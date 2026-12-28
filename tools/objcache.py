#!/usr/bin/env python3
"""objcache.py: compiled objects by content, for tools/gamelink.py.

compile_tu() here is match.compile_tu() with a store in build/cache/obj/.  The key is a hash of
everything the compiler reads: the compiler itself, the flags, the source as it is compiled (for a
target other than Black with its addresses mapped, tools/white_map.py) and every header it includes,
followed through the #include lines.  An object is reused only when all of these are equal.

A file is compiled without the store when the list cannot be made (#include MACRO) or when the text
names __FILE__, __DATE__ or __TIME__, whose value is not in the key.

Comments do not count: an object does not depend on them, and white_map also maps the addresses in the
header comments.  The defines of a target (VERSION, LANGUAGE) are part of the key only when the source or one of its
headers names them, so the targets share the objects of all other files.

    ALETHEIA_NO_OBJCACHE=1    compile everything
    ALETHEIA_OBJCACHE_CHECK=1 compile everything and stop when a stored object differs
"""
import hashlib
import os
import re
import shutil
import sys
import threading

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import match  # noqa: E402
import targets  # noqa: E402

STORE = os.path.join(ROOT, "build", "cache", "obj")
GAME = os.path.join(ROOT, "src", "game")
INCLUDE = re.compile(rb'^[ \t]*#[ \t]*include\b[ \t]*(.*)$', re.M)
NAME = re.compile(rb'["<]([^">]+)[">]')
WORD = re.compile(rb"[A-Za-z_]\w*")
DEFINE = re.compile(rb"^[ \t]*#[ \t]*define[ \t]+(\w+)", re.M)
COMMENT = re.compile(rb'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'|/\*.*?\*/|//(?:\\\r?\n|[^\n])*', re.S)
VERSION_H = os.path.join(GAME, "version.h")
PATH_MACROS = {b"__FILE__", b"__DATE__", b"__TIME__", b"__TIMESTAMP__"}
STATS = {"stored": 0, "reused": 0, "uncached": 0}
_LOCK = threading.Lock()
_FILES = {}      # path -> (stamp, content)
_FACTS = {}      # path -> (content, _facts)
_EXISTS = {}
_EXE = {}


def _read(path):
    st = os.stat(path)
    stamp = (st.st_mtime_ns, st.st_size)
    got = _FILES.get(path)
    if got is None or got[0] != stamp:
        with open(path, "rb") as fh:
            got = _FILES[path] = (stamp, fh.read())
    return got[1]


def _exe_id(version):
    if version not in _EXE:
        d = os.path.dirname(match.compiler_path(version))
        h = hashlib.sha256()
        for f in sorted(os.listdir(d)):
            p = os.path.join(d, f)
            if os.path.isfile(p) and f.lower().endswith((".exe", ".dll")):
                h.update(f.encode() + b"\0" + hashlib.sha256(_read(p)).digest())
        _EXE[version] = h.hexdigest()
    return _EXE[version]


def _facts(text):
    """(names it includes or None, its identifiers, its hash, its macros) of one file; comments do not count."""
    text = COMMENT.sub(lambda m: b" " + b"\n" * m.group(0).count(b"\n") if m.group(0)[:1] == b"/" else m.group(0),
                       text)               # the line numbers stay
    digest = hashlib.sha256(text).digest()
    names = []
    for m in INCLUDE.finditer(text):
        n = NAME.match(m.group(1).strip())
        if not n:
            names = None               # #include MACRO
            break
        names.append(n.group(1).decode("latin1"))
    return names, frozenset(WORD.findall(text)), digest, frozenset(DEFINE.findall(text))


def _file_facts(path):
    text = _read(path)
    got = _FACTS.get(path)
    if got is None or got[0] is not text:
        got = _FACTS[path] = (text, _facts(text))
    return got[1]


def _is_file(path):
    if path not in _EXISTS:
        _EXISTS[path] = os.path.isfile(path)
    return _EXISTS[path]


def _closure(src, body):
    """[(name, facts)] of the source and all its headers, or None when they cannot be listed."""
    srcdir = os.path.dirname(os.path.abspath(src))
    first = _facts(body)
    out, seen, todo = [("", first)], set(), [(srcdir, first)]
    while todo:
        here, facts = todo.pop()
        if facts[0] is None:
            return None
        for name in facts[0]:
            # every file of that name on the search path counts, whichever of them the compiler takes
            hits = set(os.path.normpath(os.path.join(d, name)) for d in {here, srcdir, GAME})
            hits = [q for q in hits if q in seen or _is_file(q)]
            if not hits:
                # a header of the native build (stddef.h under #ifndef __MWERKS__).  Had the compiler
                # needed it, the compile would have failed and nothing would be stored
                out.append(("missing " + name, _facts(b"")))
            for q in hits:
                if q not in seen:
                    seen.add(q)
                    f = _file_facts(q)
                    out.append((os.path.relpath(q, ROOT), f))
                    todo.append((os.path.dirname(q), f))
    return out


def key_of(src, version, flags, thumb, lang):
    """The hash for this compile, or None when the file has to be compiled every time."""
    target = targets.current()
    body = _read(src)
    if b"build/gen/" in body:
        import gendata
        gendata.generate_all(text=body.decode("latin1"))         # as match.compile_tu does before it compiles
    if target != "black" and "game" in os.path.abspath(src).replace("\\", "/").split("/"):
        import white_map
        body = white_map.remap_source(body.decode("latin1"), os.path.abspath(src)).encode("latin1")
    files = _closure(src, body)
    if files is None or any(PATH_MACROS & f[1] for _n, f in files):
        return None
    defines = [str(x) for x in targets.defines(target)]
    names = set(re.findall(r"[A-Za-z_]\w*", " ".join(defines))) - {"d", "D"}
    # version.h turns the defines into its own macros: a file that includes it depends on the target
    # only when something else in the list uses one of them
    names = set(n.encode() for n in names)
    vh = os.path.relpath(VERSION_H, ROOT)
    for n, f in files:
        if n == vh:
            names |= f[3]
    if names and not any(names & f[1] for n, f in files if n != vh):
        defines = []
    h = hashlib.sha256()
    for part in ["1", _exe_id(version), repr(match.BASE_FLAGS), repr(list(flags)), repr(bool(thumb)), repr(lang),
                 repr(defines), os.path.basename(src),
                 repr(sorted((k, v) for k, v in os.environ.items() if k.upper().startswith("MW")))]:
        h.update(part.encode() + b"\0")
    for n, f in sorted(files, key=lambda x: x[0]):
        h.update(n.encode() + b"\0" + f[2])
    return h.hexdigest()


def compile_tu(src, version, flags, thumb, lang, workdir):
    """match.compile_tu, from the store when the same compile was done before."""
    if os.environ.get("ALETHEIA_NO_OBJCACHE"):
        return match.compile_tu(src, version, flags, thumb, lang, workdir)
    with _LOCK:            # white_map and the header store are not made for threads
        key = key_of(src, version, flags, thumb, lang)
    path = os.path.join(STORE, key[:2], key + ".o") if key else None
    check = os.environ.get("ALETHEIA_OBJCACHE_CHECK")
    if path and os.path.exists(path) and not check:
        obj = os.path.join(workdir, "tu.o")
        shutil.copyfile(path, obj)
        STATS["reused"] += 1
        return obj, [], "", 0
    r = match.compile_tu(src, version, flags, thumb, lang, workdir)
    if r[0] is None:
        return r
    if path is None:
        STATS["uncached"] += 1
        return r
    if check and os.path.exists(path):
        if open(path, "rb").read() != open(r[0], "rb").read():
            raise RuntimeError("objcache: the stored object of %s differs from a new compile (%s)" % (src, path))
        STATS["reused"] += 1
        return r
    os.makedirs(os.path.dirname(path), exist_ok=True)
    tmp = "%s.%d.%d" % (path, os.getpid(), threading.get_ident())
    shutil.copyfile(r[0], tmp)
    os.replace(tmp, path)
    STATS["stored"] += 1
    return r

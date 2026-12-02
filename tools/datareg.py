#!/usr/bin/env python3
"""datareg.py: build the data object registry (layout/data_objects.json).

The registry lists standalone data objects of a region's data tail: address,
size, kind, name and, for pointer-bearing kinds, the target addresses.  It
holds NO data values: numeric tables are described by element type and count
only, strings by size only.  tools/datagen.py turns registry + the user's own
extracted image into typed C in a gitignored folder.

The classifier reads the image bytes (to decide kinds) and the disassembly
listings under asm/ (to find the tail and the object boundaries).  Only its
output, addresses/sizes/types/counts/names, is committed.

kinds: string, numeric (elem u8/u16/u32 + count), pointer_table (targets),
       struct (fields runs of u32/ptr + targets), zero, raw (byte array)

Regions: arm9 (fixed scout range), every overlay ovNNN (tail = everything
after the last traced code line of the overlay listing, or after the last
function of layout/function_addrs.tsv that starts beyond it: a callback that only
a data table names is not traced by the listing, see tools/codeasdata.py) and twl (the DSi-mode
block: the byte ranges between the src/game/twl files, TWL_RANGES, kept under the registry key twl_data; names from
TWL_NAMES, function targets named by layout/function_addrs.tsv).  Each object also
carries "ev", the evidence classes that fix its start: tail (region start),
label (listing label), datamap (layout/data_objects.txt, arm9), pool (a code
literal pool word names it), ptr (a pointer stored in the tail names it),
matched (a symbols: block of matched code names it), str (string split),
fnword (a cut that --retype-funcwords makes to type function words).  An
object whose ev is only tail/str has no outside witness for its start: it is a
boundary kept as large as the evidence allows.

usage: python tools/datareg.py [--region arm9 --region ov203 ...]
                               (no --region: arm9 and every overlay)
       python tools/datareg.py --report     per-region coverage table
       python tools/datareg.py --retype-cross [--region ovNNN ...]
                                            retype only the objects that point at functions of an
                                            overlay loaded with theirs; boundaries stay
                                            (externs of such targets carry "region")
       python tools/datareg.py --retype-idtables
                                            retype only the tables of ID_TABLES, whose rows name
                                            the overlay of their pointers; boundaries stay
                                            ("region" is a list when several overlays share an address)
       python tools/datareg.py --retype-funcwords
                                            type as pointers the overlay data words that hold a function
                                            of their overlay or arm9 that src/game names nowhere else
"""
from __future__ import annotations

import argparse
import json
import os
import re
import struct
import sys
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REG_PATH = os.path.join(ROOT, "layout", "data_objects.json")
ASM = os.path.join(ROOT, "asm")

# Default regions: the ARM9 standalone tail (scout range) and the ov203 pilot.
ARM9_TAIL = (0x0209D86C, 0x020A9E80)

# twl: the bytes of the DSi block that no src/game/twl file writes (the gaps of tools/twllink.py with
# --image-gaps): the embedded DSP component, a pointer table of mi_sharedWram.c, the strings and one
# variable of the DSP files, and the zero padding up to the bss.  A range must lie between two files.
TWL_RANGES = ((0x02707CB4, 0x0272E9E8), (0x027301E0, 0x02730210), (0x02732D54, 0x02732D7C),
              (0x02732D81, 0x02732DA0))
# The registry key of region twl.  It is not "twl": tools/gamegaps.py and tools/tuboundary.py read the
# key of a region as "the data tail starts at range[0]", which is wrong for a block with data in the middle.
REG_KEY = {"twl": "twl_data"}
# twl object names, from the code that uses each object (see docs/WHITE.md "twl data")
TWL_NAMES = {
    0x02707CB4: "DSPi_StaticComponentG711",    # FS_CreateFileFromMemory(file, data, ...) in DSPi_OpenStaticComponentG711Core
    0x027301E0: "MIi_GetWramBankMasterFuncs",  # MI_GetWramBankMaster: funcs[type](bank), the _A/_B/_C functions
    0x027301EC: "MIi_GetWramMapStartFuncs",    # MI_GetWramMapStart
    0x027301F8: "MIi_SetWramBankEnableFuncs",  # MIi_SetWramBankEnable
    0x02730204: "MIi_SetWramBankMasterFuncs",  # MIi_SetWramBankMaster
    0x02732D54: "DSPi_ProcessNameFlagged",     # STD_CompareString(name, ...) == 0 sets flags |= 1
    0x02732D64: "DSPi_SegNameDataA",           # STD_SearchString(name, ...), bank A, flags & 8
    0x02732D68: "DSPi_SegNameDataAHigh",       # the same, size + 0x20000
    0x02732D6C: "DSPi_SegNameDataB",           # bank B, flags & 0x10
    0x02732D70: "DSPi_SegNameDataBHigh",
    0x02732D74: "DSPi_DefaultProcessName",     # DSP_InitProcessContext: src == 0
    0x02732D81: "twl_pad_02732D81",            # linker alignment up to the bss
}
# kind overrides where the byte classifier cannot know: the variable DSPi_SoundPriority is a word
TWL_FORCE = {0x02732D78: {"kind": "numeric", "elem": "u32", "count": 1, "name": "DSPi_SoundPriority"}}

CODE_RE = re.compile(r"/\* ([0-9A-F]{8})  ((?:[0-9A-F]{2} ?)+)")
DATA_RE = re.compile(r"^\s*\.(word|byte|short|hword)\s+(\S+)\s+/\* ([0-9A-F]{8})")
LABEL_RE = re.compile(r"^([A-Za-z_][A-Za-z0-9_]*):")
SIZES = {"word": 4, "byte": 1, "short": 2, "hword": 2}


def hx(v):
    return "0x%08X" % v


def load_layout():
    with open(os.path.join(ROOT, "layout", "layout.json"), encoding="utf-8") as fh:
        return json.load(fh)


def region_image(layout, region):
    """(base, image bytes, listing path) of one region."""
    ex = os.path.join(ROOT, layout["extract_dir"])
    if region == "arm9":
        st = layout["arm9"]["static"]
        with open(os.path.join(ex, "arm9_dec.bin"), "rb") as fh:
            img = fh.read()
        return (st["ram_start"], img[st["src_offset"]:st["src_offset"] + st["size"]],
                os.path.join(ASM, "arm9", "main.s"))
    if region == "twl":
        t = layout["twl"]
        with open(os.path.join(ex, t["decompressed_file"]), "rb") as fh:
            img = fh.read()
        return (t["ram_start"], img[t["src_offset"]:t["src_offset"] + t["code_size"]],
                os.path.join(ASM, "twl", "twl.s"))
    m = re.fullmatch(r"ov(\d{3})", region)
    if not m:
        raise SystemExit("unknown region %r" % region)
    oid = int(m.group(1))
    for o in layout["overlays"]:
        if o["id"] == oid:
            with open(os.path.join(ex, o["decompressed_file"].replace("/", os.sep)), "rb") as fh:
                img = fh.read()
            return (o["ram_start"], img[:o["code_size"]],
                    os.path.join(ASM, "overlays", "ov%03d.s" % oid))
    raise SystemExit("no overlay %r" % region)


def scan_listing(path):
    """-> (last code end, data line list [(addr,size)], labels {addr:name},
    word values [(site, value)])."""
    code_end = 0
    data = []
    labels = {}
    words = []
    with open(path, "r", encoding="utf-8", errors="replace") as fh:
        for line in fh:
            m = DATA_RE.match(line)
            if m:
                a = int(m.group(3), 16)
                data.append((a, SIZES[m.group(1)]))
                if m.group(1) == "word":
                    try:
                        words.append((a, int(m.group(2), 0)))
                    except ValueError:
                        pass
                continue
            m = CODE_RE.search(line)
            if m:
                a = int(m.group(1), 16)
                n = len(m.group(2).split())
                if a + n > code_end:
                    code_end = a + n
                continue
            m = LABEL_RE.match(line)
            if m:
                name = m.group(1)
                h = re.search(r"([0-9A-F]{8})$", name)
                if h:
                    labels.setdefault(int(h.group(1), 16), name)
    return code_end, data, labels, words


SYM_RE = re.compile(r"^\s*\*\s+\S+\s+(0x[0-9A-Fa-f]{8})")
REGION_RE = re.compile(r"^ \* region:\s+(ov\d{3})")


def load_matched_addrs():
    """{region: set(addresses)} named by the symbols: blocks of matched overlay
    code (src/matched/ov, src/matched/ov_sdk).  Read-only; headers only."""
    out = {}
    for sub in ("ov", "ov_sdk"):
        d = os.path.join(ROOT, "src", "matched", sub)
        if not os.path.isdir(d):
            continue
        for fn in os.listdir(d):
            if not fn.endswith(".c"):
                continue
            region = None
            in_sym = False
            with open(os.path.join(d, fn), encoding="utf-8", errors="replace") as fh:
                for line in fh:
                    if not line.startswith(" *"):
                        if region and line.startswith("#"):
                            break
                        if line.startswith("/*") or line.strip() == "":
                            continue
                        break
                    m = REGION_RE.match(line)
                    if m:
                        region = m.group(1)
                        continue
                    if line.startswith(" * symbols:"):
                        in_sym = True
                        continue
                    if in_sym:
                        m = SYM_RE.match(line)
                        if m and region:
                            out.setdefault(region, set()).add(int(m.group(1), 16))
                        elif line.strip() == "*":
                            in_sym = False
    return out


def load_datamap_starts():
    out = set()
    p = os.path.join(ROOT, "layout", "data_objects.txt")
    if not os.path.isfile(p):
        return out
    with open(p, encoding="utf-8") as fh:
        for line in fh:
            if line.startswith("#"):
                continue
            t = line.split()
            if len(t) >= 3 and t[0] == "arm9" and t[2] in ("pool", "string", "data-decl", "table-guess"):
                out.add(int(t[1], 16))
    return out


# --------------------------------------------------------------------------
# classification
# --------------------------------------------------------------------------

def is_zero(b):
    return not any(b)


def string_like(b):
    if len(b) < 2 or 0 not in b:
        return False
    pr = sum(1 for c in b if 0x20 <= c < 0x7F)
    cov = sum(1 for c in b if 0x20 <= c < 0x7F or c == 0)
    return pr >= 0.35 * len(b) and cov >= 0.9 * len(b) and pr >= 2


def split_strings(addr, b):
    """Split a string-like segment after each terminator that precedes the
    next printable run; trailing NULs stay with the previous string."""
    cuts = [0]
    i = 0
    n = len(b)
    while i < n:
        while i < n and b[i] != 0:
            i += 1
        while i < n and b[i] == 0:
            i += 1
        if i < n:
            cuts.append(i)
    cuts.append(n)
    return [(addr + cuts[k], b[cuts[k]:cuts[k + 1]]) for k in range(len(cuts) - 1)]


def has_stride(b):
    n = len(b)
    if n < 16:
        return True
    for st in range(2, min(64, n // 2) + 1):
        good = 0
        for col in range(st):
            c = Counter(b[col::st])
            tot = sum(c.values())
            if tot and c.most_common(1)[0][1] >= 0.6 * tot:
                good += 1
        if good >= 0.5 * st:
            return True
    return False


def numeric_elem(addr, b):
    n = len(b)
    if addr % 4 == 0 and n % 4 == 0:
        w = struct.unpack("<%dI" % (n // 4), b)
        if sum(1 for x in w if x >= 0x10000) >= 0.3 * len(w):
            return "u32", n // 4
    if addr % 2 == 0 and n % 2 == 0:
        h = struct.unpack("<%dH" % (n // 2), b)
        if sum(1 for x in h if x >= 0x100) >= 0.3 * len(h):
            return "u16", n // 2
    return "u8", n


# Functions of other overlays the current region's data may point at (see cross_overlay_entries):
# {start: (overlay, thumb)}.  Set per region by build_region; empty for arm9 and twl.
CROSS = {}


def resolve(v, syms):
    """(target address, addend) if v names a known symbol (thumb bit aware).
    A function of another overlay (CROSS) matches only its exact entry: start + 1 for Thumb,
    start for ARM."""
    if v in syms and not CROSS.get(v, (None, False))[1]:
        return v, 0
    if v & 1 and (v - 1) in syms and CROSS.get(v - 1, (None, True))[1]:
        return v - 1, 1
    return None


SYMLINE_REGION_RE = re.compile(r"^ \*\s+\w+\s+0x[0-9A-Fa-f]{8}\s+(?:thumb|arm)\s+(ov\d{3})\b", re.M)


def cross_overlay_entries(layout, region):
    """{start: (overlay, thumb)} of the functions of the overlays that `region` is loaded with.

    An overlay counts as loaded with `region` when the region's own src/game code calls into it
    (a symbols: line that names the overlay) and its RAM range does not overlap the region's.
    A start is kept only when no other overlay outside the region's range has a function there,
    named or not: the word alone cannot say which one it means (the field gimmick and event tables
    of ov021, whose overlay depends on the map: ID_TABLES types those from the row's overlay id).
    build_region and retype_cross also refuse an
    object whose targets lie in two overlays that overlap each other (they are never loaded together)."""
    rng = {}
    for o in layout["overlays"]:
        rng["ov%03d" % o["id"]] = (o["ram_start"], o["ram_start"] + o["code_size"])
    if region not in rng:
        return {}
    lo, hi = rng[region]
    named = set()
    d = os.path.join(ROOT, "src", "game", region)
    for dirpath, _dirs, files in os.walk(d):
        for f in files:
            if f.endswith((".c", ".h")):
                with open(os.path.join(dirpath, f), encoding="utf-8", errors="replace") as fh:
                    named.update(SYMLINE_REGION_RE.findall(fh.read()))
    outside = {x for x in rng if x != region and not (rng[x][0] < hi and lo < rng[x][1])}
    named &= outside
    seen = {}
    path = os.path.join(ROOT, "layout", "function_addrs.tsv")
    with open(path, encoding="utf-8") as fh:
        next(fh)
        for line in fh:
            t = line.rstrip("\n").split("\t")
            if t[0] in outside:
                seen.setdefault(int(t[1], 16), set()).add((t[0], t[3] == "thumb"))
    return {a: next(iter(s)) for a, s in seen.items() if len(s) == 1 and next(iter(s))[0] in named}


def cross_targets_conflict(layout, c, syms):
    """True when classification `c` points into two overlays of CROSS that overlap in RAM."""
    regs = []
    for t in c.get("targets", []):
        if t:
            r = resolve(int(t, 16), syms)
            if r and r[0] in CROSS:
                regs.append(CROSS[r[0]][0])
    return overlays_overlap(layout, regs)


def overlays_overlap(layout, regions):
    """True when two of the overlays `regions` overlap in RAM (they are never loaded together)."""
    rng = {"ov%03d" % o["id"]: (o["ram_start"], o["ram_start"] + o["code_size"]) for o in layout["overlays"]}
    rs = sorted(set(regions))
    return any(rng[x][0] < rng[y][1] and rng[y][0] < rng[x][1] for i, x in enumerate(rs) for y in rs[i + 1:])


def classify(addr, b, syms):
    n = len(b)
    if is_zero(b):
        return {"kind": "zero"}
    if string_like(b):
        return {"kind": "string"}
    if addr % 4 == 0 and n % 4 == 0 and n >= 4:
        words = struct.unpack("<%dI" % (n // 4), b)
        nres = sum(1 for w in words if w and resolve(w, syms))
        if nres:
            others = sum(1 for w in words if w and not resolve(w, syms))
            targets = [hx(w) if w and resolve(w, syms) else 0 for w in words]
            if others == 0 and nres >= 0.5 * sum(1 for w in words if w) and nres >= 1:
                # every non-zero word is a named target (zeros are null slots)
                return {"kind": "pointer_table", "count": len(words),
                        "targets": [hx(w) if w else 0 for w in words]}
            if nres >= 0.2 * len(words):
                fields = []
                tg = []
                for w in words:
                    t = "ptr" if (w and resolve(w, syms)) else "u32"
                    if t == "ptr":
                        tg.append(hx(w))
                    if fields and fields[-1][0] == t:
                        fields[-1][1] += 1
                    else:
                        fields.append([t, 1])
                return {"kind": "struct", "fields": fields, "targets": tg}
    if n > 16 and not has_stride(b):
        return {"kind": "raw"}
    e, c = numeric_elem(addr, b)
    return {"kind": "numeric", "elem": e, "count": c}


# --------------------------------------------------------------------------

def region_functions(region):
    """{start: end} of the functions layout/function_addrs.tsv gives region."""
    out = {}
    path = os.path.join(ROOT, "layout", "function_addrs.tsv")
    if not os.path.isfile(path):
        return out
    with open(path, encoding="utf-8") as fh:
        next(fh)
        for line in fh:
            t = line.rstrip("\n").split("\t")
            if t[0] == region:
                a = int(t[1], 16)
                out[a] = a + int(t[4])
    return out


def build_region(layout, region, lo_hi, arm9_labels, datamap, old_names, matched=None,
                 arm9_data=None):
    base, img, listing = region_image(layout, region)
    code_end, data, labels, words = scan_listing(listing)
    if region != "arm9":
        # functions of src/game that the listing did not trace (named only by a
        # data table) are code: the tail starts after them, and they are
        # function targets of the tail's pointers
        # (a function that starts before the listing's last code line keeps
        # its literal pool in the tail, as before)
        traced_end = code_end
        for a, e in region_functions(region).items():
            if a >= traced_end:
                code_end = max(code_end, e)
            labels.setdefault(a, "func_%08X" % a)
    if lo_hi:
        lo, hi = lo_hi
    else:
        cand = [a for a, s in data if a >= code_end]
        if not cand:
            return None
        lo = min(cand)
        hi = max(a + s for a, s in data)
        hi = min(hi, base + len(img))
    if lo >= hi:
        return None
    b = img[lo - base:hi - base]

    ev = {lo: {"tail"}}
    for a in labels:
        if lo < a < hi:
            ev.setdefault(a, set()).add("label")
    if region == "arm9":
        for a in datamap:
            if lo < a < hi:
                ev.setdefault(a, set()).add("datamap")
    for site, v in words:
        if lo < v < hi:
            ev.setdefault(v, set()).add("ptr" if lo <= site < hi else "pool")
    for a in (matched or {}).get(region, ()):
        if lo < a < hi:
            ev.setdefault(a, set()).add("matched")
    starts = set(ev)
    # externs: labelled addresses outside the tail
    known = dict((a, n) for a, n in labels.items())
    if region != "arm9":
        for a, n in arm9_labels.items():
            known.setdefault(a, n)
        for a, n in (arm9_data or {}).items():
            known.setdefault(a, n)
    else:
        for a in datamap:
            known.setdefault(a, "g_%08X" % a)

    segs = []
    order = sorted(starts)
    for i, s in enumerate(order):
        e = order[i + 1] if i + 1 < len(order) else hi
        segs.append((s, b[s - lo:e - lo]))

    # symbol universe for pointer resolution: in-tail starts (grow as strings
    # split, but strings are never pointer targets of interest) + externs
    # + the functions of the overlays loaded with this one.
    syms = set(starts) | {a for a in known if not (lo <= a < hi)}
    CROSS.clear()
    if region != "arm9":
        CROSS.update(cross_overlay_entries(layout, region))
        syms |= set(CROSS)

    objs = []
    cross_saved = dict(CROSS)
    for s, sb in segs:
        c = classify(s, sb, syms)
        if cross_saved and cross_targets_conflict(layout, c, syms):
            CROSS.clear()
            c = classify(s, sb, syms - set(cross_saved))
            CROSS.update(cross_saved)
        if c["kind"] == "string":
            for k, (a2, sb2) in enumerate(split_strings(s, sb)):
                e2 = set(ev[s]) if k == 0 else {"str"}
                objs.append((a2, sb2, {"kind": "string"} if not is_zero(sb2) else {"kind": "zero"}, e2))
        else:
            objs.append((s, sb, c, ev[s]))
    externs = {}
    out = []
    # a function of src/game is code even where the listing traced no label (the arm9
    # three-word jump functions of the NNS Gfd VRAM tables sit in the data map)
    src_funcs = set(region_functions("arm9")) | set(region_functions(region))
    for a, sb, c, e in objs:
        o = {"addr": hx(a), "size": len(sb), "kind": c["kind"],
             "name": old_names.get(a, "g_%08X" % a)}
        for k in ("elem", "count", "fields", "targets"):
            if k in c:
                o[k] = c[k]
        o["ev"] = ",".join(x for x in EV_ORDER if x in e)
        out.append(o)
        for t in c.get("targets", []):
            if t:
                v = int(t, 16)
                r = resolve(v, syms)
                if r and r[0] in CROSS and r[0] not in known:
                    externs[r[0]] = {"addr": hx(r[0]), "name": "func_%08X" % r[0], "kind": "func",
                                     "region": CROSS[r[0]][0]}
                elif r and not (lo <= r[0] < hi):
                    nm = known.get(r[0], "g_%08X" % r[0])
                    kind = "func" if nm.startswith("func_") or r[0] in src_funcs else "data"
                    externs[r[0]] = {"addr": hx(r[0]), "name": ("func_%08X" % r[0]) if kind == "func" else (arm9_data or {}).get(r[0], "g_%08X" % r[0]),
                                     "kind": kind}
    return {"base": hx(base), "range": [hx(lo), hx(hi)], "objects": out,
            "externs": [externs[k] for k in sorted(externs)]}


def twl_functions():
    """[(address, size, name, file stem)] of the functions of src/game/twl (layout/function_addrs.tsv)."""
    out = []
    with open(os.path.join(ROOT, "layout", "function_addrs.tsv"), encoding="utf-8") as fh:
        next(fh)
        for line in fh:
            t = line.rstrip("\n").split("\t")
            if t[0] == "twl":
                out.append((int(t[1], 16), int(t[4]), t[2], os.path.splitext(os.path.basename(t[5]))[0]))
    return sorted(out)


def build_twl(layout, old_names):
    """The registry region `twl`: the objects of TWL_RANGES.  Each object carries "owner", the
    twl source file whose code refers to it first (its companion is named after that file)."""
    base, img, listing = region_image(layout, "twl")
    _ce, _data, _labels, words = scan_listing(listing)
    funcs = twl_functions()
    fstart = {a: (n, f) for a, _s, n, f in funcs}
    inside = lambda v: any(lo <= v < hi for lo, hi in TWL_RANGES)

    def owner_of(addr):
        sites = sorted(site for site, v in words if v == addr and not inside(site))
        for site in sites:
            for a, sz, _n, f in funcs:
                if a <= site < a + sz:
                    return f
        # a literal pool lies after its function: take the function before it
        for site in sites:
            prev = [x for x in funcs if x[0] <= site]
            if prev:
                return prev[-1][3]
        return None

    objs = []
    externs = {}
    for lo, hi in TWL_RANGES:
        b = img[lo - base:hi - base]
        starts = {lo} | {v for site, v in words if lo < v < hi and not inside(site)}
        starts |= {a for a in TWL_FORCE if lo < a < hi} | {a for a in TWL_NAMES if lo < a < hi}
        order = sorted(starts)
        syms = set(order) | set(fstart)
        for i, st in enumerate(order):
            e = order[i + 1] if i + 1 < len(order) else hi
            sb = b[st - lo:e - lo]
            if st in TWL_FORCE:
                c = {k: v for k, v in TWL_FORCE[st].items() if k != "name"}
            elif len(sb) > 0x1000:
                c = {"kind": "raw"}          # an embedded binary image: no classifier
            else:
                c = classify(st, sb, syms)
            parts = [(st, sb, c)]
            if c["kind"] == "string":
                parts = [(a2, sb2, {"kind": "string"} if not is_zero(sb2) else {"kind": "zero"})
                         for a2, sb2 in split_strings(st, sb)]
            for a2, sb2, c2 in parts:
                nm = TWL_FORCE.get(a2, {}).get("name") or TWL_NAMES.get(a2) or old_names.get(a2) or "g_%08X" % a2
                o = {"addr": hx(a2), "size": len(sb2), "kind": c2["kind"], "name": nm}
                for k in ("elem", "count", "fields", "targets"):
                    if k in c2:
                        o[k] = c2[k]
                ow = owner_of(a2)
                if ow:
                    o["owner"] = ow
                objs.append(o)
                for t in c2.get("targets", []):
                    if t:
                        r = resolve(int(t, 16), syms)
                        if r and r[0] in fstart:
                            externs[r[0]] = {"addr": hx(r[0]), "name": fstart[r[0]][0], "kind": "func"}
    return {"base": hx(base), "range": [hx(TWL_RANGES[0][0]), hx(TWL_RANGES[-1][1])],
            "ranges": [[hx(a), hx(b)] for a, b in TWL_RANGES],
            "objects": objs, "externs": [externs[k] for k in sorted(externs)]}


EV_ORDER = ("matched", "pool", "label", "datamap", "ptr", "str", "tail", "fnword")


def dump(reg, path):
    lines = ["{"]
    lines.append('"tool": "datareg.py", "version": 1,')
    lines.append('"note": "addresses, sizes, types, counts and names only; contains no game data",')
    lines.append('"regions": {')
    rk = list(reg["regions"])
    for ri, r in enumerate(rk):
        R = reg["regions"][r]
        lines.append('%s: {"base": %s, "range": %s,' % (json.dumps(r), json.dumps(R["base"]), json.dumps(R["range"])))
        if "ranges" in R:
            lines.append('"ranges": %s,' % json.dumps(R["ranges"]))
        lines.append('"objects": [')
        for i, o in enumerate(R["objects"]):
            lines.append(json.dumps(o, separators=(", ", ": ")) + ("," if i + 1 < len(R["objects"]) else ""))
        lines.append('],')
        lines.append('"externs": [')
        for i, o in enumerate(R["externs"]):
            lines.append(json.dumps(o, separators=(", ", ": ")) + ("," if i + 1 < len(R["externs"]) else ""))
        lines.append(']}' + ("," if ri + 1 < len(rk) else ""))
    lines.append("}}")
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")


HDR_DATA = re.compile(r"classified\s+0x[0-9A-F]+ bytes code \([0-9.]+%\), 0x([0-9A-F]+) bytes data")


def listing_data_bytes(layout, region):
    """Data bytes the listing header reports for the region (ovstats' figure)."""
    _b, _i, path = region_image(layout, region)
    with open(path, encoding="utf-8", errors="replace") as fh:
        for _ in range(30):
            m = HDR_DATA.search(fh.readline())
            if m:
                return int(m.group(1), 16)
    return 0


def report(layout, reg):
    rows = []
    for r in reg:
        if r in ("arm9", "twl_data"):
            continue
        R = reg[r]
        cov = sum(o["size"] for o in R["objects"])
        rows.append((r, len(R["objects"]), cov, listing_data_bytes(layout, r)))
    print("%-6s %8s %10s %12s %12s" % ("region", "objects", "covered B", "listing data", "undescribed"))
    to = tc = td = 0
    for r, n, c, d in rows:
        print("%-6s %8d %10d %12d %12d" % (r, n, c, d, max(d - c, 0)))
        to += n
        tc += c
        td += d
    all_ov = [o["id"] for o in layout["overlays"]]
    missing = ["ov%03d" % i for i in all_ov if "ov%03d" % i not in reg]
    print("overlays: %d regions with a tail, %d objects, %d B covered of %d B listing data "
          "(%d B undescribed; %d overlays without a tail: %s)"
          % (len(rows), to, tc, td, td - tc, len(missing), " ".join(missing)))


def retype_cross(layout, reg, regions):
    """Retype, in place, the objects of an existing registry that hold pointers to functions of an
    overlay loaded with theirs (cross_overlay_entries).  Object boundaries, names and every other
    object stay as they are; an object is changed only when its old classification reproduces
    without those functions (otherwise it is reported and left alone)."""
    total = Counter()
    for r in regions:
        R = reg.get(r)
        if R is None or not re.fullmatch(r"ov\d{3}", r):
            continue
        cross = cross_overlay_entries(layout, r)
        if not cross:
            continue
        base, img, _ = region_image(layout, r)
        old_syms = {int(o["addr"], 16) for o in R["objects"]} | {int(e["addr"], 16) for e in R["externs"]}
        for o in R["objects"]:
            for t in o.get("targets", []):
                if t:
                    v = int(t, 16)
                    old_syms.add(v & ~1 if v & 1 and (v & ~1) not in old_syms and v not in old_syms else v)
        ext = {int(e["addr"], 16): e for e in R["externs"]}
        for o in R["objects"]:
            if o["kind"] in ("string", "zero"):
                continue
            a = int(o["addr"], 16)
            b = img[a - base:a - base + o["size"]]
            CROSS.clear()
            before = classify(a, b, old_syms)
            CROSS.update(cross)
            after = classify(a, b, old_syms | set(cross))
            new_t = [int(t, 16) for t in after.get("targets", []) if t]
            hits = [v for v in new_t if resolve(v, old_syms | set(cross)) and resolve(v, set(cross)) and
                    resolve(v, set(cross))[0] in cross]
            if not hits:
                continue
            if overlays_overlap(layout, [cross[resolve(v, set(cross))[0]][0] for v in hits]):
                print("%s %s: targets in overlays that are never loaded together, left alone" % (r, o["name"]))
                continue
            want ={k: o[k] for k in ("kind", "elem", "count", "fields", "targets") if k in o}
            if before != want:
                print("%s %s: old type does not reproduce, left alone" % (r, o["name"]))
                continue
            new = {"addr": o["addr"], "size": o["size"], "kind": after["kind"], "name": o["name"]}
            for k in ("elem", "count", "fields", "targets"):
                if k in after:
                    new[k] = after[k]
            new["ev"] = o["ev"]
            o.clear()
            o.update(new)
            for v in hits:
                s = resolve(v, set(cross))[0]
                ext.setdefault(s, {"addr": hx(s), "name": "func_%08X" % s, "kind": "func", "region": cross[s][0]})
            total[r] += len(hits)
            print("%s %s: %d words point into %s" % (r, o["name"], len(hits),
                  ",".join(sorted({cross[resolve(v, set(cross))[0]][0] for v in hits}))))
        R["externs"] = [ext[k] for k in sorted(ext)]
    CROSS.clear()
    print("retyped words:", dict(total), "total", sum(total.values()))


# Tables whose rows name the overlay their pointers go into.  The value of a word alone cannot
# say which overlay it means (the gimmick and effect overlays share one RAM window), but the
# code loads the overlay of the row before it uses the row's pointers, so the row's overlay id
# is the evidence.  Per table: region, first row, rows, row stride, pointer offsets in the row,
# where the overlay id is (("row", offset) or ("table", address, stride)), and the target kind.
#   weather.c WEATHER_LoadOverlay(gWeatherTable[i].overlayId), then .taskParam
#   field_gimmick.c GF_OVERLAY_Load(gFieldGimmickOverlayIds[id]), then the init/exit/update tables
#   enceff.c ENCEFF_LoadOverlay(d_021DB4FC[kind].overlayId), then .build and .update
#   event_shortcut_menu.c GAMESYSTEM_CallProc(.., d_021712CC[i].overlayId, .procTemplate, ..); row 9 has
#     overlay id -1 because its init (EVENT_FIELD_PROCLINK_CreateMailParam) loads ov136 itself
#   irc_compatible.c PROCSYS_Push(.., IRC_COMPATIBLE_StepTable[i].overlayId, .procData, ..)
#   br_main.c PROCSYS_Push(.., scenes[i].procId, .procDescriptor, ..)
#   wifibattlematch_sys.c PROCSYS_Push of d_02213C58[i] (WIFIBATTLEMATCH_SYS_CreateProcWork); row 8 has
#     overlay id -1: ov199 loads ov093 itself and its symbols place data_021EFDAC there
#   br_proc_sys.c PROCSYS_Push(.., ops->overlayId, ops->procData, ..) over d_02200254 (BrProcOps)
# An optional last element maps a row to its overlay where the code, not the row, names it.
# A word that points inside the table's own region stays a local pointer.
ID_TABLES = [
    ("ov021", 0x021D8868, 15, 8, (0,), ("row", 4), "data"),          # gWeatherTable
    ("ov021", 0x021D9CBC, 55, 4, (0,), ("table", 0x021D9D98, 4), "func"),  # gFieldGimmickInitFuncs
    ("ov021", 0x021D9BE0, 55, 4, (0,), ("table", 0x021D9D98, 4), "func"),  # gFieldGimmickExitFuncs
    ("ov021", 0x021D9E74, 55, 4, (0,), ("table", 0x021D9D98, 4), "func"),  # gFieldGimmickCallbackTbl
    ("ov021", 0x021DB4FC, 0x25, 0x14, (0, 4), ("row", 8), "func"),   # d_021DB4FC (EncEffEntry)
    ("ov010", 0x021712CC, 12, 24, (4,), ("row", 0), "data", {9: 136}),  # d_021712CC (ShortcutProc)
    ("ov101", 0x021B74B8, 5, 16, (4,), ("row", 0), "data"),          # IRC_COMPATIBLE_StepTable
    ("ov187", 0x0220B2A0, 2, 16, (4,), ("row", 0), "data"),          # d_0220B2A0 (BrSceneEntry)
    ("ov199", 0x02213C58, 9, 16, (4,), ("row", 0), "data", {8: 93}),  # d_02213C58 (WifiBattleMatchSysStep)
    ("ov186", 0x02200254, 13, 20, (0,), ("row", 8), "data"),         # d_02200254 (BrProcOps)
]


def retype_id_tables(layout, reg):
    """Retype, in place, the objects that ID_TABLES covers.  A data word must lie in the row's
    overlay.  A code word must start a function of the row's overlay, or else of exactly one
    overlay outside the region (ov077 holds the update of the ov079..ov081 effects, which load it
    with them).  Boundaries, names and ev stay; externs carry the overlay, or a list of overlays
    when rows of one table name the same address in several."""
    rng = {"ov%03d" % o["id"]: (o["ram_start"], o["ram_start"] + o["code_size"]) for o in layout["overlays"]}
    starts = {}
    with open(os.path.join(ROOT, "layout", "function_addrs.tsv"), encoding="utf-8") as fh:
        next(fh)
        for line in fh:
            t = line.rstrip("\n").split("\t")
            if t[0] in rng:
                starts.setdefault(int(t[1], 16), set()).add(t[0])
    for spec in ID_TABLES:
        region, first, rows, stride, poffs, idloc, kind = spec[:7]
        row_ov = spec[7] if len(spec) > 7 else {}
        R = reg[region]
        base, img, _ = region_image(layout, region)
        lo, hi = rng[region]
        word = lambda a: struct.unpack_from("<I", img, a - base)[0]
        ptrs = {}                                   # address of the word -> (value, overlay)
        for i in range(rows):
            row = first + i * stride
            ov = word(row + idloc[1]) if idloc[0] == "row" else word(idloc[1] + i * idloc[2])
            ov = row_ov.get(i, ov)
            ovr = "ov%03d" % ov
            for off in poffs:
                v = word(row + off)
                if v == 0 or lo <= v < hi:
                    continue
                if kind == "data":
                    if not rng[ovr][0] <= v < rng[ovr][1]:
                        raise SystemExit("%s %08X row %d: %08X is not in %s" % (region, first, i, v, ovr))
                    ptrs[row + off] = (v, ovr)
                    continue
                s = starts.get(v & ~1, set())
                if ovr in s:
                    ptrs[row + off] = (v, ovr)
                else:
                    out = sorted(x for x in s if not (rng[x][0] < hi and lo < rng[x][1]))
                    if len(out) != 1:
                        raise SystemExit("%s %08X row %d: %08X starts no function of %s, candidates %s"
                                         % (region, first, i, v, ovr, out))
                    ptrs[row + off] = (v, out[0])
        end = first + rows * stride
        ext = {int(e["addr"], 16): e for e in R["externs"]}
        for o in R["objects"]:
            a = int(o["addr"], 16)
            if a < first < a + o["size"]:
                raise SystemExit("%s %s starts before table %08X and runs into it" % (region, o["name"], first))
            if not (first <= a < end):
                continue
            if a % 4 or o["size"] % 4:
                raise SystemExit("%s %s in table %08X is not word aligned" % (region, o["name"], first))
            words = [(a + 4 * k, word(a + 4 * k)) for k in range(o["size"] // 4)]
            if not any(w in ptrs for w, _v in words):
                continue
            # the pointers the object already holds stay pointers
            had = set()
            if o["kind"] == "pointer_table":
                had = {w for w, v in words if v}
            elif o["kind"] == "struct":
                k = 0
                for t, c in o["fields"]:
                    if t == "ptr":
                        had |= {a + 4 * (k + j) for j in range(c)}
                    k += c
            ptr_words = set(ptrs) | had
            new = {"addr": o["addr"], "size": o["size"], "name": o["name"]}
            if all(v == 0 or w in ptr_words for w, v in words):
                new["kind"] = "pointer_table"
                new["count"] = len(words)
                new["targets"] = [hx(v) if v else 0 for _w, v in words]
            else:
                fields, tg = [], []
                for w, v in words:
                    t = "ptr" if w in ptr_words else "u32"
                    if t == "ptr":
                        tg.append(hx(v))
                    if fields and fields[-1][0] == t:
                        fields[-1][1] += 1
                    else:
                        fields.append([t, 1])
                new["kind"] = "struct"
                new["fields"] = fields
                new["targets"] = tg
            new = {k: new[k] for k in ("addr", "size", "kind", "name", "count", "fields", "targets") if k in new}
            new["ev"] = o["ev"]
            o.clear()
            o.update(new)
            n = 0
            for w, _v in words:
                if w not in ptrs:
                    continue
                v, ovr = ptrs[w]
                s = v if kind == "data" else v & ~1
                e = ext.setdefault(s, {"addr": hx(s), "name": ("g_%08X" if kind == "data" else "func_%08X") % s,
                                       "kind": kind})
                if e["kind"] != kind or (lo <= s < hi) or ("region" not in e and len(e) > 3):
                    raise SystemExit("%s: extern %08X clashes: %r" % (region, s, e))
                have = e.get("region", [])
                have = set([have] if isinstance(have, str) else have) | {ovr}
                e["region"] = sorted(have)[0] if len(have) == 1 else sorted(have)
                n += 1
            print("%s %s: %d words point into the row's overlay" % (region, o["name"], n))
        R["externs"] = [ext[k] for k in sorted(ext)]


# Function words that src/game also reaches by name, typed from the code that uses the word.
FUNC_WORD_EXTRA = {
    ("ov213", 0x021BAE68),   # literal of the jump function at 0x021BAE64 (ldr r3, [pc]; bx r3) to G3D_SYSTEM_DrawEnd
}
_DECL_PREV_RE = re.compile(r"^(?:[A-Za-z_]\w*[\s*]+)+$")
_NOT_DECL = {"return", "else", "case", "goto", "do", "sizeof"}


def source_uses(names):
    """{name: the src/game files (paths as layout/function_addrs.tsv writes them) that use it} for the
    names of `names` that a file uses outside comments, definitions and prototypes: a call, or the
    name taken as a value.  src/game is the source the game builds from (src/matched holds older
    pieces whose names can differ)."""
    pat = re.compile(r"\b(?:%s)\b" % "|".join(sorted(map(re.escape, names), key=len, reverse=True)))
    used = {}
    for d, _s, fs in os.walk(os.path.join(ROOT, "src", "game")):
        for f in fs:
            if not f.endswith((".c", ".h", ".inc")):
                continue
            path = os.path.join(d, f)
            rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
            with open(path, encoding="utf-8", errors="replace") as fh:
                s = fh.read()
            s = re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group()), s, flags=re.S)
            for m in pat.finditer(s):
                if rel in used.get(m.group(), ()):
                    continue
                cut = max(s.rfind(c, 0, m.start()) for c in ";{}")
                prev = "\n".join(x for x in s[cut + 1:m.start()].split("\n") if not x.lstrip().startswith("#"))
                prev = prev.strip()
                rest = s[m.end():m.end() + 600]
                decl = (prev and _DECL_PREV_RE.match(prev + " ") and prev.split()[0] not in _NOT_DECL
                        and re.match(r"\s*\([^;{}]*\)\s*(\{|;|__attribute__)", rest))
                if not decl:
                    used.setdefault(m.group(), set()).add(rel)
    return used


def retype_func_words(layout, reg):
    """Type as code pointers the words of overlay data that hold the entry of a function (address + 1
    for Thumb) of their own overlay or of arm9, when src/game reaches that function by no name (no call,
    no use as a value): with every function of the game in src/game, the data word is then its only
    reference.  FUNC_WORD_EXTRA adds words whose code shows the use.  An object that does not start on
    a word is cut at its first and last whole word; the cut starts carry ev "fnword"."""
    fn = {}                                       # region -> {entry value: (start, name)}
    with open(os.path.join(ROOT, "layout", "function_addrs.tsv"), encoding="utf-8") as fh:
        next(fh)
        for line in fh:
            t = line.rstrip("\n").split("\t")
            if not t[1].startswith("0x"):
                continue
            a = int(t[1], 16)
            fn.setdefault(t[0], {})[a + 1 if t[3] == "thumb" else a] = (a, t[2], t[6] == "yes", t[5])
    cand = {}                                     # (region, object index) -> {word address: start}
    names = set()
    for region, R in reg.items():
        if not region.startswith("ov"):
            continue
        base, img, _ = region_image(layout, region)
        for i, o in enumerate(R["objects"]):
            if o["kind"] not in ("numeric", "raw", "struct"):
                continue
            a, n = int(o["addr"], 16), o["size"]
            isptr = set()
            if o["kind"] == "struct":
                k = 0
                for t, c in o["fields"]:
                    if t == "ptr":
                        isptr |= {a + 4 * (k + j) for j in range(c)}
                    k += c
            for w in range((a + 3) & ~3, a + n - 3, 4):
                if w in isptr:
                    continue
                v = struct.unpack_from("<I", img, w - base)[0]
                hit = fn.get(region, {}).get(v) or fn["arm9"].get(v)
                if hit:
                    cand.setdefault((region, i), {})[w] = hit
                    names.add(hit[1])
    used = source_uses(names)
    # a static function is reached only from its own file
    reached = lambda nm, static, path: path in used.get(nm, ()) if static else bool(used.get(nm))
    total = 0
    for (region, i), words in sorted(cand.items(), key=lambda x: (x[0][0], -x[0][1])):
        R = reg[region]
        ptrs = {w: h[0] for w, h in words.items() if not reached(*h[1:]) or (region, w) in FUNC_WORD_EXTRA}
        if not ptrs:
            continue
        base, img, _ = region_image(layout, region)
        o = R["objects"][i]
        a, n = int(o["addr"], 16), o["size"]
        a4, e4 = (a + 3) & ~3, (a + n) & ~3
        word = lambda x: struct.unpack_from("<I", img, x - base)[0]
        had = set()
        if o["kind"] == "struct":
            k = 0
            for t, c in o["fields"]:
                if t == "ptr":
                    had |= {a + 4 * (k + j) for j in range(c)}
                k += c
        ws = [(x, word(x)) for x in range(a4, e4, 4)]
        mid = {"addr": hx(a4), "size": e4 - a4}
        if all(v == 0 or x in ptrs or x in had for x, v in ws):
            mid.update(kind="pointer_table", count=len(ws), targets=[hx(v) if v else 0 for _x, v in ws])
        else:
            fields, tg = [], []
            for x, v in ws:
                t = "ptr" if (x in ptrs or x in had) else "u32"
                if t == "ptr":
                    tg.append(hx(v))
                if fields and fields[-1][0] == t:
                    fields[-1][1] += 1
                else:
                    fields.append([t, 1])
            mid.update(kind="struct", fields=fields, targets=tg)
        pieces = []
        if a4 > a:
            pieces.append(dict(addr=o["addr"], size=a4 - a, name=o["name"], ev=o["ev"],
                               **classify(a, bytes(img[a - base:a4 - base]), set())))
            mid.update(name="g_%08X" % a4, ev="fnword")
        else:
            mid.update(name=o["name"], ev=o["ev"])
        pieces.append(mid)
        if a + n > e4:
            pieces.append(dict(addr=hx(e4), size=a + n - e4, name="g_%08X" % e4, ev="fnword",
                               **classify(e4, bytes(img[e4 - base:a + n - base]), set())))
        order = ("addr", "size", "kind", "name", "elem", "count", "fields", "targets", "ev")
        R["objects"][i:i + 1] = [{k: p[k] for k in order if k in p} for p in pieces]
        ext = {int(e["addr"], 16): e for e in R["externs"]}
        for s in ptrs.values():
            ext.setdefault(s, {"addr": hx(s), "name": "func_%08X" % s, "kind": "func"})
        R["externs"] = [ext[k] for k in sorted(ext)]
        total += len(ptrs)
        print("%s %s: %d function words%s" % (region, o["name"], len(ptrs),
                                             ", cut at %08X" % a4 if a4 > a else ""))
    print("total %d function words" % total)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--region", action="append")
    ap.add_argument("--out", default=REG_PATH)
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--retype-cross", action="store_true",
                    help="only retype the objects of the existing registry that point into a co-loaded overlay")
    ap.add_argument("--retype-idtables", action="store_true",
                    help="only retype the tables of ID_TABLES, whose rows name the overlay of their pointers")
    ap.add_argument("--retype-funcwords", action="store_true",
                    help="only type as pointers the words that hold a function src/game reaches by no name")
    a = ap.parse_args()
    layout = load_layout()
    old = {}
    if os.path.isfile(a.out):
        with open(a.out, encoding="utf-8") as fh:
            old = json.load(fh).get("regions", {})
    if a.report:
        report(layout, old)
        return
    if a.retype_cross:
        regions = a.region or ["ov%03d" % o["id"] for o in layout["overlays"]]
        retype_cross(layout, old, regions)
        dump({"regions": old}, a.out)
        return
    if a.retype_idtables:
        retype_id_tables(layout, old)
        dump({"regions": old}, a.out)
        return
    if a.retype_funcwords:
        retype_func_words(layout, old)
        dump({"regions": old}, a.out)
        return
    regions = a.region or ["arm9"] + ["ov%03d" % o["id"] for o in layout["overlays"]] + ["twl"]
    reg = dict(old)
    reg.pop("twl", None)       # the key of an earlier run (see REG_KEY)
    _c, _d, arm9_labels, _w = scan_listing(os.path.join(ASM, "arm9", "main.s"))
    arm9_labels = {k: v for k, v in arm9_labels.items() if v.startswith("func_")}
    datamap = load_datamap_starts()
    matched = load_matched_addrs()
    for r in regions:
        key = REG_KEY.get(r, r)
        names = {int(o["addr"], 16): o["name"] for o in old.get(key, {}).get("objects", [])
                 if o["name"] != "g_%s" % o["addr"][2:]}
        arm9_data = {int(o["addr"], 16): o["name"] for o in reg.get("arm9", {}).get("objects", [])}
        if r == "twl":
            res = build_twl(layout, names)
        else:
            res = build_region(layout, r, ARM9_TAIL if r == "arm9" else None,
                               arm9_labels, datamap, names, matched, arm9_data)
        if res is None:
            reg.pop(key, None)
        else:
            reg[key] = res
    out = {"regions": {k: reg[k] for k in sorted(reg, key=lambda x: (x != "arm9", x))}}
    dump(out, a.out)
    for r in regions:
        r = REG_KEY.get(r, r)
        if r not in reg:
            print(r, "no data tail")
            continue
        c = Counter(o["kind"] for o in reg[r]["objects"])
        by = Counter()
        for o in reg[r]["objects"]:
            by[o["kind"]] += o["size"]
        print(r, reg[r]["range"], len(reg[r]["objects"]), "objects;",
              ", ".join("%s %d (%d B)" % (k, c[k], by[k]) for k in sorted(c)),
              "; externs", len(reg[r]["externs"]))


if __name__ == "__main__":
    main()

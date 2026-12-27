#!/usr/bin/env python3
"""langaddrs.py -- where the data of a Japanese or Korean target stands, as a table.

English states the address of every data object and name in the source (`symbols:` blocks,
layout/).  A Japanese or Korean cartridge adds, splits, resizes and reorders tables, so its
addresses cannot be computed from the English ones.  This tool writes them down once, from
links that equal the original byte for byte:

    python tools/langaddrs.py extract --target black_ja [--out FILE]

reads, for the ARM9 and each overlay with a passing data-mode link, the placement that link was
made with (build/<t>/place_<region>.json) and its names (ov.elf), and writes
layout/langaddrs/<t>.tsv, one row per object and per name:

    region <tab> kind <tab> Black address <tab> target address <tab> Black size

kind is `obj` (an object of the data tail; target `-`: the cartridge does not have it) or `name`
(a name of a `symbols:` block whose target address does not follow from the object that holds it;
size 0).  Addresses and sizes only, no game data.  A region whose link does not pass is listed and
makes the exit code 1.

datagen.companions and arm9data read the table (`place`, `names`).  An object that no row covers
stops them: its address has to be found and written down.  Only a target without a table is still
placed by content (tools/jatail.py, tools/jafix.py), to make its first table.  Stdlib only.
"""
import argparse
import bisect
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import gamelink  # noqa: E402
import targets  # noqa: E402

_TABLE = {}


def table_path(t):
    return os.path.join(ROOT, "layout", "langaddrs", t + ".tsv")


def table(t):
    """{region: {"obj": [(Black start, Black end, target start or None)], "name": {Black: target}}},
    or None for a target without a table."""
    if t not in _TABLE:
        try:
            with open(table_path(t), encoding="utf-8") as fh:
                rows = [ln.split("\t") for ln in fh.read().split("\n")[1:] if ln]
        except OSError:
            _TABLE[t] = None
            return None
        res = {}
        for rg, kind, b, a, n in rows:
            r = res.setdefault(rg, {"obj": [], "name": {}})
            b = int(b, 16)
            if kind == "name":
                r["name"][b] = int(a, 16)
            else:
                r["obj"].append((b, b + int(n, 16), None if a == "-" else int(a, 16)))
        for r in res.values():
            r["obj"].sort()
        _TABLE[t] = res
    return _TABLE[t]


def place(t, rg, items):
    """Target start per item (dicts with addr and size, in any order; None: the target does not
    have it) from the table, or None when the target has no table."""
    tab = table(t)
    if tab is None:
        return None
    rows = tab.get(rg, {"obj": []})["obj"]
    starts = [r[0] for r in rows]
    out, unknown = [], []
    for it in items:
        k = bisect.bisect_right(starts, it["addr"]) - 1
        if k < 0 or it["addr"] >= rows[k][1]:
            unknown.append(it["addr"])
            out.append(None)
        else:
            b, _e, a = rows[k]
            out.append(None if a is None else a + (it["addr"] - b))
    if unknown:
        raise SystemExit("%s %s: no address for %s in layout/langaddrs/%s.tsv" % (
            t, rg, ", ".join("%08X" % u for u in unknown[:8]), t))
    return out


def names(t, rg):
    """{Black address: target address} of the names that stand away from their object, and of the
    objects themselves."""
    r = (table(t) or {}).get(rg, {"obj": [], "name": {}})
    res = {b: a for b, _e, a in r["obj"] if a is not None}
    res.update(r["name"])
    return res


def save_place(t, rg, items, starts):
    """Keep the placement a generator used, for `extract`."""
    p = os.path.join(targets.build_dir(t), "place_%s.json" % rg)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8", newline="\n") as fh:
        json.dump([[it["addr"], it.get("size0", it["size"]), a] for it, a in zip(items, starts)], fh)


def single_names(rg, syms):
    """{name: (Black address, address in the link)} of the names that stand for one object only.
    File statics can share a name (ov016 FILE_NAME): the link's address of such a name is the one
    of some file, so it says nothing about the others."""
    d, black, here = os.path.join(ROOT, "src", "game", rg), {}, {}
    for f in sorted(os.listdir(d)):
        if f.endswith(".c"):
            with open(os.path.join(d, f), encoding="latin1") as fh:
                head = fh.read().split("*/", 1)[0]
            for m in re.finditer(r"^ \*\s+(\w+)\s+0x([0-9A-Fa-f]{8})\s+data\b(?!.*\b(?:ja|ko)\s*$)", head, re.M):
                black.setdefault(m.group(1), set()).add(int(m.group(2), 16))
    for y in syms:
        if y["name"] in black and y["shndx"]:
            here.setdefault(y["name"], set()).add(y["value"])
    return {n: (min(b), min(here[n])) for n, b in black.items() if len(b) == 1 and len(here.get(n, ())) == 1}


def region_rows(rg, t):
    """Rows of one region, or a string that says why it has none."""
    link = os.path.join(ROOT, "build", "gamelink_data", "%s_%s" % ("arm9_main" if rg == "arm9" else rg, t))
    try:
        with open(os.path.join(link, "ov.json"), encoding="utf-8") as fh:
            if not json.load(fh).get("ok"):
                return "its link does not pass"
        with open(os.path.join(targets.build_dir(t), "place_%s.json" % rg), encoding="utf-8") as fh:
            objs = sorted(json.load(fh))
    except OSError:
        return "no data-mode link"
    rows = [("obj", b, a, n) for b, n, a in objs]
    if not objs:
        return []
    _d, _secs, syms = gamelink.read_elf(os.path.join(link, "ov.elf"))
    starts = [o[0] for o in objs]
    # an absolute name (section index 0xFFF1) counts as well: the link checked its uses
    away = {}
    for ba, a in single_names(rg, syms).values():
        k = bisect.bisect_right(starts, ba) - 1
        if k < 0 or ba >= objs[k][0] + objs[k][1]:
            continue        # not in the data tail
        if objs[k][2] is None or a != objs[k][2] + (ba - objs[k][0]):
            away.setdefault(ba, set()).add(a)
    for ba, a in sorted(away.items()):
        if len(a) > 1:
            return "the names at %08X have several addresses: %s" % (ba, ", ".join("%08X" % x for x in sorted(a)))
        rows.append(("name", ba, min(a), 0))
    return sorted(set(rows), key=lambda r: (r[1], r[0]))


def extract(t, out):
    with open(os.path.join(targets.layout_dir(t), "layout.json"), encoding="utf-8") as fh:
        ids = [o["id"] for o in json.load(fh)["overlays"]]
    lines, bad, regions = [], [], 0
    for rg in ["arm9"] + ["ov%03d" % n for n in ids]:
        if not os.path.isdir(os.path.join(ROOT, "src", "game", rg)):
            continue
        rows = region_rows(rg, t)
        if isinstance(rows, str):
            bad.append("%s: %s" % (rg, rows))
            continue
        regions += bool(rows)
        lines.extend("%s\t%s\t%08X\t%s\t%X" % (rg, k, b, "-" if a is None else "%08X" % a, n) for k, b, a, n in rows)
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("region\tkind\tblack\ttarget\tsize\n" + "".join(x + "\n" for x in lines))
    print("%s: %d regions, %d objects, %d names off their object -> %s" % (
        t, regions, sum("\tobj\t" in x for x in lines), sum("\tname\t" in x for x in lines), out))
    for b in bad:
        print("  " + b)
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=("extract",))
    ap.add_argument("--target", required=True)
    ap.add_argument("--out", help="default: layout/langaddrs/<target>.tsv")
    a = ap.parse_args()
    if not targets.east_asian(a.target):
        ap.error("%s has the English data layout: it needs no table" % a.target)
    return extract(a.target, a.out or table_path(a.target))


if __name__ == "__main__":
    sys.exit(main())

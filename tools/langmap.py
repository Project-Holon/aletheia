#!/usr/bin/env python3
"""langmap.py: address maps from English Black to the other cartridges, for a port that runs
one build (English layout) on every European cartridge.

For each target, every global function and data object of every region is looked up by name in
the target's own passing data-mode link (build/gamelink_data/<region>_<target>/ov.elf) and in
Black's (build/gamelink_data/<region>/ov.elf).  Run it after `romlink.py --relink` of the targets.
An English object the target link holds only inside a raw block (a file whose data differs per
language, datagen VOLATILE_RUNS) is placed from the block's labels, the pointer words that reach
it and the relocations of its neighbours (place_in_blocks).  A run never spans an object with no
place.

Output (addresses, sizes and offsets only, no game bytes):
  layout/langmap/<target>.tsv           region, english_start, english_end, target_start, owner: runs
                                        of consecutive objects that move by the same amount (an
                                        English address A in [english_start, english_end) is
                                        A - english_start + target_start in the target).  A
                                        region's rows outside its own extent (an overlay's place,
                                        or for the ARM9 everything outside the overlays' places)
                                        are its reference rows: the objects of other regions it
                                        links to or its data points at, each with the shift of
                                        the region that owns the object, so a run never bridges
                                        two overlays that share a window.  owner is the region
                                        whose own run the row is (the row's region for its own
                                        rows, '?' for an object no region owns): where overlays
                                        share a window, the row of the overlay loaded with the
                                        region is the one that holds
  layout/langmap/word_pairs.tsv         the pointer words of a region's data (objects of the same
                                        size in both links) whose target value the rows do not
                                        give, or that more than one of its rows holds read back
                                        from the target: target, region, the English value, the
                                        target value
                                        (pointers into the middle of data laid out differently,
                                        and into data with no object of the same name)
  layout/langmap/size_changed.tsv       the objects of every target whose size differs from
                                        English, with both addresses: a port takes those from
                                        the target's ROM instead of remapping the English ones.
                                        An object placed inside a raw block has the bytes up to
                                        the next object as its target size (its row stops
                                        there): the word lists of ov110, or padding
  layout/langmap/size_changed_ptrs.tsv  the pointer words of the size-changed data objects in
                                        the target: offset in the target object and the address
                                        the word holds in the target (from the link's
                                        relocations)
  layout/langmap/not_mapped.tsv         English data objects with no object of the same name in
                                        the target (data the target's link places by content,
                                        cut into other pieces, and secure-area pieces): a pointer
                                        into one of them has no run and needs the target's data
  build/langmap/<target>.tsv            the full table, one row per object: region, name, kind,
                                        english_addr, target_addr, english_size, target_size

usage: python tools/langmap.py [TARGET ...]     (default: white and the eight European targets)
"""
import bisect
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import gamelink  # noqa: E402

DEFAULT = ['white', 'black_fr', 'white_fr', 'black_de', 'white_de', 'black_it', 'white_it',
           'black_es', 'white_es']
OUT = os.path.join(ROOT, 'layout', 'langmap')
FULL = os.path.join(ROOT, 'build', 'langmap')
R_ARM_ABS32 = 2


def read(path):
    """(elf bytes, sections, {name: (address, size, kind)}) of a link; None when missing."""
    if not os.path.exists(path):
        return None
    d, secs, ys = gamelink.read_elf(path)
    out = {}
    for y in ys:
        typ = y['info'] & 15
        if y['name'] and (y['info'] >> 4) == 1 and 0 < y['shndx'] < 0xFF00 and typ in (1, 2):
            # the low bit is the Thumb bit of a function only: data can start at an odd address
            out[y['name']] = (y['value'] & ~1 if typ == 2 else y['value'], y['size'],
                              'func' if typ == 2 else 'data')
    return d, secs, out


def pointer_words(d, secs, lo, hi):
    """[(address, value, how)] of the pointer words in [lo, hi) of a linked image: its absolute
    32-bit relocations ('reloc').  An object the link took as one block of the target's own bytes
    has no relocations; then every aligned word whose value is a main-memory address is listed
    ('scan')."""
    out = [(a, v, 'reloc') for a, v in relocated_words(d, secs, lo, hi)]
    if out:
        return out
    for s in secs:
        if s['type'] == 1 and s['addr'] <= lo and hi <= s['addr'] + s['size']:
            for a in range((lo + 3) & ~3, hi - 3, 4):
                v, = struct.unpack_from('<I', d, s['off'] + a - s['addr'])
                if 0x02000000 <= v < 0x02400000:
                    out.append((a, v, 'scan'))
            break
    return out


def relocated_words(d, secs, lo, hi):
    """[(address, value)] of the absolute 32-bit relocations in [lo, hi) of a linked image."""
    out = []
    for r in secs:
        if r['type'] != 4 or not r['ent']:
            continue
        tgt = secs[r['info']]
        if not (tgt['addr'] <= lo < tgt['addr'] + tgt['size']):
            continue
        for k in range(r['size'] // r['ent']):
            off, info, _add = struct.unpack_from('<III', d, r['off'] + k * r['ent'])
            if info & 255 == R_ARM_ABS32 and lo <= off < hi:
                v, = struct.unpack_from('<I', d, tgt['off'] + off - tgt['addr'])
                out.append((off, v))
    return sorted(out)


def labels(path):
    """{name: address} of the global labels (no type, no size) of a link: in a target whose
    objects of a file differ (datagen VOLATILE_RUNS) the file's data is one raw block, and the
    names the code uses are labels inside it, placed from the target's own literal pools (the
    exact link checks them)."""
    _d, _s, ys = gamelink.read_elf(path)
    return {y['name']: y['value'] for y in ys
            if y['name'] and (y['info'] >> 4) == 1 and (y['info'] & 15) == 0 and 0 < y['shndx'] < 0xFF00}


def reloc_names(path):
    """({address: set of symbol names} of what the absolute relocations of a link point at,
    {address of a relocated word: the symbol name it points at})."""
    d, secs, ys = gamelink.read_elf(path)
    out, at = {}, {}
    for r in secs:
        if r['type'] != 4 or not r['ent']:
            continue
        tgt = secs[r['info']]
        for k in range(r['size'] // r['ent']):
            off, info, _add = struct.unpack_from('<III', d, r['off'] + k * r['ent'])
            if info & 255 != R_ARM_ABS32 or not (tgt['addr'] <= off < tgt['addr'] + tgt['size']):
                continue
            v, = struct.unpack_from('<I', d, tgt['off'] + off - tgt['addr'])
            out.setdefault(v & ~1, set()).add(ys[info >> 8]['name'])
            at[off] = ys[info >> 8]['name']
    return out, at


def word_at(img, a):
    """The 32-bit word at address a of a linked image, or None."""
    d, secs = img[0], img[1]
    for s in secs:
        if s['type'] == 1 and s['addr'] <= a and a + 4 <= s['addr'] + s['size']:
            return struct.unpack_from('<I', d, s['off'] + a - s['addr'])[0]
    return None


def place_in_blocks(blink, bpath, tlink, tpath, demoted=frozenset()):
    """({name: (target address, how, room)}, names to demote) for the English data objects the
    target link has no object for (or whose target object of that name is demoted) but holds in
    its raw data.  Evidence, in rounds until nothing changes:
      label    a label of the same name in the target, or of the name of an English label at
               the object's start (placed from the target's code)
      ptr      a word at one offset of an English function or object and of its target place
               (one size in both links, or an object placed here) that points into the English
               object: the target word, less the same offset into it (a literal pool of matched
               code, a pointer table)
      follows  an object right after a placed one (English addresses) that nothing points at
               but through the name of that object or of the placed objects right before it
               that move with it (a field or an element of one array), moved the same
    A place that sticks out of its target data, or that two rules give differently, is dropped.
    The room of a place is the bytes up to the next placed object or kept object of the target,
    or to the end of its free area (raw blocks, demoted objects, objects English has no name
    for).  An object of the target link whose English name only comes from its position (no
    relocation or label confirms it) and whose start lies in the reach of another object's place
    (its English size, cut at the next place, confirmed object or function) is to be demoted:
    the caller runs again without its name."""
    eng = blink[2]
    tgt = {n: v for n, v in tlink[2].items() if n not in demoted}
    miss = {n: (a, s) for n, (a, s, k) in eng.items() if k == 'data' and s and n not in tgt}
    if not miss:
        return {}, set()
    # the raw blocks (datagen names one dg_<English start>, with another size than the English
    # object there), each widened back over the link's gap bytes to the symbol before it (German
    # ov110: the first list starts 4 bytes before the block)
    by_addr = {}
    for n, (a, s, k) in eng.items():
        by_addr.setdefault(a, set()).add(s)
    _d, _s, ys = gamelink.read_elf(tpath)
    named = sorted((y['value'] & ~((y['info'] & 15) == 2), (y['value'] & ~((y['info'] & 15) == 2)) + y['size'],
                    y['name']) for y in ys if y['size'] and (y['info'] & 15) in (1, 2) and 0 < y['shndx'] < 0xFF00)
    sized = [(b, e) for b, e, _n in named]
    blocks = []         # the widened raw blocks
    block_names = set()
    for n, (a, s, k) in tlink[2].items():
        m = re.fullmatch(r'dg_([0-9A-F]{8})', n)
        if k != 'data' or not m or not by_addr.get(int(m.group(1), 16)) or s in by_addr[int(m.group(1), 16)]:
            continue
        blocks.append((max([e for b, e in sized if e <= a], default=a), a + s))
        block_names.add(n)
    blocks.sort()
    # free areas: raw blocks, demoted objects and data objects English has no name for (White's
    # dgw_ words), merged where they touch
    free = sorted(blocks + [(a, a + s) for n, (a, s, k) in tlink[2].items()
                            if k == 'data' and s and (n in demoted or n not in eng)])
    areas = []
    for a, b in free:
        if areas and a <= areas[-1][1]:
            areas[-1][1] = max(areas[-1][1], b)
        else:
            areas.append([a, b])
    astarts = [x[0] for x in areas]

    def area_of(ta):
        i = bisect.bisect_right(astarts, ta) - 1
        return areas[i] if i >= 0 and areas[i][0] <= ta < areas[i][1] else None

    # a place lies in a free area or in any data object of the target
    hosts = sorted([tuple(x) for x in areas] + [(a, a + s) for n, (a, s, k) in tlink[2].items() if k == 'data' and s])
    hstarts = [h[0] for h in hosts]
    widest = max([b - a for a, b in hosts], default=0)

    def block_of(ta, size):
        """The largest host that holds [ta, ta + size), or None."""
        best = None
        for j in range(bisect.bisect_right(hstarts, ta) - 1, -1, -1):
            a, b = hosts[j]
            if ta - a > widest:
                break
            if a <= ta and ta + size <= b and (best is None or b - a > best[1] - best[0]):
                best = hosts[j]
        return best

    lab = labels(tpath)
    eobjs = sorted((a, a + s, n) for n, (a, s) in miss.items())
    estarts = [o[0] for o in eobjs]

    def eobj_at(ea):
        i = bisect.bisect_right(estarts, ea) - 1
        if i >= 0 and eobjs[i][0] <= ea < eobjs[i][1]:
            return eobjs[i]
        return None

    place, bad = {}, set()

    def put(n, ta, how):
        if n in bad:
            return False
        if n in place:
            if place[n][0] != ta:
                bad.add(n)
                del place[n]
            return False
        if block_of(ta, 1) is None:
            bad.add(n)
            return False
        place[n] = (ta, how)
        return True

    # the object's own name, or an English label at its start, as a label of the target
    elab = {}
    for nm, a in labels(bpath).items():
        elab.setdefault(a, []).append(nm)
    for n, (a, _s) in miss.items():
        for nm in [n] + sorted(elab.get(a, [])):
            if nm in lab:
                put(n, lab[nm], 'label')
    refs, relocated = reloc_names(bpath)
    _trefs, trelocated = reloc_names(tpath)
    english_names = (set(eng) | set(nm for v in elab.values() for nm in v)) - block_names
    # functions (their literal pools) and data of one size in both links
    seeds = [(n, a, s, tgt[n][0]) for n, (a, s, k) in eng.items()
             if n in tgt and tgt[n][1] == s and s >= 4 and '__v' not in n]
    # confirmed: one word of a function or object of both links names it in both, at the same
    # offset into it, or a label English has at its start is at its start in the target too.
    # A relocation of the target alone confirms nothing: the target link names the objects of a
    # data area it lays out by content after their position (arm9 0x0209F8A0 in white_es:
    # dg_0209F8EF + 0x10 for the word English points at dg_0209F93F with)
    confirmed = set()
    for n, ea, es, ta in seeds:
        for off in range((-ea) & 3, es - 3, 4):
            nm = relocated.get(ea + off)
            if nm is None or nm not in tgt or nm not in eng or trelocated.get(ta + off) != nm:
                continue
            e, v = word_at(blink, ea + off), word_at(tlink, ta + off)
            if e is not None and v is not None and (e & ~1) - eng[nm][0] == (v & ~1) - tgt[nm][0]:
                confirmed.add(nm)
    for nm, (a, s, k) in tgt.items():
        if nm in eng and any(lab.get(x) == a for x in elab.get(eng[nm][0], ())):
            confirmed.add(nm)
    # the English data objects the target keeps by name, by English address
    kept = sorted((a, a + s, n) for n, (a, s, k) in eng.items()
                  if k == 'data' and s and n in tgt and a < 0x02800000)
    kstarts = [o[0] for o in kept]
    demote = set()
    changed = True
    while changed:
        changed = False
        work = [(n, ea, es, ta, eng[n][2]) for n, ea, es, ta in seeds]
        # a placed object is read up to the next place or kept object of the target only
        stops = sorted(set([p[0] for p in place.values()] +
                           [b for b, e, nm in named if area_of(b) is None and (nm in tgt or nm not in eng)]))

        def reach(ta, size):
            i = bisect.bisect_right(stops, ta)
            return min(size, (stops[i] - ta) if i < len(stops) else size)

        work += [(n, miss[n][0], reach(place[n][0], miss[n][1]), place[n][0], 'raw') for n in list(place)]
        for n, ea, es, ta, kind in work:
            for off in range((-ea) & 3, es - 3, 4):
                e = word_at(blink, ea + off)
                hit = e is not None and eobj_at(e & ~1)
                if not hit and e is not None and kind == 'data' and ea + off in relocated:
                    # a pointer table's word into an object the target keeps by name: a target
                    # word elsewhere shows the name only came from the object's position
                    i = bisect.bisect_right(kstarts, e & ~1) - 1
                    if i >= 0 and kept[i][0] <= (e & ~1) < kept[i][1] and kept[i][2] not in confirmed:
                        x = kept[i]
                        v = word_at(tlink, ta + off)
                        if v is not None and trelocated.get(ta + off) not in (None, relocated[ea + off]) \
                                and (v & ~1) != tgt[x[2]][0] + (e & ~1) - x[0]:
                            demote.add(x[2])
                if not hit:
                    continue
                # in the target link the word is relocated to the same name or to one English
                # does not have (a label, a raw block), or it is the cartridge's own raw word (a
                # data object's word into a raw block).  A function's relocated word needs a
                # relocated word in the target: its literal pool can hold other words in another
                # order (ov110 PMS_INPUT_SEARCH), or a number.  A word raw in both links (the
                # data-mode link keeps the pools of pms_word.c raw) pairs as it stands; two
                # different pairs drop the place
                tn = trelocated.get(ta + off)
                if ea + off in relocated:
                    if tn is None and kind == 'func':
                        continue
                    if tn is not None and tn != relocated[ea + off] and tn in english_names and kind == 'func':
                        continue
                elif tn is not None:
                    continue
                v = word_at(tlink, ta + off)
                if v is None:
                    continue
                changed |= put(hit[2], (v & ~1) - ((e & ~1) - hit[0]), 'ptr')
        seeds = []
        for a, b, n in eobjs:
            prev = eobj_at(a - 1)
            if n in place or n in bad or prev is None or prev[2] not in place:
                continue
            # the placed objects right before it that move together (an array cut into pieces)
            chain, c = set(), prev
            shift = place[prev[2]][0] - prev[0]
            while c is not None and c[2] in place and place[c[2]][0] - c[0] == shift:
                chain.add(c[2])
                c = eobj_at(c[0] - 1)
            names = set().union(*[refs.get(x, set()) for x in range(a, b)])
            if names - chain:
                continue
            changed |= put(n, place[prev[2]][0] + a - prev[0], 'follows')
    # the room of each placed object: up to the next placed object or object of the target, or
    # the end of its block
    place = {n: p for n, p in place.items() if n not in bad}
    # target objects whose English name only comes from their position, in the way of a place
    # a place reaches over its English size, but not past the next place, confirmed object or
    # function (its size in the target can be smaller)
    stops = sorted(set([p[0] for p in place.values()] +
                       [b for b, e, nm in named if nm in confirmed or nm not in tgt or tgt[nm][2] != 'data']))
    for n, (ta, how) in place.items():
        i = bisect.bisect_right(stops, ta)
        reach = min(ta + miss[n][1], stops[i] if i < len(stops) else ta + miss[n][1])
        for b, e, nm in named:
            if ta <= b < reach and nm != n and nm in tgt and tgt[nm][2] == 'data' and nm in eng \
                    and nm not in confirmed and area_of(b) is None:
                demote.add(nm)
    tstarts = sorted(set([p[0] for p in place.values()] +
                         [b for b, e, nm in named if area_of(b) is None]))
    out = {}
    for n, (ta, how) in place.items():
        i = bisect.bisect_right(tstarts, ta)
        ar = area_of(ta)
        end = ar[1] if ar else block_of(ta, 1)[1]
        room = min(end, tstarts[i] if i < len(tstarts) else end) - ta
        out[n] = (ta, how, room)
    return out, demote


def regions():
    base = os.path.join(ROOT, 'build', 'gamelink_data')
    return sorted(g for g in os.listdir(base) if re.match(r'^(arm9_main|ov\d{3})$', g)
                  and os.path.exists(os.path.join(base, g, 'ov.elf')))


def runs_of(objs, holes=()):
    """Runs of consecutive objects (sorted by English address) with one shift.  A run never
    spans an English address of `holes` (the start of an object with no place in the target)."""
    holes = sorted(holes)
    out = []
    cur = None
    for ea, ta, es in sorted(objs):
        if cur and ta - ea == cur[2] - cur[0] and ea >= cur[1] and \
                bisect.bisect_left(holes, ea) == bisect.bisect_left(holes, cur[1]):
            cur[1] = max(cur[1], ea + es)
            continue
        if cur:
            out.append(cur)
        cur = [ea, ea + es, ta]
    if cur:
        out.append(cur)
    return out


def write(path, rows):
    with open(path, 'w', encoding='utf-8', newline='\n') as fh:
        fh.write('\n'.join(rows) + '\n')


def extents():
    """{region: (lo, hi)} of every overlay's English place, .bss included."""
    import json
    lay = json.load(open(os.path.join(ROOT, 'layout', 'layout.json'), encoding='utf-8'))
    return {'ov%03d' % o['id']: (o['ram_start'], max(o['ram_end'], o['bss_end']))
            for o in lay['overlays']}


def is_own(g, ea, ext):
    """Whether English address ea lies in region g's own place."""
    if g in ext:
        lo, hi = ext[g]
        return lo <= ea < hi
    return not any(lo <= ea < hi for lo, hi in ext.values())


def data_words(img, lo, hi):
    """{offset: word} of the aligned words of [lo, hi) in a linked image."""
    d, secs = img[0], img[1]
    if lo & 3:
        return {}
    for s in secs:
        if s['type'] == 1 and s['addr'] <= lo and hi <= s['addr'] + s['size']:
            return {a - lo: struct.unpack_from('<I', d, s['off'] + a - s['addr'])[0]
                    for a in range(lo, hi - 3, 4)}
    return {}


def find_row(rows, ea):
    """The shift of the run holding ea, or None."""
    for a, b, c in rows:
        if a <= ea < b:
            return c - a
    return None


def main(argv):
    targets = argv or DEFAULT
    os.makedirs(OUT, exist_ok=True)
    os.makedirs(FULL, exist_ok=True)
    regs = regions()
    ext = extents()
    blinks = {g: read(os.path.join(ROOT, 'build', 'gamelink_data', g, 'ov.elf')) for g in regs}
    black = {g: blinks[g][2] for g in regs}
    changed = ['target\tregion\tname\tkind\tenglish_addr\ttarget_addr\tenglish_size\ttarget_size']
    ptrs = ['target\tregion\tname\toffset\ttarget_value\thow']
    notmapped = ['target\tregion\tname\tenglish_addr\tenglish_size']
    pairs_out = ['target\tregion\tenglish_value\ttarget_value']
    for t in targets:
        rows = ['region\tname\tkind\tenglish_addr\ttarget_addr\tenglish_size\ttarget_size\thow']
        runs = ['region\tenglish_start\tenglish_end\ttarget_start\towner']
        missing = []
        links = {}
        objs = {}           # region -> [(ea, ta, size, name, own)]
        owner = {}          # name -> the region whose own object it is
        owned = []          # (ea, ea + size, ta, region) of every region's own objects
        holes = {}          # region -> English starts of its objects with no place
        for g in regs:
            got = read(os.path.join(ROOT, 'build', 'gamelink_data', '%s_%s' % (g, t), 'ov.elf'))
            if got is None:
                missing.append(g)
                continue
            links[g] = got
            d, secs, ts = got
            demoted = set()
            while True:
                inblock, dem = place_in_blocks(blinks[g], os.path.join(ROOT, 'build', 'gamelink_data', g, 'ov.elf'),
                                               got, os.path.join(ROOT, 'build', 'gamelink_data', '%s_%s' % (g, t), 'ov.elf'),
                                               frozenset(demoted))
                if dem <= demoted:
                    break
                demoted |= dem
            ts = {n: v for n, v in ts.items() if n not in demoted}
            objs[g] = []
            # with every object of the blocks placed, the room of a place is its size in the target
            complete = all(n in inblock for n, (_a, s, k) in black[g].items()
                           if k == 'data' and s and n not in ts)
            for name, (ba, bsz, kind) in sorted(black[g].items(), key=lambda kv: kv[1][0]):
                if name in inblock:
                    # the row stops at the room; a room other than the English size (a list of
                    # another length, or padding) is listed with the size-changed objects
                    ta, how, room = inblock[name]
                    if room != bsz and complete:
                        changed.append('%s\t%s\t%s\t%s\t0x%08X\t0x%08X\t%d\t%d' % (t, g, name, kind, ba, ta, bsz, room))
                    rows.append('%s\t%s\t%s\t0x%08X\t0x%08X\t%d\t%d\t%s' % (g, name, kind, ba, ta, bsz, room, how))
                    if ba < 0x02800000:
                        own = is_own(g, ba, ext)
                        objs[g].append((ba, ta, min(bsz, room), name, own))
                        if own:
                            owner[name] = g
                            owned.append((ba, ba + min(bsz, room), ta, g))
                    continue
                if name not in ts:
                    if kind == 'data' and bsz:
                        notmapped.append('%s\t%s\t%s\t0x%08X\t%d' % (t, g, name, ba, bsz))
                        holes.setdefault(g, []).append(ba)
                    continue
                ta, tsz, _k = ts[name]
                how = 'object'
                rows.append('%s\t%s\t%s\t0x%08X\t0x%08X\t%d\t%d\t%s' % (g, name, kind, ba, ta, bsz, tsz, how))
                if bsz != tsz:
                    changed.append('%s\t%s\t%s\t%s\t0x%08X\t0x%08X\t%d\t%d' % (t, g, name, kind, ba, ta, bsz, tsz))
                    if kind == 'data':
                        for a, v, how in pointer_words(d, secs, ta, ta + tsz):
                            ptrs.append('%s\t%s\t%s\t0x%X\t0x%08X\t%s' % (t, g, name, a - ta, v, how))
                # the link's own stand-in sections (0x0E000000 up) are not memory
                if bsz and '__v' not in name and ba < 0x02800000:
                    own = is_own(g, ba, ext)
                    objs[g].append((ba, ta, bsz, name, own))
                    if own:
                        owner[name] = g
                        owned.append((ba, ba + bsz, ta, g))
        owned.sort()
        starts = [o[0] for o in owned]

        def owning(ea, delta):
            """The smallest own object (ea, end, ta, region) of any region that holds English
            address ea and moves by delta, or None."""
            i = bisect.bisect_right(starts, ea)
            best = None
            for j in range(i - 1, max(-1, i - 256), -1):
                a, b, c, g = owned[j]
                if a <= ea < b and c - a == delta and (best is None or b - a < best[1] - best[0]):
                    best = owned[j]
            return best

        own_runs = {g: runs_of([(ea, ta, sz) for ea, ta, sz, _n, o in objs[g] if o], holes.get(g, ()))
                    for g in links}

        def owner_run(region, ea, delta):
            """The run of region's own rows that holds English address ea with that shift."""
            for a, b, c in own_runs.get(region, ()):
                if a <= ea < b and c - a == delta:
                    return (a, b, c, region)
            return None

        for g in regs:
            if g not in links:
                continue
            # reference rows: the owning region's own run of each object the region links to
            # (the run stays inside that region's place, so it never spans two overlays), or the
            # object alone when no region owns it
            ref = set()
            for ea, ta, sz, name, o in objs[g]:
                if not o:
                    ref.add(owner_run(owner.get(name), ea, ta - ea) or (ea, ea + sz, ta, '?'))
            # the pointer words of the region's data, English and target value
            words = set()
            same = set()        # words of the same value in both, checked for ambiguity only
            for name, (ba, bsz, kind) in black[g].items():
                if kind != 'data' or not bsz or name not in links[g][2]:
                    continue
                ta, tsz, _k = links[g][2][name]
                if tsz != bsz:
                    continue
                wb = data_words(blinks[g], ba, ba + bsz)
                wt = data_words(links[g], ta, ta + tsz)
                for off, e in wb.items():
                    v = wt.get(off)
                    if v == e and 0x02000000 <= e < 0x02400000:
                        same.add((e, v))
                    if v is None or v == e or not 0x02000000 <= e < 0x02400000 or abs(v - e) > 0x4000:
                        continue
                    words.add((e, v))
            leftover = []
            for e, v in sorted(words):
                ea, delta = e & ~1, v - e
                if is_own(g, ea, ext):
                    if find_row(own_runs[g], ea) != delta:
                        leftover.append((e, v))
                    continue
                if any(a <= ea < b and c - a == delta for a, b, c, _o in ref):
                    continue
                hit = owning(ea, delta)
                if hit is None:
                    leftover.append((e, v))
                    continue
                ref.add(owner_run(hit[3], ea, delta) or hit)
            out = set((a, b, c, g) for a, b, c in own_runs[g])
            # a reference row stops at the region's own place
            for a, b, c, o in ref:
                if g in ext:
                    lo, hi = ext[g]
                    if a < lo:
                        out.add((a, min(b, lo), c, o))
                    if b > hi:
                        out.add((max(a, hi), b, c + max(a, hi) - a, o))
                else:
                    out.add((a, b, c, o))
            for ea, ee, ta, o in sorted(out):
                runs.append('%s\t0x%08X\t0x%08X\t0x%08X\t%s' % (g, ea, ee, ta, o))
            # a target value that more than one of the region's rows holds (overlays sharing a
            # window) is ambiguous read back: the pair settles it
            for e, v in sorted(words | same):
                if (e, v) in leftover:
                    continue
                back = set(v - ta + ea for ea, ee, ta, _o in out if ta <= (v & ~1) < ta + ee - ea)
                if (e, v) in same and (len(back) < 2 or e not in back):
                    continue        # one reading, or none: a number, or no row is needed
                if back != {e}:
                    leftover.append((e, v))
            for e, v in leftover:
                pairs_out.append('%s\t%s\t0x%08X\t0x%08X' % (t, g, e, v))
        write(os.path.join(FULL, t + '.tsv'), rows)
        write(os.path.join(OUT, t + '.tsv'), runs)
        print('%s: %d objects, %d runs%s' % (t, len(rows) - 1, len(runs) - 1,
                                            ('; no link for ' + ', '.join(missing)) if missing else ''))
    write(os.path.join(OUT, 'size_changed.tsv'), changed)
    write(os.path.join(OUT, 'size_changed_ptrs.tsv'), ptrs)
    write(os.path.join(OUT, 'not_mapped.tsv'), notmapped)
    write(os.path.join(OUT, 'word_pairs.tsv'), pairs_out)
    print('size_changed.tsv: %d rows, size_changed_ptrs.tsv: %d rows, not_mapped.tsv: %d rows, '
          'word_pairs.tsv: %d rows' % (len(changed) - 1, len(ptrs) - 1, len(notmapped) - 1,
                                       len(pairs_out) - 1))


if __name__ == '__main__':
    main(sys.argv[1:])

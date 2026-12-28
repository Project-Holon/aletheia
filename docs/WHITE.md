# Pokémon White: how it differs from Black

Black and White build from the same source. `python tools/romlink.py --target white --relink`
builds White, byte-identical to the dump in [ROMS.md](ROMS.md). This page says what differs between
the two English cartridges and how the build handles it. It holds names, addresses and counts, no
game bytes. The list per function is `docs/restructure/white_diff.tsv`.

## How the build handles White

- `src/game/version.h` names the constants that differ: `PM_VERSION_ID` (21 Black, 20 White),
  `PM_VERSION_MASK`, `PM_VERSION_BIT`, `PM_VERSION_LEGEND_SPECIES` and `MSG_PROFANITY_NOTICE`.
  `PM_VERSION_BW(black, white)` picks a value. A few files have their own
  `#if VERSION == VERSION_WHITE`.
- Every address in the source is a Black address. For White, `tools/white_map.py` maps it, in the
  linker files and in the source text that is compiled.
- `tools/whitelink.py` links every overlay for White without its data and compares the result.
- The tools take `--target white` or `ALETHEIA_TARGET=white`. `--version white` still works.

## Header and layout facts

| Field | Black | White |
|---|---|---|
| title / game code | POKEMON B / IRBO | POKEMON W / IRAO |
| ROM size | 0x10000000 | 0x10000000 |
| ARM9 compressed size | 0x6F898 | 0x6F8A4 (+12) |
| ARM9 decompressed size | 681920 | 681952 (+32) |
| NTR used size (header 0x80) | 0xC3B8E00 | 0xC3B9400 (+0x600) |
| TWL used size (header 0x210) | 0xC45D400 | 0xC45D400 |
| ARM9 load / entry | 0x02004000 / 0x02004800 | same |
| overlay table | 237 entries | 237 entries, same flags |
| NitroFS files | 247 | 247 |
| header CRC16 (0x15E) | 0x8485 | 0xF6BF |
| logo CRC16 (0x15C) | 0xCF56 | 0xCF56 |

Header bytes that differ: title and game code, ARM9 size, NTR size, ARM9i size
(0x1CC), the secure-area CRC, header CRC, digest and HMAC fields (0x300 to 0x3B3),
and the tail 0xF80..0xFFF. Everything else matches.

The ARM9 static module is 32 bytes longer (its end moves from 0x020A9E80 to
0x020A9EA0), so the overlay RAM area starts 0x20 higher: 232 of the 237 overlays load
0x20 higher in White. Only
overlay 88 changes size (17536 to 17568 bytes, +32). The three ITCM/DTCM/VRAM autoload
blocks and their sizes are unchanged.

## Regions: headline numbers

243 compared units: the ARM9 static module, the 4 ARM9 autoload blocks, 237 overlays and
overlay 230's decrypted view (`ov230d`). The DSi block is not in this comparison: its code is
the same in both games (see "The data and the DSi block").

| Class | Units |
|---|---|
| byte-identical | 59 |
| identical after relocation masking (only addresses and constants moved) | 158 |
| real differences beyond masking | 26 (ARM9 static and 25 overlays) |

Of the 25 overlays: 19 have 1 to 5 unmatched words (mostly one version-dependent
immediate each, see below), and 6 have more (ov010 6 words, ov011 13, ov021 84,
ov088 74 on the Black side and 82 on the White side, ov172 8, ov181 70).

Data files (NitroFS): 5 of 247 differ, 242 are identical.

| File | Black | White |
|---|---|---|
| a/0/8/6 | 3356 | 3356 (5 bytes differ) |
| a/1/2/6 | 35284 | 35284 (382 bytes differ) |
| a/1/7/8 | 168792 | 168792 (296 bytes differ) |
| a/0/2/6 | 22228 | 22528 (+300) |
| a/2/3/1 | 1208900 | 1210248 (+1348) |

Other units: the banner differs (2789 bytes, title text), the overlay and file
allocation tables differ only in the entries that follow from the size changes.

## Functions (per-function rows in white_diff.tsv)

| Kind | Functions | Meaning |
|---|---|---|
| same | 10590 | raw bytes identical at the same region offset |
| constant | 18133 | same offset, only relocation or constant words differ |
| shifted | 7097 | same code at a different region offset (ARM9 after 0x02011C40) |
| differs | 71 (1632 bytes in total) | code differs beyond relocations |
| new | 41 ranges (2212 bytes in total) | White-only bytes, no Black twin |

The row counts include the small helper entries the listings label as functions, so the
figures are listing entries, not a count of C functions.

`differs` by region: ARM9 15 (452 bytes), ov021 5 (336), ov088 5 (296), ov181 7 (280),
and 1 to 4 small ones in 21 other overlays. 45 of the 71 differ by one word. The
single-word cases are version-dependent immediates: Thumb `mov rN, #imm` or `ldr`
operands that change by one (for example 0x15 to 0x14, 0x0F to 0x0E) in ov012, ov032,
ov099, ov114, ov116, ov119, ov125, ov093, ov206, ov225 and others. These are the
natural `#if VERSION` sites. The larger rows are real code changes:

- ARM9 0x02026A60 (360 bytes differ, plus 52 new bytes beside it at 0x02026A88 and
  0x02026AB4): the biggest single change in the main module.
- ARM9 0x0209D850 (24 bytes) and 12-byte changes at 0x020139B0 and 0x02084AB0.
- ARM9 data tail, 0x020A6518 to 0x020A9BDC: about 1.8 KB of White-only bytes in 11
  ranges, plus unmatched words in the data after the last code. This reads as a table
  that grew or was rewritten; treat it as data, not functions.
- ov021 0x021B6708 (252 bytes) and 0x021B6934 (56), with 8 small new ranges (212
  bytes); ov088 0x021B965C (124), 0x021BAB64 (116) and 0x021BD3B8 (48) with 7 new
  ranges (120 bytes); ov181 seven functions (280 bytes), the largest at 0x021BAB00
  (144); ov172 0x021BA280 (32); ov111 0x021C842C (16).

Code with no Black twin is therefore small: about 2.2 KB total, most of it in the ARM9
tail and in ov021, ov088, ov181.

## Overlay 230

Overlay 230 differs in 193 of its 6816 bytes, in the encrypted file and in the decrypted
view alike. The one byte that differs in the decryptor
(0x021889E4..0x02188B48) is a relocation, not a constant of the scheme: White loads the
overlay at 0x02187F20 instead of 0x02187F00, and the one differing byte is the low byte of
the pool word END (0x02188B3C, the overlay's end address: 0xA0 in Black, 0xC0 in White).
KEY, DELTA, the bias and the cipher are the same.

`tools/ovcrypt.py` takes both games. The version is the overlay's load address
(`VERSIONS`: shift 0x00 Black, 0x20 White); every address it pins moves by the shift, and each
version has its own SHA-1 for the three spans it reads (decryptor, cipher, dispatcher; the
White decryptor and dispatcher differ only in pool words, the cipher span hashes the same).
A load address that is neither is refused as before. For White it opens both layers: 5
initialisers, 28 first-layer ranges and 18 sealed bodies (46 ranges, the same counts as
Black), every range a clean ARM function, and `encrypt()` of the view gives the White file
back.

Aligned against Black, the `ov230d` view is identical after relocation masking: 18
functions byte-identical, 35 with only address words moved, nothing else (185 changed
words, all address constants). So overlay 230's code is the same source in both games.

## The data and the DSi block

The data tails of every overlay and of the ARM9 static
module are C generated from `extract_white/`, and `romlink.py --target white --relink` links them.

How the companions are made (`datagen.py companions N --version white`, `arm9data.py --version white`;
output in `build/datac_white/`, `build/gen/datac_white/`, never committed):

- The structure of a tail (objects, owner files, names, link order) is Black's. It is the same source
  in both games, so the objects are the same ones.
- The values come from White's image. Each Black object is read at its White address: the same offset
  for an overlay that only moved by 0x20, the block map of `white_map.to_white_ov` for the six overlays
  whose code moved (ov021, ov088, ov172, ov181, ov203, ov204), `white_map.to_white` for the ARM9.
- A pointer stays a symbol (`&name + addend`) only when White holds the word the Black pointer maps
  to. A pointer into another overlay is a plain constant (its place depends on which overlay is
  loaded). Every other White-specific word is a constant too.
- ARM9: White has 8 bytes of data (before the object at 0x020A6500) that Black has not. They become one raw
  object (`dgw_020A6518`) that follows the object before it. The secure area is generated from White's
  thunk positions (`white_map.secure_map`) and its own filler bytes.
- `gamelink.py N --data --version white`: the tail segments (`dtail`, `ddata`) of an overlay whose
  code moved come from White's layout (static-initialiser table, end of the image), and the ARM9 tail
  ends at White's end of the static module.
- `white_map.to_white` and `to_black` leave every address from 0x02400000 up (the DSi block, DTCM, IO)
  as it is. Before, the DSi block was moved by 0x20 like an overlay.

The DSi block (`twl`, both games): `tools/twllink.py [--version=white]` links `src/game/twl`. White's
DSi code is Black's code (the same 48 files link byte-identical in both games; only the ARM9 callees
move). `romlink.py` rebuilds `arm9i.bin` from that link: the code range of the decrypted block is
replaced, the block is compressed again with `tools/blz.py`, and the first 0x4000 bytes are enciphered
again with AES-CTR (`tools/modcrypt.py`, key constant from `ALETHEIA_DSI_KEY`). The result equals the
original file for Black and for White. The 159,147 bytes of data between the files are C too:
`tools/twldata.py` (region `twl_data` of layout/data_objects.json: address, size, kind, name, owner file,
no values) writes one companion per object into `build/datac/twl/` (White: `build/datac_white/twl/`,
Black's structure, White's values) and `tools/twllink.py` links them in plain mode, so the report lists no
`twl gap`. The objects: the embedded DSP component (`DSPi_StaticComponentG711`, 159,028 bytes, read through
`FS_CreateFileFromMemory`), four function tables of mi_sharedWram.c, the segment name strings and one
variable (`DSPi_SoundPriority`) of the DSP files, and 31 bytes of zero padding up to the bss.
`twllink.py --image-gaps` keeps the old link with image bytes. The digest tables are not computed again: the code is the
original, so they stay valid.

Per-function White tracking: docs/WHITE_TRACKING.md, tools/whitetrack.py, layout/matched_white/, progress/report_white.json.

## Measure again

    python tools/ndsrom.py extract white.nds -o extract_white
    python tools/delink.py -e extract_white -l build/white/layout
    python tools/white_diff.py

`tools/white_diff.py` compares every region after lining up the two programs. Addresses inside
instructions and data are masked, so "differs" counts real code changes and "constant" counts
functions where only an address or a constant changed. It writes
`docs/restructure/white_diff.tsv` and `build/white/summary.json`.

# Roadmap

The decompilation is complete. Every function is matched, and `src/game` builds the 14
cartridges in [ROMS.md](ROMS.md) byte-identical. The current figures are in the
[README](../README.md).

## Done

1. **Extraction and rebuild.** `tools/ndsrom.py` splits a ROM into its parts and builds the same
   ROM from them.
2. **Delinking and disassembly.** `tools/delink.py` and `tools/disasm.py` turn the compressed
   program and its 237 overlays into listings that reassemble to the same bytes.
   `tools/blz.py` compresses them again exactly as the original tool did.
3. **Matching C.** Every function of the game and of the SDK code in it, including the
   encrypted overlay 230 and the DSi code.
4. **Pokémon White and the other languages.** One source with two switches, the version and the
   language ([WHITE.md](WHITE.md), [LANGUAGES.md](LANGUAGES.md)).

The details of the ROM format, the compression and the repacking are in [NOTES.md](NOTES.md).

## Open

- **The native port.** [eidos](https://github.com/Project-Holon/eidos) compiles this source for
  PCs, phones and consoles. Problems it finds in the source are fixed here. The DS build stays
  byte-identical.
- **Building on Linux and macOS.** The CodeWarrior programs run through Wine there. This is new
  and not fully tested.

Known bugs of the original game stay as they are: [ORIGINAL_BUGS.md](ORIGINAL_BUGS.md).

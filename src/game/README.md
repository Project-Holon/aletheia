# src/game: the source of the game

One `.c` file per original source file, with shared types and one declaration per function and
global. This is the source that `tools/romlink.py` builds the ROMs from, and that
[eidos](https://github.com/Project-Holon/eidos) compiles.

`src/matched/` holds the older matching work, one function or small unit per file. It stays as the
record.

## Layout

- `src/game/<region>/<name>.c`: `<region>` is `arm9`, an overlay (`ov000` to `ov236`), `twl` (DSi code)
  or `arm9_autoload0_ITCM`.
- Names come from the game's own `__FILE__` strings where it has them (`config.c`, `bmp.c`).
  The other names are descriptive.
- `src/game/version.h`: the switches for the game version and the language
  ([docs/LANGUAGES.md](../../docs/LANGUAGES.md)).
- The comment at the top of each file gives its address, its compiler and flags, and the addresses
  of the symbols it uses. All of them are English Black addresses. The build reads this comment.

## How it is checked

- `python tools/gameverify.py`: each file compiles to the original bytes.
- `python tools/gamecheck.py`: each function is defined exactly once.
- `python tools/romlink.py`: the linked ROM equals the original.

The naming rules and their evidence are in [docs/NAMING.md](../../docs/NAMING.md).

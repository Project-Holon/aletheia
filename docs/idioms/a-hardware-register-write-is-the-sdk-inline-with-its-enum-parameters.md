# A hardware register write is the SDK inline with its enum parameters

summary: A store to a 0x04xxxxxx display register, above all a
read-modify-write whose constants stay unfolded or whose field extractions
all happen before any shift, came from an SDK `static inline` with enum or
BOOL parameters. Write the register write with the named register and the
enum values from the SDK headers, as a small inline function of your own that
takes the fields as parameters, and call it with the game's arguments. Writing
the effect inline in the caller does not match.

Found in: src/matched/ov/ov082_func_021F5648.c (0x021F5648),
src/matched/ov/ov091_func_021B907C.c (0x021B907C); earlier precedent
src/matched/arm9/sub_0200FEBC.c.

- ov082 0x021F5648 writes BG3CNT (0x0400000E) from four bitfields. The
  original extracts all four fields, then shifts and ORs them in the order
  D, C, B, A: the four values are function arguments, evaluated before the
  body runs. Twelve hand-written extraction orders, u16 and u32 locals and a
  bitfield struct all stayed 16 bytes out; an inline function with four
  enum-typed parameters that builds the BG3CNT value is EXACT.
- ov091 0x021B907C writes WIN0H/WIN0V, WININ (0x04000048), WINOUT
  (0x0400004A) and BLDCNT (0x04000050). The original keeps `| 0x1f` and
  `| 0x20` apart where every constant spelling folds them into `0x3f`: the
  effect bit is set by a separate `if (effect)` step inside an inline
  function with a BOOL parameter, so it stays its own instruction. The blend
  write passes the BLDCNT register address to func_0207D658.

The registers are `(*(volatile u16 *)0x0400xxxx)` macros named after the
hardware register; the file needs a ` * volatile:` header line naming them.

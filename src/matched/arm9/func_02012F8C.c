/*
 * function: GAME_DATA_GetGameSync
 * address:  0x02012F8C
 * packet:   pkt_02012F8C
 * region:   arm9
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Unlabelled leaf: tail-calls func_02009448(*p).  Filed as the witness for
 * ov021 SCRCMD_CheckDreamWorldAccount, SCRCMD_DreamWorldDecorOperation and SCRCMD_SetDreamWorldDecorNameWord.
 *
 * symbols:
 *   GAME_DATA_GetGameSync  0x02012F8C  thumb
 *   func_02009448  0x02009448  thumb
 */

typedef unsigned int u32;

struct Sub02009448Obj;
extern struct Sub02009448Obj *func_02009448(void *sys);

u32 GAME_DATA_GetGameSync(u32 *p)
{
    return (u32)func_02009448((void *)(*p));
}

/*
 * function: BOX2_UI_PlaceMarkFrameIcons
 * address: 0x021ED8A4
 * packet: pkt_ov170_021ED8A4
 * region: ov170
 * compiler: dsi/1.1p1
 * flags: -O4,p
 * isa: thumb
 * status: EXACT
 * symbols:
 *   BGWINFRM_GetPos 0x0202CF98 thumb
 *   BOX2_SEQ_AddActorSurfacePos 0x021EC08C thumb ov170
 */
#include "../include/Obj14281.h"
#include "../include/Obj24023.h"
typedef unsigned int u32;
typedef signed char s8;
struct WinMgr;
extern void BGWINFRM_GetPos(struct WinMgr *mgr, u32 idx, s8 *x, s8 *y);
extern void BOX2_SEQ_AddActorSurfacePos(char *p, int i, int a, int b, unsigned short c);
void BOX2_UI_PlaceMarkFrameIcons(char *p)
{
    signed char t[2];
    unsigned i;
    short x, y;
    BGWINFRM_GetPos(*(struct WinMgr * *)&((struct Obj24023 *)(*(char * *)&((struct Obj14281 *)p)->f2C))->f74, 7, &t[1], &t[0]);
    i = 0;
    y = t[0] * 8 + 8;
    x = t[1] * 8 + 0x17;
    for (; i < 6; i++)
        BOX2_SEQ_AddActorSurfacePos(*(char * *)&((struct Obj14281 *)p)->f2C, i + 0xd, (short)(x + (i % 2) * 0x20), (short)(y + (i / 2) * 0x18), (short)0);
}

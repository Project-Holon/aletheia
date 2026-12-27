/*
 * function: BOX2_SEQ_PutPartyLeft
 * address:  0x021EA75C
 * packet:   pkt_021DC9A0
 * region:   ov170
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   BOX2_UI_PutPartyFrameLeft  0x021EF32C  thumb  ov170
 *   BOX2_SEQ_PlacePartyIconsLeft  0x021EC688  thumb  ov170
 *
 * Stop one 0x74 sub-object, then the plain stop.
 */
#include "../include/Obj18491.h"



struct WinMgr;
extern void BOX2_UI_PutPartyFrameLeft(struct WinMgr *mgr);
extern void BOX2_SEQ_PlacePartyIconsLeft(char *p);
void BOX2_SEQ_PutPartyLeft(int p)
{
    BOX2_UI_PutPartyFrameLeft(*(struct WinMgr **)(((struct Obj18491 *)p)->f2C + 0x74));
    BOX2_SEQ_PlacePartyIconsLeft((char *)p);
}

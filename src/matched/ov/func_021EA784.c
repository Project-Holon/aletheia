/*
 * function: BOX2_SEQ_PutPartyLeftIconsFirst
 * address:  0x021EA784
 * packet:   pkt_021DC9A0
 * region:   ov170
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT*
 *
 * symbols:
 *   BOX2_UI_PutPartyFrameLeft  0x021EF32C  thumb  ov170
 *   BOX2_SEQ_PlacePartyIconsLeft  0x021EC688  thumb  ov170
 *
 * Plain stop, then stop the 0x74 sub-object.
 */
#include "../include/Obj18495.h"



struct WinMgr;
extern void BOX2_UI_PutPartyFrameLeft(struct WinMgr *mgr);
extern void BOX2_SEQ_PlacePartyIconsLeft(char *p);
void BOX2_SEQ_PutPartyLeftIconsFirst(int p)
{
    BOX2_SEQ_PlacePartyIconsLeft((char *)p);
    BOX2_UI_PutPartyFrameLeft(*(struct WinMgr **)(((struct Obj18495 *)p)->f2C + 0x74));
}

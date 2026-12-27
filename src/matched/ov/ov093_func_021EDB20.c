/*
 * function: BTLV_SCU_ProcAbilityPlateMosaicAt
 * address:  0x021EDB20
 * packet:   pkt_ov093_021EDB20
 * region:   ov093
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   BTLV_SCU_GetAbilityPlateSide  0x021EDA3C  thumb  ov093
 *   BTLV_SCU_ProcAbilityPlateMosaic  0x021EDFC4  thumb  ov093
 */
#include "../include/Obj21614.h"
typedef unsigned char u8;
typedef unsigned int u32;
extern int BTLV_SCU_GetAbilityPlateSide(u8 *, u32);
extern int BTLV_SCU_ProcAbilityPlateMosaic(u8 *);
void BTLV_SCU_ProcAbilityPlateMosaicAt(u8 *p, u32 x)
{
    BTLV_SCU_ProcAbilityPlateMosaic(p + 0x90 + BTLV_SCU_GetAbilityPlateSide(*(u8 * *)&((struct Obj21614 *)p)->f134, x) * 0x24);
}

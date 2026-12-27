/*
 * function: FIELD_PLAYER_CORE_ClearRememberedObjCode
 * address:  0x021A394C
 * packet:   pkt_ov021_021A394C
 * region:   ov021
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Unlabelled leaf (no lr save, prints as .word data in the listing),
 * filed as the sole blocker of ov021 FIELD_PLAYER_ClearRememberedObjCode (itself a blocker of
 * ov018 func_0217BCDC): tail call on the object's word at +0xC.
 * symbols:
 *   GAME_DATA_SetPlayerObjCodeOverride  0x02012B30  thumb
 */
#include "../include/Obj19777.h"

typedef unsigned char u8;
typedef unsigned int u32;

typedef unsigned short u16;
struct Rec44;
extern void GAME_DATA_SetPlayerObjCodeOverride(struct Rec44 *p, u16 v);

void FIELD_PLAYER_CORE_ClearRememberedObjCode(u8 *p)
{
    GAME_DATA_SetPlayerObjCodeOverride((struct Rec44 *)(((struct Obj19777 *)p)->fC), 0xFFFF);
}

/*
 * function: MOVE_POKEMON_CreateChatterEvent
 * address:  0x0215EF40
 * packet:   pkt_0215EF40
 * region:   ov010
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT*
 *
 * Stamp the fixed id on the record, then hand three of the record's own
 * fields to the overlay pair call.
 *
 * symbols:
 *   GAME_BEACON_SEARCH_SetCountValue   0x02165534  thumb  ov010
 *   EVENT_PERAP_RECORD_Create   0x021D1C24  thumb
 */
#include "../include/Obj12044.h"
#include "../include/Obj17700.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern void GAME_BEACON_SEARCH_SetCountValue(void *a0);
extern void EVENT_PERAP_RECORD_Create(int, int, unsigned);

void MOVE_POKEMON_CreateChatterEvent(void *a0, void *a1)
{
    GAME_BEACON_SEARCH_SetCountValue((void *)0x1C0);
    EVENT_PERAP_RECORD_Create(((struct Obj12044 *)a1)->f8, ((struct Obj12044 *)a1)->f10,
                 (u8)((struct Obj17700 *)a0)->f0);
}


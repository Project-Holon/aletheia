/*
 * function: B_PLIST_MAIN_MoveCursor
 * address:  0x02211A6C
 * packet:   pkt_02211A40
 * region:   ov198
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   B_PLIST_MAIN_LayoutCursorActors   0x02211A24  thumb  ov198
 */

typedef unsigned char u8;
typedef unsigned int   u32;

extern void B_PLIST_MAIN_LayoutCursorActors(u8 *, unsigned);

void B_PLIST_MAIN_MoveCursor(u8 *p, u32 idx)
{
    B_PLIST_MAIN_LayoutCursorActors(p, idx);
}

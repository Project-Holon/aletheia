/*
 * function: BEACON_DETAIL_CloseDetailWin
 * address:  0x02185310
 * packet:   pkt_02185310
 * region:   ov219
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   BMP_MENUWORK_ClearWindowBorder  0x0201F7A8  thumb
 *   BMP_WIN_Delete  0x020452E8  arm
 *
 * Addresses are Black-image addresses.
 */
#include "../include/Obj14780.h"

typedef unsigned int   u32;
struct Descriptor;
extern void BMP_MENUWORK_ClearWindowBorder(void *desc, u32 kind);
extern u32 BMP_WIN_Delete(struct Descriptor *d);

void BEACON_DETAIL_CloseDetailWin(char *p)
{
    char *q = p + 0xc040;
    BMP_MENUWORK_ClearWindowBorder((void *)(((struct Obj14780 *)q)->f0), 0);
    BMP_WIN_Delete((struct Descriptor *)(((struct Obj14780 *)q)->f0));
}

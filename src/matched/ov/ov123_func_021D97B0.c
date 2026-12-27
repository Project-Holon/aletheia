/*
 * function: PDWACC_MESSAGE_ClearWindow
 * address:  0x021D97B0
 * packet:   pkt_021D97B0
 * region:   ov123
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT*
 *
 * symbols:
 *   BMP_MENUWORK_ClearWindowBorder  0x0201F7A8  thumb
 *   BMP_WIN_ClearScreen  0x020456F8  arm
 *   func_02041B6C  0x02041B6C  arm
 *
 * Addresses are Black-image addresses.
 */
#include "../include/Obj13999.h"

typedef unsigned int u32;

struct Descriptor;
extern void BMP_MENUWORK_ClearWindowBorder(void *desc, u32 kind);
extern void BMP_WIN_ClearScreen(struct Descriptor *d);
extern void func_02041B6C(u32 bit);

void PDWACC_MESSAGE_ClearWindow(char *p)
{
    BMP_MENUWORK_ClearWindowBorder(((struct Obj13999 *)p)->f4C, 2);
    BMP_WIN_ClearScreen(((struct Obj13999 *)p)->f4C);
    func_02041B6C(6);
}

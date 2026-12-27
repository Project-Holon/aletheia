/*
 * function: POKE_SUMMARY_MAIN_ClearWindow
 * address:  0x021B74D8
 * packet:   pkt_021B74D8
 * region:   ov173
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   BMP_MENUWORK_ClearWindowBorder  0x0201F7A8  thumb
 *   BMP_WIN_ClearScreen  0x020456F8  arm
 *   BMP_WIN_GetBgLayer  0x02045730  arm
 *   func_02041B6C  0x02041B6C  arm
 */
#include "../include/Obj14315.h"
typedef unsigned int u32;

typedef unsigned char  u8;
struct Descriptor;
extern void BMP_MENUWORK_ClearWindowBorder(void *desc, u32 kind);
extern void BMP_WIN_ClearScreen(struct Descriptor *d);
extern u8 BMP_WIN_GetBgLayer(struct Descriptor *p);
extern void func_02041B6C(u32 bit);

void POKE_SUMMARY_MAIN_ClearWindow(char *p)
{
    u32 x;

    BMP_MENUWORK_ClearWindowBorder((void *)(((struct Obj14315 *)p)->f20), 2);
    x = ((struct Obj14315 *)p)->f20;
    BMP_WIN_ClearScreen((struct Descriptor *)x);
    func_02041B6C(BMP_WIN_GetBgLayer((struct Descriptor *)x));
}

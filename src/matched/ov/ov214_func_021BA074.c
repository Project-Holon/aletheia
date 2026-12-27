/*
 * unit: yes
 * function: BTL_REC_SEL_DrawWindow, BTL_REC_SEL_ClearWindowBorder
 * address: 0x021BA074
 * packet: pkt_ov214_021BA074
 * region: ov214
 * compiler: dsi/1.1p1
 * flags: -O4,p
 * isa: thumb
 * status: EXACT
 * Parameter evidence: original narrows third input to u16 before BMP_MENUWORK_DrawWindow.
 * symbols:
 *   BMP_MENUWORK_DrawWindow 0x0201F73C thumb
 *   BMP_WIN_TransferChars 0x02045334 arm
 *   BMP_WIN_MakeScreen 0x02045374 arm
 *   BMP_WIN_GetBgLayer 0x02045730 arm
 *   func_02041B6C 0x02041B6C arm
 *   BMP_MENUWORK_ClearWindowBorder 0x0201F7A8 thumb
 */
#include "../include/Obj10935.h"
#include "../include/Obj25724.h"
struct Descriptor;struct Cfg;
typedef unsigned int   u32;
extern void BMP_MENUWORK_DrawWindow(void *a0, int a1, int a2, int a3);
extern void BMP_WIN_TransferChars(struct Descriptor *);
extern void BMP_WIN_MakeScreen(struct Cfg *);
extern void func_02041B6C(unsigned);
extern void BMP_MENUWORK_ClearWindowBorder(void *desc, u32 kind);
extern unsigned char BMP_WIN_GetBgLayer(struct Descriptor *);
void BTL_REC_SEL_DrawWindow(int unused,char *p){struct Descriptor *d;BMP_MENUWORK_DrawWindow(((struct Obj10935 *)p)->f6C,1,(unsigned short)(((struct Obj10935 *)p)->f74),10);d=*(struct Descriptor * *)&((struct Obj10935 *)p)->f6C;BMP_WIN_TransferChars(d);BMP_WIN_MakeScreen((struct Cfg *)d);func_02041B6C(BMP_WIN_GetBgLayer(d));}
void BTL_REC_SEL_ClearWindowBorder(int unused,char *p){BMP_MENUWORK_ClearWindowBorder(((struct Obj25724 *)p)->f6C,(int)1);}

/*
 * function: INTRO_MSG_DrawMenuList
 * address: 0x021BF4E8
 * packet: pkt_ov204_021BF4E8
 * region: ov204
 * compiler: 1.1p1
 * flags: -O4,p
 * lang: c99
 * isa: thumb
 * status: EXACT*
 * Trailing two bytes are zero alignment padding.
 * symbols:
 *   BMP_MENUWORK_ClearWindowBorder 0x0201F7A8 thumb
 *   BMP_WIN_GetBmp 0x02045770 arm
 *   BMP_Clear 0x02043B5C arm
 *   BMP_WIN_TransferChars 0x02045334 arm
 *   BMP_MENULIST_Delete 0x0202020C thumb
 *   BMP_MENUWORK_Delete 0x0201F868 thumb
 *   MI_CpuFill8 0x02082BCC arm
 */
#include "../include/Obj10880.h"
#include "../include/Obj14623.h"

extern void BMP_MENUWORK_ClearWindowBorder(void *, unsigned int);
typedef unsigned short u16;
typedef unsigned char  u8;
struct CharBuf;
struct Descriptor;
struct Obj;
extern void *BMP_WIN_GetBmp(struct Descriptor *p);
extern void BMP_Clear(struct CharBuf *buf, u8 value);
extern void BMP_WIN_TransferChars(struct Descriptor *d);
extern void BMP_MENULIST_Delete(struct Obj *o, u16 *a, u16 *b);
typedef unsigned int   u32;
extern u32 BMP_MENUWORK_Delete(void *p);
extern void MI_CpuFill8(void *, int, unsigned int);

void INTRO_MSG_DrawMenuList(char *p)
{
    char *block = p + 0x24;
    BMP_MENUWORK_ClearWindowBorder(((struct Obj10880 *)p)->f38, 0);
    BMP_Clear(BMP_WIN_GetBmp(((struct Obj10880 *)p)->f38), 0);
    BMP_WIN_TransferChars(((struct Obj10880 *)p)->f38);
    BMP_MENULIST_Delete(((struct Obj14623 *)block)->f0, 0, 0);
    BMP_MENUWORK_Delete(((struct Obj14623 *)block)->f4);
    MI_CpuFill8(block, 0, 12);
}

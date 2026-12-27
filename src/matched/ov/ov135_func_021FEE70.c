/*
 * function: WORLDTRADE_SEARCH_StateLevelMenuInput
 * address: 0x021FEE70
 * packet: pkt_ov135_021FEE70
 * region: ov135
 * compiler: dsi/1.1p1
 * flags: -O4,p
 * isa: thumb
 * status: EXACT
 * symbols:
 *   WORLDTRADE_INPUT_MenuUpdate 0x021F99F0 thumb ov135
 *   WORLDTRADE_SEARCH_SetBlendEffect 0x021FF570 thumb ov135
 *   BMP_MENUWORK_ClearWindowBorder 0x0201F7A8 thumb
 *   BMP_WIN_TransferChars 0x02045334 arm
 *   BMP_WIN_MakeScreen 0x02045374 arm
 *   BMP_WIN_GetBgLayer 0x02045730 arm
 *   BG_SYS_PushTile 0x020409B4 arm
 *   BMP_Clear 0x02043B5C arm
 *   WORLDTRADE_DEPOSIT_GetLevelBracket 0x021F882C thumb ov135
 *   WORLDTRADE_DEPOSIT_PrintLevelRange 0x021F8154 thumb ov135
 *   BMP_WIN_GetBmp  0x02045770  arm  arm9
 */
#include "../include/Obj05417.h"
typedef unsigned short u16;
extern int WORLDTRADE_INPUT_MenuUpdate(void *);
typedef unsigned int   u32;
typedef unsigned char  u8;
struct Cfg;
struct CharBuf;
struct Descriptor;
extern void WORLDTRADE_SEARCH_SetBlendEffect(u32 v);
extern void BMP_MENUWORK_ClearWindowBorder(void *, unsigned);
extern void BMP_WIN_TransferChars(struct Descriptor *d);
extern void BMP_WIN_MakeScreen(struct Cfg *cfg);
extern u8 BMP_WIN_GetBgLayer(struct Descriptor *p);
extern void BG_SYS_PushTile(u32 index);
extern void *BMP_WIN_GetBmp(struct Descriptor *p);
extern void BMP_Clear(struct CharBuf *buf, u8 value);
extern void WORLDTRADE_DEPOSIT_GetLevelBracket(u8 *dst, int i, int kind);
extern void WORLDTRADE_DEPOSIT_PrintLevelRange(void *, void *, int, unsigned, unsigned, u16, int, void *);
int WORLDTRADE_SEARCH_StateLevelMenuInput(char *p)
{
    unsigned r = WORLDTRADE_INPUT_MenuUpdate(((struct Obj05417 *)p)->fDE4);
    switch (r) {
    case 11:
    case -2:
        WORLDTRADE_SEARCH_SetBlendEffect(0);
        ((struct Obj05417 *)p)->f28 = 0;
        break;
    case -1: break;
    default:
        WORLDTRADE_SEARCH_SetBlendEffect(0);
        WORLDTRADE_DEPOSIT_GetLevelBracket((u8 *)(p + 0xb56), r, 1);
        ((struct Obj05417 *)p)->f28 = 0;
        BMP_Clear(BMP_WIN_GetBmp(((struct Obj05417 *)p)->fDA4), 0);
        WORLDTRADE_DEPOSIT_PrintLevelRange(((struct Obj05417 *)p)->fDA4, ((struct Obj05417 *)p)->fB6C, r, 0, 0, 0x3c40, 1, p + 0xfa0);
        break;
    }
    return 2;
}

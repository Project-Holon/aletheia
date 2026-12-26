/*
 * function: WORLDTRADE_SEARCH_CreateWindows
 * address:  0x021FDF2C
 * packet:   pkt_021FDF2C
 * region:   ov135
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   BMP_WIN_Create  0x020450F0  arm
 *   BMP_WIN_GetBmp  0x02045770  arm
 *   BMP_Clear  0x02043B5C  arm
 *   BMP_WIN_TransferChars  0x02045334  arm
 *   BMP_WIN_MakeScreen  0x02045374  arm
 *   BMP_WIN_GetBgLayer  0x02045730  arm
 *   BG_SYS_PushTile  0x020409B4  arm
 *   BG_SYS_FillTiles  0x02040C14  arm
 *   tbl_022037A8   0x022037A8  data  a2
 *   tbl_022037B0   0x022037B0  data  a2
 *   tbl_022037BC   0x022037BC  data  a2
 */

typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 x;
    u16 y;
} Pos;

typedef struct {
    u8 pad0[0xD40];
    u32 frame;
    u8 padD44[0xD90 - 0xD44];
    u32 item[6];
    u32 page[3];
    u8 padDB4[0xDD8 - 0xDB4];
    u32 tab[2];
} Menu;

extern const Pos tbl_022037A8[];
extern const Pos tbl_022037B0[];
extern const Pos tbl_022037BC[];

extern u32 BMP_WIN_Create(u32 layer, u32 a, u32 b, u32 tiles, u8 c, u8 d, u8 slot);
struct Descriptor;
extern void *BMP_WIN_GetBmp(struct Descriptor *p);
struct Cfg;
struct CharBuf;
extern void BMP_Clear(struct CharBuf *buf, u8 value);
extern void BMP_WIN_TransferChars(struct Descriptor *d);
extern void BMP_WIN_MakeScreen(struct Cfg *cfg);
extern u8 BMP_WIN_GetBgLayer(struct Descriptor *p);
extern void BG_SYS_PushTile(u32 v);
extern void BG_SYS_FillTiles(u32 a, u32 b, u32 c, u32 d);

void WORLDTRADE_SEARCH_CreateWindows(Menu *p)
{
    int i;
    u32 v;

    p->frame = BMP_WIN_Create(0, (u8)2, (u8)0x15, (u8)0x1b, 2, 0xd, (u16)1);
    BMP_Clear((struct CharBuf *)((u32)BMP_WIN_GetBmp((struct Descriptor *)p->frame)), 0);
    v = p->frame;
    BMP_WIN_TransferChars((struct Descriptor *)v);
    BMP_WIN_MakeScreen((struct Cfg *)v);
    BG_SYS_PushTile(BMP_WIN_GetBgLayer((struct Descriptor *)v));
    BG_SYS_FillTiles(3, 0, 1, 0);
    for (i = 0; i < 6; i++) {
        p->item[i] = BMP_WIN_Create(3, (u8)tbl_022037BC[i].x, (u8)tbl_022037BC[i].y, (u8)0xb, 2, 0xd, (u16)0);
        BMP_Clear((struct CharBuf *)((u32)BMP_WIN_GetBmp((struct Descriptor *)p->item[i])), 0);
        v = p->item[i];
        BMP_WIN_TransferChars((struct Descriptor *)v);
        BMP_WIN_MakeScreen((struct Cfg *)v);
        BG_SYS_PushTile(BMP_WIN_GetBgLayer((struct Descriptor *)v));
    }
    for (i = 0; i < 2; i++) {
        p->tab[i] = BMP_WIN_Create(3, (u8)tbl_022037A8[i].x, (u8)tbl_022037A8[i].y, (u8)0x1c, 2, 0xd, (u16)0);
        BMP_Clear((struct CharBuf *)((u32)BMP_WIN_GetBmp((struct Descriptor *)p->tab[i])), 0);
        v = p->tab[i];
        BMP_WIN_TransferChars((struct Descriptor *)v);
        BMP_WIN_MakeScreen((struct Cfg *)v);
        BG_SYS_PushTile(BMP_WIN_GetBgLayer((struct Descriptor *)v));
    }
    for (i = 0; i < 3; i++) {
        p->page[i] = BMP_WIN_Create(3, (u8)tbl_022037B0[i].x, (u8)tbl_022037B0[i].y, (u8)0xa, 2, 0xd, (u16)0);
        BMP_Clear((struct CharBuf *)((u32)BMP_WIN_GetBmp((struct Descriptor *)p->page[i])), 0);
        v = p->page[i];
        BMP_WIN_TransferChars((struct Descriptor *)v);
        BMP_WIN_MakeScreen((struct Cfg *)v);
        BG_SYS_PushTile(BMP_WIN_GetBgLayer((struct Descriptor *)v));
    }
}

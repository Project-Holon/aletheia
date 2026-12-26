/*
 * function: ITEMMENU_InitDisplayBanks
 * address:  0x021B8F98
 * packet:   pkt_ov070_021B8F98
 * region:   ov070
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * BG setup: GX_SetDispSelect(0), then seven 32-byte BG templates copied
 * to the stack and handed to BG_SYS_InitBgLayer for BGs 0-6, each followed by
 * its clear/enable calls.
 *
 * volatile: 0x04000304 (POWCNT1, read-modify-write at 0x021B8FA0/0x021B8FA8)
 *
 * symbols:
 *   BG_SYS_InitBgLayer  0x0203FCA0  arm
 *   BG_SYS_FreeSlot  0x020414AC  arm
 *   BG_SYS_PushTile  0x020409B4  arm
 *   func_02040588  0x02040588  arm
 *   BG_SYS_FillTiles  0x02040C14  arm
 *   BG_SYS_ClearSlot  0x020414EC  arm
 *   d_021BBB40     0x021BBB40  data  a4
 *   d_021BBB60     0x021BBB60  data  a4
 *   d_021BBB80     0x021BBB80  data  a4
 *   d_021BBB20     0x021BBB20  data  a4
 *   d_021BBAC0     0x021BBAC0  data  a4
 *   d_021BBAE0     0x021BBAE0  data  a4
 *   d_021BBB00     0x021BBB00  data  a4
 */

typedef unsigned short u16;
typedef unsigned int u32;

#define reg_GX_POWCNT (*(volatile u16 *)0x04000304)
#define REG_GX_POWCNT_DSEL_MASK 0x8000
#define REG_GX_POWCNT_DSEL_SHIFT 15

typedef enum {
    GX_DISP_SELECT_SUB_MAIN = 0,
    GX_DISP_SELECT_MAIN_SUB = 1
} GXDispSelect;

static inline void GX_SetDispSelect(GXDispSelect sel)
{
    reg_GX_POWCNT = (u16)((reg_GX_POWCNT & ~REG_GX_POWCNT_DSEL_MASK) |
                          (sel << REG_GX_POWCNT_DSEL_SHIFT));
}

typedef struct BgTemplate {
    u32 w[8];
} BgTemplate;

extern const BgTemplate d_021BBB40;
extern const BgTemplate d_021BBB60;
extern const BgTemplate d_021BBB80;
extern const BgTemplate d_021BBB20;
extern const BgTemplate d_021BBAC0;
extern const BgTemplate d_021BBAE0;
extern const BgTemplate d_021BBB00;

extern void BG_SYS_InitBgLayer(u32 bgId, const struct BgTemplate *tmpl, u32 type);
extern void BG_SYS_FreeSlot(int bg);
extern void BG_SYS_PushTile(u32 layer);
extern void func_02040588(unsigned char which, unsigned char enable);
extern void BG_SYS_FillTiles(u32 layer, u32 value, u32 count, u32 index);
extern void BG_SYS_ClearSlot(u32 i);

void ITEMMENU_InitDisplayBanks(void)
{
    BgTemplate t0;
    BgTemplate t1;
    BgTemplate t2;
    BgTemplate t3;
    BgTemplate t4;
    BgTemplate t5;
    BgTemplate t6;

    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);

    t0 = d_021BBB40;
    BG_SYS_InitBgLayer(0, &t0, 0);
    BG_SYS_FreeSlot(0);
    BG_SYS_PushTile(0);
    func_02040588(0, 0);

    t1 = d_021BBB60;
    BG_SYS_InitBgLayer(1, &t1, 0);
    BG_SYS_FreeSlot(1);
    BG_SYS_PushTile(1);
    func_02040588(1, 0);

    t2 = d_021BBB80;
    BG_SYS_InitBgLayer(2, &t2, 0);
    BG_SYS_FreeSlot(2);
    BG_SYS_PushTile(2);
    func_02040588(2, 0);

    t3 = d_021BBB20;
    BG_SYS_InitBgLayer(3, &t3, 0);
    BG_SYS_FillTiles(3, 0, 1, 0);
    BG_SYS_FreeSlot(3);
    BG_SYS_PushTile(3);
    func_02040588(3, 0);

    t4 = d_021BBAC0;
    BG_SYS_InitBgLayer(4, &t4, 0);
    func_02040588(4, 0);
    BG_SYS_PushTile(4);

    t5 = d_021BBAE0;
    BG_SYS_InitBgLayer(5, &t5, 0);
    func_02040588(5, 0);

    t6 = d_021BBB00;
    BG_SYS_InitBgLayer(6, &t6, 0);
    func_02040588(6, 0);
    BG_SYS_FillTiles(6, 0, 1, 0);
    BG_SYS_ClearSlot(6);
}

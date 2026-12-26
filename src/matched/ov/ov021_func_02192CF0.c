/*
 * function: FIELD_MSGBG_InitBgTwoLayer
 * address:  0x02192CF0
 * packet:   pkt_ov021_02192CF0
 * region:   ov021
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Two-layer twin of FIELD_MSGBG_InitBgOneLayer.
 *
 * symbols:
 *   BG_SYS_InitBgLayer  0x0203FCA0  arm
 *   BG_SYS_FillTiles  0x02040C14  arm
 *   BG_SYS_SetTileEntry  0x02041300  arm
 *   BG_SYS_PushTile  0x020409B4  arm
 *   FIELD_MSGBG_LoadWindowGraphicsAll  0x02192FA4  thumb  ov021
 *   TALKMSGWIN_Create  0x02194670  thumb  ov021
 *   func_0207D63C  0x0207D63C  arm
 *   func_02040588  0x02040588  arm
 *   d_021D3ED8     0x021D3ED8  data  a4
 *   d_021D3EF8     0x021D3EF8  data  a4
 * Addresses are Black-image addresses.
 */
#include "../include/Obj01031.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { int w[8]; } B32;
typedef struct { u16 a; int b; int c; u16 d; int e; u8 f; u8 g; } Req;

extern const B32 d_021D3ED8;
extern const B32 d_021D3EF8;
struct BgTemplate;
extern void BG_SYS_InitBgLayer(unsigned int bgId, const struct BgTemplate *tmpl, unsigned int type);
typedef unsigned int   u32;
extern void BG_SYS_FillTiles(u32 layer, u32 value, u32 count, u32 index);
extern void BG_SYS_SetTileEntry(int, int, int, int, int, int, int);
extern void BG_SYS_PushTile(u32 index);
extern void FIELD_MSGBG_LoadWindowGraphicsAll(int, int);
extern void *TALKMSGWIN_Create(u16 *a);
extern void func_0207D63C(int, int, int, int, int);
extern void func_02040588(unsigned char which, unsigned char enable);

void FIELD_MSGBG_InitBgTwoLayer(char *p, int flag)
{
    B32 tmp1;
    B32 tmp2;
    Req r;

    ((struct Obj01031 *)p)->f2 = 1;
    tmp1 = d_021D3ED8;
    BG_SYS_InitBgLayer(((struct Obj01031 *)p)->f2 & 0xff, (const struct BgTemplate *)(&tmp1), 0);
    ((struct Obj01031 *)p)->f4 = 2;
    tmp2 = d_021D3EF8;
    BG_SYS_InitBgLayer(((struct Obj01031 *)p)->f4 & 0xff, (const struct BgTemplate *)(&tmp2), 0);
    BG_SYS_FillTiles(((struct Obj01031 *)p)->f2, 0, 1, 0);
    BG_SYS_SetTileEntry(((struct Obj01031 *)p)->f2 & 0xff, 0, 0, 0, 0x20, 0x20, 0x11);
    BG_SYS_SetTileEntry(((struct Obj01031 *)p)->f4 & 0xff, 0, 0, 0, 0x20, 0x20, 0x11);
    BG_SYS_PushTile(((struct Obj01031 *)p)->f2 & 0xff);
    BG_SYS_PushTile(((struct Obj01031 *)p)->f4 & 0xff);
    if (flag)
        FIELD_MSGBG_LoadWindowGraphicsAll(((struct Obj01031 *)p)->f2, ((struct Obj01031 *)p)->f0);
    if (((struct Obj01031 *)p)->f168 != 0) {
        r.a = ((struct Obj01031 *)p)->f0;
        r.b = ((struct Obj01031 *)p)->f168;
        r.c = ((struct Obj01031 *)p)->f8;
        r.d = 0xb;
        r.e = 1;
        r.f = 0xc;
        r.g = 0xb;
        ((struct Obj01031 *)p)->f15C = (int)TALKMSGWIN_Create((u16 *)(&r));
    }
    func_0207D63C(0x04000050, 4, 0x1b, 0x10, 4);
    func_02040588(((struct Obj01031 *)p)->f2 & 0xff, 1);
    func_02040588(((struct Obj01031 *)p)->f4 & 0xff, 1);
    ((struct Obj01031 *)p)->f6 = 0xe;
}

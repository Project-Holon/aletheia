/*
 * function: WIFICLUB_DeleteWindow
 * address:  0x021BA8BC
 * packet:   pkt_021B95A0
 * region:   ov099
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT*
 *
 * symbols:
 *   BMP_MENUWORK_ClearWindowBorder  0x0201F7A8  thumb
 *   BMP_WIN_Delete  0x020452E8  arm
 *
 * Null-guarded two-step release; always answers 0.  The `adds r4, r0, #0`
 * before the `beq` is the compare, not a copy.
 */

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned long  u32;
typedef signed short   s16;
typedef int BOOL;

struct Descriptor;
extern void BMP_MENUWORK_ClearWindowBorder(void *desc, u32 kind);
extern u32 BMP_WIN_Delete(struct Descriptor *d);

int WIFICLUB_DeleteWindow(void *p)
{
    if (p != 0) {
        BMP_MENUWORK_ClearWindowBorder(p, 0);
        BMP_WIN_Delete(p);
    }

    return 0;
}

/*
 * function: WIFIBATTLEMATCH_UTIL_DeleteMenu
 * address:  0x021E89D0
 * packet:   pkt_ov177_021E89D0
 * region:   ov177
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   BMP_MENULIST_Delete  0x0202020C  thumb
 *   BMP_MENUWORK_Delete  0x0201F868  thumb
 *   BMP_MENUWORK_ClearWindowBorder  0x0201F7A8  thumb
 *   BMP_WIN_ClearScreen  0x020456F8  arm
 *   BMP_WIN_Delete  0x020452E8  arm
 *   func_020307B0  0x020307B0  arm
 */

typedef struct {
    int f0;
    char pad0[0xc];
    int f10;
    int f14;
} S;

typedef unsigned short u16;
typedef unsigned int   u32;
struct Descriptor;
struct Obj;
extern void BMP_MENULIST_Delete(struct Obj *o, u16 *a, u16 *b);
extern u32 BMP_MENUWORK_Delete(void *p);
extern void BMP_MENUWORK_ClearWindowBorder(void *desc, u32 kind);
extern void BMP_WIN_ClearScreen(struct Descriptor *d);
extern u32 BMP_WIN_Delete(struct Descriptor *d);
extern u32 func_020307B0(void *p);

void WIFIBATTLEMATCH_UTIL_DeleteMenu(S *p)
{
    BMP_MENULIST_Delete((struct Obj *)p->f10, 0, 0);
    BMP_MENUWORK_Delete((void *)p->f14);
    BMP_MENUWORK_ClearWindowBorder((void *)p->f0, 0);
    BMP_WIN_ClearScreen((struct Descriptor *)p->f0);
    BMP_WIN_Delete((struct Descriptor *)p->f0);
    func_020307B0(p);
}

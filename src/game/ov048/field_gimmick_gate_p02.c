/*
 * file:     field_gimmick_gate_p02.c
 * unit:     yes
 * function: func_021F3818, func_021F3830
 * address:  0x021F3818
 * region:   ov048
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * symbols:
 *   func_02012EBC 0x02012EBC thumb
 *   func_0200C0F0 0x0200C0F0 thumb
 *   func_0200C3B8 0x0200C3B8 thumb
 *   func_0201296C  0x0201296C  thumb
 *   func_02014314  0x02014314  thumb
 *   func_021F37A4  0x021F37A4  thumb  ov048
 */
#include "../../matched/include/Obj00377.h"

struct Big;
struct Blk34;
struct BigObj;
typedef unsigned short u16;

typedef unsigned char u8;

typedef unsigned int   u32;

extern void *func_02012EBC(struct Big *p);
extern void *func_0200C0F0(void *p);
extern void func_0200C3B8(struct Blk34 *p, u16 v);
extern unsigned int func_0201296C(const struct BigObj *p);
extern void func_02014314(char *a0, int a1);
extern u8 *func_021F37A4(u32 a);
void func_021F3818(int *p);
void func_021F3830(int *p);

void func_021F3818(int *p) { func_0200C3B8(func_0200C0F0(func_02012EBC(((struct Obj00377 *)p)->f8)), ((struct Obj00377 *)p)->f64); }


void func_021F3830(const RomHeader *hdr, enum SegType *list, SegInfo *seg, u32 *child_recv)
{
    switch (*list) {
    case SEG_A:
        if (hdr->main.ram_address >= 0x02000000 && hdr->main.ram_address < 0x022C0000 &&
            hdr->main.ram_address + hdr->main.size <= 0x022C0000) {
            seg->size = hdr->main.size;
            seg->recv_addr = seg->load_addr = hdr->main.ram_address;
            seg->target = 0;
        } else {
            OS_Terminate();
        }
        break;
    case SEG_B: {
        int reload;
        int bad;
        u32 end;
        reload = bad = 0;
        end = hdr->sub.ram_address + hdr->sub.size;
        if (hdr->sub.ram_address >= 0x02000000 && hdr->sub.ram_address < 0x023FE800) {
            if (end <= 0x02300000) {
            } else if (end < 0x023FE800 && hdr->sub.size <= 0x40000) {
                reload = 1;
            } else {
                bad = 1;
            }
        } else if (hdr->sub.ram_address >= 0x03040000 && hdr->sub.ram_address < 0x03057000) {
            if (end <= 0x03057000) {
                reload = 1;
            } else {
                bad = 1;
            }
        } else {
            bad = 1;
        }
        if (bad == 1) {
            OS_Terminate();
        }
        seg->size = hdr->sub.size;
        seg->load_addr = hdr->sub.ram_address;
        if (!reload) {
            seg->recv_addr = seg->load_addr;
        } else {
            seg->recv_addr = *child_recv;
            *child_recv += seg->size;
        }
        seg->target = 1;
        break;
    }
    case SEG_C:
        seg->size = 0x160;
        seg->recv_addr = seg->load_addr = 0x027FFE00;
        seg->target = 0;
        break;
    }
}

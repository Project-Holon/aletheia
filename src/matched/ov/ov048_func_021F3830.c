/*
 * function: func_021F3830
 * address:  0x021F3830
 * packet:   pkt_ov048_021F3830
 * region:   ov048
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT*
 *
 * symbols:
 *   func_0201296C  0x0201296C  thumb
 *   func_02014314  0x02014314  thumb
 *   func_021F37A4  0x021F37A4  thumb  ov048
 */

typedef unsigned char u8;
typedef unsigned short u16;

struct BigObj;
extern unsigned int func_0201296C(const struct BigObj *p);
extern void func_02014314(char *a0, int a1);
typedef unsigned int   u32;
extern u8 *func_021F37A4(u32 a);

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

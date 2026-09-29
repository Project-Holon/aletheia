/*
 * function: func_021F3830
 * address:  0x021F3830
 * packet:   pkt_ov107_021F3830
 * region:   ov107
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   DIFF
 * notes: DIFF, 115 bytes. const RomHeader/RomRegion params give the right load CSE. Residue: case B has error_flag in r3 and load_last_addr in r2 (image: error r2, last r3); the inner size<=0x40000 test tail-merges with the next arm's movls/movhi pair (image keeps it as movls r4 / bls / b error). Tried decl permutations, flag init orders, || chain, inverted inner test.
 *
 * sdk:      MBi_SetSegmentInfo (libmb.TWL.HYB.a mb_fileinfo.o)
 *
 * symbols:
 *   func_02088234  0x02088234  arm
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 offset;
    u32 entry;
    u32 ram_address;
    u32 size;
} RomRegion;

typedef struct {
    u8 pad0[0x20];
    RomRegion main;
    RomRegion sub;
} RomHeader;

typedef struct {
    u32 recv_addr;
    u32 load_addr;
    u32 size;
    u32 target : 1;
} SegInfo;

enum SegType { SEG_A, SEG_B, SEG_C };

extern void func_02088234(void);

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

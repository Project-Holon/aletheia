/*
 * file:     unit_021F2F1C_p02.c
 * unit:     yes
 * function: func_021F3830, func_021F398C
 * address:  0x021F3830
 * region:   ov107
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * symbols:
 *   func_02088234  0x02088234  arm
 *   mbc          0x021F6FA0  data  a4
 *   _u32_div_f   0x0209C2B0  arm
 */
#define MB_DL_SEGMENT_NUM 3
#define MBi_GetSegmentInfo(mdfi, i) \
    ((MbSegmentInfo *)((char *)(mdfi) + 0xc + (i) * 16))
#define MBC_BLOCK_SIZE_MAX (*(u32_021F398C *)(mbc + 0x1318))
typedef unsigned char u8;

typedef unsigned int u32_021F3830;

typedef struct {
    u32_021F3830 offset;
    u32_021F3830 entry;
    u32_021F3830 ram_address;
    u32_021F3830 size;
} RomRegion;

typedef struct {
    u8 pad0[0x20];
    RomRegion main;
    RomRegion sub;
} RomHeader;

typedef struct {
    u32_021F3830 recv_addr;
    u32_021F3830 load_addr;
    u32_021F3830 size;
    u32_021F3830 target : 1;
} SegInfo;

enum SegType { SEG_A, SEG_B, SEG_C };

typedef unsigned long u32_021F398C;

typedef unsigned short u16;

typedef int BOOL;

typedef struct
{
    u32_021F398C seg_src_offset[3];
    u16 seg_head_blockno[3];
    u16 block_num;
}
MB_BlockInfoTable;

typedef struct
{
    u32_021F398C recv_addr;
    u32_021F398C load_addr;
    u32_021F398C size;
    u32_021F398C target;
}
MbSegmentInfo;

typedef struct
{
    u32_021F398C arm9EntryAddr;
    u32_021F398C arm7EntryAddr;
    u32_021F398C reserved;
}
MbDownloadFileInfoHeader;

extern void func_02088234(void);
extern BOOL IsAbleToLoad(u8 segment_no, u32_021F398C address, u32_021F398C size);
void MBi_SetSegmentInfo(const RomHeader *hdr, enum SegType *list, SegInfo *seg, u32_021F3830 *child_recv);
BOOL MBi_MakeBlockInfoTable(MB_BlockInfoTable *table, MbDownloadFileInfoHeader *mdfi);
extern char *mbc;



void MBi_SetSegmentInfo(const RomHeader *hdr, enum SegType *list, SegInfo *seg, u32 *child_recv)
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


BOOL MBi_MakeBlockInfoTable(MB_BlockInfoTable *table, MbDownloadFileInfoHeader *mdfi)
{
    u16 *head = table->seg_head_blockno;
    u8 i;
    u32 offset = 0;

    if (mdfi == 0)
        return 0;

    for (i = 0; i < MB_DL_SEGMENT_NUM; i++) {
        table->seg_src_offset[i] = offset;
        offset += MBi_GetSegmentInfo(mdfi, i)->size;
    }

    head[0] = 0;
    for (i = 0; i < MB_DL_SEGMENT_NUM; i++) {
        MbSegmentInfo *seg = MBi_GetSegmentInfo(mdfi, i);
        u16 next = head[i] + (u16)((seg->size + MBC_BLOCK_SIZE_MAX - 1) / MBC_BLOCK_SIZE_MAX);

        if (!IsAbleToLoad(i, seg->load_addr, seg->size))
            return 0;
        if (i < MB_DL_SEGMENT_NUM - 1)
            head[i + 1] = next;
        else
            table->block_num = next;
    }
    return 1;
}

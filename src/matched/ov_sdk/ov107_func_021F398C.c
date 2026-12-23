/*
 * function: MBi_MakeBlockInfoTable
 * address:  0x021F398C
 * packet:   pkt_ov107_021F398C
 * region:   ov107
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * sdk:      MBi_MakeBlockInfoTable
 *
 * Fills the block table of a download file: the byte offset where each of
 * the three segments starts, the first block number of each segment and the
 * total block count. Returns 0 when there is no file header or when a
 * segment cannot be loaded. Decompiled from the ROM listing; a pointer local
 * for the block-number array and the segment size read in place (not kept in
 * a local) give the original register and load order.
 *
 * symbols:
 *   mbc          0x021F6FA0  data  a4
 *   _u32_div_f   0x0209C2B0  arm
 */

typedef unsigned long u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int BOOL;

typedef struct
{
    u32 seg_src_offset[3];
    u16 seg_head_blockno[3];
    u16 block_num;
}
MB_BlockInfoTable;

typedef struct
{
    u32 recv_addr;
    u32 load_addr;
    u32 size;
    u32 target;
}
MbSegmentInfo;

typedef struct
{
    u32 arm9EntryAddr;
    u32 arm7EntryAddr;
    u32 reserved;
}
MbDownloadFileInfoHeader;

extern char *mbc;
extern BOOL IsAbleToLoad(u8 segment_no, u32 address, u32 size);

#define MB_DL_SEGMENT_NUM 3
#define MBi_GetSegmentInfo(mdfi, i) \
    ((MbSegmentInfo *)((char *)(mdfi) + 0xc + (i) * 16))
#define MBC_BLOCK_SIZE_MAX (*(u32 *)(mbc + 0x1318))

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

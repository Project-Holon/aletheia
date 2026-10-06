/*
 * function: func_021F398C
 * address:  0x021F398C
 * packet:   pkt_ov043_021F398C
 * region:   ov043
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   func_021F398C  0x021F398C  thumb
 *   func_0201210C  0x0201210C  thumb
 *   func_02188C80  0x02188C80  thumb  ov021
 *   func_021897BC  0x021897BC  thumb  ov021
 *   func_020120F4  0x020120F4  thumb
 *   func_02012EC4  0x02012EC4  thumb
 *   func_0200B3A4  0x0200B3A4  thumb
 *   func_020122C0  0x020122C0  thumb
 *   func_021F3AC0  0x021F3AC0  thumb
 *   d_021F4490    0x021F4490  data  a4
 */

typedef unsigned int u32;

typedef struct {
    int a;
    int b;
    int pad[4];
} E;

extern E d_021F4490[];

struct Ctx;
extern void *func_0201210C(const struct Ctx *p);
typedef unsigned char  u8;
struct Big;
struct Desc;
extern void *func_02188C80(void *p);
extern int *func_021897BC(char *p, int idx);
extern void *func_020120F4(const struct Ctx *p);
extern u8 *func_02012EC4(struct Big *p);
typedef signed int     s32;
struct Rec94;
extern s32 *func_0200B3A4(struct Rec94 *p, u32 b);
extern struct Desc *func_020122C0(void *owner, void *a, void *b, u32 size);
extern int func_021F3AC0(void *a, int *b);

BOOL func_021F398C(MB_BlockInfoTable *table, MbDownloadFileInfoHeader *mdfi)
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

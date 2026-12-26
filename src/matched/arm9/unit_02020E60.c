/*
 * unit:     yes
 * function: FILE_UTIL_Get
 * address:  0x02020E60
 * packet:   pkt_02020E60
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   ITEM_GFX_GetRowIndex       0x0202F170  thumb
 *   func_020490F4       0x020490F4  arm
 *   ARC_TOOL_LoadHandleMember       0x02049250  arm
 *   ARC_TOOL_LoadMember       0x02048F60  arm
 *   item_gfx_member     0x0209EB6C  data
 *   item_gfx_member_x   0x0209E9E8  data
 *
 * The item archive's own accessor block: 0x02020E60..0x02020F84, seven
 * functions, five of them unlabelled leaves that print as a `.word`/`.byte`
 * run in the listing (see docs/idioms/unlabelled-leaf-functions-hide-in-
 * word-runs.md).
 *
 * This is the file that closes the item chain
 * FILE_UTIL_Get_1014 <- FILE_UTIL_Get_0FE4 <- FILE_UTIL_LoadItemRecord: three separate functions
 * here name the item archive id 0x18 as a plain immediate
 * (FILE_UTIL_CreateItemArcHandle's handle open, FILE_UTIL_LoadItemRecord's one-shot member read) and
 * two name the item graphics archive 0x19 (FILE_UTIL_GetItemGfxArchiveId answers it as a
 * constant, FILE_UTIL_LoadItemRecord reads members of it).  Archive ids are the
 * decimal spelling of the a/X/Y/Z path, so 0x18 = 24 = a/0/2/4 and
 * 0x19 = 25 = a/0/2/5.
 *
 * 626 is the last item id: a/0/2/4 has 627 members, 0..626.  Both bounds
 * checks in this file clamp an out of range id to 0 rather than rejecting.
 *
 * Blocked at MATCH, not EXACT: three relocation sites have no witness
 * outside this range.
 *   - item_gfx_member_x (0x0209E9E8) and ITEM_GFX_GetRowIndex (0x0202F170) are
 *     named only from here anywhere in the image.
 *   - item_gfx_member (0x0209EB6C) has exactly one literal witness,
 *     0x02020F7C, which is FILE_UTIL_LoadItemRecord's own pool and therefore inside
 *     this range.  FILE_UTIL_Get's copy of the same word sits at
 *     0x02020EF4 but is not indexed as a literal pool by disasm.py: that
 *     pool is inside the `.byte` run this unit's leaf functions live in.
 *     Splitting FILE_UTIL_Get and FILE_UTIL_LoadItemRecord into two files does not
 *     fix it either: verified separately, the split leaves
 *     FILE_UTIL_Get attested (literal 0x02020F7C, now outside its range)
 *     and FILE_UTIL_LoadItemRecord still not, since its only witness is its own
 *     pool word.  `tu --suggest-split` agrees and leaves both out.
 *
 * The middle piece that --suggest-split does keep, the five leaf
 * accessors 0x02020F08..0x02020F34, is filed EXACT on its own as
 * src/matched/unit_02020F08.c; this file stays as the whole-range record.
 *
 * Every concrete byte of this range is reproduced; only the relocation
 * fields above stay wildcarded.
 *
 * Verified with:
 *   python tools/match.py tu --src src/pending/unit_02020E60.c \
 *       --addr 0x02020E60 --thumb
 */

typedef unsigned short u16;
typedef unsigned int   u32;

struct ItemGfxMember {
    u16 lo;
    u16 hi;
};

extern struct ItemGfxMember item_gfx_member[];
extern struct ItemGfxMember item_gfx_member_x[];

extern u32   ITEM_GFX_GetRowIndex(u32 item);
extern void *func_020490F4(unsigned int id, unsigned int heap);
struct ArcFile;
extern void *ARC_TOOL_LoadHandleMember(struct ArcFile *arc, u32 member, u32 heap);
extern void *ARC_TOOL_LoadMember(u32 archive_id, u32 member, u32 heap);

u32 FILE_UTIL_Get(u32 item, u32 which)
{
    if (item > 626) {
        item = 0;
    }

    switch (which) {
    case 0:
        if (item == 0 || item == 0xFFFF) {
            break;
        }
        return item;
    case 1:
        if (item == 0) {
            return 1001;
        }
        if (item == 0xFFFF) {
            return 1003;
        }
        return item_gfx_member[item].lo;
    case 2:
        if (item == 0) {
            return 1002;
        }
        if (item == 0xFFFF) {
            return 1004;
        }
        return item_gfx_member[item].hi;
    case 3:
        return item_gfx_member_x[ITEM_GFX_GetRowIndex(item)].lo;
    case 4:
        return item_gfx_member_x[ITEM_GFX_GetRowIndex(item)].hi;
    }

    return 0;
}

u32 FILE_UTIL_GetItemGfxArchiveId(void)
{
    return 0x19;
}

u32 FILE_UTIL_GetBankCount(void)
{
    return 1;
}

u32 FILE_UTIL_GetBaseIndex(void)
{
    return 0;
}

void *FILE_UTIL_CreateItemArcHandle(u32 heap)
{
    return func_020490F4(0x18, heap);
}

u32 FILE_UTIL_LoadArcMember(void *handle, u32 item, u32 arg)
{
    if (item > 626) {
        item = 0;
    }

    return (u32)ARC_TOOL_LoadHandleMember(handle, item, arg);
}

void *FILE_UTIL_LoadItemRecord(u32 item, u32 which, u32 heap)
{
    if (item > 626) {
        item = 0;
    }

    switch (which) {
    case 0:
        return ARC_TOOL_LoadMember(0x18, item, heap);
    case 1:
        return ARC_TOOL_LoadMember(0x19, item_gfx_member[item].lo, heap);
    case 2:
        return ARC_TOOL_LoadMember(0x19, item_gfx_member[item].hi, heap);
    }

    return 0;
}

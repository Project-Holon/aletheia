/*
 * function: B_BAG_MAIN_RegisterItemChars
 * address: 0x0220C0B4
 * packet: pkt_ov197_0220C0B4
 * region: ov197
 * compiler: dsi/1.1p1
 * flags: -O4,p
 * lang: c99
 * isa: thumb
 * status: EXACT
 * matching: arc declared before first/second fixes the three spill homes.
 *   0204ABF0 argument4 is u16: caller explicitly truncates i*32.
 *   0202F138 result widened to reproduce caller's explicit u16 narrowing;
 *   its own ITEM_GFX_GetItemId returns u16, which removed the observed shifts.
 * symbols:
 *   ITEM_GFX_GetItemId 0x0202F138 thumb
 *   FILE_UTIL_GetItemGfxArchiveId 0x02020F08 thumb
 *   func_020490F4 0x020490F4 arm
 *   FILE_UTIL_Get 0x02020E60 thumb
 *   CLACT_RegisterCharacter 0x0204A6C8 arm
 *   CLACT_RegisterPalette 0x0204ABF0 arm
 *   FILE_UTIL_GetBankCount 0x02020F0C thumb
 *   FILE_UTIL_GetBaseIndex 0x02020F10 thumb
 *   CLACT_RegisterCellAnim 0x0204AF28 arm
 *   ARC_TOOL_DeleteHandle 0x02049238 arm
 */
#include "../include/Obj00315.h"
#include "../include/Obj25015.h"
#include "../include/Obj25016.h"
#include "../include/Obj25017.h"
#include "../include/Obj25018.h"
#include "../include/Obj25019.h"
typedef unsigned short u16;
typedef unsigned int   u32;
extern u16 ITEM_GFX_GetItemId(u32 i);
extern unsigned FILE_UTIL_GetItemGfxArchiveId(void),FILE_UTIL_Get(unsigned,unsigned);
extern void *func_020490F4(u32 id, u32 heap);
extern int CLACT_RegisterCharacter(void *,unsigned,unsigned,unsigned,u16);
typedef signed int     s32;
extern s32 CLACT_RegisterPalette(void *a, u32 b, u32 c, u32 d, u16 g);
extern int FILE_UTIL_GetBankCount(void),FILE_UTIL_GetBaseIndex(void);
extern int CLACT_RegisterCellAnim(void *,unsigned,unsigned,unsigned);
extern void ARC_TOOL_DeleteHandle(void *);
void B_BAG_MAIN_RegisterItemChars(char *p)
{
    u16 item,i;
    void *arc;
    unsigned first,second;
    int a;
    if(((struct Obj25015 *)(*(char * *)&((struct Obj00315 *)p)->f0))->f8==1) {item=(unsigned)ITEM_GFX_GetItemId(0);first=3;second=4;}
    else {first=1;item=1;second=2;}
    arc=func_020490F4(FILE_UTIL_GetItemGfxArchiveId(),(u16)((((struct Obj25016 *)(*(char * *)&((struct Obj00315 *)p)->f0))->fC&0x7fff)|0x8000));
    for(i=0;i<7;i++) {
        *(int *)(p+i*4+0x544)=CLACT_RegisterCharacter(arc,FILE_UTIL_Get(item,first),0,1,((struct Obj25017 *)(*(char * *)&((struct Obj00315 *)p)->f0))->fC);
        *(int *)(p+i*4+0x568)=CLACT_RegisterPalette(arc,FILE_UTIL_Get(item,second),1,(u16)(i*32),((struct Obj25018 *)(*(char * *)&((struct Obj00315 *)p)->f0))->fC);
    }
    a=FILE_UTIL_GetBankCount();
    ((struct Obj00315 *)p)->f58C=CLACT_RegisterCellAnim(arc,a,FILE_UTIL_GetBaseIndex(),((struct Obj25019 *)(*(char * *)&((struct Obj00315 *)p)->f0))->fC);
    ARC_TOOL_DeleteHandle(arc);
}

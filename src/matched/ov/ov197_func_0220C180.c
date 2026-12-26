/*
 * function: B_BAG_MAIN_LoadItemGraphic
 * address: 0x0220C180
 * packet: pkt_ov197_0220C180
 * region: ov197
 * compiler: dsi/1.1p1
 * flags: -O4,p
 * isa: thumb
 * status: EXACT
 * matching: u16 item restores entry spill order without extra truncation; unsigned item differs in eight bytes.
 * symbols:
 *   FILE_UTIL_GetItemGfxArchiveId 0x02020F08 thumb
 *   func_020490F4 0x020490F4 arm
 *   FILE_UTIL_Get 0x02020E60 thumb
 *   ARC_UTIL_LoadScreenDataFromHandle 0x02049E74 arm
 *   CLACT_TransferCharacter 0x0204A9D0 arm
 *   func_020307B0 0x020307B0 arm
 *   PALANM_LoadHandlePaletteToSlot 0x020216B4 thumb
 *   ARC_TOOL_DeleteHandle 0x02049238 arm
 */
#include "../include/Obj01075.h"
#include "../include/Obj14545.h"
#include "../include/Obj25020.h"
#include "../include/Obj25021.h"
typedef unsigned short u16;
extern unsigned FILE_UTIL_GetItemGfxArchiveId(void);
extern void *func_020490F4(unsigned int id, unsigned int heap);
extern unsigned FILE_UTIL_Get(unsigned,unsigned);
typedef unsigned int   u32;
struct PalAnmSlot;
extern void *ARC_UTIL_LoadScreenDataFromHandle(void *a0, u32 a1, u32 a2, u32 a3, u16 a4);
struct Sub0204A9D0;
extern void CLACT_TransferCharacter(int a, struct Sub0204A9D0 *b);
extern u32 func_020307B0(void *p);
extern void PALANM_LoadHandlePaletteToSlot(struct PalAnmSlot *slots, void *arc, u32 fileId, u32 tag, u32 idx, u32 count, u16 off);
extern void ARC_TOOL_DeleteHandle(void *);
void B_BAG_MAIN_LoadItemGraphic(char *p,u16 item,unsigned slot,unsigned offset)
{
    char *q=*(char * *)&((struct Obj01075 *)p)->f0;
    unsigned first, second;
    void *arc;
    void *data,*buffer;
    if(((struct Obj14545 *)q)->f8==1) {first=3;second=4;} else {first=1;second=2;}
    arc=func_020490F4(FILE_UTIL_GetItemGfxArchiveId(),(u16)((((struct Obj14545 *)q)->fC&0x7fff)|0x8000));
    buffer=ARC_UTIL_LoadScreenDataFromHandle(arc,FILE_UTIL_Get(item,first),0,(u32)(&data),((struct Obj25020 *)(*(char * *)&((struct Obj01075 *)p)->f0))->fC);
    CLACT_TransferCharacter(*(int *)(p+slot*4+0x544),data);
    func_020307B0(buffer);
    PALANM_LoadHandlePaletteToSlot(((struct Obj01075 *)p)->f8,(void *)((unsigned)arc),FILE_UTIL_Get(item,second),((struct Obj25021 *)(*(char * *)&((struct Obj01075 *)p)->f0))->fC,3,32,offset*16);
    ARC_TOOL_DeleteHandle(arc);
}

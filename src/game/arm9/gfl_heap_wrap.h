#ifndef GAME_ARM9_GFL_HEAP_WRAP_H
#define GAME_ARM9_GFL_HEAP_WRAP_H

/* BEGIN mkheaders: generated region, rewritten by tools/mkheaders.py, keep hand-written code outside it */
/* Public functions of gfl_heap_wrap.c, prototypes copied from their definitions. */

#include "../types.h"

void GFL_HEAP_DeleteChecked(u32 heapId);
void *GFL_HEAP_Alloc(u32 heapId, u32 size, int clear, const char *site, u16 tag);
u32 GFL_HEAP_Free(void *block);
void GFL_HEAP_InitAllocatorChecked(void *block, u32 heapId, s32 newSize);
void GFL_HEAP_ResizeMemoryChecked(void *block, u32 size);
u32 GFL_HEAP_GetTotalFreeSizeChecked(u32 heapId);
u32 GFL_HEAP_IsHeapValidChecked(u32 heapId);
void GFL_HEAP_StampAllocSite(void *payload, const char *site, u16 tag);
int GFL_HEAP_ReadAllocSiteName(u8 *nameBuf, const char *blockName);
void GFL_HEAP_ReportOutOfMemory(u32 heapId, u32 size, const char *site, int tag);
void GFL_HEAP_AuditAlloc(void *payload, u32 size);
void GFL_HEAP_AuditFree(void *payload);
void GFL_HEAP_NotifyAlloc(u32 heapId, void *payload, u32 size);
void GFL_HEAP_NotifyFree(void *payload);
void GFL_HEAP_DumpIfLive(u32 heapId);
void GFL_HEAP_WalkBlocksCallback(void *block, void * heapArg, int userParam);
void GFL_HEAP_DumpReport(u32 heapId);
void GFL_HEAP_InitSystemHeapChecked(u32 size);
void *GFL_HEAP_AllocSystemChecked(u32 size);
int GFL_HEAP_FreeSystemChecked(void *idx);
/* END mkheaders: generated region */

#endif

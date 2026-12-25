#ifndef GAME_ARM9_DREAM_WORLD_SAVE_H
#define GAME_ARM9_DREAM_WORLD_SAVE_H

/* BEGIN mkheaders: generated region, rewritten by tools/mkheaders.py, keep hand-written code outside it */
/* Public functions of dream_world_save.c, prototypes copied from their definitions. */

struct CGearSave;
struct DreamWorldSave;
struct DreamWorldRecord;

#include "../types.h"

u32 CGEAR_SAVE_TestPanelMark(const struct CGearSave *save, int row, int col, int kind);
void CGEAR_SAVE_SetPanelMark(struct CGearSave *save, int row, int col, int kind, int marked, int flagged);
void *CGEAR_SAVE_InitPanelMarks(void *save);
void CGEAR_SAVE_SetPanelState(struct CGearSave *save, u8 value);
u8 CGEAR_SAVE_GetPanelState(const struct CGearSave *save);
struct CGearSave *CGEAR_SAVE_GetBlock(void *sys);
struct CGearSave *CGEAR_SAVE_GetBlockFromGameData(void *p);
u32 DREAM_WORLD_SAVE_GetBlockSize(void);
void DREAM_WORLD_SAVE_InitBlock(struct DreamWorldSave *block);
u8 *DREAM_WORLD_SAVE_GetPokemon(struct DreamWorldSave *block);
void DREAM_WORLD_SAVE_SetPokemon(struct DreamWorldSave *block, const void *src);
u32 DREAM_WORLD_SAVE_TestBit(const u8 *bits, int n);
void DREAM_WORLD_SAVE_SetMode(struct DreamWorldSave *block, u8 value);
u8 DREAM_WORLD_SAVE_GetMode(const struct DreamWorldSave *block);
void DREAM_WORLD_SAVE_SetPending(struct DreamWorldSave *block, u8 value);
u8 DREAM_WORLD_SAVE_GetPending(const struct DreamWorldSave *block);
void DREAM_WORLD_SAVE_SetActive(struct DreamWorldSave *block, u8 value);
u8 DREAM_WORLD_SAVE_GetActive(const struct DreamWorldSave *block);
u16 DREAM_WORLD_SAVE_GetEntryId(const struct DreamWorldSave *block, int index);
u8 DREAM_WORLD_SAVE_GetEntryValue(const struct DreamWorldSave *block, int index);
void DREAM_WORLD_SAVE_SetEntry(struct DreamWorldSave *block, int index, u16 id, u8 value);
void DREAM_WORLD_SAVE_ClearEntry(struct DreamWorldSave *block, int index);
u32 DREAM_WORLD_SAVE_CountEntries(const struct DreamWorldSave *block);
struct DreamWorldRecord *DREAM_WORLD_SAVE_GetRecord(struct DreamWorldSave *block, int index);
void DREAM_WORLD_SAVE_SetRecord(struct DreamWorldSave *block, int index, const void *src);
u32 DREAM_WORLD_SAVE_GetDateStamp(const struct DreamWorldSave *block);
void DREAM_WORLD_SAVE_SetDateStamp(struct DreamWorldSave *block, u32 value);
s32 DREAM_WORLD_SAVE_GetSavedValue(const struct DreamWorldSave *block);
void DREAM_WORLD_SAVE_SetSavedValue(struct DreamWorldSave *block, s32 value);
u32 DREAM_WORLD_SAVE_GetProgress(const struct DreamWorldSave *block);
void DREAM_WORLD_SAVE_SetProgress(struct DreamWorldSave *block, int value);
u32 DREAM_WORLD_SAVE_GetFlag(const struct DreamWorldSave *block);
void DREAM_WORLD_SAVE_SetFlag(struct DreamWorldSave *block, int value);
/* END mkheaders: generated region */

#endif

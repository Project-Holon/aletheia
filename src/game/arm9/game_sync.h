#ifndef GAME_ARM9_GAME_SYNC_H
#define GAME_ARM9_GAME_SYNC_H

/* BEGIN mkheaders: generated region, rewritten by tools/mkheaders.py, keep hand-written code outside it */
/* Public functions of game_sync.c, prototypes copied from their definitions. */

struct DreamWorldSave;
struct WifiHistoryBlock;
struct SaveControl;

#include "../types.h"

struct DreamWorldSave *DREAM_WORLD_SAVE_GetBlock(struct SaveControl *saveControl);
u32 WIFI_HISTORY_GetBlockSize(void);
void WIFI_HISTORY_ClearBlock(struct WifiHistoryBlock *data);
/* END mkheaders: generated region */

#endif

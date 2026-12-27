/*
 * file:     game_sync.c
 * unit:     yes
 * function: DREAM_WORLD_SAVE_GetBlock, WIFI_HISTORY_GetBlockSize, WIFI_HISTORY_ClearBlock
 * address:  0x02009448
 * region:   arm9
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Cut from wifilist.c by tools/splitfile.py.
 *
 * symbols:
 *   MIi_CpuClear32  0x02082A7C  arm
 *   SAVE_CONTROL_GetBlock    0x020071CC  thumb
 *   WIFI_HISTORY_SetCountryRegionState  0x020094D8  thumb
 */
#include "game_sync_shared_types.h"
#include "../version.h"

#define GAME_SYNC_BLOCK_ID 0x23

/*
 * Two save blocks meet here.  DREAM_WORLD_SAVE_GetBlock fetches block 0x23, the Game Sync
 * (Dream World) block of 0x1AC bytes laid out in dream_world_save.c.  The size and the
 * clear after it are the save table's functions for block 0x1D, the Wi-Fi history of
 * 0x1338 bytes laid out in wifi_history.c.
 */
struct DreamWorldSave;

struct WifiHistoryBlock {
    u8 data[0x1338];
};

#include "save_control.h"

#include "mi_memory.h"

#if LANGUAGE == LANGUAGE_KOREAN
#include "wifi_history.h"

/* The Wi-Fi country code the Korean cartridge starts with, and the map state of the player's own region. */
#define COUNTRY_KOREA 0xAA
#define COUNTRY_REGION_OWN 3
#endif

struct DreamWorldSave *DREAM_WORLD_SAVE_GetBlock(struct SaveControl *saveControl);

u32 WIFI_HISTORY_GetBlockSize(void);

void WIFI_HISTORY_ClearBlock(struct WifiHistoryBlock *data);

static inline void MI_CpuClear32(void *dest, u32 size)
{
    MIi_CpuClear32(0, dest, size);
}


/*
 * Part of a translation unit, matched as one byte range.  Written from the
 * disassembly in asm/arm9/src/001_02007664.s.
 *
 * alias: the getter of save block 0x23, then the size and the constructor of
 * save block 0x1D (the save table at 0x0209DA28 pairs 0x1D with 0x02009454 and
 * 0x0200945C, and 0x23 with 0x02009228).  Three functions, forty bytes, and not
 * one of them carries a label.
 *
 * WIFI_HISTORY_GetBlockSize is `ldr r0, [pc, #0]; bx lr` over its own pool word: 0x1338 is
 * past every Thumb immediate and past `movs` plus one `lsls`, so the constant
 * costs a word.  WIFI_HISTORY_ClearBlock loads the same constant into its own pool rather
 * than calling WIFI_HISTORY_GetBlockSize, so the source spells the size out in both, which
 * is what `sizeof` does.
 *
 * `MI_CpuClear32` is the SDK header's inline wrapper over MIi_CpuClear32 with
 * a zero fill value, and it is the last statement of a void function, so it
 * comes out as the pool word and `bx` of
 * docs/idioms/tail-call-is-a-pool-word-and-bx.md rather than as a `blx`.
 *
 * Verified with:
 *   python tools/match.py tu --src src/matched/unit_02009448.c \
 *       --addr 0x02009448 --thumb
 */
struct DreamWorldSave *DREAM_WORLD_SAVE_GetBlock(struct SaveControl *saveControl)
{
    return SAVE_CONTROL_GetBlock(saveControl, GAME_SYNC_BLOCK_ID);
}

u32 WIFI_HISTORY_GetBlockSize(void)
{
    return sizeof(struct WifiHistoryBlock);
}

void WIFI_HISTORY_ClearBlock(struct WifiHistoryBlock *data)
{
    MI_CpuClear32(data, sizeof(struct WifiHistoryBlock));
#if LANGUAGE == LANGUAGE_KOREAN
    /* The same save block, with the layout of wifi_history.c. */
    WIFI_HISTORY_SetCountryRegionState((struct WifiHistory *)data, COUNTRY_KOREA, 0, COUNTRY_REGION_OWN);
#endif
}

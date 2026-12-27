/*
 * file:     pmsiv_edit.c
 * unit:     yes
 * function: PMSIV_EDIT_Create, PMSIV_EDIT_Delete, PMSIV_EDIT_Setup, GX_GetVCount, PMSIV_EDIT_UpdateFramePosition, PMSIV_EDIT_StartPanelScroll, PMSIV_EDIT_StepPanelScroll, PMSIV_EDIT_LoadPalette, PMSIV_EDIT_ApplyPalette, PMSIV_EDIT_InitSlotPositions, PMSIV_EDIT_CreateWordIcons, PMSIV_EDIT_CreateCursors, PMSIV_EDIT_Redraw, PMSIV_EDIT_GetSlotRect, PMSIV_EDIT_DrawFreeText, PMSIV_EDIT_ParserInit, PMSIV_EDIT_ParserFree, PMSIV_EDIT_ParserNext, PMSIV_EDIT_SlotPosToBoxOrigin, PMSIV_EDIT_BoxOriginToSlotPos, PMSIV_EDIT_ClearSlotBox, PMSIV_EDIT_DrawSlotWord, PMSIV_EDIT_SetCursorPressed, PMSIV_EDIT_IsSubScreenLayer, PMSIV_EDIT_GetSlotCount, PMSIV_EDIT_GetSlotWordId, PMSIV_EDIT_ReleaseCursor, PMSIV_EDIT_PressCursor, PMSIV_EDIT_SetCursorsVisible, PMSIV_EDIT_NoopA, PMSIV_EDIT_NoopB, PMSIV_EDIT_PlaceCursorAtSlot
 * address:  0x021BBC5C
 * region:   ov110
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Cut from pmsiv_edit.c by tools/splitfile.py.
 *
 * In Korean a word in a sentence template is followed by its particle, whose
 * form depends on the last letter of the word, so the template's word tag also
 * names the particle.
 *
 * symbols:
 *   GFL_HEAP_Alloc 0x02030734 arm
 *   GFL_HEAP_Free 0x020307B0 arm
 *   PMS_INPUT_GetUiInputModePtr 0x021BF6D4 thumb ov110
 *   TCB_DeleteTask 0x02030EAC arm
 *   PMSIV_EDIT_Create 0x021BBC5C thumb ov110
 *   PMSIV_EDIT_Setup 0x021BBD60 thumb ov110
 *   ARC_UTIL_UploadBgPaletteFromHandle 0x020498F4 arm
 *   ARC_UTIL_UploadBgCharFromHandle 0x02049658 arm
 *   BMP_WIN_Create 0x020450F0 arm
 *   BMP_WIN_GetBmp 0x02045770 arm
 *   BMP_Clear 0x02043B5C arm
 *   PMS_INPUT_GetInputMode 0x021BF6D8 thumb ov110
 *   BMP_WIN_Delete 0x020452E8 arm
 *   PMSIV_EDIT_Delete 0x021BBCF0 thumb ov110
 *   PMSIV_EDIT_Redraw 0x021BC23C thumb ov110
 *   PMSIV_EDIT_PlaceCursorAtSlot 0x021BC72C thumb ov110
 *   PMSIV_EDIT_SetCursorsVisible 0x021BC704 thumb ov110
 *   PMSIV_EDIT_NoopA 0x021BC724 thumb ov110
 *   PMSIV_EDIT_NoopB 0x021BC728 thumb ov110
 *   PMSIV_EDIT_ReleaseCursor 0x021BC6EC thumb ov110
 *   PMSIV_EDIT_StartPanelScroll 0x021BBEF4 thumb ov110
 *   PMSIV_EDIT_StepPanelScroll 0x021BBF54 thumb ov110
 *   PMSIV_EDIT_PressCursor 0x021BC6F8 thumb ov110
 *   PMSIV_EDIT_GetSlotCount  0x021BC6DC  thumb  ov110
 *   PMSIV_EDIT_GetSlotWordId  0x021BC6E0  thumb  ov110
 *   PMSIV_EDIT_GetSlotRect  0x021BC320  thumb  ov110
 *   MSGDATA_CreateFromArchive 0x02045B38 arm
 *   STRBUF_Delete 0x02045808 arm
 *   MSGDATA_Delete 0x02045C04 arm
 *   BMP_WIN_TransferChars 0x02045334 arm
 *   BMP_WIN_MakeScreen 0x02045374 arm
 *   BMP_WIN_GetBgLayer 0x02045730 arm
 *   BG_SYS_MarkTileDirty 0x02041B6C arm
 *   STRBUF_Create 0x020457B0 arm
 *   STRBUF_SetStringN 0x02045994 arm
 *   CLACT_DeleteActor 0x0204B3B4 arm
 *   BG_SYS_ChangeScrollImmediate 0x02040618 arm
 *   PMS_INPUT_VIEW_GetFont 0x021BAC44 thumb ov110
 *   GF_FONT_SetTextColor 0x0201DD78 thumb
 *   PRINTSYS_MeasureWidestLine 0x0201D304 thumb
 *   PRINTSYS_Print 0x0201C7A4 thumb
 *   PMS_INPUT_VIEW_GetUiRes 0x021BAC64 thumb ov110
 *   PMS_INPUT_VIEW_CreateActor 0x021BAC78 thumb ov110
 *   CLACT_SetActorAnimSeq 0x0204B878 arm
 *   CLACT_SetActorDrawEnable 0x0204B3DC arm
 *   CLACT_AddActorSurfacePos 0x0204B404 arm
 *   sPmsivEditAllocSite 0x021C3C58 data a1
 *   BMP_CURSOR_Create 0x02020D18 thumb
 *   BGWINFRM_Create 0x0202C9B4 thumb
 *   BGWINFRM_Delete 0x0202CA0C thumb
 *   BMP_CURSOR_Delete 0x02020D3C thumb
 *   PMSIV_EDIT_LoadPalette 0x021BC068 thumb ov110
 *   PMSIV_EDIT_InitSlotPositions 0x021BC120 thumb ov110
 *   PMSIV_EDIT_CreateWordIcons 0x021BC160 thumb ov110
 *   PMSIV_EDIT_CreateCursors 0x021BC1B8 thumb ov110
 *   BGWINFRM_AddFrame 0x0202CA3C thumb
 *   BGWINFRM_SetFrameDataArcHandle 0x0202CB18 thumb
 *   BGWINFRM_PutFrame 0x0202CB4C thumb
 *   BGWINFRM_PutBmpWin 0x0202CEBC thumb
 *   BGWINFRM_ShowFrame 0x0202CC58 thumb
 *   BG_SYS_SetTileEntry 0x02041300 arm
 *   GFL_USE_AddHBlankTask 0x02005624 thumb
 *   GFL_USE_AddMainTask 0x020056A0 thumb
 *   GX_GetVCount 0x021BBE80 thumb ov110
 *   CLACT_GetActorSurfacePosAxis 0x0204B4EC arm
 *   CLACT_SetActorSurfacePosAxis 0x0204B49C arm
 *   ARC_UTIL_UploadPaletteFromHandleWhole 0x02049B68 arm
 *   ARC_UTIL_LoadPaletteBlockFromHandle 0x02049F78 arm
 *   MIi_CpuCopy16 0x02082A60 arm
 *   DC_FlushRange 0x020862F0 arm
 *   PMS_INPUT_GetSentenceType 0x021BF6E4 thumb ov110
 *   GX_LoadBGPltt 0x0207E3D0 arm
 *   GXS_LoadBGPltt 0x0207E468 arm
 *   PMS_INPUT_VIEW_GetCursorRes 0x021BAC50 thumb ov110
 *   CLACT_SetActorBgPriority 0x0204B84C arm
 *   PMS_INPUT_GetWord 0x021BF6F0 thumb ov110
 *   PMS_INPUT_GetSentenceString 0x021BF708 thumb ov110
 *   STRBUF_GetChars 0x02045A90 arm
 *   PRINTSYS_GetTagParam 0x0201D670 thumb
 *   PRINTSYS_SkipTag 0x0201D688 thumb
 *   BMP_FillRect 0x02043AF4 arm
 *   PMSI_PARAM_IsDecoWord 0x02024508 thumb
 *   PMSI_PARAM_GetDecoId 0x02024520 thumb
 *   BMP_WIN_GetPosX 0x02045758 arm
 *   BMP_WIN_GetPosY 0x02045760 arm
 *   BG_SYS_GetPriority 0x020416D4 arm
 *   PMS_WORD_LoadString 0x02024838 thumb
 *   STRBUF_Clear 0x0204581C arm
 *   STRBUF_AppendChar 0x02045AFC arm
 *   WORDSET_GetLastChar 0x0201F528 thumb ko
 *   JOSA_Select 0x0202FC40 thumb ko
 *   JOSA_SelectForDecoWord 0x0202FCA8 thumb ko
 */
#include "pms_input_data_shared_types.h"
#include "../sdk_ioreg.h"
#include "pms_input_view_shared_types.h"
#include "pmsiv_category_shared_types.h"
#include "pmsiv_edit_shared_types.h"

#define PMSIV_EDIT_HEAP 42

#define PMSIV_EDIT_SLOT_COUNT 2

#define PMSIV_EDIT_SCREEN_COUNT 2

#define PMSIV_EDIT_PALETTE_BYTES 320

enum {
    PMSIV_EDIT_MODE_SINGLE = 0,
    PMSIV_EDIT_MODE_DOUBLE = 1,
    PMSIV_EDIT_MODE_FREE_TEXT = 2,
};

enum {
    PMSIV_EDIT_TOKEN_TEXT = 0,
    PMSIV_EDIT_TOKEN_SLOT = 1,
    PMSIV_EDIT_TOKEN_NEWLINE = 2,
    PMSIV_EDIT_TOKEN_END = 3,
};

#define PMSIV_EDIT_CHAR_SLOT 0xf000

#define PMSIV_EDIT_CHAR_NEWLINE 0xfffe

#define PMSIV_EDIT_CHAR_END 0xffff

typedef struct { short x, y; } PmsivEditScreenPos;


/* Unpacked palette resource: the raw colors sit at +0xC. */
struct PaletteData {
    u32 format;
    u32 isExtended;
    u32 sizeBytes;
    void *rawData;
};

/* Splits a sentence template into text runs, word slots and line breaks. */
struct PmsivTextParser {
    struct U16Vec *text;
    u16 *cursor;
    u32 state;
#if LANGUAGE != LANGUAGE_JAPANESE
    u16 slotWordId;
#endif
#if LANGUAGE == LANGUAGE_KOREAN
    u32 josaType; /* the particle that follows the slot's word */
#endif
};

struct PmsivEdit {
    struct PmsInputView *view;
    struct PmsInputState *input;
    void *param;
    struct BmpWin *windows[PMSIV_EDIT_SCREEN_COUNT];
    struct ClactActor *cursors[PMSIV_EDIT_SCREEN_COUNT];
    struct ClactActor *wordIcons[PMSIV_EDIT_SLOT_COUNT][PMSIV_EDIT_SCREEN_COUNT];
    struct MsgBank *messageBank;
    struct U16Vec *text;
    void *bmpCursor;
    PmsivEditScreenPos slotPos[PMSIV_EDIT_SLOT_COUNT];
#if LANGUAGE != LANGUAGE_JAPANESE
    u16 slotWordId[PMSIV_EDIT_SLOT_COUNT];
#endif
    int slotCount;
    struct PmsivTextParser parser;
    u8 palette[PMSIV_EDIT_PALETTE_BYTES];
    short scrollOffset;
    short bgOffset;
    u8 scrollStep;
    u8 scrollClosing;
    int *modeFlag;
    void *scrollTask;
    int unusedWord1A8;
    int unusedWord1AC;
    void *frameTask;
    struct WinMgr *frameMgr;
    int frameDirty;
};

#include "../types.h"

struct WinMgr;

#include "../arm9/gfl_heap_wrap.h"
struct PmsInput;

#include "pms_input.h"
struct TcbTask;

#include "../arm9/tcb_list.h"

#include "../arm9/arc_util.h"

struct BmpWin;
struct Bmp;

#include "../arm9/bmp_win.h"
struct Bmp;

typedef short s16_p07;
#include "../arm9/bmp.h"

#include "../arm9/msgdata.h"
struct Strbuf;

#include "../arm9/strbuf.h"

struct BmpWin;


#include "../arm9/bg_sys.h"


struct ClactActor;

#ifdef __MWERKS__
#define CLACT_GetActorSurfacePosAxis CLACT_GetActorSurfacePosAxis_hdr
#define CLACT_SetActorSurfacePosAxis CLACT_SetActorSurfacePosAxis_hdr
#endif
#include "../arm9/clact.h"
#ifdef __MWERKS__
#undef CLACT_GetActorSurfacePosAxis
#undef CLACT_SetActorSurfacePosAxis
short CLACT_GetActorSurfacePosAxis(struct ClactActor *, u16, unsigned);
void CLACT_SetActorSurfacePosAxis(struct ClactActor *, short, u16, unsigned);
#endif


struct GfFont;

#include "pms_input_view.h"


#include "../arm9/printsys.h"



struct MenuCursor;

#include "../arm9/bmp_cursor.h"
struct BgWinFrmWork;

#include "../arm9/bgwinfrm.h"









#include "../arm9/gfl_use.h"






#include "../arm9/mi_memory.h"

#include "../arm9/os_cache.h"
struct PmsInput;



#include "../arm9/gx_load2d.h"









#include "../arm9/gf_font.h"







#include "../arm9/pmsi_param.h"






#include "../arm9/pms_word.h"
#include "../version.h"
#include "../arm9/hangul_input.h"
#include "../arm9/wordset.h"

struct PmsivEdit *PMSIV_EDIT_Create(struct PmsInputView *view, struct PmsInputState *input, void *param);

void PMSIV_EDIT_LoadPalette(struct PmsivEdit *p, void *arcHandle);

void PMSIV_EDIT_InitSlotPositions(struct PmsivEdit *p);

void PMSIV_EDIT_CreateWordIcons(struct PmsivEdit *p);

void PMSIV_EDIT_CreateCursors(struct PmsivEdit *p);

void PMSIV_EDIT_Redraw(struct PmsivEdit *p);

void PMSIV_EDIT_Delete(struct PmsivEdit *p);

void PMSIV_EDIT_Setup(struct PmsivEdit *p, void *arcHandle);

extern const char sPmsivEditAllocSite[];

struct PmsivEdit *PMSIV_EDIT_Create(struct PmsInputView *view, struct PmsInputState *input, void *param)
{
    struct PmsivEdit *p;
    p = GFL_HEAP_Alloc(PMSIV_EDIT_HEAP, sizeof(struct PmsivEdit), 1, sPmsivEditAllocSite, PM_SRC_LINE(211, 198));
    p->view = view;
    p->input = input;
    p->param = param;
    p->modeFlag = (int *)PMS_INPUT_GetUiInputModePtr((struct PmsInput *)input);
    p->cursors[0] = 0;
    p->cursors[1] = 0;
    p->scrollTask = 0;
    p->text = (struct U16Vec *)STRBUF_Create(128, PMSIV_EDIT_HEAP);
    p->messageBank = MSGDATA_CreateFromArchive(0, 2, PM_LANG_JA(146, 139), PMSIV_EDIT_HEAP);
    p->bmpCursor = BMP_CURSOR_Create(PMSIV_EDIT_HEAP);
    p->scrollOffset = 0;
    p->bgOffset = 0;
    p->unusedWord1A8 = 0;
    p->unusedWord1AC = 0;
    p->frameTask = 0;
    p->frameMgr = (struct WinMgr *)BGWINFRM_Create(1, 1, PMSIV_EDIT_HEAP);
    return p;
}

void PMSIV_EDIT_Delete(struct PmsivEdit *p)
{
    BGWINFRM_Delete((struct BgWinFrmWork *)p->frameMgr);
    if (p->frameTask) TCB_DeleteTask(p->frameTask);
    if (p->scrollTask) TCB_DeleteTask(p->scrollTask);
    if (p->bmpCursor) BMP_CURSOR_Delete(p->bmpCursor);
    if (p->cursors[0]) CLACT_DeleteActor((struct ClactActor *)p->cursors[0]);
    if (p->cursors[1]) CLACT_DeleteActor((struct ClactActor *)p->cursors[1]);
    if (p->messageBank) MSGDATA_Delete(p->messageBank);
    if (p->text) STRBUF_Delete((struct Strbuf *)p->text);
    BMP_WIN_Delete((struct BmpWin *)p->windows[0]);
    BMP_WIN_Delete((struct BmpWin *)p->windows[1]);
    GFL_HEAP_Free(p);
}

/*
 * prototype: legacy 02040618 fourth input is unused by its full 02042360 target; caller sets only r0-r2.
 */
void PMSIV_EDIT_Setup(struct PmsivEdit *p, void *arcHandle)
{
    PMSIV_EDIT_LoadPalette(p, (void *)arcHandle);
    ARC_UTIL_UploadBgPaletteFromHandle((void *)arcHandle, 25, 0, 0, 0, 0, PMSIV_EDIT_HEAP);
    ARC_UTIL_UploadBgPaletteFromHandle((void *)arcHandle, 25, 4, 0, 0, 0, PMSIV_EDIT_HEAP);
    p->bgOffset = -192;
    BG_SYS_ChangeScrollImmediate(4, 3, p->bgOffset);
    ARC_UTIL_UploadBgCharFromHandle((void *)arcHandle, 14, 0, 0, 0, 0, PMSIV_EDIT_HEAP);
    ARC_UTIL_UploadBgCharFromHandle((void *)arcHandle, 14, 4, 0, 0, 0, PMSIV_EDIT_HEAP);
    p->windows[0] = BMP_WIN_Create(0, 3, 1, PM_LANG_JA(28, 27), 4, 0, 1);
    p->windows[1] = BMP_WIN_Create(4, 3, 1, PM_LANG_JA(28, 27), 4, 0, 1);
    BMP_WIN_MakeScreen(p->windows[0]);
    BMP_WIN_MakeScreen(p->windows[1]);
    PMSIV_EDIT_InitSlotPositions(p);
    PMSIV_EDIT_CreateWordIcons(p);
    PMSIV_EDIT_Redraw(p);
    PMSIV_EDIT_CreateCursors(p);
    BGWINFRM_AddFrame((struct BgWinFrmWork *)p->frameMgr, 0, 0, 32, 6);
    BGWINFRM_SetFrameDataArcHandle((struct BgWinFrmWork *)p->frameMgr, 0, (void *)arcHandle, 25, 0);
    BGWINFRM_PutFrame((struct BgWinFrmWork *)p->frameMgr, 0, 0, 0);
    BGWINFRM_PutBmpWin((struct BgWinFrmWork *)p->frameMgr, 0, p->windows[0]);
    BGWINFRM_ShowFrame((struct BgWinFrmWork *)p->frameMgr, 0);
    p->frameDirty = 0;
}

vu16 GX_GetVCount(void)
{
    return *(vu16 *)REG_VCOUNT_ADDR;
}

void PMSIV_EDIT_UpdateFramePosition(struct TcbTask *task, void *pArg);

void PMSIV_EDIT_StartPanelScroll(struct PmsivEdit *p, u8 closing);

int PMSIV_EDIT_StepPanelScroll(struct PmsivEdit *p);

void PMSIV_EDIT_ApplyPalette(struct PmsivEdit *p);

void PMSIV_EDIT_GetSlotRect(struct PmsivEdit *p, unsigned char *rect, int slot);

int PMSIV_EDIT_DrawFreeText(struct PmsivEdit *p, struct BmpWin *window, u8 screen);

void PMSIV_EDIT_ParserInit(struct PmsivTextParser *parser, struct PmsivEdit *p);

void PMSIV_EDIT_ParserFree(struct PmsivTextParser *parser);

int PMSIV_EDIT_ParserNext(struct PmsivTextParser *parser, struct U16Vec *out);

void PMSIV_EDIT_SlotPosToBoxOrigin(const short *pos, short *boxOrigin);

void PMSIV_EDIT_BoxOriginToSlotPos(const short *boxOrigin, short *pos);

void PMSIV_EDIT_ClearSlotBox(struct BmpWin *window, const PmsivEditScreenPos *pos);

void PMSIV_EDIT_DrawSlotWord(struct PmsivEdit *p, struct BmpWin *window, const PmsivEditScreenPos *pos, u32 wordId, struct ClactActor *icon);

void PMSIV_EDIT_SetCursorPressed(struct PmsivEdit *p, int pressed);

u32 PMSIV_EDIT_IsSubScreenLayer(u32 layer);

unsigned int PMSIV_EDIT_GetSlotCount(struct PmsivEdit *p);

#if LANGUAGE != LANGUAGE_JAPANESE
u16 PMSIV_EDIT_GetSlotWordId(struct PmsivEdit *p, int slot);
#endif

void PMSIV_EDIT_ReleaseCursor(struct PmsivEdit *p);

void PMSIV_EDIT_PressCursor(struct PmsivEdit *p);

void PMSIV_EDIT_SetCursorsVisible(struct PmsivEdit *p, u32 visible);

void PMSIV_EDIT_NoopA(struct PmsivEdit *p);

void PMSIV_EDIT_NoopB(struct PmsivEdit *p);

void PMSIV_EDIT_PlaceCursorAtSlot(struct PmsivEdit *p, int slot);

void PMSIV_EDIT_UpdateFramePosition(struct TcbTask *task, void *pArg)
{
    struct PmsivEdit *p = pArg;
    p->unusedWord1A8 = 0;
    p->unusedWord1AC = 0;
    if (p->frameDirty) {
        BG_SYS_SetTileEntry(0, 0, 0, 0, 32, 6, 17);
        BGWINFRM_PutFrame((struct BgWinFrmWork *)p->frameMgr, 0, 0, (s8)(-p->scrollOffset / 8));
        BGWINFRM_ShowFrame((struct BgWinFrmWork *)p->frameMgr, 0);
        p->frameDirty = 0;
    }
}

#ifndef __MWERKS__
static void PMSIV_EDIT_ScrollHBlankTask(struct TcbTask *task, void *work)
{
    GX_GetVCount();
}
#endif

void PMSIV_EDIT_StartPanelScroll(struct PmsivEdit *p, u8 closing)
{
    p->scrollStep = 0;
    p->scrollClosing = closing;
    if (p->scrollTask) TCB_DeleteTask(p->scrollTask);
#ifdef __MWERKS__
    p->scrollTask = GFL_USE_AddHBlankTask((void (*)(struct TcbTask *, void *))(GX_GetVCount), p, 1);
#else
    p->scrollTask = GFL_USE_AddHBlankTask(PMSIV_EDIT_ScrollHBlankTask, p, 1);
#endif
    p->unusedWord1A8 = 0;
    p->unusedWord1AC = 0;
    if (p->frameTask) TCB_DeleteTask(p->frameTask);
    p->frameTask = GFL_USE_AddMainTask(PMSIV_EDIT_UpdateFramePosition, (void *)p, 1);
}

/*
 * lever: plain signed-halfword assignments and named coordinate results.
 * prototype: original call truncates space to u16; legacy 02040618 fourth input is unused by 02042360.
 */
int PMSIV_EDIT_StepPanelScroll(struct PmsivEdit *p)
{
    int delta, i, j;
    if (p->scrollStep > 5) return 1;
    if (p->scrollClosing) delta = -8;
    else delta = 8;
    p->bgOffset = p->bgOffset + delta;
    p->scrollOffset = p->scrollOffset + delta;
    BG_SYS_ChangeScrollImmediate(4, 3, p->bgOffset);
    for (i = 0; i < PMSIV_EDIT_SCREEN_COUNT; i++) {
        short pos = CLACT_GetActorSurfacePosAxis(p->cursors[i], i, 1) - delta;
        CLACT_SetActorSurfacePosAxis(p->cursors[i], pos, i, 1);
        for (j = 0; j < PMSIV_EDIT_SLOT_COUNT; j++) {
            short pos = CLACT_GetActorSurfacePosAxis(p->wordIcons[j][i], i, 1) - delta;
            CLACT_SetActorSurfacePosAxis(p->wordIcons[j][i], pos, i, 1);
        }
    }
    p->scrollStep++;
    if (p->scrollClosing && p->scrollStep == 7) {
        TCB_DeleteTask(p->scrollTask);
        p->scrollTask = 0;
        TCB_DeleteTask(p->frameTask);
        p->frameTask = 0;
    }
    p->frameDirty = 1;
    return 0;
}

/*
 * extent: two bytes of zero alignment padding after the return.
 */
void PMSIV_EDIT_LoadPalette(struct PmsivEdit *p, void *arcHandle)
{
    struct PaletteData *data;
    void *handle;
    ARC_UTIL_UploadPaletteFromHandleWhole(arcHandle, 3, 0, 0, 448, PMSIV_EDIT_HEAP);
    ARC_UTIL_UploadPaletteFromHandleWhole(arcHandle, 4, 4, 0, 160, PMSIV_EDIT_HEAP);
    handle = ARC_UTIL_LoadPaletteBlockFromHandle((void *)arcHandle, 6, ((void **)&data), PMSIV_EDIT_HEAP);
    MIi_CpuCopy16(data->rawData, p->palette, PMSIV_EDIT_PALETTE_BYTES);
    DC_FlushRange(p->palette, PMSIV_EDIT_PALETTE_BYTES);
    GFL_HEAP_Free(handle);
}

void PMSIV_EDIT_ApplyPalette(struct PmsivEdit *p)
{
    if (PMS_INPUT_GetInputMode((struct PmsInput *)p->input) == PMSIV_EDIT_MODE_FREE_TEXT && (unsigned)PMS_INPUT_GetSentenceType((struct PmsInput *)p->input) < 5) {
        unsigned n = (unsigned)PMS_INPUT_GetSentenceType((struct PmsInput *)p->input) + 1;
        GX_LoadBGPltt(p->palette + n * 32, 0, 32);
        GXS_LoadBGPltt(p->palette + n * 32, 0, 32);
    } else {
        GX_LoadBGPltt(p->palette, 0, 32);
        GXS_LoadBGPltt(p->palette, 0, 32);
    }
}

void PMSIV_EDIT_InitSlotPositions(struct PmsivEdit *p)
{
    switch (PMS_INPUT_GetInputMode((struct PmsInput *)p->input)) {
    case PMSIV_EDIT_MODE_SINGLE: p->slotPos[0].x = 104; p->slotPos[0].y = 16; p->slotCount = 1; break;
    case PMSIV_EDIT_MODE_DOUBLE: p->slotPos[0].x = 48; p->slotPos[0].y = 16; p->slotPos[1].x = 160; p->slotPos[1].y = 16; p->slotCount = 2; break;
    case PMSIV_EDIT_MODE_FREE_TEXT: p->slotCount = 0; break;
    }
}

void PMSIV_EDIT_CreateWordIcons(struct PmsivEdit *p)
{
    struct PmsInputViewSpriteRes setup;
    int i, j;
    for (i = 0; i < PMSIV_EDIT_SCREEN_COUNT; i++) {
        PMS_INPUT_VIEW_GetCursorRes((struct PmsInputView *)p->view, (struct PmsInputViewSpriteRes *)&setup, i);
        for (j = 0; j < PMSIV_EDIT_SLOT_COUNT; j++) {
            p->wordIcons[j][i] = PMS_INPUT_VIEW_CreateActor(p->view, &setup, (int)0, (int)0, (int)2, i + 1);
            CLACT_SetActorDrawEnable(p->wordIcons[j][i], 0);
        }
    }
}

/*
 * extent: two bytes zero alignment padding after return.
 * lever: coordinate arguments are int; the callee stores low halfwords
 * without caller-side narrowing, including y+192.
 */
void PMSIV_EDIT_CreateCursors(struct PmsivEdit *p)
{
    struct PmsInputViewSpriteRes setup;
    PmsivEditScreenPos pos;
    if (p->slotCount) PMSIV_EDIT_BoxOriginToSlotPos((short *)&p->slotPos[0], (short *)&pos);
    else { pos.x = 128; pos.y = 24; }
    PMS_INPUT_VIEW_GetUiRes(p->view, &setup, 1, 0);
    p->cursors[1] = PMS_INPUT_VIEW_CreateActor(p->view, &setup, pos.x, pos.y + 192, 0, 2);
    CLACT_SetActorAnimSeq(p->cursors[1], 1);
    CLACT_SetActorBgPriority(p->cursors[1], 1);
    PMS_INPUT_VIEW_GetUiRes(p->view, &setup, 0, 0);
    p->cursors[0] = PMS_INPUT_VIEW_CreateActor(p->view, &setup, pos.x, pos.y, 0, 1);
    PMSIV_EDIT_SetCursorPressed(p, 1);
}

/*
 * extent: two bytes zero alignment padding at 0x021BC31E.
 */
void PMSIV_EDIT_Redraw(struct PmsivEdit *p)
{
    int i, j;
    PMSIV_EDIT_ApplyPalette(p);
    for (i = 0; i < PMSIV_EDIT_SCREEN_COUNT; i++) {
        for (j = 0; j < PMSIV_EDIT_SLOT_COUNT; j++) {
            if (p->wordIcons[j][i]) CLACT_SetActorDrawEnable(p->wordIcons[j][i], 0);
        }
        BMP_Clear(BMP_WIN_GetBmp((struct BmpWin *)p->windows[i]), 15);
        switch (PMS_INPUT_GetInputMode((struct PmsInput *)p->input)) {
        case PMSIV_EDIT_MODE_SINGLE:
            PMSIV_EDIT_ClearSlotBox(p->windows[i], &p->slotPos[0]);
            PMSIV_EDIT_DrawSlotWord(p, p->windows[i], &p->slotPos[0], PMS_INPUT_GetWord((struct PmsInput *)p->input, 0), p->wordIcons[0][i]);
            break;
        case PMSIV_EDIT_MODE_DOUBLE:
            PMSIV_EDIT_ClearSlotBox(p->windows[i], &p->slotPos[0]);
            PMSIV_EDIT_ClearSlotBox(p->windows[i], &p->slotPos[1]);
            PMSIV_EDIT_DrawSlotWord(p, p->windows[i], &p->slotPos[0], PMS_INPUT_GetWord((struct PmsInput *)p->input, 0), p->wordIcons[0][i]);
            PMSIV_EDIT_DrawSlotWord(p, p->windows[i], &p->slotPos[1], PMS_INPUT_GetWord((struct PmsInput *)p->input, 1), p->wordIcons[1][i]);
            break;
        case PMSIV_EDIT_MODE_FREE_TEXT:
            p->slotCount = PMSIV_EDIT_DrawFreeText(p, p->windows[i], i);
            break;
        }
        BMP_WIN_TransferChars((struct BmpWin *)p->windows[i]);
    }
    BG_SYS_MarkTileDirty(0);
    BG_SYS_MarkTileDirty(4);
}

/*
 * Unlabelled Thumb leaf in a .word run.  Extent 0x021BC320..0x021BC340
 * (32 bytes).  Packs the selection rectangle of slot into rect.
 */
void PMSIV_EDIT_GetSlotRect(struct PmsivEdit *p, unsigned char *rect, int slot)
{
    rect[2] = p->slotPos[slot].x - 0x18;
    rect[3] = rect[2] + 0x60;
    rect[0] = p->slotPos[slot].y;
    rect[1] = rect[0] + 0x10;
}
int PMSIV_EDIT_DrawFreeText(struct PmsivEdit *p, struct BmpWin *window, u8 screen)
{
    struct U16Vec *run;
#if LANGUAGE != LANGUAGE_JAPANESE
    u16 wordId;
#endif
#if LANGUAGE == LANGUAGE_KOREAN
    u32 word;
    u16 josa;
#endif
    int y, running, slotCount, x;
    struct GfFont *font;
    run = PMS_INPUT_GetSentenceString((struct PmsInput *)p->input, PMSIV_EDIT_HEAP);
    font = PMS_INPUT_VIEW_GetFont(p->view);
    slotCount = 0; y = 0; running = 1; x = 0;
    PMSIV_EDIT_ParserInit(&p->parser, p);
    do {
        switch (PMSIV_EDIT_ParserNext(&p->parser, run)) {
        case PMSIV_EDIT_TOKEN_TEXT:
            GF_FONT_SetTextColor(1, 2, 15);
            PRINTSYS_Print(BMP_WIN_GetBmp((struct BmpWin *)window), x, y, (struct Strbuf *)run, font);
            x += PRINTSYS_MeasureWidestLine((struct Strbuf *)run, font, 0);
            break;
        case PMSIV_EDIT_TOKEN_SLOT: {
#if LANGUAGE != LANGUAGE_JAPANESE
            wordId = p->parser.slotWordId;
            p->slotWordId[slotCount] = wordId;
#endif
            p->slotPos[slotCount].x = x + 50;
            p->slotPos[slotCount].y = y + 8;
            PMSIV_EDIT_ClearSlotBox(window, &p->slotPos[slotCount]);
#if LANGUAGE == LANGUAGE_KOREAN
            word = PMS_INPUT_GetWord((struct PmsInput *)p->input, wordId);
            PMSIV_EDIT_DrawSlotWord(p, window, &p->slotPos[slotCount], word, p->wordIcons[slotCount][screen]);
#else
            PMSIV_EDIT_DrawSlotWord(p, window, &p->slotPos[slotCount], PMS_INPUT_GetWord((struct PmsInput *)p->input, PM_LANG_JA(wordId, slotCount)), p->wordIcons[slotCount][screen]);
#endif
            slotCount++;
            x += 100;
#if LANGUAGE == LANGUAGE_KOREAN
            if (PMSI_PARAM_IsDecoWord(word)) {
                josa = JOSA_SelectForDecoWord(PMSI_PARAM_GetDecoId(word), p->parser.josaType);
            } else {
                u16 lastChar;
                if (word != 0xffff) {
                    PMS_WORD_LoadString(word, p->text, PMSIV_EDIT_HEAP);
                    lastChar = WORDSET_GetLastChar((struct Strbuf *)p->text, 0);
                } else {
                    lastChar = L' ';
                }
                josa = JOSA_Select(lastChar, p->parser.josaType);
            }
            if (josa != 0) {
                STRBUF_Clear((struct Strbuf *)p->text);
                STRBUF_AppendChar((struct Strbuf *)p->text, josa);
                GF_FONT_SetTextColor(1, 2, 15);
                PRINTSYS_Print(BMP_WIN_GetBmp((struct BmpWin *)window), x, y, (struct Strbuf *)p->text, font);
                x += PRINTSYS_MeasureWidestLine((struct Strbuf *)p->text, font, 0);
            }
#endif
            break;
        }
        case PMSIV_EDIT_TOKEN_NEWLINE: y += 16; x = 0; break;
        case PMSIV_EDIT_TOKEN_END: running = 0; break;
        }
    } while (running);
    PMSIV_EDIT_ParserFree(&p->parser);
    STRBUF_Delete((struct Strbuf *)run);
    return slotCount;
}

/*
 * extent: two bytes of zero alignment padding after return.
 */
void PMSIV_EDIT_ParserInit(struct PmsivTextParser *parser, struct PmsivEdit *p)
{
    parser->text = PMS_INPUT_GetSentenceString((struct PmsInput *)p->input, PMSIV_EDIT_HEAP);
    parser->cursor = STRBUF_GetChars((struct Strbuf *)parser->text);
    if (*parser->cursor == PMSIV_EDIT_CHAR_SLOT) parser->state = 1;
    else parser->state = 0;
}

void PMSIV_EDIT_ParserFree(struct PmsivTextParser *parser)
{
    STRBUF_Delete((struct Strbuf *)parser->text);
}

int PMSIV_EDIT_ParserNext(struct PmsivTextParser *parser, struct U16Vec *out)
{
    u16 *start;
    int token;
    start = parser->cursor;
    switch (parser->state) {
    case 0:
        while (parser->state == 0) {
            switch (*parser->cursor) {
            case PMSIV_EDIT_CHAR_NEWLINE: parser->state = 2; break;
            case PMSIV_EDIT_CHAR_END: parser->state = 3; break;
            case PMSIV_EDIT_CHAR_SLOT: parser->state = 1; break;
            default: parser->cursor += 1; break;
            }
        }
        STRBUF_SetStringN((struct Strbuf *)out, start, (parser->cursor - start) + 1);
        return PMSIV_EDIT_TOKEN_TEXT;
    case 1:
#if LANGUAGE != LANGUAGE_JAPANESE
        parser->slotWordId = PRINTSYS_GetTagParam(start, 0);
#endif
#if LANGUAGE == LANGUAGE_KOREAN
        parser->josaType = PRINTSYS_GetTagParam(parser->cursor, 1);
#endif
        parser->cursor = PRINTSYS_SkipTag(parser->cursor);
        token = PMSIV_EDIT_TOKEN_SLOT;
        break;
    case 2:
        parser->cursor = start + 1;
        token = PMSIV_EDIT_TOKEN_NEWLINE;
        break;
    case 3:
    default:
        return PMSIV_EDIT_TOKEN_END;
    }
    switch (*parser->cursor) {
    case PMSIV_EDIT_CHAR_NEWLINE: parser->state = 2; break;
    case PMSIV_EDIT_CHAR_END: parser->state = 3; break;
    case PMSIV_EDIT_CHAR_SLOT: parser->state = 1; break;
    default: parser->state = 0; break;
    }
    return token;
}

void PMSIV_EDIT_SlotPosToBoxOrigin(const short *pos, short *boxOrigin)
{
    boxOrigin[0] = pos[0] - 48;
    boxOrigin[1] = pos[1] - 8;
}

void PMSIV_EDIT_BoxOriginToSlotPos(const short *boxOrigin, short *pos)
{
    pos[0] = boxOrigin[0] + 24;
    pos[1] = boxOrigin[1] + 8;
}

void PMSIV_EDIT_ClearSlotBox(struct BmpWin *window, const PmsivEditScreenPos *pos)
{
    PmsivEditScreenPos origin;
    PMSIV_EDIT_SlotPosToBoxOrigin((const short *)pos, (short *)&origin);
    BMP_FillRect(BMP_WIN_GetBmp((struct BmpWin *)window), origin.x, origin.y, 0x60, 16, 14);
}

void PMSIV_EDIT_DrawSlotWord(struct PmsivEdit *p, struct BmpWin *window, const PmsivEditScreenPos *pos, u32 wordId, struct ClactActor *icon)
{
    PmsivEditScreenPos origin;
    PmsivEditScreenPos iconPos;
    struct GfFont *font;
    u32 decoIndex;
    u32 surface;
    font = PMS_INPUT_VIEW_GetFont(p->view);
    if (wordId == 0xffff) return;
    PMSIV_EDIT_SlotPosToBoxOrigin((const short *)pos, (short *)&origin);
    if (PMSI_PARAM_IsDecoWord(wordId) != 0) {
        decoIndex = PMSI_PARAM_GetDecoId(wordId) - 1;
        surface = PMSIV_EDIT_IsSubScreenLayer(BMP_WIN_GetBgLayer((struct BmpWin *)window));
        iconPos.x = origin.x + BMP_WIN_GetPosX((struct BmpWin *)window) * 8;
        iconPos.y = origin.y + BMP_WIN_GetPosY((struct BmpWin *)window) * 8;
        if (surface == 1) iconPos.y += 192;
        CLACT_SetActorAnimSeq(icon, decoIndex);
        CLACT_AddActorSurfacePos(icon, (const struct ClactVec2 *)&iconPos, (u16)surface);
        CLACT_SetActorDrawEnable(icon, 1);
        CLACT_SetActorBgPriority(icon, (int)(BG_SYS_GetPriority(BMP_WIN_GetBgLayer((struct BmpWin *)window))));
    } else {
        PMS_WORD_LoadString(wordId, p->text, PMSIV_EDIT_HEAP);
        GF_FONT_SetTextColor((u32)3, (u32)4, (u32)14);
        PRINTSYS_Print(BMP_WIN_GetBmp((struct BmpWin *)window), (short)origin.x, (short)origin.y, (struct Strbuf *)p->text, font);
    }
}

void PMSIV_EDIT_SetCursorPressed(struct PmsivEdit *p, int pressed)
{
    if (p->slotCount != 0) {
        if (pressed != 0) CLACT_SetActorAnimSeq(p->cursors[0], 0);
        else CLACT_SetActorAnimSeq(p->cursors[0], 1);
    } else {
        if (pressed != 0) CLACT_SetActorAnimSeq(p->cursors[0], 14);
        else CLACT_SetActorAnimSeq(p->cursors[0], 15);
    }
}

u32 PMSIV_EDIT_IsSubScreenLayer(u32 layer)
{
    if (layer >= 4) return 1;
    return 0;
}

unsigned int PMSIV_EDIT_GetSlotCount(struct PmsivEdit *p)
{
    return p->slotCount;
}

/*
 * Halfword accessor: p + slot*2 + 0x40.
 */
#if LANGUAGE != LANGUAGE_JAPANESE
u16 PMSIV_EDIT_GetSlotWordId(struct PmsivEdit *p, int slot)
{
    return p->slotWordId[slot];
}
#endif

void PMSIV_EDIT_ReleaseCursor(struct PmsivEdit *p)
{
    PMSIV_EDIT_SetCursorPressed(p, 0);
}

void PMSIV_EDIT_PressCursor(struct PmsivEdit *p)
{
    PMSIV_EDIT_SetCursorPressed(p, 1);
}

void PMSIV_EDIT_SetCursorsVisible(struct PmsivEdit *p, u32 visible)
{
    CLACT_SetActorDrawEnable(p->cursors[0], visible);
    CLACT_SetActorDrawEnable(p->cursors[1], visible);
    PMSIV_EDIT_SetCursorPressed(p, 1);
}

void PMSIV_EDIT_NoopA(struct PmsivEdit *p) { }

void PMSIV_EDIT_NoopB(struct PmsivEdit *p) { }

struct CursorPlacement {
    short rawX, rawY;
    short x, y;
};

void PMSIV_EDIT_PlaceCursorAtSlot(struct PmsivEdit *p, int slot)
{
    struct CursorPlacement t;
    if (p->slotCount != 0) {
        PMSIV_EDIT_BoxOriginToSlotPos((const short *)&p->slotPos[slot], (short *)&t);
        t.x = t.rawX;
        t.y = t.rawY;
    } else {
        t.x = 0x80;
        t.y = 0x18;
    }
    CLACT_AddActorSurfacePos(p->cursors[0], (const struct ClactVec2 *)&t.x, 0);
    t.y += 0xC0;
    CLACT_AddActorSurfacePos(p->cursors[1], (const struct ClactVec2 *)&t.x, 1);
    PMSIV_EDIT_SetCursorPressed(p, 1);
}

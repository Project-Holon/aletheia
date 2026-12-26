/*
 * file:     wifibattlematch_view.c
 * unit:     yes
 * function: WIFIBATTLEMATCH_VIEW_Create, WIFIBATTLEMATCH_VIEW_Delete, WIFIBATTLEMATCH_VIEW_LoadBgPalette, WIFIBATTLEMATCH_VIEW_GetFrameIndex, WIFIBATTLEMATCH_VIEW_UpdateAnimation, WIFIBATTLEMATCH_VIEW_BlendColors, WIFIBATTLEMATCH_VIEW_DrawTaggedText, WIFIBATTLEMATCH_VIEW_CreateMainWindow, WIFIBATTLEMATCH_VIEW_DeleteMainWindow, WIFIBATTLEMATCH_VIEW_CreateStatusWindow, WIFIBATTLEMATCH_VIEW_DeleteStatusWindow, WIFIBATTLEMATCH_VIEW_DrawStatusWindow, WIFIBATTLEMATCH_VIEW_CreateDateWindow, WIFIBATTLEMATCH_VIEW_DeleteDateWindow, WIFIBATTLEMATCH_VIEW_DrawDateWindow, WIFIBATTLEMATCH_VIEW_UpdatePokeList, WIFIBATTLEMATCH_VIEW_StepMainWindow, WIFIBATTLEMATCH_VIEW_StepMainWindowIdle, WIFIBATTLEMATCH_VIEW_SetupMainWindow, WIFIBATTLEMATCH_VIEW_SetupDateWindow, WIFIBATTLEMATCH_VIEW_SetupTimeWindow, WIFIBATTLEMATCH_VIEW_UpdateWindow, WIFIBATTLEMATCH_VIEW_DeleteWindow, WIFIBATTLEMATCH_VIEW_CreatePokeActors, WIFIBATTLEMATCH_VIEW_DeletePokeActors, WIFIBATTLEMATCH_VIEW_CreatePokeActor, WIFIBATTLEMATCH_VIEW_DeletePokeActor, WIFIBATTLEMATCH_VIEW_CreateActorFromTable, WIFIBATTLEMATCH_VIEW_DeleteActorFromTable, WIFIBATTLEMATCH_VIEW_CreateActorFromInfo, WIFIBATTLEMATCH_VIEW_DeleteActorFromInfo, WIFIBATTLEMATCH_VIEW_CreateRecordWindow, WIFIBATTLEMATCH_VIEW_DeleteRecordWindow, WIFIBATTLEMATCH_VIEW_UpdateRecordWindow, WIFIBATTLEMATCH_VIEW_StepRecordWindow, WIFIBATTLEMATCH_VIEW_SetupRecordWindow, WIFIBATTLEMATCH_VIEW_UpdateRecordWindowInner, WIFIBATTLEMATCH_VIEW_DeleteRecordWin, WIFIBATTLEMATCH_VIEW_CreateRecordActor, WIFIBATTLEMATCH_VIEW_DeleteRecordActor, WIFIBATTLEMATCH_VIEW_CreateRecordActorFromRec, WIFIBATTLEMATCH_VIEW_DeleteRecordActorObj, WIFIBATTLEMATCH_VIEW_GetEntryValue, WIFIBATTLEMATCH_VIEW_CreateActorArray, WIFIBATTLEMATCH_VIEW_DeleteActorArray, WIFIBATTLEMATCH_VIEW_Noop, WIFIBATTLEMATCH_VIEW_SetActorVisible, WIFIBATTLEMATCH_VIEW_CreatePartyWindow, WIFIBATTLEMATCH_VIEW_DeletePartyWindow, WIFIBATTLEMATCH_VIEW_StepPartyWindow, WIFIBATTLEMATCH_VIEW_StepPartyWindowAlt, WIFIBATTLEMATCH_VIEW_UpdatePartyWindow
 * address:  0x021E567C
 * region:   ov177
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Cut from wifibattlematch_view.c by tools/splitfile.py.
 *
 * symbols:
 *   GFL_HEAP_Alloc 0x02030734 arm
 *   MI_CpuFill8 0x02082BCC arm
 *   GFL_HEAP_Free 0x020307B0 arm
 *   d_021E8DBC 0x021E8DBC data a1
 *   MI_CpuCopy8 0x02082D44 arm
 *   ARC_TOOL_CreateHandle 0x020490F4 arm
 *   ARC_UTIL_UploadPaletteFromHandleWhole 0x02049B68 arm
 *   ARC_UTIL_UploadPaletteFromArchiveWhole 0x02049B40 arm
 *   ARC_UTIL_UploadBgCharFromHandle 0x02049658 arm
 *   CLACT_RegisterPalette 0x0204ABF0 arm
 *   CLACT_RegisterCharacter 0x0204A6C8 arm
 *   CLACT_RegisterCellAnim 0x0204AF28 arm
 *   ARC_UTIL_LoadPaletteBlockFromHandle 0x02049F78 arm
 *   ARC_TOOL_DeleteHandle 0x02049238 arm
 *   BG_SYS_FillTiles 0x02040C14 arm
 *   BMP_MENUWORK_LoadCharAndPltt 0x0201F5BC thumb
 *   BG_SYS_ChangeScrollImmediate 0x02040618 arm
 *   FX_SinCosTable_  0x020A1B38  data  a2
 *   NNS_GfdRegisterNewVramTransferTask    0x02061CA4  arm
 *   MSGDATA_CreateFromArchive 0x02045B38 arm
 *   WORDSET_CreateDefault 0x0201EC64 thumb
 *   STRBUF_Create 0x020457B0 arm
 *   BMP_WIN_GetWidth 0x02045738 arm
 *   MSGDATA_AllocString 0x02045EC0 arm
 *   WORDSET_SetSlotNumber 0x0201EFA4 thumb
 *   WORDSET_CopyTaggedText 0x0201F250 thumb
 *   PRINTSYS_MeasureWidestLine 0x0201D304 thumb
 *   BMP_WIN_GetBmp 0x02045770 arm
 *   PRINTSYS_PrintQue 0x0201C6FC thumb
 *   STRBUF_Delete 0x02045808 arm
 *   WORDSET_Delete 0x0201ED04 thumb
 *   MSGDATA_Delete 0x02045C04 arm
 *   G2x_SetBlendAlpha_ 0x0207D63C arm
 *   CLACT_AddActorSurfacePos 0x0204B404 arm
 *   BG_SYS_FillTileMap 0x020413B0 arm
 *   BG_SYS_PushTile 0x020409B4 arm
 *   BMP_Clear 0x02043B5C arm
 *   BG_SYS_GetScrollX 0x020407E8 arm
 *   CLACT_SetActorDrawEnable 0x0204B3DC arm
 *   PRINTSYS_PrintQueColor 0x0201C724 thumb
 *   d_021E8D36 0x021E8D36 data a1
 *   d_021E8CCE 0x021E8CCE data a1
 *   d_021E8D0E 0x021E8D0E data a1
 *   PRINTSYS_QUE_IsExistTarget 0x0201C6C4 thumb
 *   BMP_WIN_TransferChars 0x02045334 arm
 *   REGULATION_Party_GetValue 0x0200B214 thumb
 *   CLACT_DeleteActor 0x0204B3B4 arm
 *   CLACT_ReleaseCharacter 0x0204A8D4 arm
 *   CLACT_ReleaseCellAnim 0x0204AFD8 arm
 *   CLACT_ReleasePalette 0x0204ADA4 arm
 *   d_021E8CBE 0x021E8CBE data a1
 *   CLACT_RegisterPaletteEx 0x0204AC18 arm
 *   CLACT_CreateActor 0x0204B294 arm
 *   CLACT_SetActorPaletteOffset 0x0204B6F4 arm
 *   PMS_DRAW_Delete 0x0202DC08 thumb
 *   d_021E8CEE 0x021E8CEE data a1
 *   PMS_DRAW_Main 0x0202DBC4 thumb
 *   PMS_DRAW_IsPrintEnd 0x0202DC98 thumb
 *   BMP_WIN_ClearScreen 0x020456F8 arm
 *   BMP_WIN_Delete 0x020452E8 arm
 *   BMP_WIN_Create  0x020450F0  arm
 *   BMP_WIN_MakeScreen  0x02045374  arm
 *   BMP_WIN_GetBgLayer  0x02045730  arm
 *   MSGDATA_ReadString  0x02045CAC  arm
 *   POKE_TOOL_GetBoxParam  0x020185F4  thumb  arm9
 *   POKE_TOOL_CalcGraphicIndex  0x0201BABC  thumb  arm9
 *   POKE_TOOL_GetIconPalette  0x0201BBE8  thumb  arm9
 *   PMS_DRAW_Create  0x0202DB0C  thumb  arm9
 *   PMS_DRAW_Print  0x0202DC48  thumb  arm9
 *   PMS_DRAW_SetNullColorPalette  0x0202DE5C  thumb  arm9
 *   PMS_DRAW_SetPrintColor  0x0202DE64  thumb  arm9
 *   PMS_DRAW_SetFollowBgScroll  0x0202DE68  thumb  arm9
 *   STRBUF_SetString  0x02045924  arm  arm9
 *   CLACT_RegisterPaletteCompressed  0x0204ACEC  arm  arm9
 *   CLACT_GetActorSurfacePos  0x0204B454  arm  arm9
 *   GFL_USE_PlaySeDefaultVolume  0x020061E4  thumb  arm9
 *   GFL_USE_StopSeSlot  0x020061F8  thumb  arm9
 *   POKEPARTY_GetCount  0x0201AA18  thumb  arm9
 *   POKEPARTY_GetMember  0x0201AB28  thumb  arm9
 *   POKE_TOOL_GetGraphicIndex  0x0201BA68  thumb  arm9
 *   POKE_TOOL_CalcIconPalette  0x0201BB5C  thumb  arm9
 *   CLACT_SetActorAutoAnim  0x0204B92C  arm  arm9
 *   WORDSET_SetSlotFromKeyedMessage  0x0201F094  thumb  arm9
 *   BG_SYS_GetBuf  0x0204162C  arm  arm9
 *   BG_SYS_ChangeScroll  0x02041EE4  arm  arm9
 *   WORDSET_SetSlotMyStatus  0x0201F02C  thumb  arm9
 *   WORDSET_SetSlotFromMsgE7  0x0201F048  thumb  arm9
 *   WORDSET_SetSlotMonth  0x0201F230  thumb  arm9
 *   BG_SYS_FreeTiles  0x02040DA8  arm  arm9
 *   BG_SYS_DrawTileEx  0x020410D0  arm  arm9
 *   APP_ICON_GetArchiveId  0x020275E4  thumb  arm9
 *   APP_ICON_GetItemCellFileId  0x02027694  thumb  arm9
 *   APP_ICON_GetItemPaletteFileId  0x02027698  thumb  arm9
 *   APP_ICON_GetItemAnimFileId  0x0202769C  thumb  arm9
 *   APP_ICON_GetItemFrameFileId  0x020276A0  thumb  arm9
 *   POKE_TOOL_GetPartyValue  0x02017E1C  thumb  arm9
 *   POKE_TOOL_GetIconPaletteArcId  0x0201BC3C  thumb  arm9
 *   POKE_TOOL_GetIconCellArcId  0x0201BC40  thumb  arm9
 *   POKE_TOOL_GetIconCellEntryId  0x0201BCB4  thumb  arm9
 *   MYSTATUS_NameToStrbuf  0x02008500  thumb  arm9
 *   BATTLE_BOX_CreateParty  0x0200BAF4  thumb  arm9
 *   ARC_UTIL_UploadBgPaletteFromArchive  0x0204989C  arm  arm9
 *   ARC_UTIL_UploadBgPaletteFromHandle  0x020498F4  arm  arm9
 *   MYSTATUS_GetName  0x020084F4  thumb  arm9
 *   MYSTATUS_GetTrainerView  0x02008554  thumb  arm9
 *   MYSTATUS_GetNation  0x0200856C  thumb  arm9
 *   MYSTATUS_GetArea  0x02008570  thumb  arm9
 *   _u32_div_f                   0x0209C2B0  arm
 */
#include "../version.h"
#include "wifibattlematch_graphic_shared_types.h"
#include "../sdk_ioreg.h"
#include "wifibattlematch_view_shared_types.h"
#include "wifibattlematch_view_types.h"

struct WordSet;

struct Rec;

struct StrObj;

struct ClactActor;

struct ClactVec2;

struct Strbuf;

struct Rec1E;

struct PmsDraw;

struct MyStatus;

#include "../types.h"
/* DS-original prototypes: the DS code was built against narrower or wider integer parameters than the header; the host build uses the header. */
#ifdef __MWERKS__
#define CLACT_AddActorSurfacePos CLACT_AddActorSurfacePos_header
#define CLACT_RegisterCellAnim CLACT_RegisterCellAnim_header
#define CLACT_RegisterPaletteEx CLACT_RegisterPaletteEx_header
#endif
#include "../arm9/clact.h"
#ifdef __MWERKS__
#undef CLACT_AddActorSurfacePos
#undef CLACT_RegisterCellAnim
#undef CLACT_RegisterPaletteEx
extern void CLACT_AddActorSurfacePos(struct ClactActor *, const struct ClactVec2 *, u16);
extern s32 CLACT_RegisterCellAnim(void *, u32, u32, u16);
extern unsigned CLACT_RegisterPaletteEx(void *, u32, u32, unsigned short, u16, u16, u16);
#endif
/* DS-original prototypes: the DS code was built against narrower or wider integer parameters than the header; the host build uses the header. */
#ifdef __MWERKS__
#define STRBUF_Create STRBUF_Create_header
#endif
#include "../arm9/strbuf.h"
#ifdef __MWERKS__
#undef STRBUF_Create
extern struct Strbuf * STRBUF_Create(u32, u16);
#endif

typedef enum 
{
  BG2 = 2,
  BG6 = 6
} Layer;

typedef struct { short x, y; } WifibattlematchViewPt;

typedef struct { u8 a, b, c, d; } WinDef;

typedef struct {
    char pad0[0x94];
    unsigned date1;      /* 0x94 */
    unsigned date2;      /* 0x98 */
    unsigned pad9c;
    u16 statA0;          /* 0xa0 */
    u16 statA2;          /* 0xa2 */
    union { u32 total; struct { u16 a4, a6; } h; } statTotal; /* 0xa4 */
    u16 statA8;          /* 0xa8 */
} WifiBattleMatchViewStatusInfo;

/*
 * The date/time window reads the same 0xAC record as the status window. 0xA4
 * is one word the status view reads as a u32 and the time view as two u16,
 * the union the ov176 digitalcardcheck.c filler spells out
 * (union { u32 total; struct { u16 a4, a6; } h; }).
 */
typedef WifiBattleMatchViewStatusInfo WifiBattleMatchViewTimeInfo;

typedef struct { short x, y; unsigned short id; unsigned char a, flag; } WifibattlematchViewRequest;

typedef struct { unsigned char bg, x, y, w; } WinTemplate;

#include "../arm9/gfl_heap_wrap.h"

#include "../arm9/mi_memory.h"



#include "../arm9/arc_tool.h"

#include "../arm9/arc_util.h"








#include "../arm9/bg_sys.h"

#include "../arm9/bmp_menuwork.h"







#include "../arm9/nns_gfd_vram_transfer.h"

#include "../arm9/msgdata.h"

#include "../arm9/gf_font.h"

struct BmpWin;

#include "../arm9/bmp_win.h"


#include "../arm9/wordset.h"

struct GfFont;

#include "../arm9/printsys.h"
struct Bmp;

struct PrintQueue;





#include "../arm9/g2.h"




typedef short s16_p07;
#include "../arm9/bmp.h"


struct ClactVec2;
struct ClactActor;



#include "../arm9/gfl_use.h"









#include "../arm9/mystatus.h"




#include "../arm9/poke_tool_ext.h"



struct RegulationParty;

#include "../arm9/regulation.h"


#include "../arm9/app_icon.h"










#include "../arm9/pms_draw.h"













struct BeaconDetailGraQuad;






struct BoxMonGroup;
struct Party;

#include "../arm9/nns_g2d_res_types.h"
#include "../arm9/battle_box.h"

#include "../arm9/pokeparty.h"
struct PokemonParam;


#include "../arm9/poke_tool.h"
struct BoxPokemon;




WifiBattleMatchViewRoot *WIFIBATTLEMATCH_VIEW_Create(struct Unit *unused, int mode, u16 heap);

void WIFIBATTLEMATCH_VIEW_Delete(WifiBattleMatchViewRoot *p);

void WIFIBATTLEMATCH_VIEW_LoadBgPalette(WifiBattleMatchViewRoot *unused, int mode, unsigned color);

int WIFIBATTLEMATCH_VIEW_GetFrameIndex(int *p, int i);

void WIFIBATTLEMATCH_VIEW_UpdateAnimation(WifiBattleMatchViewAnimState *p);

void WIFIBATTLEMATCH_VIEW_BlendColors(u32 slot, u16 *out, const u16 *phase, u32 unused, u8 a, u8 b, u16 c0, u16 c1);

void WIFIBATTLEMATCH_VIEW_DrawTaggedText(WifibattlematchViewSlot *p, struct PrintQueue *win, struct GfFont *str, u32 c2, u32 c1, u16 heap);

WifibattlematchViewWork *WIFIBATTLEMATCH_VIEW_CreateMainWindow(const WifiBattleMatchViewMainInfo *info, u32 headerMsgId, void *myStatus, void *owner, void *table, struct GfFont *font, void *printQue, void *msgData, void *wordSet, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteMainWindow(void *p);

void *WIFIBATTLEMATCH_VIEW_CreateStatusWindow(char *info, u32 a, void *b, void *owner, void *table, struct GfFont *c, void *d, void *e, void *f, void *record, int mode, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteStatusWindow(void *p);

void WIFIBATTLEMATCH_VIEW_DrawStatusWindow(void *p, int mode, void *mgr, void *print, struct GfFont *font, u16 unused);

void *WIFIBATTLEMATCH_VIEW_CreateDateWindow(char *info, void *a, void *owner, void *table, struct GfFont *b, void *c, void *d, void *e, void *record, int mode, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteDateWindow(void *p);

void WIFIBATTLEMATCH_VIEW_DrawDateWindow(void *p, int mode, void *mgr, void *print, struct GfFont *font, u32 unused);

int WIFIBATTLEMATCH_VIEW_UpdatePokeList(WifibattlematchViewWork *p, struct PrintQueue *mgr);

int WIFIBATTLEMATCH_VIEW_StepMainWindow(WifibattlematchViewWork *w);

int WIFIBATTLEMATCH_VIEW_StepMainWindowIdle(WifibattlematchViewWork *w);

void WIFIBATTLEMATCH_VIEW_SetupMainWindow(WifibattlematchViewWork *w, unsigned headerMsgId, const WifiBattleMatchViewMainInfo *info, void *myStatus, struct GfFont *font, void *printQue, void *msgData, void *wordSet, int highlight, u16 h);

void WIFIBATTLEMATCH_VIEW_SetupDateWindow(WifibattlematchViewWork *w, unsigned drawTotal, const WifiBattleMatchViewStatusInfo *info, void *myStatus, struct GfFont *font, void *printQue, void *msgData, void *wordSet, u16 heap);

void WIFIBATTLEMATCH_VIEW_SetupTimeWindow(WifibattlematchViewWork *w, const WifiBattleMatchViewTimeInfo *info, void *myStatus, struct GfFont *font, void *printQue, void *msgData, void *wordSet, u16 heap);

int WIFIBATTLEMATCH_VIEW_UpdateWindow(WifibattlematchViewWork *pArg, struct PrintQueue *mgr);

void WIFIBATTLEMATCH_VIEW_DeleteWindow(WifibattlematchViewWork *p);

void WIFIBATTLEMATCH_VIEW_CreatePokeActors(WifibattlematchViewWork *w, void *owner, void *rec, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeletePokeActors(char *p);

void WIFIBATTLEMATCH_VIEW_CreatePokeActor(unsigned char *p, unsigned idx, void *owner, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeletePokeActor(char *p);

void WIFIBATTLEMATCH_VIEW_CreateActorFromTable(char *p, void *owner, void *table, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteActorFromTable(int *p);

void WIFIBATTLEMATCH_VIEW_CreateActorFromInfo(char *p, const WifiBattleMatchViewMainInfo *desc, void *owner, void *table, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteActorFromInfo(char *p);

WifiBattleMatchViewRecordWork *WIFIBATTLEMATCH_VIEW_CreateRecordWindow(const WifiBattleMatchViewRecord *rec, void *clunit, void *table, void *font, void *printQue, void *msgData, void *wordSet, u32 mode, u32 owner, int style, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteRecordWindow(char *p);

int WIFIBATTLEMATCH_VIEW_UpdateRecordWindow(void *p, void *mgr);

int WIFIBATTLEMATCH_VIEW_StepRecordWindow(WifiBattleMatchViewRecordWork *p);

void WIFIBATTLEMATCH_VIEW_SetupRecordWindow(WifiBattleMatchViewRecordWork *p, const WifiBattleMatchViewRecord *data, struct GfFont *font, void *print, void *msg, void *fmt, int alt, u16 heap);

int WIFIBATTLEMATCH_VIEW_UpdateRecordWindowInner(unsigned char *p, void *mgr);

void WIFIBATTLEMATCH_VIEW_DeleteRecordWin(WifiBattleMatchViewRecordWork *p);

void WIFIBATTLEMATCH_VIEW_CreateRecordActor(char *p, unsigned idx, void *owner, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteRecordActor(char *p);

void WIFIBATTLEMATCH_VIEW_CreateRecordActorFromRec(char *p, const WifiBattleMatchViewRecord *q, void *x, void *data, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteRecordActorObj(WifiBattleMatchViewRecordWork *p);

unsigned WIFIBATTLEMATCH_VIEW_GetEntryValue(u32 total, unsigned wins, unsigned losses);

void **WIFIBATTLEMATCH_VIEW_CreateActorArray(void *owner, void *src, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeleteActorArray(void **p);

void WIFIBATTLEMATCH_VIEW_Noop(void **p);

void WIFIBATTLEMATCH_VIEW_SetActorVisible(void **p, int on);

WifiBattleMatchViewPartyWork *WIFIBATTLEMATCH_VIEW_CreatePartyWindow(void *src, void *owner, void *table, struct GfFont *font, void *print, void *msg, u16 heap);

void WIFIBATTLEMATCH_VIEW_DeletePartyWindow(char *p);

int WIFIBATTLEMATCH_VIEW_StepPartyWindow(WifiBattleMatchViewPartyWork *p);

int WIFIBATTLEMATCH_VIEW_StepPartyWindowAlt(WifiBattleMatchViewPartyWork *p);

int WIFIBATTLEMATCH_VIEW_UpdatePartyWindow(WifiBattleMatchViewPartyWork *pArg, struct PrintQueue *q);

extern const char d_021E8DBC[];

extern const short FX_SinCosTable_[];

extern const WinDef d_021E8D36[];

extern const WinDef d_021E8CCE[];

extern const WinDef d_021E8D0E[];

extern const unsigned char d_021E8CBE[];

extern const WinTemplate d_021E8CEE[];

/*
 * note 2026-10-05 (wP4 S8): EXACT first compile. Twin shape from ov177 021E58A4 (same heap-id mask) and ov172 021BBA94. 0x85 kept in a local (reused as k + 0x9b), 02030734 heap parameter u32 (no halfword truncate before the call).
 */
WifiBattleMatchViewRoot *WIFIBATTLEMATCH_VIEW_Create(struct Unit *unused, int mode, u16 heap)
{
    WifiBattleMatchViewRoot *w;
    u32 c;
    u32 k;
    void *h;
    void *hd;
    NNSG2dPaletteData *out;
    u8 *data;
    u32 l, m;
    w = GFL_HEAP_Alloc(heap, sizeof(WifiBattleMatchViewRoot), 0, d_021E8DBC, PM_SRC_LINE(0x7d, 0x7c));
    MI_CpuFill8(w, 0, sizeof(WifiBattleMatchViewRoot));
    k = 0x85;
    c = (heap & 0x7fff) | 0x8000;
    h = ARC_TOOL_CreateHandle(k, (u16)c);
    ARC_UTIL_UploadPaletteFromHandleWhole(h, 0, 0, 0, 0, c);
    ARC_UTIL_UploadPaletteFromHandleWhole(h, 0, 4, 0, 0, c);
    ARC_UTIL_UploadBgCharFromHandle(h, 2, 3, 0, 0, 0, c);
    ARC_UTIL_UploadBgCharFromHandle(h, 2, 7, 0, 0, 0, c);
    WIFIBATTLEMATCH_VIEW_LoadBgPalette(w, mode, heap);
    w->palMain = CLACT_RegisterPalette(h, 1, 0, 0, c);
    w->chrMain = CLACT_RegisterCharacter(h, 3, 0, 0, c);
    w->cellMain = CLACT_RegisterCellAnim(h, 4, 0xb, c);
    w->palSub = CLACT_RegisterPalette(h, 1, 1, 0, c);
    w->chrSub = CLACT_RegisterCharacter(h, 3, 0, 1, c);
    w->cellSub = CLACT_RegisterCellAnim(h, 4, 0xb, c);
    hd = ARC_UTIL_LoadPaletteBlockFromHandle((void *)h, 0, &out, heap);
    data = out->pRawData;
    MI_CpuCopy8(data, w->original, 0x20);
    k += 0x9b;
    MI_CpuCopy8(data + k, w->target, 0x20);
    GFL_HEAP_Free(hd);
    ARC_TOOL_DeleteHandle(h);
    l = 0x17;
    m = 5;
    ARC_UTIL_UploadPaletteFromArchiveWhole(l, m, 0, 0x1e0, 0x20, c);
    ARC_UTIL_UploadPaletteFromArchiveWhole(l, m, 4, 0x1e0, 0x20, c);
    BG_SYS_FillTiles(0, 0, 1, 0);
    BMP_MENUWORK_LoadCharAndPltt(0, 1, 0xd, 0, c);
    BMP_MENUWORK_LoadCharAndPltt(0, 0xa, 0xe, 0, c);
    BG_SYS_ChangeScrollImmediate(2, 0, -256);
    BG_SYS_ChangeScrollImmediate(1, 0, -256);
    BG_SYS_ChangeScrollImmediate(6, 0, -256);
    BG_SYS_ChangeScrollImmediate(m, 0, -256);
    return w;
}

void WIFIBATTLEMATCH_VIEW_Delete(WifiBattleMatchViewRoot *p)
{
    CLACT_ReleasePalette(p->palMain);
    CLACT_ReleaseCharacter(p->chrMain);
    CLACT_ReleaseCellAnim(p->cellMain);
    CLACT_ReleasePalette(p->palSub);
    CLACT_ReleaseCharacter(p->chrSub);
    CLACT_ReleaseCellAnim(p->cellSub);
    BG_SYS_FreeTiles(0, 1, 0);
    GFL_HEAP_Free(p);
}

void WIFIBATTLEMATCH_VIEW_LoadBgPalette(WifiBattleMatchViewRoot *unused, int mode, unsigned color)
{
    sptr h;
    unsigned c = (color & 0x7fff) | 0x8000;
    h = (sptr)ARC_TOOL_CreateHandle((int)0x85, (unsigned short)c);
    ARC_UTIL_UploadBgPaletteFromHandle((void *)h, 5, 3, 0, 0, 0, c);
    ARC_UTIL_UploadBgPaletteFromHandle((void *)h, 6, 7, 0, 0, 0, c);
    switch (mode) {
    case 2:
        ARC_UTIL_UploadBgPaletteFromHandle((void *)h, 8, 6, 0, 0, 0, c);
        break;
    case 3:
        ARC_UTIL_UploadBgPaletteFromHandle((void *)h, 10, 2, 0, 0, 0, c);
        break;
    case 0:
    case 1:
        ARC_UTIL_UploadBgPaletteFromHandle((void *)h, 10, 6, 0, 0, 0, c);
        break;
    }
    BG_SYS_ChangeScrollImmediate(2, 0, -256);
    BG_SYS_ChangeScrollImmediate(1, 0, -256);
    BG_SYS_ChangeScrollImmediate(6, 0, -256);
    BG_SYS_ChangeScrollImmediate(5, 0, -256);
    ARC_TOOL_DeleteHandle((void *)h);
}

int WIFIBATTLEMATCH_VIEW_GetFrameIndex(int *p, int i)
{
    return p[i];
}

/*
 * lever: observed three color arrays; cached phase on wrap, compound increment reload on no-wrap.
 */
void WIFIBATTLEMATCH_VIEW_UpdateAnimation(WifiBattleMatchViewAnimState *p)
{
    int i;
    unsigned short phase = p->phase;
    if (phase + 0x200 >= 0x10000)
        p->phase = phase - 0xfe00;
    else
        p->phase += 0x200;
    for (i = 0; i < 16; i++) {
        WIFIBATTLEMATCH_VIEW_BlendColors(15, &p->out[i], &p->phase, 0, 0, i, p->original[i], p->target[i]);
        WIFIBATTLEMATCH_VIEW_BlendColors(31, &p->out[i], &p->phase, 0, 0, i, p->original[i], p->target[i]);
        WIFIBATTLEMATCH_VIEW_BlendColors(14, &p->out[i], &p->phase, 0, 2, i, p->original[i], p->target[i]);
    }
}

/*
 * note: 2026-10-02 lane07: DIFF, 172 bytes. Channel unpack/blend scheduling differs (orig reads c0 via add r1,sp,#0x18 before table load, builds 0x1f<<10 mask by reusing the 0x1f register, blend order B,R,G). Tried u8 locals, decl orders, shifted-mask forms.
 * note 2026-10-05: orig packs `(g << 5) | r | (b << 10)` (orrs g5,r then b10); tried that order:
 * the compiler then rebuilds 0x1f from a shifted register and the function shrinks to 156 B (orig 172).
 * The original keeps c0 in r6 and c1 in r1 and builds each mask with its own movs/lsls; no source form
 * found that reproduces this. Still DIFF.
 * 2026-10-05 (wave D9 lane10): DIFF, now 172 bytes (same size as the original), 94 bytes differ
 *   (was 157 with a 164-byte body). New form: c1 channels in u8 locals (b1, r1, g1) as separate
 *   statements, blends written back into the c0 locals in order b, r, g, pack "r | (g << 5) | (b << 10)".
 *   This reproduces every u8 truncation, every mask constant (0x3e<<4, 0x1f, 0x1f<<10, no 0x1f held in
 *   a register), the blend order and out in r7. Residue: register colouring only. Ours keeps c0 in r1
 *   and hoists c1's 0x1f<<10 mask into r6 at the top; the original keeps c0 in r6 (loaded before the
 *   table read) and builds that mask in r6 after c0 dies. Also g0/r0 swap r3/r4 and b0 is r1 (orig r2).
 *   Tried: declaration order of the locals (no change, all propagated), c0 extraction before t (worse,
 *   100), u8 casts inline in the blends (CSE of 0x1f into r7 when all six channels are u8 inline),
 *   a static inline u8 Blend helper (120), U-suffixed masks (no change).
 * 2026-10-05 (wave D9r lane06): DIFF, 172 bytes, 77 bytes differ (was 94). New form: copy c0 into an
 *   `int col` local as the first statement, before t. This puts `add r1,sp,#0x18` at +6 as in the image.
 *   Residue: colouring only. The image loads c0 into r6 at +0x12 (before the table ldrsh) and c1 into r1;
 *   ours loads col into r1 after t, c1 into r2, and hoists c1's 0x1f<<10 mask into r6. g0/r0 also swap
 *   r3/r4. Tried without gain: u16 col (94), u32 col (77), short col (176 B), col reused for c1 (77),
 *   a second int col1 for c1 (137), statement order of the six channel locals (all 94, mwcc rebuilds the
 *   trees per use), g0 or g0+r0 extracted before t with and without col (100/106), static inline Blend
 *   (u16 c0, u16 c1, int t / short t / u16 phase) (94/96), short t (96), pack (g<<5)|r|(b<<10) (109).
 * 2026-10-05 (wave D9r lane33): DIFF, code unchanged (77 bytes differ). Listing reading: the image
 *   colours c0 last (r6, the only free register), so c0 is a short, low-degree value in the image and the
 *   post-RA scheduler then lifts its ldrh to +0x12 and builds c1's 0x7c00 mask in r6 only after c0 dies.
 *   Ours colours c0 (or col) first into r1, leaving r6 free, so the scheduler hoists that mask to the top.
 *   Tried: t through a static inline CalcT(phase) helper (77, same code); blends into three new u8 locals
 *   bb/rr/gg instead of writing back (90); int c0 channel locals with (u8) casts at each assignment (81);
 *   mask-first operand order `0x3e0 & c0` with and without col (94/77, no change).
 *
 * 2026-10-05 (wave D9r lane37): EXACT. Closed with the form of the matched twin ov068 BLINK_PALANM_BlendStep
 *   (arm9 twin BLINK_PALANM_Update, blink_palanm.c): f as an s16 local, all six channels as u8 locals extracted
 *   mask-then-shift, the blends as s32 locals with a u8 cast, and the pack (b << 10) | (r | (g << 5)).
 */
void WIFIBATTLEMATCH_VIEW_BlendColors(u32 slot, u16 *out, const u16 *phase, u32 unused, u8 a, u8 b, u16 c0, u16 c1)
{
    s16 f;
    u8 r0, g0, b0, r1, g1, b1;
    s32 r, g, bl;

    f = (FX_SinCosTable_[((*phase >> 4) << 1) + 1] + 0x1000) / 2;
    r0 = c0 & 0x1f;
    g0 = (c0 & 0x3e0) >> 5;
    b0 = (c0 & 0x7c00) >> 10;
    r1 = c1 & 0x1f;
    g1 = (c1 & 0x3e0) >> 5;
    b1 = (c1 & 0x7c00) >> 10;
    bl = (u8)(b0 + (((b1 - b0) * f) >> 12));
    r = (u8)(r0 + (((r1 - r0) * f) >> 12));
    g = (u8)(g0 + (((g1 - g0) * f) >> 12));
    *out = (u16)((bl << 10) | (r | (g << 5)));
    NNS_GfdRegisterNewVramTransferTask(slot, a * 32 + b * 2, out, 2);
}

/*
 * note 2026-10-05 (final push G6L3): EXACT*. The three running x values are separate locals (x, x1 = x - w, x2 = x1 - w, third draw x2 - w), not one x updated in place; the separate values give each its own live range and the original colours (str r4, p r5, heap-base temp and buf r6, x r7). Earlier notes (all pragmas, declaration orders, inline helpers, u8/u16 widths) did not move the colours.
 */
void WIFIBATTLEMATCH_VIEW_DrawTaggedText(WifibattlematchViewSlot *p, struct PrintQueue *win, struct GfFont *str, u32 c2, u32 c1, u16 heap)
{
    struct MsgBank *msg;
    struct WordSet *ws;
    struct Strbuf *buf;
    void *e;
    int x, x1, x2;
    u16 w;

    msg = MSGDATA_CreateFromArchive(0, 2, 0xa3, heap);
    ws = WORDSET_CreateDefault(heap);
    buf = STRBUF_Create(0x20, heap);
    x = (u16)(BMP_WIN_GetWidth(p->win) << 3);

    e = MSGDATA_AllocString(msg, 2);
    WORDSET_SetSlotNumber(ws, 0, c1, 8, 0, PM_LANG_HALF_WIDTH_DIGITS);
    WORDSET_CopyTaggedText(ws, (struct Strbuf *)buf, e);
    w = PRINTSYS_MeasureWidestLine((struct Strbuf *)buf, (struct GfFont *)str, 0);
    x1 = x - w;
    PRINTSYS_PrintQue(win, BMP_WIN_GetBmp(p->win), (s16)x1, 0, (struct Strbuf *)buf, (struct GfFont *)str);
    p->shown = 1;
    STRBUF_Delete((struct Strbuf *)e);

    e = MSGDATA_AllocString(msg, 0);
    w = PRINTSYS_MeasureWidestLine(e, (struct GfFont *)str, 0);
    x2 = x1 - w;
    PRINTSYS_PrintQue(win, BMP_WIN_GetBmp(p->win), (s16)x2, 0, e, (struct GfFont *)str);
    p->shown = 1;
    STRBUF_Delete((struct Strbuf *)e);

    e = MSGDATA_AllocString(msg, 1);
    WORDSET_SetSlotNumber(ws, 0, c2, 8, 0, PM_LANG_HALF_WIDTH_DIGITS);
    WORDSET_CopyTaggedText(ws, (struct Strbuf *)buf, e);
    w = PRINTSYS_MeasureWidestLine((struct Strbuf *)buf, (struct GfFont *)str, 0);
    PRINTSYS_PrintQue(win, BMP_WIN_GetBmp(p->win), (s16)(x2 - w), 0, (struct Strbuf *)buf, (struct GfFont *)str);
    p->shown = 1;
    STRBUF_Delete((struct Strbuf *)e);
    STRBUF_Delete((struct Strbuf *)buf);
    WORDSET_Delete(ws);
    MSGDATA_Delete((struct MsgBank *)msg);
}

/*
 * note 2026-10-05 (recoup R4): EXACT. Lever: heap parameter u16 with u16 heap parameters on every callee (02030734 first, 021E6718 last, 021E72FC fourth, 021E7464 fifth), no heapId local. u8 also gives EXACT; u16 chosen to match the sibling constructors 5D68/6118/7520. The earlier u16-only try changed only this function and gave 264 B.
 */
WifibattlematchViewWork *WIFIBATTLEMATCH_VIEW_CreateMainWindow(const WifiBattleMatchViewMainInfo *info, u32 headerMsgId, void *myStatus, void *owner,
                    void *table, struct GfFont *font, void *printQue, void *msgData, void *wordSet, u16 heap)
{
    WifibattlematchViewWork *w;
    u32 kind;
    u32 size;
    int alt;
    WifibattlematchViewPt pos;
    size = sizeof(WifibattlematchViewWork);
    w = GFL_HEAP_Alloc(heap, size, 0, d_021E8DBC, PM_SRC_LINE(0x229, 0x228));
    MI_CpuFill8(w, 0, size);
    w->bg = 5;
    w->palette = 15;
    w->palSlot = 3;
    w->spritePalSlot = 7;
    w->layer = 1;
    alt = 1;
    G2x_SetBlendAlpha_((void *)REG_DB_BLDCNT_ADDR, 4, 8, 15, 3);
    kind = WIFIBATTLEMATCH_VIEW_GetEntryValue(info->total, info->a, info->b);
    if (kind != 5) alt = 0;
    WIFIBATTLEMATCH_VIEW_SetupMainWindow(w, headerMsgId, info, myStatus, font, printQue, msgData, wordSet, alt, heap);
    WIFIBATTLEMATCH_VIEW_CreatePokeActor((unsigned char *)((u8 *)w), info->name, (void *)owner, heap);
    pos.x = 0x120;
    pos.y = 0x44;
    CLACT_AddActorSurfacePos((struct ClactActor *)w->objs[7], (const struct ClactVec2 *)&pos, 1);
    WIFIBATTLEMATCH_VIEW_CreateActorFromInfo((char *)w, info, owner, table, heap);
    BG_SYS_FillTileMap(6, 0, 0, 0x20, 6, 1);
    BG_SYS_FillTileMap(6, 0, 6, 0x20, 18, kind + 3);
    BG_SYS_PushTile(6);
    G2x_SetBlendAlpha_((void *)REG_DB_BLDCNT_ADDR, 4, 8, 15, 3);
    return w;
}

void WIFIBATTLEMATCH_VIEW_DeleteMainWindow(void *p)
{
    *(unsigned short *)0x04001050 = 0;
    WIFIBATTLEMATCH_VIEW_DeleteActorFromInfo(p);
    WIFIBATTLEMATCH_VIEW_DeletePokeActor(p);
    WIFIBATTLEMATCH_VIEW_DeleteWindow(p);
    GFL_HEAP_Free(p);
}

void *WIFIBATTLEMATCH_VIEW_CreateStatusWindow(char *info, u32 a, void *b, void *owner, void *table, struct GfFont *c, void *d, void *e, void *f, void *record, int mode, u16 heap)
{
  char *w;
  Layer layer;
  WifibattlematchViewPt pos;
  WifiBattleMatchViewStatusInfo *tmp;
  w = GFL_HEAP_Alloc(heap, sizeof(WifibattlematchViewWork), 0, d_021E8DBC, PM_SRC_LINE(0x27f, 0x27e));
  MI_CpuFill8(w, 0, sizeof(WifibattlematchViewWork));
  ((WifibattlematchViewWork *)w)->record = record;
  ((WifibattlematchViewWork *)w)->heap = heap;
  ((WifibattlematchViewWork *)w)->owner = owner;
  if (mode)
  {
    layer = 2;
    ((WifibattlematchViewWork *)w)->bg = 1;
    ((WifibattlematchViewWork *)w)->palette = 15;
    ((WifibattlematchViewWork *)w)->palSlot = 5;
    ((WifibattlematchViewWork *)w)->spritePalSlot = 9;
    ((WifibattlematchViewWork *)w)->layer = 0;
    G2x_SetBlendAlpha_((void *) REG_BLDCNT_ADDR, 4, 8, 15, 3);
  }
  else
  {
    ((WifibattlematchViewWork *)w)->bg = 5;
    ((WifibattlematchViewWork *)w)->palette = 15;
    ((WifibattlematchViewWork *)w)->palSlot = 3;
    ((WifibattlematchViewWork *)w)->spritePalSlot = 7;
    ((WifibattlematchViewWork *)w)->layer = 1;
    layer = 6;
    G2x_SetBlendAlpha_((void *) REG_DB_BLDCNT_ADDR, 4, 8, 15, 3);
  }
  tmp = (WifiBattleMatchViewStatusInfo *) info;
  switch (*((u16 *) (info + 0xaa)))
  {
    case 0:
      BG_SYS_FillTileMap(layer, 0, 0, 32, 5, 1);
      BG_SYS_FillTileMap(layer, 0, 5, 32, 18, 3);
      BG_SYS_PushTile((u8) layer);
      break;

    case 1:
      BG_SYS_FillTileMap(layer, 0, 0, 32, 5, 1);
      BG_SYS_FillTileMap(layer, 0, 5, 32, 18, 7);
      BG_SYS_PushTile((u8) layer);
      break;

  }

  WIFIBATTLEMATCH_VIEW_SetupDateWindow((WifibattlematchViewWork *)w, a, tmp, b, c, d, e, f, heap);
  WIFIBATTLEMATCH_VIEW_CreatePokeActors((WifibattlematchViewWork *)w, owner, record, heap);
  info += 0x9c;
  WIFIBATTLEMATCH_VIEW_CreatePokeActor((unsigned char *)((u8 *) w), *((u32 *) info), (void *)owner, heap);
  pos.x = 0x120;
  pos.y = 0x6e;
  CLACT_AddActorSurfacePos((struct ClactActor *)(((WifibattlematchViewWork *)w)->objs[7]), (const struct ClactVec2 *)&pos, ((WifibattlematchViewWork *)w)->layer);
  WIFIBATTLEMATCH_VIEW_CreateActorFromTable(w, owner, table, heap);
  return w;
}

void WIFIBATTLEMATCH_VIEW_DeleteStatusWindow(void *p)
{
    *(unsigned short *)0x04001050 = 0;
    WIFIBATTLEMATCH_VIEW_DeleteActorFromTable(p);
    WIFIBATTLEMATCH_VIEW_DeletePokeActor(p);
    WIFIBATTLEMATCH_VIEW_DeletePokeActors(p);
    WIFIBATTLEMATCH_VIEW_DeleteWindow(p);
    GFL_HEAP_Free(p);
}

/*
 * note 2026-10-05 (wave D9r lane 131): removed the 3 dead first assignments
 * (`layer1=0x240;` before `layer1=0x234;`; `layer2=0x240;` before
 * `layer2=0x234;` and 1 more). Game code has no line table, so these were
 * stand-ins. The plain single assignment gives EXACT in --lang c99 and
 * --lang c: the output bytes do not change. Older text in this header that
 * asks for the double assignment is superseded.
 */
void WIFIBATTLEMATCH_VIEW_DrawStatusWindow(void *pArg, int mode, void *mgr, void *print, struct GfFont *font, u16 unused)
{
    char *p = pArg;
    int i;
    void *s;
    int x;
    int base,layer1,secondary,layer2;
    WifibattlematchViewPt pos;
    BMP_Clear(BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->wins[7]),0);
    i=0;
    WIFIBATTLEMATCH_VIEW_DeletePokeActors(p);
    base=0x240;
    WIFIBATTLEMATCH_VIEW_CreatePokeActors((WifibattlematchViewWork *)p,((WifibattlematchViewWork *)p)->owner,((WifibattlematchViewWork *)p)->record,((WifibattlematchViewWork *)p)->heap);
    x=32-BG_SYS_GetScrollX(((WifibattlematchViewWork *)p)->bg);
    layer1=0x234;
    layer2=0x234;
    secondary=0x1a8;
    base=0x16c;
    for(;i<6;i++) {
        void *o;
        char *q;
        pos.y=168;pos.x=x+i*32;
        q=(char *)((void **)p + i);
        o=((WifibattlematchViewWork *)q)->objs[0];
        if(o)CLACT_AddActorSurfacePos((struct ClactActor *)o, (const struct ClactVec2 *)&pos, ((WifibattlematchViewWork *)p)->layer);
        o=((WifibattlematchViewWork *)q)->objs[15];
        if(o) {
            pos.x+=12;pos.y+=8;
            CLACT_AddActorSurfacePos((struct ClactActor *)o, (const struct ClactVec2 *)&pos, ((WifibattlematchViewWork *)p)->layer);
        }
    }
    switch(mode) {
    case 0:
        for(i=0;i<6;i++) {
            char *q;
            void *o;
            q=(char *)((void **)p + i);
            o=((WifibattlematchViewWork *)q)->objs[15];
            if(o)CLACT_SetActorDrawEnable(o,1);
            o=((WifibattlematchViewWork *)q)->objs[0];
            if(o)CLACT_SetActorDrawEnable(o,1);
        }
        CLACT_SetActorDrawEnable(((WifibattlematchViewWork *)p)->objs[8],1);
        s=MSGDATA_AllocString(mgr,17);
        PRINTSYS_PrintQueColor(print,BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->slots[7].win),0,0,s,font,0x3c40);
        ((WifibattlematchViewWork *)p)->slots[7].shown=1;
        break;
    case 1:
        for(i=0;i<6;i++) {
            char *q;
            void *o;
            q=(char *)((void **)p + i);
            o=((WifibattlematchViewWork *)q)->objs[15];
            if(o)CLACT_SetActorDrawEnable(o,1);
            o=((WifibattlematchViewWork *)q)->objs[0];
            if(o)CLACT_SetActorDrawEnable(o,1);
        }
        CLACT_SetActorDrawEnable(((WifibattlematchViewWork *)p)->objs[8],0);
        s=MSGDATA_AllocString(mgr,18);
        PRINTSYS_PrintQueColor(print,BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->slots[7].win),0,0,s,font,0x3c40);
        ((WifibattlematchViewWork *)p)->slots[7].shown=1;
        break;
    case 2:
        for(i=0;i<6;i++) {
            char *q;
            void *o;
            q=(char *)((void **)p + i);
            o=((WifibattlematchViewWork *)q)->objs[15];
            if(o)CLACT_SetActorDrawEnable(o,0);
            o=((WifibattlematchViewWork *)q)->objs[0];
            if(o)CLACT_SetActorDrawEnable(o,0);
        }
        CLACT_SetActorDrawEnable(((WifibattlematchViewWork *)p)->objs[8],0);
        s=MSGDATA_AllocString(mgr,19);
        PRINTSYS_PrintQueColor(print,BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->slots[7].win),0,0,s,font,0x3c40);
        ((WifibattlematchViewWork *)p)->slots[7].shown=1;
        break;
    }
    STRBUF_Delete(s);
}

void *WIFIBATTLEMATCH_VIEW_CreateDateWindow(char *info, void *a, void *owner, void *table, struct GfFont *b, void *c, void *d, void *e, void *record, int mode, u16 heap)
{
  char *w;
  Layer layer;
  WifibattlematchViewPt pos;
  WifiBattleMatchViewTimeInfo *tmp;
  w = GFL_HEAP_Alloc(heap, sizeof(WifibattlematchViewWork), 0, d_021E8DBC, PM_SRC_LINE(0x354, 0x353));
  MI_CpuFill8(w, 0, sizeof(WifibattlematchViewWork));
  ((WifibattlematchViewWork *)w)->record = record;
  ((WifibattlematchViewWork *)w)->heap = heap;
  ((WifibattlematchViewWork *)w)->owner = owner;
  if (mode)
  {
    layer = 2;
    ((WifibattlematchViewWork *)w)->bg = 1;
    ((WifibattlematchViewWork *)w)->palette = 15;
    ((WifibattlematchViewWork *)w)->palSlot = 5;
    ((WifibattlematchViewWork *)w)->spritePalSlot = 9;
    ((WifibattlematchViewWork *)w)->layer = 0;
    G2x_SetBlendAlpha_((void *) REG_BLDCNT_ADDR, 4, 8, 15, 3);
  }
  else
  {
    ((WifibattlematchViewWork *)w)->bg = 5;
    ((WifibattlematchViewWork *)w)->palette = 15;
    ((WifibattlematchViewWork *)w)->palSlot = 3;
    ((WifibattlematchViewWork *)w)->spritePalSlot = 7;
    ((WifibattlematchViewWork *)w)->layer = 1;
    layer = 6;
    G2x_SetBlendAlpha_((void *) REG_DB_BLDCNT_ADDR, 4, 8, 15, 3);
  }
  tmp = (WifiBattleMatchViewTimeInfo *) info;
  switch (*((u16 *) (info + 0xa8)))
  {
    case 0:
      BG_SYS_FillTileMap(layer, 0, 0, 32, 5, 1);
      BG_SYS_FillTileMap(layer, 0, 5, 32, 18, 3);
      BG_SYS_PushTile((u8) layer);
      break;

    case 1:
      BG_SYS_FillTileMap(layer, 0, 0, 32, 5, 1);
      BG_SYS_FillTileMap(layer, 0, 5, 32, 18, 7);
      BG_SYS_PushTile((u8) layer);
      break;

  }

  WIFIBATTLEMATCH_VIEW_SetupTimeWindow((WifibattlematchViewWork *)w, tmp, a, b, c, d, e, heap);
  WIFIBATTLEMATCH_VIEW_CreatePokeActors((WifibattlematchViewWork *)w, owner, record, heap);
  info += 0x9c;
  WIFIBATTLEMATCH_VIEW_CreatePokeActor((unsigned char *)((u8 *) w), *((u32 *) info), (void *)owner, heap);
  pos.x = 0x120;
  pos.y = 0x6e;
  CLACT_AddActorSurfacePos((struct ClactActor *)(((WifibattlematchViewWork *)w)->objs[7]), (const struct ClactVec2 *)&pos, ((WifibattlematchViewWork *)w)->layer);
  WIFIBATTLEMATCH_VIEW_CreateActorFromTable(w, owner, table, heap);
  return w;
}

void WIFIBATTLEMATCH_VIEW_DeleteDateWindow(void *p)
{
    *(unsigned short *)0x04001050 = 0;
    WIFIBATTLEMATCH_VIEW_DeleteActorFromTable(p);
    WIFIBATTLEMATCH_VIEW_DeletePokeActor(p);
    WIFIBATTLEMATCH_VIEW_DeletePokeActors(p);
    WIFIBATTLEMATCH_VIEW_DeleteWindow(p);
    GFL_HEAP_Free(p);
}

void WIFIBATTLEMATCH_VIEW_DrawDateWindow(void *pArg, int mode, void *mgr, void *print, struct GfFont *font, u32 unused)
{
    char *p = pArg;
    int i;
    void *s;
    int x;
    int base,layer1,secondary,layer2;
    WifibattlematchViewPt pos;
    BMP_Clear(BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->wins[9]),0);
    i=0;
    WIFIBATTLEMATCH_VIEW_DeletePokeActors(p);
    base=0x240;
    WIFIBATTLEMATCH_VIEW_CreatePokeActors((WifibattlematchViewWork *)p,((WifibattlematchViewWork *)p)->owner,((WifibattlematchViewWork *)p)->record,((WifibattlematchViewWork *)p)->heap);
    x=32-BG_SYS_GetScrollX(((WifibattlematchViewWork *)p)->bg);
    layer1=0x234;
    layer2=0x234;
    secondary=0x1a8;
    base=0x16c;
    for(;i<6;i++) {
        void *o;
        char *q;
        pos.y=168;pos.x=x+i*32;
        q=(char *)((void **)p + i);
        o=((WifibattlematchViewWork *)q)->objs[0];
        if(o)CLACT_AddActorSurfacePos((struct ClactActor *)o, (const struct ClactVec2 *)&pos, ((WifibattlematchViewWork *)p)->layer);
        o=((WifibattlematchViewWork *)q)->objs[15];
        if(o) {
            pos.x+=12;pos.y+=8;
            CLACT_AddActorSurfacePos((struct ClactActor *)o, (const struct ClactVec2 *)&pos, ((WifibattlematchViewWork *)p)->layer);
        }
    }
    switch(mode) {
    case 0:
        for(i=0;i<6;i++) {
            char *q;
            void *o;
            q=(char *)((void **)p + i);
            o=((WifibattlematchViewWork *)q)->objs[15];
            if(o)CLACT_SetActorDrawEnable(o,1);
            o=((WifibattlematchViewWork *)q)->objs[0];
            if(o)CLACT_SetActorDrawEnable(o,1);
        }
        CLACT_SetActorDrawEnable(((WifibattlematchViewWork *)p)->objs[8],1);
        s=MSGDATA_AllocString(mgr,17);
        PRINTSYS_PrintQueColor(print,BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->slots[9].win),0,0,s,font,0x3c40);
        ((WifibattlematchViewWork *)p)->slots[9].shown=1;
        break;
    case 1:
        for(i=0;i<6;i++) {
            char *q;
            void *o;
            q=(char *)((void **)p + i);
            o=((WifibattlematchViewWork *)q)->objs[15];
            if(o)CLACT_SetActorDrawEnable(o,1);
            o=((WifibattlematchViewWork *)q)->objs[0];
            if(o)CLACT_SetActorDrawEnable(o,1);
        }
        CLACT_SetActorDrawEnable(((WifibattlematchViewWork *)p)->objs[8],0);
        s=MSGDATA_AllocString(mgr,18);
        PRINTSYS_PrintQueColor(print,BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->slots[9].win),0,0,s,font,0x3c40);
        ((WifibattlematchViewWork *)p)->slots[9].shown=1;
        break;
    case 2:
        for(i=0;i<6;i++) {
            char *q;
            void *o;
            q=(char *)((void **)p + i);
            o=((WifibattlematchViewWork *)q)->objs[15];
            if(o)CLACT_SetActorDrawEnable(o,0);
            o=((WifibattlematchViewWork *)q)->objs[0];
            if(o)CLACT_SetActorDrawEnable(o,0);
        }
        CLACT_SetActorDrawEnable(((WifibattlematchViewWork *)p)->objs[8],0);
        s=MSGDATA_AllocString(mgr,19);
        PRINTSYS_PrintQueColor(print,BMP_WIN_GetBmp(((WifibattlematchViewWork *)p)->slots[9].win),0,0,s,font,0x3c40);
        ((WifibattlematchViewWork *)p)->slots[9].shown=1;
        break;
    }
    STRBUF_Delete(s);
}

/*
 * Unlabelled ov177 thunk hidden in a word run: forwards to WIFIBATTLEMATCH_VIEW_UpdateWindow.
 * Matched to supply the `matched` witness for the pending ov176 caller
 * DIGITALCARDCHECK_DeleteAlt.
 */
int WIFIBATTLEMATCH_VIEW_UpdatePokeList(WifibattlematchViewWork *p, struct PrintQueue *mgr)
{
    return WIFIBATTLEMATCH_VIEW_UpdateWindow(p, mgr);
}

int WIFIBATTLEMATCH_VIEW_StepMainWindow(WifibattlematchViewWork *w)
{
    int ret;
    int level;
    int i;
    WifibattlematchViewPt cur, pos;
    if (BG_SYS_GetScrollX(w->bg) == 0)
        return 1;
    ret = 0;
    if (w->objCount == 0) {
        for (i = 0; i < 22; i++) {
            if (w->objs[i] != 0) {
                CLACT_GetActorSurfacePos(w->objs[i], (struct ClactVec2 *)&cur, (unsigned short)w->layer);
                w->baseX[i] = cur.x;
            }
        }
        GFL_USE_PlaySeDefaultVolume(0x63b);
    }
    level = (w->objCount << 8) / 20 - 0x100;
    for (i = 0; i < 22; i++) {
        if (w->objs[i] != 0) {
            CLACT_GetActorSurfacePos((struct ClactActor *)w->objs[i], (struct ClactVec2 *)&pos, (unsigned short)w->layer);
            pos.x = w->baseX[i] - (w->objCount << 8) / 20;
            CLACT_AddActorSurfacePos((struct ClactActor *)w->objs[i], (const struct ClactVec2 *)&pos, w->layer);
        }
    }
    if (w->objCount++ >= 20) {
        level = 0;
        w->objCount = 0;
        ret = 1;
    }
    BG_SYS_ChangeScroll((unsigned char)(w->bg + 1), (int)0, (int)level);
    BG_SYS_ChangeScroll((unsigned char)w->bg, (int)0, (int)level);
    return ret;
}

int WIFIBATTLEMATCH_VIEW_StepMainWindowIdle(WifibattlematchViewWork *w)
{
    int ret = 0;
    int level;
    int i;
    WifibattlematchViewPt cur, pos;
    if (w->objCount == 0) {
        for (i = 0; i < 22; i++) {
            if (w->objs[i] != 0) {
                CLACT_GetActorSurfacePos(w->objs[i], (struct ClactVec2 *)&cur, (unsigned short)w->layer);
                w->baseX[i] = cur.x;
            }
        }
        GFL_USE_PlaySeDefaultVolume(0x63b);
    }
    level = (w->objCount << 8) / 20;
    for (i = 0; i < 22; i++) {
        if (w->objs[i] != 0) {
            CLACT_GetActorSurfacePos((struct ClactActor *)w->objs[i], (struct ClactVec2 *)&pos, (unsigned short)w->layer);
            pos.x = w->baseX[i] - (w->objCount << 8) / 20;
            CLACT_AddActorSurfacePos((struct ClactActor *)w->objs[i], (const struct ClactVec2 *)&pos, w->layer);
        }
    }
    if (w->objCount++ >= 20) {
        level = 0x100;
        w->objCount = 0;
        ret = 1;
    }
    BG_SYS_ChangeScroll((unsigned char)(w->bg + 1), (int)0, (int)level);
    BG_SYS_ChangeScroll((unsigned char)w->bg, (int)0, (int)level);
    return ret;
}

void WIFIBATTLEMATCH_VIEW_SetupMainWindow(WifibattlematchViewWork *w, unsigned headerMsgId, const WifiBattleMatchViewMainInfo *info, void *myStatus, struct GfFont *font, void *printQue, void *msgData, void *wordSet, int highlight, u16 h)
{
    unsigned i;
    void *s1, *s2;
    int j;
    int draw;
    u16 color;
    w->count = 11;
    for (i = 0; i < w->count; i++) {
        void *win;
        w->wins[i] = (void *)BMP_WIN_Create(5, d_021E8D36[i].a, d_021E8D36[i].b, d_021E8D36[i].c, d_021E8D36[i].d, 0xf, 1);
        BMP_Clear(BMP_WIN_GetBmp(w->wins[i]), 0);
        win = w->wins[i];
        BMP_WIN_TransferChars(win);
        BMP_WIN_MakeScreen(win);
        BG_SYS_PushTile(BMP_WIN_GetBgLayer(win));
        if (w->wins[i] != 0) {
            w->slots[i].win = w->wins[i];
            w->slots[i].shown = 0;
        }
    }
    s1 = STRBUF_Create(0x80, h);
    s2 = STRBUF_Create(0x80, h);
    for (j = 0; j < 11; j++) {
        color = (highlight == 1) ? 0x3c40 : 0x440;
        draw = 1;
        switch (j) {
        case 0:
            MSGDATA_ReadString(msgData, headerMsgId, s2);
            color = 0x3c40;
            break;
        case 1:
            MSGDATA_ReadString(msgData, info->kind + 2, s2);
            color = 0x3c40;
            break;
        case 2:
            MSGDATA_ReadString(msgData, 7, s1);
            WORDSET_SetSlotMyStatus(wordSet, 0, myStatus);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            color = 0x3c40;
            break;
        case 3:
            if (headerMsgId)
                MSGDATA_ReadString(msgData, 8, s2);
            else
                draw = 0;
            break;
        case 4:
            if (headerMsgId) {
                MSGDATA_ReadString(msgData, 9, s1);
                WORDSET_SetSlotNumber(wordSet, 0, info->count, 4, 1, PM_LANG_HALF_WIDTH_DIGITS);
                WORDSET_CopyTaggedText(wordSet, s2, s1);
            } else {
                draw = 0;
            }
            break;
        case 5:
            MSGDATA_ReadString(msgData, 10, s2);
            break;
        case 6:
            MSGDATA_ReadString(msgData, 11, s1);
            WORDSET_SetSlotNumber(wordSet, 0, info->total, 6, 1, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            break;
        case 7:
            MSGDATA_ReadString(msgData, 12, s2);
            break;
        case 8:
            MSGDATA_ReadString(msgData, 13, s1);
            WORDSET_SetSlotNumber(wordSet, 0, info->a, 5, 1, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            break;
        case 9:
            MSGDATA_ReadString(msgData, 14, s2);
            break;
        case 10:
            MSGDATA_ReadString(msgData, 15, s1);
            WORDSET_SetSlotNumber(wordSet, 0, info->b, 5, 1, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            break;
        }
        if (draw) {
            PRINTSYS_PrintQueColor(printQue, BMP_WIN_GetBmp(w->slots[j].win), 0, 0, s2, (struct GfFont *)font, color);
            w->slots[j].shown = 1;
        }
    }
    STRBUF_Delete(s1);
    STRBUF_Delete(s2);
}

void WIFIBATTLEMATCH_VIEW_SetupDateWindow(WifibattlematchViewWork *w, unsigned drawTotal, const WifiBattleMatchViewStatusInfo *info, void *myStatus, struct GfFont *font, void *printQue, void *msgData, void *wordSet, u16 heap)
{
    unsigned i;
    void *s1, *s2;
    int j;
    int draw;
    u16 color;
    w->count = 8;
    for (i = 0; i < w->count; i++) {
        void *win;
        w->wins[i] = (void *)BMP_WIN_Create(w->bg, d_021E8CCE[i].a, d_021E8CCE[i].b, d_021E8CCE[i].c, d_021E8CCE[i].d, w->palette, 1);
        BMP_Clear(BMP_WIN_GetBmp(w->wins[i]), 0);
        win = w->wins[i];
        BMP_WIN_TransferChars(win);
        BMP_WIN_MakeScreen(win);
        BG_SYS_PushTile(BMP_WIN_GetBgLayer(win));
        if (w->wins[i] != 0) {
            w->slots[i].win = w->wins[i];
            w->slots[i].shown = 0;
        }
    }
    s1 = STRBUF_Create(0x80, heap);
    s2 = STRBUF_Create(0x80, heap);
    for (j = 0; j < 8; j++) {
        unsigned d1, d2;
        draw = 1;
        color = 0x440;
        switch (j) {
        case 0:
            STRBUF_SetString(s2, (const u16 *)info);
            color = 0x3c40;
            break;
        case 1:
            d1 = info->date1;
            d2 = info->date2;
            MSGDATA_ReadString(msgData, 0x10, s1);
            WORDSET_SetSlotNumber(wordSet, 0, (u16)((u8)(d1 >> 24) + 2000), 4, 0, PM_LANG_HALF_WIDTH_DIGITS);
            if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
                WORDSET_SetSlotMonth(wordSet, 1, (u8)(d1 >> 16));
            } else {
                WORDSET_SetSlotNumber(wordSet, 1, (u8)(d1 >> 16), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            }
            WORDSET_SetSlotNumber(wordSet, 2, (u8)(d1 >> 8), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_SetSlotNumber(wordSet, 3, (u16)((u8)(d2 >> 24) + 2000), 4, 0, PM_LANG_HALF_WIDTH_DIGITS);
            if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
                WORDSET_SetSlotMonth(wordSet, 4, (u8)(d2 >> 16));
            } else {
                WORDSET_SetSlotNumber(wordSet, 4, (u8)(d2 >> 16), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            }
            WORDSET_SetSlotNumber(wordSet, 5, (u8)(d2 >> 8), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            color = 0x3c40;
            break;
        case 2:
            MYSTATUS_NameToStrbuf(myStatus, s2);
            color = 0x3c40;
            break;
        case 3:
            MSGDATA_ReadString(msgData, 8, s2);
            break;
        case 4:
            MSGDATA_ReadString(msgData, 9, s1);
            WORDSET_SetSlotNumber(wordSet, 0, info->statA0, 4, 1, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            break;
        case 5:
            MSGDATA_ReadString(msgData, 10, s2);
            break;
        case 6:
            if (drawTotal) {
                WIFIBATTLEMATCH_VIEW_DrawTaggedText(&w->slots[j], printQue, font, info->statTotal.total, info->statA8, heap);
                draw = 0;
            } else {
                MSGDATA_ReadString(msgData, 11, s1);
                WORDSET_SetSlotNumber(wordSet, 0, info->statTotal.total, 6, 1, PM_LANG_HALF_WIDTH_DIGITS);
                WORDSET_CopyTaggedText(wordSet, s2, s1);
            }
            break;
        case 7:
            MSGDATA_ReadString(msgData, 0x11, s2);
            color = 0x3c40;
            break;
        }
        if (draw) {
            PRINTSYS_PrintQueColor(printQue, BMP_WIN_GetBmp(w->slots[j].win), 0, 0, s2, (struct GfFont *)font, color);
            w->slots[j].shown = 1;
        }
    }
    STRBUF_Delete(s1);
    STRBUF_Delete(s2);
}

void WIFIBATTLEMATCH_VIEW_SetupTimeWindow(WifibattlematchViewWork *w, const WifiBattleMatchViewTimeInfo *info, void *myStatus, struct GfFont *font, void *printQue, void *msgData, void *wordSet, u16 heap)
{
    unsigned i;
    void *s1, *s2;
    int j;
    int draw;
    u16 color;
    w->count = 10;
    for (i = 0; i < w->count; i++) {
        void *win;
        w->wins[i] = (void *)BMP_WIN_Create(w->bg, d_021E8D0E[i].a, d_021E8D0E[i].b, d_021E8D0E[i].c, d_021E8D0E[i].d, w->palette, 1);
        BMP_Clear(BMP_WIN_GetBmp(w->wins[i]), 0);
        win = w->wins[i];
        BMP_WIN_TransferChars(win);
        BMP_WIN_MakeScreen(win);
        BG_SYS_PushTile(BMP_WIN_GetBgLayer(win));
        if (w->wins[i] != 0) {
            w->slots[i].win = w->wins[i];
            w->slots[i].shown = 0;
        }
    }
    s1 = STRBUF_Create(0x80, heap);
    s2 = STRBUF_Create(0x80, heap);
    for (j = 0; j < 10; j++) {
        unsigned d1, d2;
        draw = 1;
        color = 0x440;
        switch (j) {
        case 0:
            STRBUF_SetString(s2, (const u16 *)info);
            color = 0x3c40;
            break;
        case 1:
            d1 = info->date1;
            d2 = info->date2;
            MSGDATA_ReadString(msgData, 0x10, s1);
            WORDSET_SetSlotNumber(wordSet, 0, (u16)((u8)(d1 >> 24) + 2000), 4, 0, PM_LANG_HALF_WIDTH_DIGITS);
            if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
                WORDSET_SetSlotMonth(wordSet, 1, (u8)(d1 >> 16));
            } else {
                WORDSET_SetSlotNumber(wordSet, 1, (u8)(d1 >> 16), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            }
            WORDSET_SetSlotNumber(wordSet, 2, (u8)(d1 >> 8), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_SetSlotNumber(wordSet, 3, (u16)((u8)(d2 >> 24) + 2000), 4, 0, PM_LANG_HALF_WIDTH_DIGITS);
            if (PM_LANGUAGE_IS(LANGUAGE_ENGLISH)) {
                WORDSET_SetSlotMonth(wordSet, 4, (u8)(d2 >> 16));
            } else {
                WORDSET_SetSlotNumber(wordSet, 4, (u8)(d2 >> 16), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            }
            WORDSET_SetSlotNumber(wordSet, 5, (u8)(d2 >> 8), 2, 0, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            color = 0x3c40;
            break;
        case 2:
            MYSTATUS_NameToStrbuf(myStatus, s2);
            color = 0x3c40;
            break;
        case 3:
            MSGDATA_ReadString(msgData, 12, s2);
            break;
        case 4:
            MSGDATA_ReadString(msgData, 13, s1);
            WORDSET_SetSlotNumber(wordSet, 0, info->statA0, 5, 1, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            break;
        case 5:
            MSGDATA_ReadString(msgData, 14, s2);
            break;
        case 6:
            MSGDATA_ReadString(msgData, 15, s1);
            WORDSET_SetSlotNumber(wordSet, 0, info->statA2, 5, 1, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(wordSet, s2, s1);
            break;
        case 7:
            MSGDATA_ReadString(msgData, 10, s2);
            break;
        case 8:
            WIFIBATTLEMATCH_VIEW_DrawTaggedText(&w->slots[j], printQue, font, info->statTotal.h.a4, info->statTotal.h.a6, heap);
            draw = 0;
            break;
        case 9:
            MSGDATA_ReadString(msgData, 0x11, s2);
            color = 0x3c40;
            break;
        }
        if (draw) {
            PRINTSYS_PrintQueColor(printQue, BMP_WIN_GetBmp(w->slots[j].win), 0, 0, s2, (struct GfFont *)font, color);
            w->slots[j].shown = 1;
        }
    }
    STRBUF_Delete(s1);
    STRBUF_Delete(s2);
}

/*
 * lever: signed inner index cast keeps cleanup address apart from unsigned polling address.
 */
#ifdef __MWERKS__
int WIFIBATTLEMATCH_VIEW_UpdateWindow(WifibattlematchViewWork *pArg, struct PrintQueue *mgr)
{
    unsigned char *p = (unsigned char *)pArg;
    unsigned i;
    int result = 1;
    for (i = 0; i < ((WifibattlematchViewWork *)p)->count; i++) {
        if (*(void **)(p + i * 4 + 4)) {
            unsigned char *e = p + i * 8;
            if (e[0x80] != 0) {
                if (PRINTSYS_QUE_IsExistTarget(mgr, BMP_WIN_GetBmp(((WifibattlematchViewWork *)e)->slots[0].win)) == 0) {
                    BMP_WIN_TransferChars(*(void **)((uptr)p + (int)i * 8 + 0x7c));
                    *(unsigned char *)((uptr)p + (int)i * 8 + 0x80) = 0;
                }
            }
            result &= e[0x80] == 0;
        }
    }
    return result;
}
#else
int WIFIBATTLEMATCH_VIEW_UpdateWindow(WifibattlematchViewWork *pArg, struct PrintQueue *mgr)
{
    unsigned i;
    int result = 1;
    for (i = 0; i < pArg->count; i++) {
        if (pArg->wins[i]) {
            WifibattlematchViewSlot *e = &pArg->slots[i];
            if (e->shown != 0) {
                if (PRINTSYS_QUE_IsExistTarget(mgr, BMP_WIN_GetBmp(e->win)) == 0) {
                    BMP_WIN_TransferChars(e->win);
                    e->shown = 0;
                }
            }
            result &= e->shown == 0;
        }
    }
    return result;
}
#endif

void WIFIBATTLEMATCH_VIEW_DeleteWindow(WifibattlematchViewWork *p)
{
    unsigned i;
    for (i = 0; i < p->count; i++) {
        if (p->wins[i] != 0)
            BMP_WIN_Delete(p->wins[i]);
    }
}

void WIFIBATTLEMATCH_VIEW_CreatePokeActors(WifibattlematchViewWork *w, void *owner, void *rec, u16 heap)
{
    u8 form;
    u8 shown;
    void *h;
    u16 species;
    u8 gender;
    int i;
    WifibattlematchViewRequest req, sub;
    h = ARC_TOOL_CreateHandle(7, heap);
    w->pal = CLACT_RegisterPaletteCompressed(h, POKE_TOOL_GetIconPaletteArcId(), w->layer, (u16)(w->palSlot << 5), (heap & 0x7fff) | 0x8000);
    w->cell = CLACT_RegisterCellAnim(h, POKE_TOOL_GetIconCellArcId(), POKE_TOOL_GetIconCellEntryId(), heap);
    for (i = 0; i < 6; i++) {
        species = REGULATION_Party_GetValue(rec, 0, i);
        form = REGULATION_Party_GetValue(rec, 1, i);
        gender = REGULATION_Party_GetValue(rec, 3, i);
        w->chr[i] = CLACT_RegisterCharacter(h, POKE_TOOL_CalcGraphicIndex((u16)(species != 0 ? species : 1), form, gender, 0), 0, w->layer, (heap & 0x7fff) | 0x8000);
    }
    ARC_TOOL_DeleteHandle(h);
    h = ARC_TOOL_CreateHandle(APP_ICON_GetArchiveId(), heap);
    w->pal2 = CLACT_RegisterPaletteEx(h, APP_ICON_GetItemCellFileId(), w->layer, (u16)((w->palSlot + 3) << 5), (u32)0, (u32)1, (heap & 0x7fff) | 0x8000);
    w->chr2 = CLACT_RegisterCharacter(h, APP_ICON_GetItemPaletteFileId(), 0, w->layer, (heap & 0x7fff) | 0x8000);
    w->cell2 = CLACT_RegisterCellAnim(h, APP_ICON_GetItemAnimFileId(2), APP_ICON_GetItemFrameFileId(2), heap);
    ARC_TOOL_DeleteHandle(h);
    MI_CpuFill8(&req, 0, 8);
    req.y = 0xa8;
    req.id = 1;
    req.flag = 1;
    req.a = 1;
    for (i = 0; i < 6; i++) {
        species = REGULATION_Party_GetValue(rec, 0, i);
        form = REGULATION_Party_GetValue(rec, 1, i);
        gender = REGULATION_Party_GetValue(rec, 3, i);
        shown = REGULATION_Party_GetValue((struct RegulationParty *)rec, 2, i);
        if (species != 0) {
            req.x = (i << 5) + 0x120;
            w->objs[i] = CLACT_CreateActor((struct Unit *)owner, w->chr[i], w->pal, w->cell, (const struct ActorInitParam *)&req, w->layer, heap);
            CLACT_SetActorPaletteOffset(w->objs[i], POKE_TOOL_CalcIconPalette(species, form, gender, 0), 0);
            if (shown != 0) {
                sub = req;
                sub.x += 12;
                sub.y += 8;
                sub.a = 0;
                sub.id = 0;
                w->objs[i + 15] = CLACT_CreateActor((struct Unit *)owner, w->chr2, w->pal2, w->cell2, (const struct ActorInitParam *)&sub, w->layer, heap);
            } else {
                w->objs[i + 15] = 0;
            }
        } else {
            w->objs[i] = 0;
            w->objs[i + 15] = 0;
        }
    }
}

void WIFIBATTLEMATCH_VIEW_DeletePokeActors(char *p)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (((WifibattlematchViewWork *)((void **)p + i))->objs[0]) {
            CLACT_DeleteActor(((WifibattlematchViewWork *)((void **)p + i))->objs[0]);
            ((WifibattlematchViewWork *)((void **)p + i))->objs[0] = 0;
        }
        if (((WifibattlematchViewWork *)((void **)p + i))->objs[15]) {
            CLACT_DeleteActor(((WifibattlematchViewWork *)((void **)p + i))->objs[15]);
            ((WifibattlematchViewWork *)((void **)p + i))->objs[15] = 0;
        }
    }
    for (i = 0; i < 6; i++)
        CLACT_ReleaseCharacter(((WifibattlematchViewWork *)((u32 *)p + i))->chr[0]);
    CLACT_ReleaseCellAnim(*(unsigned *)&((WifibattlematchViewWork *)p)->cell);
    CLACT_ReleasePalette(*(unsigned *)&((WifibattlematchViewWork *)p)->pal);
    CLACT_ReleaseCharacter(*(unsigned *)&((WifibattlematchViewWork *)p)->chr2);
    CLACT_ReleasePalette(*(unsigned *)&((WifibattlematchViewWork *)p)->pal2);
    CLACT_ReleaseCellAnim(*(unsigned *)&((WifibattlematchViewWork *)p)->cell2);
}

/*
 * lever: full flag byte times 32 narrowed by fourth callee parameter; no three-bit mask.
 */
void WIFIBATTLEMATCH_VIEW_CreatePokeActor(unsigned char *p, unsigned idx, void *owner, u16 heap)
{
    void *handle;
    WifibattlematchViewRequest req;
    handle = ARC_TOOL_CreateHandle(0x20, heap);
    ((WifibattlematchViewWork *)p)->actorPal = CLACT_RegisterPaletteEx(handle, 0, ((WifibattlematchViewWork *)p)->layer, p[0x233] * 32, d_021E8CBE[idx], 1, heap);
    ((WifibattlematchViewWork *)p)->actorChr = CLACT_RegisterCharacter(handle, idx + 0x31, 0, ((WifibattlematchViewWork *)p)->layer, heap);
    ((WifibattlematchViewWork *)p)->actorCell = CLACT_RegisterCellAnim(handle, 0x41, 0x42, heap);
    ARC_TOOL_DeleteHandle(handle);
    MI_CpuFill8(&req, 0, 8);
    req.y = 0;
    req.x = 0;
    req.flag = 1;
    ((WifibattlematchViewWork *)p)->objs[7] = CLACT_CreateActor((struct Unit *)owner, ((WifibattlematchViewWork *)p)->actorChr, ((WifibattlematchViewWork *)p)->actorPal, ((WifibattlematchViewWork *)p)->actorCell, (const struct ActorInitParam *)&req, ((WifibattlematchViewWork *)p)->layer, heap);
    CLACT_SetActorPaletteOffset(((WifibattlematchViewWork *)p)->objs[7], 0, 1);
}

void WIFIBATTLEMATCH_VIEW_DeletePokeActor(char *p)
{
    CLACT_DeleteActor(((WifibattlematchViewWork *)p)->objs[7]);
    CLACT_ReleaseCharacter((u32)(((WifibattlematchViewWork *)p)->actorChr));
    CLACT_ReleaseCellAnim((u32)(((WifibattlematchViewWork *)p)->actorCell));
    CLACT_ReleasePalette((u32)(((WifibattlematchViewWork *)p)->actorPal));
}

void WIFIBATTLEMATCH_VIEW_CreateActorFromTable(char *p, void *owner, void *table, u16 heap)
{
    WifibattlematchViewRequest req;
    unsigned v, a, b, c;
    MI_CpuFill8(&req, 0, 8);
    req.x = 0x118;
    req.y = 0x98;
    req.id = 7;
    req.flag = 1;
    v = ((WifibattlematchViewWork *)p)->layer;
    a = WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)table, v + 2);
    b = WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)table, ((WifibattlematchViewWork *)p)->layer);
    c = WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)table, v + 4);
    ((WifibattlematchViewWork *)p)->objs[8] = CLACT_CreateActor((struct Unit *)owner, a, b, c, (const struct ActorInitParam *)&req, v, heap);
}

void WIFIBATTLEMATCH_VIEW_DeleteActorFromTable(int *p)
{
    CLACT_DeleteActor((struct ClactActor *)(((WifibattlematchViewWork *)p)->objs[8]));
}

void WIFIBATTLEMATCH_VIEW_CreateActorFromInfo(char *p, const WifiBattleMatchViewMainInfo *desc, void *owner, void *table, u16 heap)
{
    unsigned n, i, a, b, c;
    WifibattlematchViewRequest req;
    n = WIFIBATTLEMATCH_VIEW_GetEntryValue(desc->total, desc->a, desc->b);
    MI_CpuFill8(&req, 0, 8);
    req.x = 0x100;
    req.y = 0x10;
    for (i = 0; i < n; i++) {
        req.x += 0x10;
        req.id = i + 2;
        a = WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)table, 3);
        b = WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)table, 1);
        c = WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)table, 5);
        ((WifibattlematchViewWork *)((void **)p + i))->objs[9] = CLACT_CreateActor((struct Unit *)owner, a, b, c, (const struct ActorInitParam *)&req, 1, heap);
    }
}

void WIFIBATTLEMATCH_VIEW_DeleteActorFromInfo(char *p)
{
    int i;
    for (i = 9; i < 14; i++) {
        if (((WifibattlematchViewWork *)((void **)p + i))->objs[0] != 0) {
            CLACT_DeleteActor(((WifibattlematchViewWork *)((void **)p + i))->objs[0]);
            ((WifibattlematchViewWork *)((void **)p + i))->objs[0] = 0;
        }
    }
}

WifiBattleMatchViewRecordWork *WIFIBATTLEMATCH_VIEW_CreateRecordWindow(const WifiBattleMatchViewRecord *rec, void *clunit, void *table, void *font, void *printQue, void *msgData, void *wordSet, u32 mode, u32 owner, int style, u16 heap)
{
    WifiBattleMatchViewRecordWork *w;
    u32 kind;
    int alt;
    w = GFL_HEAP_Alloc(heap, sizeof(*w), 0, d_021E8DBC, PM_SRC_LINE(0x952, 0x941));
    MI_CpuFill8(w, 0, sizeof(*w));
    w->owner = owner;
    w->mode = mode;
    w->menu = PMS_DRAW_Create(clunit, 0, printQue, font, 5, 1, heap);
    PMS_DRAW_SetFollowBgScroll(w->menu, 1);
    PMS_DRAW_SetNullColorPalette(w->menu, 0);
    kind = WIFIBATTLEMATCH_VIEW_GetEntryValue(rec->total, rec->score, rec->losses);
    alt = 0;
    if (mode - 2 <= 1)
        alt = kind == 5;
    WIFIBATTLEMATCH_VIEW_SetupRecordWindow(w, rec, font, printQue, msgData, wordSet, alt, heap);
    WIFIBATTLEMATCH_VIEW_CreateRecordActor((char *)w, MYSTATUS_GetTrainerView((const struct MyStatus *)rec), clunit, heap);
    ARC_UTIL_UploadBgPaletteFromArchive(0x85, 9, 2, 0, 0, 0, (heap & 0x7fff) | 0x8000);
    switch (mode) {
    case 2:
    case 3:
        WIFIBATTLEMATCH_VIEW_CreateRecordActorFromRec((char *)w, rec, clunit, table, heap);
        BG_SYS_FillTileMap(2, 0, 0, 0x20, 2, 1);
        BG_SYS_FillTileMap(2, 0, 3, 0x20, 0x20, kind + 3);
        BG_SYS_FillTileMap(2, 0, 3, 1, 2, 1);
        BG_SYS_FillTileMap(2, 0x1f, 3, 1, 2, 1);
        break;
    case 0:
    case 1:
        BG_SYS_DrawTileEx(2, 0, 0, 0x20, 2, (void *)(BG_SYS_GetBuf(2)), 0, 0x18, 0x20, 0x20);
        switch (style) {
        case 0:
            BG_SYS_FillTileMap(2, 0, 0, 0x20, 2, 1);
            BG_SYS_FillTileMap(2, 0, 3, 0x20, 0x20, 3);
            BG_SYS_FillTileMap(2, 0, 3, 1, 2, 1);
            BG_SYS_FillTileMap(2, 0x1f, 3, 1, 2, 1);
            break;
        case 1:
            BG_SYS_FillTileMap(2, 0, 0, 0x20, 2, 1);
            BG_SYS_FillTileMap(2, 0, 3, 0x20, 0x20, 7);
            BG_SYS_FillTileMap(2, 0, 3, 1, 2, 1);
            BG_SYS_FillTileMap(2, 0x1f, 3, 1, 2, 1);
            break;
        }
        break;
    }
    BG_SYS_PushTile(2);
    BG_SYS_ChangeScrollImmediate(2, 0, ~0xff);
    BG_SYS_ChangeScrollImmediate(1, 0, ~0xff);
    G2x_SetBlendAlpha_((void *)REG_BLDCNT_ADDR, 4, 8, 0xf, 3);
    return w;
}

/*
 * volatile: 0x021E7718 writes hardware 0x04000050
 */
void WIFIBATTLEMATCH_VIEW_DeleteRecordWindow(char *p)
{
    *(volatile unsigned short *)0x04000050 = 0;
    switch (((WifiBattleMatchViewRecordWork *)p)->mode) {
    case 0: case 1: break;
    case 2: case 3: WIFIBATTLEMATCH_VIEW_DeleteRecordActorObj((WifiBattleMatchViewRecordWork *)p); break;
    }
    WIFIBATTLEMATCH_VIEW_DeleteRecordActor(p);
    WIFIBATTLEMATCH_VIEW_DeleteRecordWin((WifiBattleMatchViewRecordWork *)p);
    PMS_DRAW_Delete(((WifiBattleMatchViewRecordWork *)p)->menu);
    BG_SYS_ChangeScrollImmediate(2, 0, -256);
    BG_SYS_ChangeScrollImmediate(1, 0, -256);
    GFL_HEAP_Free(p);
}

int WIFIBATTLEMATCH_VIEW_UpdateRecordWindow(void *p, void *mgr)
{
    return WIFIBATTLEMATCH_VIEW_UpdateRecordWindowInner(p, mgr);
}

int WIFIBATTLEMATCH_VIEW_StepRecordWindow(WifiBattleMatchViewRecordWork *p)
{
    int done;
    int shift;
    WifibattlematchViewPt pos[2];
    int i;
    done = 0;
    if (p->count == 0) {
        if (p->recordActor != 0) {
            CLACT_GetActorSurfacePos(p->recordActor, (struct ClactVec2 *)&pos[1], done);
            p->base = pos[1].x;
        }
        for (i = 0; i < 5; i++) {
            if (p->obj[i] != 0) {
                CLACT_GetActorSurfacePos(p->obj[i], (struct ClactVec2 *)&pos[1], 0);
                p->objBase[i] = pos[1].x;
            }
        }
        GFL_USE_PlaySeDefaultVolume(0x63B);
    }
    shift = (p->count << 8) / 20 - 0x100;
    if (p->recordActor != 0) {
        CLACT_GetActorSurfacePos((struct ClactActor *)p->recordActor, (struct ClactVec2 *)&pos[0], 0);
        pos[0].x = p->base - (p->count << 8) / 20;
        CLACT_AddActorSurfacePos((struct ClactActor *)p->recordActor, (const struct ClactVec2 *)&pos[0], 0);
    }
    for (i = 0; i < 5; i++) {
        if (p->obj[i] != 0) {
            CLACT_GetActorSurfacePos((struct ClactActor *)p->obj[i], (struct ClactVec2 *)&pos[0], 0);
            pos[0].x = p->objBase[i] - (p->count << 8) / 20;
            CLACT_AddActorSurfacePos((struct ClactActor *)p->obj[i], (const struct ClactVec2 *)&pos[0], 0);
        }
    }
    if (p->count++ >= 20) {
        shift = 0;
        p->count = 0;
        done = 1;
    }
    BG_SYS_ChangeScroll(2, 0, shift);
    BG_SYS_ChangeScroll(1, 0, shift);
    return done;
}

void WIFIBATTLEMATCH_VIEW_SetupRecordWindow(WifiBattleMatchViewRecordWork *p, const WifiBattleMatchViewRecord *data, struct GfFont *font, void *print, void *msg, void *fmt, int alt, u16 heap)
{
    void *str;
    void *buf;
    int j;
    u16 color;
    int draw;
    void *win;
    int i;
    for (i = 0; i < 8; i++) {
        p->win[i] = (void *)BMP_WIN_Create(1, d_021E8CEE[i].bg, d_021E8CEE[i].x, d_021E8CEE[i].y, d_021E8CEE[i].w, 15, 1);
        BMP_Clear(BMP_WIN_GetBmp(p->win[i]), 0);
        win = p->win[i];
        BMP_WIN_TransferChars(win);
        BMP_WIN_MakeScreen(win);
        BG_SYS_PushTile(BMP_WIN_GetBgLayer(win));
        if (i != 7) {
            p->ent[i].win = p->win[i];
            p->ent[i].shown = 0;
        }
    }
    buf = STRBUF_Create(0x80, heap);
    str = STRBUF_Create(0x80, heap);
    for (j = 0; j < 8; j++) {
        color = alt == 1 ? 0x3C40 : 0x440;
        draw = 1;
        switch (j) {
        case 0:
            STRBUF_SetString(str, MYSTATUS_GetName((struct MyStatus *)data));
            color = 0x3C40;
            break;
        case 1:
            if (p->mode == 3) {
                MSGDATA_ReadString(msg, 12, str);
                color = 0x3C40;
            } else if (p->owner != 0) {
                MSGDATA_ReadString(msg, 8, str);
                color = 0x3C40;
            } else {
                draw = 0;
            }
            break;
        case 2:
            if (p->mode == 3) {
                MSGDATA_ReadString(msg, 13, buf);
                WORDSET_SetSlotNumber(fmt, 0, data->score, 5, 1, PM_LANG_HALF_WIDTH_DIGITS);
                WORDSET_CopyTaggedText(fmt, str, buf);
                color = 0x3C40;
            } else if (p->owner != 0) {
                MSGDATA_ReadString(msg, 9, buf);
                WORDSET_SetSlotNumber(fmt, 0, data->count, 4, 1, PM_LANG_HALF_WIDTH_DIGITS);
                WORDSET_CopyTaggedText(fmt, str, buf);
                color = 0x3C40;
            } else {
                draw = 0;
            }
            break;
        case 3:
            MSGDATA_ReadString(msg, 20, str);
            color = 0x3C40;
            break;
        case 4:
            MSGDATA_ReadString(msg, 22, buf);
            WORDSET_SetSlotFromMsgE7(fmt, 0, MYSTATUS_GetNation((const struct MyStatus *)data));
            WORDSET_CopyTaggedText(fmt, str, buf);
            break;
        case 5:
            MSGDATA_ReadString(msg, 23, buf);
            WORDSET_SetSlotFromKeyedMessage(fmt, 0, MYSTATUS_GetNation((const struct MyStatus *)data), MYSTATUS_GetArea((const struct MyStatus *)data));
            WORDSET_CopyTaggedText(fmt, str, buf);
            break;
        case 6:
            MSGDATA_ReadString(msg, 21, str);
            color = 0x3C40;
            break;
        case 7:
            PMS_DRAW_SetPrintColor(p->menu, color);
            PMS_DRAW_Print(p->menu, p->win[j], (struct BeaconDetailGraQuad *)data->name, 0);
            draw = 0;
            break;
        }
        if (draw) {
            PRINTSYS_PrintQueColor(print, BMP_WIN_GetBmp(p->ent[j].win), 0, 0, str, (struct GfFont *)font, color);
            p->ent[j].shown = 1;
        }
    }
    STRBUF_Delete(buf);
    STRBUF_Delete(str);
}

#ifdef __MWERKS__
static inline int poll_entry(unsigned char *e, void *mgr)
{
    if (e[0x28] != 0) {
        if (PRINTSYS_QUE_IsExistTarget(mgr, BMP_WIN_GetBmp(((WifiBattleMatchViewRecordWork *)e)->ent[0].win)) == 0) {
            BMP_WIN_TransferChars(((WifiBattleMatchViewRecordWork *)e)->ent[0].win);
            e[0x28] = 0;
        }
    }
    return e[0x28] == 0;
}
#else
static inline int poll_entry(unsigned char *e, void *mgr)
{
    WifibattlematchViewSlot *ent = (WifibattlematchViewSlot *)e;

    if (ent->shown != 0) {
        if (PRINTSYS_QUE_IsExistTarget(mgr, BMP_WIN_GetBmp(ent->win)) == 0) {
            BMP_WIN_TransferChars(ent->win);
            ent->shown = 0;
        }
    }
    return ent->shown == 0;
}
#endif

/*
 * lever: repeat result accumulation in each branch; hoisting through done changes cross-jump and allocation.
 */
int WIFIBATTLEMATCH_VIEW_UpdateRecordWindowInner(unsigned char *p, void *mgr)
{
    int i;
    unsigned result = 1;
    for (i = 0; i < 8; i++) {
        unsigned done;
        if (i != 7) {
#ifdef __MWERKS__
            result &= poll_entry(p + i * 8, mgr);
#else
            result &= poll_entry((unsigned char *)&((WifiBattleMatchViewRecordWork *)p)->ent[i], mgr);
#endif
        } else {
            PMS_DRAW_Main(((WifiBattleMatchViewRecordWork *)p)->menu);
            result &= PMS_DRAW_IsPrintEnd(((WifiBattleMatchViewRecordWork *)p)->menu);
        }
    }
    return result;
}

void WIFIBATTLEMATCH_VIEW_DeleteRecordWin(WifiBattleMatchViewRecordWork *p)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (p->win[i] != 0) {
            BMP_WIN_ClearScreen(p->win[i]);
            BMP_WIN_Delete(p->win[i]);
        }
    }
}

void WIFIBATTLEMATCH_VIEW_CreateRecordActor(char *p, unsigned idx, void *owner, u16 heap)
{
    void *handle;
    WifibattlematchViewRequest req;
    handle = ARC_TOOL_CreateHandle(0x20, heap);
    ((WifiBattleMatchViewRecordWork *)p)->recPal = CLACT_RegisterPaletteEx(handle, 0, 0, 0x140, d_021E8CBE[idx], 1, heap);
    ((WifiBattleMatchViewRecordWork *)p)->recChr = CLACT_RegisterCharacter(handle, idx + 0x31, 0, 0, heap);
    ((WifiBattleMatchViewRecordWork *)p)->recCell = CLACT_RegisterCellAnim(handle, 0x41, 0x42, heap);
    ARC_TOOL_DeleteHandle(handle);
    MI_CpuFill8((void *)&req, 0, 8);
    req.x = 0x120;
    req.y = 0x2c;
    ((WifiBattleMatchViewRecordWork *)p)->recordActor = CLACT_CreateActor((struct Unit *)owner, ((WifiBattleMatchViewRecordWork *)p)->recChr, ((WifiBattleMatchViewRecordWork *)p)->recPal, ((WifiBattleMatchViewRecordWork *)p)->recCell, (const struct ActorInitParam *)&req, 0, heap);
    CLACT_SetActorPaletteOffset(((WifiBattleMatchViewRecordWork *)p)->recordActor, 0, 1);
}

void WIFIBATTLEMATCH_VIEW_DeleteRecordActor(char *p)
{
    CLACT_DeleteActor(((WifiBattleMatchViewRecordWork *)p)->recordActor);
    CLACT_ReleaseCharacter(((WifiBattleMatchViewRecordWork *)p)->recChr);
    CLACT_ReleaseCellAnim(((WifiBattleMatchViewRecordWork *)p)->recCell);
    CLACT_ReleasePalette(((WifiBattleMatchViewRecordWork *)p)->recPal);
}

void WIFIBATTLEMATCH_VIEW_CreateRecordActorFromRec(char *p, const WifiBattleMatchViewRecord *q, void *x, void *data, u16 heap)
{
 unsigned i,n;
 WifibattlematchViewRequest b;
 n=WIFIBATTLEMATCH_VIEW_GetEntryValue(q->total, q->score, q->losses);
 MI_CpuFill8(&b,0,8);
 b.x=0x100;b.y=0x10;
 for(i=0;i<n;i++) {
 int a,c,d;
 b.x+=0x10;b.id=i+2;
 a=WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)data,2);c=WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)data,0);d=WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)data,4);
 ((WifiBattleMatchViewPartyWork *)((void **)p + i))->win[0]=CLACT_CreateActor((struct Unit *)x,a,c,d,(const struct ActorInitParam *)&b,0,heap);
 }
}

void WIFIBATTLEMATCH_VIEW_DeleteRecordActorObj(WifiBattleMatchViewRecordWork *p)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (p->obj[i] != 0) {
            CLACT_DeleteActor(p->obj[i]);
            p->obj[i] = 0;
        }
    }
}

unsigned WIFIBATTLEMATCH_VIEW_GetEntryValue(u32 total, unsigned wins, unsigned losses)
{
    if (wins >= 1000) {
        return 5;
    }
    if (wins >= 500) {
        return 4;
    }
    if (wins >= 200) {
        return 3;
    }
    if (wins >= 100) {
        return 2;
    }
    if (wins >= 50) {
        return 1;
    }
    return 0;
}

void **WIFIBATTLEMATCH_VIEW_CreateActorArray(void *owner, void *src, u16 heap)
{
    void **objs;
    WifibattlematchViewRequest req;
    objs = GFL_HEAP_Alloc(heap, 2 * sizeof(*objs), 0, d_021E8DBC, PM_SRC_LINE(0xBEF, 0xBDE));
    MI_CpuFill8(objs, 0, 2 * sizeof(*objs));
    MI_CpuFill8(&req, 0, 8);
    req.x = 0x80;
    req.y = 0x60;
    req.id = 1;
    req.a = 1;
    req.flag = 1;
    objs[0] = CLACT_CreateActor((struct Unit *)owner, WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)src, 2), WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)src, 0), WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)src, 4), (const struct ActorInitParam *)((const WifibattlematchViewRequest *)&req), 0, heap);
    CLACT_SetActorAutoAnim(objs[0], 1);
    req.id = 0;
    req.a = 0;
    req.flag = 1;
    objs[1] = CLACT_CreateActor((struct Unit *)owner, WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)src, 2), WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)src, 0), WIFIBATTLEMATCH_VIEW_GetFrameIndex((int *)src, 4), (const struct ActorInitParam *)((const WifibattlematchViewRequest *)&req), 0, heap);
    CLACT_SetActorAutoAnim(objs[1], 1);
    return objs;
}

void WIFIBATTLEMATCH_VIEW_DeleteActorArray(void **p)
{
    CLACT_DeleteActor(p[1]);
    CLACT_DeleteActor(p[0]);
    GFL_HEAP_Free(p);
}

/*
 * extent: bx lr followed by two bytes zero alignment and existing labelled 021E7E0C.
 */
void WIFIBATTLEMATCH_VIEW_Noop(void **p) {}

void WIFIBATTLEMATCH_VIEW_SetActorVisible(void **p, int on)
{
    if (on == 1) {
        GFL_USE_PlaySeDefaultVolume(0x80D);
    } else {
        GFL_USE_StopSeSlot(2);
    }
    CLACT_SetActorDrawEnable(p[0], on);
    CLACT_SetActorDrawEnable(p[1], on);
}

static inline unsigned HeapTemp(unsigned heap)
{
    heap &= 0x7FFF;
    heap |= 0x8000;
    return heap;
}

/*
 * The temporary heap id is formed twice: once through an inline that
 * rewrites its own parameter (the image copies heap before the and), held
 * in r7 for the first block; then as a plain expression, which the
 * compiler CSEs into a temporary slot below the loop pointers. One shared
 * expression or one shared local CSEs both blocks together.
 */
WifiBattleMatchViewPartyWork *WIFIBATTLEMATCH_VIEW_CreatePartyWindow(void *src, void *owner, void *table, struct GfFont *font, void *print, void *msg, u16 heap)
{
    WifiBattleMatchViewPartyWork *work;
    void *party;
    void *handle;
    void *mon;
    u8 x;
    void *fmt;
    void *buf;
    void *sLevel;
    void *sMale;
    void *sFemale;
    void *win;
    u8 level;
    int i;
    unsigned h;
    WifibattlematchViewRequest req;
    WifibattlematchViewRequest req2;
    WifibattlematchViewPt pos;
    work = GFL_HEAP_Alloc(heap, sizeof(WifiBattleMatchViewPartyWork), 0, d_021E8DBC, PM_SRC_LINE(0xC8A, 0xC79));
    MI_CpuFill8(work, 0, sizeof(WifiBattleMatchViewPartyWork));
    h = HeapTemp(heap);
    party = BATTLE_BOX_CreateParty(src, (u16)h);
    ARC_UTIL_UploadBgPaletteFromArchive((int)0x85, (int)7, (int)2, (int)0, (int)0, (int)0, h);
    handle = ARC_TOOL_CreateHandle(7, (unsigned)heap);
    work->pal = CLACT_RegisterPaletteCompressed(handle, POKE_TOOL_GetIconPaletteArcId(), 0, 0xA0, h);
    work->cell = CLACT_RegisterCellAnim(handle, POKE_TOOL_GetIconCellArcId(), POKE_TOOL_GetIconCellEntryId(), (u16)h);
    for (i = 0; i < (int)POKEPARTY_GetCount(party); i++) {
        mon = POKEPARTY_GetMember(party, (int)i);
        if (POKE_TOOL_GetPartyValue(mon, 0xA9, 0) != 0) {
            work->chr[i] = CLACT_RegisterCharacter(handle, POKE_TOOL_GetGraphicIndex(POKE_TOOL_GetBoxParam(mon)), 0, 0, h);
        }
    }
    ARC_TOOL_DeleteHandle(handle);
    handle = ARC_TOOL_CreateHandle(APP_ICON_GetArchiveId(), (unsigned)heap);
    work->palB = CLACT_RegisterPaletteEx(handle, APP_ICON_GetItemCellFileId(), 0, 0x100, 0, 1, (heap & 0x7FFF) | 0x8000);
    work->cellB = CLACT_RegisterCellAnim(handle, APP_ICON_GetItemAnimFileId((int)2), APP_ICON_GetItemFrameFileId((int)2), (u16)((heap & 0x7FFF) | 0x8000));
    work->chrB = CLACT_RegisterCharacter(handle, APP_ICON_GetItemPaletteFileId(), 0, 0, (heap & 0x7FFF) | 0x8000);
    ARC_TOOL_DeleteHandle(handle);
    MI_CpuFill8(&req, 0, 8);
    req.x = 0x18;
    req.y = 0x2C;
    req.id = 1;
    req.a = 1;
    for (i = 0; i < (int)POKEPARTY_GetCount(party); i++) {
        mon = POKEPARTY_GetMember((struct Party *)party, (int)i);
        if (POKE_TOOL_GetPartyValue((struct PokemonParam *)mon, 0xA9, 0) != 0) {
            req.x = i * 0x28 + 0x18;
            work->spr[i] = CLACT_CreateActor((struct Unit *)owner, work->chr[i], work->pal, work->cell, (const struct ActorInitParam *)((const WifibattlematchViewRequest *)&req), 0, heap);
            CLACT_SetActorPaletteOffset(work->spr[i], POKE_TOOL_GetIconPalette(POKE_TOOL_GetBoxParam(mon)), 0);
            if (POKE_TOOL_GetPartyValue(mon, 6, 0) != 0) {
                req2 = req;
                req2.x += 12;
                req2.y += 8;
                req2.a = 0;
                req2.id = 0;
                work->spr[i + 7] = CLACT_CreateActor((struct Unit *)owner, work->chrB, work->palB, work->cellB, (const struct ActorInitParam *)((const WifibattlematchViewRequest *)&req2), 0, heap);
            }
        }
    }
    fmt = WORDSET_CreateDefault((u16)((heap & 0x7FFF) | 0x8000));
    buf = STRBUF_Create(0x80, (u16)((heap & 0x7FFF) | 0x8000));
    sLevel = MSGDATA_AllocString(msg, 0x63);
    sMale = MSGDATA_AllocString(msg, 0x64);
    sFemale = MSGDATA_AllocString(msg, 0x65);
    for (i = 0; i < (int)POKEPARTY_GetCount(party); i++) {
        mon = POKEPARTY_GetMember(party, (int)i);
        if (POKE_TOOL_GetPartyValue(mon, 0xA9, 0) != 0) {
            work->win[i] = (void *)BMP_WIN_Create((unsigned char)1, (unsigned char)(i * 5 + 1), (unsigned char)4, (unsigned char)5, 6, 15, 1);
            win = work->win[i];
            BMP_WIN_TransferChars(win);
            BMP_WIN_MakeScreen(win);
            BG_SYS_PushTile((int)BMP_WIN_GetBgLayer(win));
            work->ent[i].win = work->win[i];
            work->ent[i].shown = 0;
            if (POKE_TOOL_GetPartyValue(mon, 0x6E, 0) == 0) {
                PRINTSYS_PrintQueColor(print, BMP_WIN_GetBmp(work->ent[i].win), 0x20, 0, sMale, (struct GfFont *)font, 0x14C0);
                work->ent[i].shown = 1;
            } else if (POKE_TOOL_GetPartyValue(mon, 0x6E, 0) == 1) {
                PRINTSYS_PrintQueColor(print, BMP_WIN_GetBmp(work->ent[i].win), 0x20, 0, sFemale, (struct GfFont *)font, 0xC80);
                work->ent[i].shown = 1;
            }
            level = POKE_TOOL_GetPartyValue(mon, 0x9E, 0);
            WORDSET_SetSlotNumber(fmt, 0, level, 3, 1, PM_LANG_HALF_WIDTH_DIGITS);
            WORDSET_CopyTaggedText(fmt, buf, sLevel);
            x = 20 - PRINTSYS_MeasureWidestLine(buf, (struct GfFont *)font, 0) / 2;
            PRINTSYS_PrintQueColor(print, BMP_WIN_GetBmp(work->ent[i].win), x, 0x24, buf, (struct GfFont *)font, 0x440);
            work->ent[i].shown = 1;
        }
    }
    STRBUF_Delete(sFemale);
    STRBUF_Delete(sMale);
    STRBUF_Delete(sLevel);
    STRBUF_Delete(buf);
    WORDSET_Delete(fmt);
    for (i = 0; i < 14; i++) {
        if (work->spr[i] != 0) {
            CLACT_GetActorSurfacePos((struct ClactActor *)work->spr[i], (struct ClactVec2 *)&pos, 0);
            pos.x += 0x100;
            CLACT_AddActorSurfacePos((struct ClactActor *)work->spr[i], (const struct ClactVec2 *)&pos, 0);
        }
    }
    BG_SYS_ChangeScrollImmediate((int)2, (int)0, (int)(-0x100));
    BG_SYS_ChangeScrollImmediate((int)1, (int)0, (int)(-0x100));
    GFL_HEAP_Free(party);
    G2x_SetBlendAlpha_((void *)REG_BLDCNT_ADDR, 4, 8, 15, 3);
    return work;
}

/*
 * volatile: hardware write 021E82C4.
 */
void WIFIBATTLEMATCH_VIEW_DeletePartyWindow(char *p)
{
 int i;
 *(volatile unsigned short *)0x04000050 = 0;
 for(i=0;i<6;i++) {if(((WifiBattleMatchViewPartyWork *)((void **)p + i))->win[0]!=0){BMP_WIN_ClearScreen(((WifiBattleMatchViewPartyWork *)((void **)p + i))->win[0]);BMP_WIN_Delete(((WifiBattleMatchViewPartyWork *)((void **)p + i))->win[0]);}}
 for(i=0;i<14;i++)if(((WifiBattleMatchViewPartyWork *)((void **)p + i))->spr[0]!=0)CLACT_DeleteActor(((WifiBattleMatchViewPartyWork *)((void **)p + i))->spr[0]);
 CLACT_ReleaseCharacter((uptr)(((WifiBattleMatchViewPartyWork *)p)->chrB));CLACT_ReleaseCellAnim((uptr)(((WifiBattleMatchViewPartyWork *)p)->cellB));CLACT_ReleasePalette((uptr)(((WifiBattleMatchViewPartyWork *)p)->palB));
 for(i=0;i<6;i++)if(((WifiBattleMatchViewPartyWork *)((void **)p + i))->spr[0]!=0)CLACT_ReleaseCharacter((uptr)(((WifiBattleMatchViewPartyWork *)((u32 *)p + i))->chr[0]));
 CLACT_ReleaseCellAnim((uptr)(((WifiBattleMatchViewPartyWork *)p)->cell));CLACT_ReleasePalette((uptr)(((WifiBattleMatchViewPartyWork *)p)->pal));GFL_HEAP_Free(p);
}

int WIFIBATTLEMATCH_VIEW_StepPartyWindow(WifiBattleMatchViewPartyWork *p)
{
    int done;
    int shift;
    WifibattlematchViewPt pos[2];
    int i;
    if (BG_SYS_GetScrollX(2) == 0) {
        return 1;
    }
    done = 0;
    if (p->count == 0) {
        for (i = done; i < 14; i++) {
            if (p->spr[i] != 0) {
                CLACT_GetActorSurfacePos(p->spr[i], (struct ClactVec2 *)&pos[1], 0);
                p->base[i] = pos[1].x;
            }
        }
    }
    shift = (p->count << 8) / 20 - 0x100;
    for (i = 0; i < 14; i++) {
        if (p->spr[i] != 0) {
            CLACT_GetActorSurfacePos((struct ClactActor *)p->spr[i], (struct ClactVec2 *)&pos[0], 0);
            pos[0].x = p->base[i] - (p->count << 8) / 20;
            CLACT_AddActorSurfacePos((struct ClactActor *)p->spr[i], (const struct ClactVec2 *)&pos[0], 0);
        }
    }
    if (p->count++ >= 20) {
        shift = 0;
        p->count = 0;
        done = 1;
    }
    BG_SYS_ChangeScroll(2, 0, shift);
    BG_SYS_ChangeScroll(1, 0, shift);
    return done;
}

int WIFIBATTLEMATCH_VIEW_StepPartyWindowAlt(WifiBattleMatchViewPartyWork *p)
{
    int done;
    int shift;
    WifibattlematchViewPt pos[2];
    int i;
    done = 0;
    if (p->count == 0) {
        for (i = done; i < 14; i++) {
            if (p->spr[i] != 0) {
                CLACT_GetActorSurfacePos(p->spr[i], (struct ClactVec2 *)&pos[1], 0);
                p->base[i] = pos[1].x;
            }
        }
    }
    shift = (p->count << 8) / 20;
    for (i = 0; i < 14; i++) {
        if (p->spr[i] != 0) {
            CLACT_GetActorSurfacePos((struct ClactActor *)p->spr[i], (struct ClactVec2 *)&pos[0], 0);
            pos[0].x = p->base[i] - (p->count << 8) / 20;
            CLACT_AddActorSurfacePos((struct ClactActor *)p->spr[i], (const struct ClactVec2 *)&pos[0], 0);
        }
    }
    if (p->count++ >= 20) {
        shift = 0x100;
        p->count = 0;
        done = 1;
    }
    BG_SYS_ChangeScroll(2, 0, shift);
    BG_SYS_ChangeScroll(1, 0, shift);
    return done;
}

#ifdef __MWERKS__
int WIFIBATTLEMATCH_VIEW_UpdatePartyWindow(WifiBattleMatchViewPartyWork *pArg, struct PrintQueue *q)
{
 char *p = (char *)pArg;
 int result=1;
 unsigned i;
 for(i=0;(int)i<6;i++) {
 if(((WifiBattleMatchViewPartyWork *)((void **)p + i))->win[0]!=0) {
 unsigned char *e=(unsigned char *)p+i*8;
 if(e[0x84]!=0) {
 if(PRINTSYS_QUE_IsExistTarget(q,BMP_WIN_GetBmp(((WifiBattleMatchViewPartyWork *)e)->ent[0].win))==0) {
 BMP_WIN_TransferChars(*(void **)((uptr)p+(int)i*8+0x80));*(unsigned char *)((uptr)p+(int)i*8+0x84)=0;
 }
 }
 result &= e[0x84]==0;
 }
 }
 return result;
}
#else
int WIFIBATTLEMATCH_VIEW_UpdatePartyWindow(WifiBattleMatchViewPartyWork *pArg, struct PrintQueue *q)
{
    int result = 1;
    unsigned i;
    for (i = 0; (int)i < 6; i++) {
        if (pArg->win[i] != 0) {
            WifibattlematchViewSlot *e = &pArg->ent[i];
            if (e->shown != 0) {
                if (PRINTSYS_QUE_IsExistTarget(q, BMP_WIN_GetBmp(e->win)) == 0) {
                    BMP_WIN_TransferChars(e->win);
                    e->shown = 0;
                }
            }
            result &= e->shown == 0;
        }
    }
    return result;
}
#endif

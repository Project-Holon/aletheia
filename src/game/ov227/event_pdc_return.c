/*
 * file:     event_pdc_return.c
 * unit:     yes
 * function: EVENT_PDC_RETURN_CreateArgs, EVENT_PDC_RETURN_DeleteArgs, EVENT_PDC_RETURN_Init, EVENT_PDC_RETURN_Exit, EVENT_PDC_RETURN_Step
 * address:  0x021B95A0
 * region:   ov227
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * ov227 event "pdc return": the overlay registers the player's caught/seen
 * Zukan record and, when the party is full, prompts for a name (ov010
 * NAMEIN_SETUP) and deposits the mon in the box. EVENT_PDC_RETURN_Step is the proc
 * state machine; EVENT_PDC_RETURN_Init/EVENT_PDC_RETURN_Exit are its init and exit callbacks.
 *
 * note: case 1/2 bodies sit under `if (procResult != 1) { ... }` with
 *   `return 0;` after the block (late per-case epilogues); the wantsNickname
 *   test goes through an `ok` flag. Pool words 0xCF/0xC2 are the overlay ids
 *   ov207_id/ov194_id.
 *
 * symbols:
 *   GFL_HEAP_Alloc 0x02030734 arm
 *   d_021B98C0 0x021B98C0 data a4
 *   GFL_HEAP_Free 0x020307B0 arm
 *   GFL_HEAP_CreateChildHeap  0x0203064C  arm
 *   PROCSYS_AllocProcWork  0x0203159C  arm
 *   STRBUF_Create  0x020457B0  arm
 *   PROCSYS_Create  0x02031324  arm
 *   PROCSYS_Delete 0x0203133C arm
 *   STRBUF_Delete 0x02045808 arm
 *   PROCSYS_FreeProcWork 0x020315D4 arm
 *   GFL_HEAP_DeleteChecked 0x020306F0 arm
 *   BOX_SAVEDATA_AddPokemon  0x020074D8  thumb
 *   BOX_SAVEDATA_GetCurrentBox  0x02007698  thumb
 *   BOX_SAVEDATA_FindFreeSlot  0x020076D0  thumb
 *   MYSTATUS_NameToStrbuf  0x02008500  thumb
 *   RECORD_AddOne  0x02008DF0  thumb
 *   MISC_GetBlock  0x0200C0F0  thumb
 *   ZUKAN_SAVE_GetFromGameData  0x0200CA1C  thumb
 *   ZUKAN_SAVE_IsNationalDexEnabled  0x0200CA38  thumb
 *   ZUKAN_SAVE_RegisterCaught  0x0200CDE0  thumb
 *   ZUKAN_SAVE_IsCaught  0x0200CED4  thumb
 *   ZUKAN_SAVE_RegisterSeen  0x0200CFA0  thumb
 *   GAME_DATA_GetMyPlayerWork  0x020127A4  thumb
 *   GAME_DATA_GetMyParty  0x02012934  thumb
 *   GAME_DATA_GetBoxManager  0x0201293C  thumb
 *   GAME_DATA_GetMyStatus  0x02012944  thumb
 *   GAME_DATA_GetEventWork  0x0201296C  thumb
 *   GAME_DATA_GetPlayerZoneId  0x02012AC8  thumb
 *   GAME_DATA_GetSaveControl  0x02012EBC  thumb
 *   GAME_DATA_GetTrainerRecord  0x02012F2C  thumb
 *   ZONEDATA_GetPlaceNameId  0x02013E4C  thumb
 *   ZONEDATA_CheckEventFlag  0x020142E8  thumb
 *   POKE_TOOL_GetPartyValue  0x02017E1C  thumb
 *   POKE_TOOL_SetPartyValue  0x02017E40  thumb
 *   POKE_TOOL_CastToBoxParam  0x020185F0  thumb
 *   POKEPARTY_Add  0x0201A98C  thumb
 *   POKEPARTY_GetCapacity  0x0201AA14  thumb
 *   POKEPARTY_GetCount  0x0201AA18  thumb
 *   SAVE_EVENT_Write  0x0202F190  thumb
 *   PROCSYS_Main  0x02031330  arm
 *   PROCSYS_Push  0x02031348  arm
 *   ov207_id  0x000000CF  data
 *   ov194_id  0x000000C2  data
 *   gNameInProcData  0x021F5580  data  ov194  a4
 *   MSGDATA_CreateFromArchive  0x02045B38  arm
 *   MSGDATA_Delete  0x02045C04  arm
 *   MSGDATA_AllocString  0x02045EC0  arm
 *   NAMEIN_SETUP_CreateCaptureArgs  0x0216C0A4  thumb  ov010
 *   NAMEIN_SETUP_FreeArgs  0x0216C0C0  thumb  ov010
 *   NAMEIN_SETUP_CopyName  0x0216C0D4  thumb  ov010
 *   NAMEIN_SETUP_IsCanceled  0x0216C0E4  thumb  ov010
 */

struct GameData;
struct SaveBlock;
struct ZukanWork;
struct PlayerWork;
struct Party;
struct PartyMon;
struct MsgBank;
struct MsgEntry;
struct BoxEntry;
struct TrainerRecord;
struct ProcSys;

#include "../types.h"
#include "../version.h"

/* proc work object of ov227 (0x38 bytes); one view for every access */
typedef struct {
    struct NameInArgs *nameArgs;          /* 0x00 NAMEIN_SETUP args */
    struct Strbuf *strbuf;            /* 0x04 the player's name, then the nickname */
    u32 alreadyCaught;     /* 0x08 1 when the species was already caught; the ov207 parameter starts here */
    struct PokemonParam *partyMon;          /* 0x0C the mon being returned */
    u32 nationalDex;       /* 0x10 ZUKAN_SAVE_IsNationalDexEnabled */
    struct Strbuf *messageCopy;  /* 0x14 second pointer to partyFullMessage, for the ov207 screen */
    void *boxManager;      /* 0x18 GAME_DATA_GetBoxManager */
    u32 freeBox;           /* 0x1C box number for the ov207 screen */
    const struct GameData *gameData;          /* 0x20 the game data object */
    u32 wantsNickname;     /* 0x24 1 when the player wants a nickname; set by the ov207 screen */
    struct Strbuf *partyFullMessage;  /* 0x28 message shown when the party was full */
    u32 freeBoxFound;      /* 0x2C box number returned by BOX_SAVEDATA_FindFreeSlot */
    u16 heapId;            /* 0x30 0x8b */
    u16 pad32;             /* 0x32 padding, never read */
    struct ProcSys *procSys;           /* 0x34 PROCSYS_Create result */
} EventPdcReturnWork;

/* step arguments of ov227 (c) */
typedef struct {
    const struct GameData *gameData;          /* 0x00 the game data object */
    u32 mode;              /* 0x04 1 return, 2 seen only */
    struct PokemonParam *partyMon;          /* 0x08 the mon */
} EventPdcReturnArgs;

#include "../arm9/gfl_heap_wrap.h"
#include "../arm9/gfl_heap.h"
struct Proc;
#include "../arm9/procsys.h"
#include "../arm9/strbuf.h"
extern void PROCSYS_Delete(ProcSys *sys);
extern unsigned int PROCSYS_Main(ProcSys *sys);
extern void PROCSYS_Push(ProcSys *sys, u32 overlayId, const ProcData *data, void *procWork);
#include "../arm9/game_data.h"
struct MyStatus;
#include "../arm9/zukan_save.h"
#include "../arm9/record.h"
#include "../arm9/mystatus.h"
struct PokemonParam;
#include "../arm9/poke_tool.h"
#include "../arm9/pokeparty.h"
#include "../arm9/box_savedata.h"
#include "../arm9/msgdata.h"
struct EventWork;
#include "../arm9/zonedata.h"
#include "../arm9/save_event.h"
struct ZukanSave;
struct SaveControl;
struct MiscSave;
#include "../arm9/beacon.h"
struct NameInArgs;
#include "../ov010/namein_setup.h"
struct BoxPokemon;
void *EVENT_PDC_RETURN_CreateArgs(const struct GameData *gameData, int mode, struct PokemonParam *mon, u32 heap);
void EVENT_PDC_RETURN_DeleteArgs(void *p);
int EVENT_PDC_RETURN_Init(struct ProcSys *procSys);
int EVENT_PDC_RETURN_Exit(struct ProcSys *procSys,void *b,void *c,char *p);
u32 EVENT_PDC_RETURN_Step(u32 task, u32 *state, EventPdcReturnArgs *c, EventPdcReturnWork *g);
extern const char d_021B98C0[];
extern unsigned char ov207_id[];
extern unsigned char ov194_id[];
extern char gNameInProcData;

void *EVENT_PDC_RETURN_CreateArgs(const struct GameData *gameData, int mode, struct PokemonParam *mon, u32 heap){
    EventPdcReturnArgs *args = GFL_HEAP_Alloc(heap, sizeof(EventPdcReturnArgs), 0, d_021B98C0, 94);

    args->gameData = gameData;
    args->mode = mode;
    args->partyMon = mon;
    return args;
}

void EVENT_PDC_RETURN_DeleteArgs(void *p){GFL_HEAP_Free(p);}

int EVENT_PDC_RETURN_Init(struct ProcSys *procSys)
{
    EventPdcReturnWork *work;

    GFL_HEAP_CreateChildHeap(1, 0x8b, 0x1000);
    work = (EventPdcReturnWork *)PROCSYS_AllocProcWork((struct Proc *)procSys, sizeof(EventPdcReturnWork), 0x8b);
    work->strbuf = STRBUF_Create(0x20, 0x8b);
    work->nameArgs = 0;
    work->partyFullMessage = 0;
    work->freeBoxFound = 0;
    work->heapId = 0x8b;
    work->procSys = PROCSYS_Create(work->heapId);
    return 1;
}

int EVENT_PDC_RETURN_Exit(struct ProcSys *procSys,void *b,void *c,char *p){EventPdcReturnWork *work;work=(EventPdcReturnWork *)p;PROCSYS_Delete(work->procSys);if(work->partyFullMessage)STRBUF_Delete(work->partyFullMessage);STRBUF_Delete(work->strbuf);PROCSYS_FreeProcWork((struct Proc *)procSys);GFL_HEAP_DeleteChecked(139);return 1;}

u32 EVENT_PDC_RETURN_Step(u32 task, u32 *state, EventPdcReturnArgs *args, EventPdcReturnWork *work)
{
    u32 procResult, placeNameId; uptr playerStatus, party, trainerRecord; void *boxManager; u32 nationalDex; uptr msgBank; void *tmp;
    int partyCount, isNew, wantsNickname;

    procResult = PROCSYS_Main((void *)work->procSys);
    if (procResult == 1) {
        return 0;
    }
    switch (*state) {
    case 0:
        party = (uptr)GAME_DATA_GetMyParty(args->gameData);
        playerStatus = (uptr)GAME_DATA_GetMyStatus((void *)args->gameData);
        tmp = ZUKAN_SAVE_GetFromGameData((void *)args->gameData);
        boxManager = GAME_DATA_GetBoxManager(args->gameData);
        if (args->mode == 1) {
            trainerRecord = (uptr)GAME_DATA_GetTrainerRecord((struct GameData *)args->gameData);
            RECORD_AddOne((struct RecordBlock *)trainerRecord, (u32)7);
            RECORD_AddOne((struct RecordBlock *)trainerRecord, (u32)0x54);
            MYSTATUS_NameToStrbuf((void *)playerStatus, (void *)work->strbuf);
            POKE_TOOL_SetPartyValue(args->partyMon, 0x8d, (PokeToolArg)work->strbuf);
            partyCount = (int)POKEPARTY_GetCount((void *)party);
            if (partyCount >= (int)POKEPARTY_GetCapacity((void *)party)) {
                u32 a, b;
                a = BOX_SAVEDATA_GetCurrentBox(boxManager);
                b = 0;
                BOX_SAVEDATA_FindFreeSlot(boxManager, (int *)(&a), (int *)(&b));
                work->freeBoxFound = a;
                msgBank = (uptr)MSGDATA_CreateFromArchive(0, 2, 0xea, 0x8b);
                work->partyFullMessage = MSGDATA_AllocString((struct MsgBank *)msgBank, ZONEDATA_CheckEventFlag((void *)GAME_DATA_GetEventWork(args->gameData), (u32)0x96d) != 0 ? 0xb1 : 0xb0);
                MSGDATA_Delete((struct MsgBank *)msgBank);
            }
            placeNameId = ZONEDATA_GetPlaceNameId((u32)GAME_DATA_GetPlayerZoneId(GAME_DATA_GetMyPlayerWork((struct GameData *)args->gameData)));
            SAVE_EVENT_Write((void *)args->partyMon, 0, (const struct MyStatus *)playerStatus, placeNameId, (u32)work->heapId);
            isNew = 0;
            nationalDex = ZUKAN_SAVE_IsNationalDexEnabled((struct ZukanSave *)tmp);
            if (ZUKAN_SAVE_IsCaught((struct ZukanSave *)tmp, (u16)POKE_TOOL_GetPartyValue(args->partyMon, 5, 0)) == 0) {
                isNew = 1;
            }
            ZUKAN_SAVE_RegisterSeen((struct ZukanSave *)tmp, (void *)args->partyMon);
            ZUKAN_SAVE_RegisterCaught((struct ZukanSave *)tmp, (void *)args->partyMon);
            work->partyMon = args->partyMon;
            work->nationalDex = nationalDex;
            work->messageCopy = work->partyFullMessage;
            work->boxManager = boxManager;
            work->freeBox = work->freeBoxFound;
            work->gameData = args->gameData;
            if (isNew) {
                work->alreadyCaught = 0;
            } else {
                work->alreadyCaught = 1;
            }
            PROCSYS_Push(work->procSys, (uptr)ov207_id, (const ProcData *)(0x0220BAB0), (void *)&work->alreadyCaught);
            (*state)++;
            break;
        }
        if (args->mode == 2) {
            ZUKAN_SAVE_RegisterSeen((struct ZukanSave *)tmp, (void *)args->partyMon);
        }
        *state = 4;
        break;
    case 1:
        if (procResult != 1) {
        tmp = GAME_DATA_GetBoxManager(args->gameData);
        wantsNickname = 0;
        if (work->wantsNickname == 1) {
            wantsNickname = 1;
        }
        if (wantsNickname) {
            work->nameArgs = NAMEIN_SETUP_CreateCaptureArgs((u32)work->heapId, (void *)args->partyMon, (u32)PM_LANG_JA_KO(0xa, 5), (struct Strbuf *)0, work->partyFullMessage, tmp, (u32)work->freeBoxFound, (void *)MISC_GetBlock(GAME_DATA_GetSaveControl((struct GameData *)args->gameData)));
            PROCSYS_Push(work->procSys, (uptr)ov194_id, (const ProcData *)&gNameInProcData, (void *)work->nameArgs);
            (*state)++;
            break;
        }
        *state = 3;
        break;
        }
        return 0;
    case 2:
        if (procResult != 1) {
        if ((u32)NAMEIN_SETUP_IsCanceled(work->nameArgs) == 0) {
            NAMEIN_SETUP_CopyName(work->nameArgs, work->strbuf);
            POKE_TOOL_SetPartyValue(args->partyMon, 0x73, (PokeToolArg)work->strbuf);
            RECORD_AddOne(GAME_DATA_GetTrainerRecord((struct GameData *)args->gameData), (u32)0x1e);
        }
        NAMEIN_SETUP_FreeArgs(work->nameArgs);
        work->nameArgs = 0;
        (*state)++;
        break;
        }
        return 0;
    case 3:
        party = (uptr)GAME_DATA_GetMyParty(args->gameData);
        if (work->partyFullMessage == 0) {
            POKEPARTY_Add((struct Party *)party, args->partyMon);
        } else {
            tmp = GAME_DATA_GetBoxManager(args->gameData);
            BOX_SAVEDATA_AddPokemon((struct GameData *)tmp, (struct BoxPokemon *)POKE_TOOL_CastToBoxParam(args->partyMon));
        }
        (*state)++;
        break;
    case 4:
    default:
        return 1;
    }
    return 0;
}

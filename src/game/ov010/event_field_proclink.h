#ifndef GAME_OV010_EVENT_FIELD_PROCLINK_H
#define GAME_OV010_EVENT_FIELD_PROCLINK_H

/* BEGIN mkheaders: generated region, rewritten by tools/mkheaders.py, keep hand-written code outside it */
/* Public functions of event_field_proclink.c, prototypes copied from their definitions. */

struct ZukanParam;
struct BagParam;
struct ViewWork;
struct TownMapParam;
struct ConfigParam;
struct TrainerCardParam;
struct ReportParam;
struct PauseObjectsWork;
struct ObjAnimWork;
struct HopWork;
struct CommProcWork;
struct CommProcParam;
struct ZoneFlagSetting;
struct ProcLinkReturnList;
typedef struct ZukanParam ZukanParam;
typedef struct BagParam BagParam;
typedef struct ViewWork ViewWork;
typedef struct TownMapParam TownMapParam;
typedef struct ConfigParam ConfigParam;
typedef struct TrainerCardParam TrainerCardParam;
typedef struct ReportParam ReportParam;
typedef struct PauseObjectsWork PauseObjectsWork;
typedef struct ObjAnimWork ObjAnimWork;
typedef struct HopWork HopWork;
typedef struct CommProcWork CommProcWork;
typedef struct CommProcParam CommProcParam;
typedef struct ZoneFlagSetting ZoneFlagSetting;
typedef struct ProcLinkReturnList ProcLinkReturnList;

#include "../ov010/field_event_types.h"
#include "../ov010/field_event_types.h"
#include "../bool_types.h"
#include "../ov131/p_status_types.h"
#include "../ov020/event_mapchange_types.h"
#include "../ov010/evolution_request_types.h"
#include "../types.h"
#include "../sdk_fx.h"
#include "../sdk_fx.h"
#include "../ov010/event_field_proclink_types.h"

PokeListParam *EVENT_FIELD_PROCLINK_CreatePokeListParam(ProcLinkWork *work, int kind, int mode, void *source);
int EVENT_FIELD_PROCLINK_ReturnPokeList(ProcLinkWork *work, PokeListParam *listResult);
ZukanParam *EVENT_FIELD_PROCLINK_CreateZukanParam(ProcLinkWork *work, int startSpecies);
Bool EVENT_FIELD_PROCLINK_ReturnZukan(ProcLinkWork *work, ZukanParam *param);
PStatusProcParam *EVENT_FIELD_PROCLINK_CreatePokeStatusParam(ProcLinkWork *work, int page, int mode, PokeListParam *listResult);
int EVENT_FIELD_PROCLINK_ReturnPokeStatus(ProcLinkWork *work, PStatusProcParam *param);
int EVENT_FIELD_PROCLINK_IsSpecialZone(GameSystem *gameSystem);
BagParam *EVENT_FIELD_PROCLINK_CreateBagParam(ProcLinkWork *work, int lastFieldPocket, int bagMode, const PokeListParam *listResult);
int EVENT_FIELD_PROCLINK_ReturnBag(ProcLinkWork *work, PokeListParam *listResult);
ViewWork *EVENT_FIELD_PROCLINK_CreateTrainerCardView(ProcLinkWork *work, int startPage);
int EVENT_FIELD_PROCLINK_ReturnTrainerCardView(ProcLinkWork *work, ViewWork *param);
TownMapParam *EVENT_FIELD_PROCLINK_CreateTownMapParam(ProcLinkWork *work);
int EVENT_FIELD_PROCLINK_ReturnTownMapSelect(ProcLinkWork *work, TownMapParam *param);
ConfigParam *EVENT_FIELD_PROCLINK_CreateConfigParam(ProcLinkWork *work);
int EVENT_FIELD_PROCLINK_ReturnConfig(int unused, ConfigParam *param);
void EVENT_FIELD_PROCLINK_StartConfigEvent(ProcLinkWork *work);
TrainerCardParam *EVENT_FIELD_PROCLINK_CreateTrainerCardParam(ProcLinkWork *work);
int EVENT_FIELD_PROCLINK_ReturnTrainerCard(ProcLinkWork *work, TrainerCardParam *param);
void *EVENT_FIELD_PROCLINK_CreateMailParam(ProcLinkWork *work, int kind, int mode, const PokeListParam *listResult);
int EVENT_FIELD_PROCLINK_ReturnMail(ProcLinkWork *work, void *mailParam);
void EVENT_FIELD_PROCLINK_UnloadMailOverlay(void *mailParam);
EvolutionRequest *EVENT_FIELD_PROCLINK_CreateEvolutionParam(ProcLinkWork *work, int kind, int mode, const PokeListParam *listResult);
int EVENT_FIELD_PROCLINK_ReturnEvolution(ProcLinkWork *work);
ReportParam *EVENT_FIELD_PROCLINK_CreateReportParam(ProcLinkWork *work);
int EVENT_FIELD_PROCLINK_ReturnReport(ProcLinkWork *work, ReportParam *param);
GameEvent *EVENT_FIELD_PROCLINK_CreateFreeEvent(GameSystem *gameSystem, void *fieldObject, u32 heapId, void *objectModel, u32 *resultOut);
int EVENT_FIELD_PROCLINK_FreeEventMain(struct GameEvent *event, int *state, void *work);
void EVENT_FIELD_PROCLINK_FreeAnimWork(void *work);
int EVENT_FIELD_PROCLINK_PauseObjectsEventMain(struct GameEvent *event, int *seq, void *work);
GameEvent *EVENT_FIELD_PROCLINK_CreatePauseObjectsEvent(GameSystem *gameSystem, void *fieldMap);
int EVENT_FIELD_PROCLINK_ObjAnimEventMain(struct GameEvent *task, int *state, void *work);
GameEvent *EVENT_FIELD_PROCLINK_CreateObjAnimEvent(GameSystem *gameSystem, void *source, int fieldObjectId, const char *animName);
GameEvent *EVENT_FIELD_PROCLINK_StartObjAnim(GameSystem *gameSystem, void *source);
void *EVENT_FIELD_PROCLINK_InitAnimNode(void *fieldObjects, unsigned int objectId);
void EVENT_FIELD_PROCLINK_ClearAnimNode(ObjAnimWork *work);
ObjAnimWork *EVENT_FIELD_PROCLINK_AddAnimNode(ObjAnimWork *work, void *handle);
int EVENT_FIELD_PROCLINK_UpdateAnimNode(ObjAnimWork *work);
int EVENT_FIELD_PROCLINK_HopEventMain(struct GameEvent *event, int *seq, void *work);
GameEvent *EVENT_FIELD_PROCLINK_CreateHopEvent(GameSystem *gameSystem, void *object, VecFx32 *start, VecFx32 *target);
void *EVENT_FIELD_PROCLINK_StartHopAnim(void *fieldObject);
int EVENT_FIELD_PROCLINK_IsHopAnimDone(void *handle);
GameEvent *EVENT_FIELD_PROCLINK_CreateCommExitEvent(GameSystem *gameSystem, GameEvent *parent, int kind, int sub, int useRealTime);
int EVENT_FIELD_PROCLINK_CommExitEventMain(struct GameEvent *event, int *state, void *work);
void EVENT_FIELD_PROCLINK_SetCommProcParam(CommProcParam *param, GameSystem *gameSystem, int kind, u8 sub, u32 flags, u8 hour, u8 minute, u8 season);
void EVENT_FIELD_PROCLINK_StartCommProc(CommProcParam *param, GameSystem *gameSystem, u8 kind, u8 sub);
void EVENT_FIELD_PROCLINK_StartSeasonCommProc(CommProcParam *param, GameSystem *gameSystem, u8 kind, u8 sub);
void EVENT_FIELD_PROCLINK_ApplyZoneChangeEnable(ZoneFlagSetting *setting);
void EVENT_FIELD_PROCLINK_InitEventdataSystem(ProcLinkReturnList *list);
ProcLinkEntry *EVENT_FIELD_PROCLINK_GetEventdataEntry(ProcLinkReturnList *list, int id, unsigned mode);
/* END mkheaders: generated region */

#endif

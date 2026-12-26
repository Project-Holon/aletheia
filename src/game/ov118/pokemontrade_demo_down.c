/*
 * file:     pokemontrade_demo_down.c
 * unit:     yes
 * function: POKETRADE_DEMO_DOWN_StepSetup, POKETRADE_DEMO_DOWN_StepSetupParticles, POKETRADE_DEMO_DOWN_StepPlaySe, POKETRADE_DEMO_DOWN_UpdateScene, POKETRADE_DEMO_DOWN_StepFade, POKETRADE_DEMO_DOWN_CompareSideMon, POKETRADE_DEMO_DOWN_CreateUnitActor, POKETRADE_DEMO_DOWN_LoadUnitResources, POKETRADE_DEMO_DOWN_ReleaseUnit, POKETRADE_DEMO_DOWN_PassThrough, POKETRADE_DEMO_DOWN_SetFrame, POKETRADE_DEMO_DOWN_SetFinishFlag, POKETRADE_DEMO_DOWN_StepStartPlayback, POKETRADE_DEMO_DOWN_StepWaitSync
 * address:  0x021D5A60
 * region:   ov118
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Cut from pokemontrade_demo_up.c, pokemontrade_demo_down.c by tools/splitfile.py.
 *
 * symbols:
 *   POKETRADE_MCSS_SlideUpdate  0x021DFC68  thumb  ov119
 *   POKETRADE_2D_ScheduleMainPlaneVisible  0x021E71F0  thumb  ov119
 *   POKETRADE_2D_ScheduleSubPlaneVisible  0x021E7208  thumb  ov119
 *   POKETRADE_PROC_IsHostSide  0x021D8AA8  thumb  ov119
 *   POKETRADE_PROC_GetSideMon  0x021D8FA4  thumb  ov119
 *   POKE_TOOL_GetPartyValue  0x02017E1C  thumb
 *   GFL_HEAP_Free  0x020307B0  arm
 *   MCSS_GetPosition  0x02015C30  thumb
 *   POKETRADE_SAVE_FreeIfSet  0x021DFD24  thumb  ov119
 *   POKETRADE_3D_AddPokemonMcssPlain  0x021E36C8  thumb  ov119
 *   MCSS_SetAnmStopFlag  0x02015E04  thumb
 *   MCSS_SetVanishFlag  0x02015EA0  thumb
 *   POKETRADE_PROC_SetStep  0x021D8E84  thumb  ov119
 *   MCSS_SetPosition  0x02015C48  thumb
 *   MCSS_ResetVanishFlag  0x02015EB0  thumb
 *   MCSS_ResetAnmStopFlag  0x02015E4C  thumb
 *   POKETRADE_PROC_DeleteAllResources  0x021DC720  thumb  ov119
 *   CLACT_ExitSystem  0x0204A5AC  arm
 *   POKETRADE_2D_InitClactSystemMain  0x021E3E40  thumb  ov119
 *   CLACT_CreateUnit  0x0204B100  arm
 *   GFL_HEAP_Alloc  0x02030734  arm
 *   POKETRADE_2D_SetupSummaryBgs  0x021E5284  thumb  ov119
 *   POKETRADE_3D_AddUnitAndInit  0x021E3208  thumb  ov119
 *   POKETRADE_3D_InitParticleSystems  0x021E2F34  thumb  ov119
 *   POKETRADE_3D_SetupParticleSystemsLow  0x021E2FB0  thumb ov119
 *   POKETRADE_3D_CreateIcaStreamsForMode  0x021E2D70  thumb  ov119
 *   POKETRADE_3D_SetupParticleSystemsHigh  0x021E3004  thumb  ov119
 *   POKETRADE_3D_RemoveCurrentUnit  0x021E3230  thumb  ov119
 *   MCSS_SetPaletteFade  0x02015F50  thumb
 *   MCSS_GetScale  0x02015C94  thumb
 *   MCSS_SetScale  0x02015CAC  thumb
 *   PARTICLE_StartEffectWithCallback  0x020515CC  arm
 *   WIPE_SYS_Start  0x0202208C  thumb
 *   POKETRADE_MCSS_SlideCreate  0x021DFB84  thumb  ov119
 *   POKETRADE_NEGO_PlaySeByKeyA  0x021DFA60  thumb  ov119
 *   POKETRADE_MCSS_SlideBegin  0x021DFB4C  thumb  ov119
 *   POKE_PERSONAL_Create  0x0201ADE4  thumb
 *   POKE_PERSONAL_GetParam  0x0201AE1C  thumb
 *   POKE_PERSONAL_Delete  0x0201AE14  thumb
 *   MYSTATUS_GetId  0x02008530  thumb
 *   CLACT_DeleteActor  0x0204B3B4  arm
 *   CLACT_ReleaseCharacter  0x0204A8D4  arm
 *   CLACT_ReleasePalette  0x0204ADA4  arm
 *   CLACT_ReleaseCellAnim  0x0204AFD8  arm
 *   BG_SYS_SetSubVisiblePlanes  0x020435F4  arm
 *   d_021D82A4  0x021D82A4  data
 *   G2x_SetBlendBrightness_  0x0207D658  arm
 *   POKETRADE_3D_FadeTexturePalette  0x021E3BB0  thumb  ov119
 *   POKETRADE_PROC_IsNetSession  0x021D8A24  thumb  ov119
 *   GFL_NET_HANDLE_GetCurrentHandle  0x020399A8  arm
 *   GFL_NET_HANDLE_SetTimingSyncRange  0x02039C68  arm
 *   GFL_NET_HANDLE_IsTimingSyncRange  0x02039CB4  arm
 *   POKETRADE_DEMO_COMMON_StepBeginPlayback  0x021D67F8  thumb  ov118
 *   ARC_TOOL_DeleteHandle  0x02049238  arm  arm9
 *   CLACT_RegisterCharacter  0x0204A6C8  arm  arm9
 *   CLACT_RegisterPaletteEx  0x0204AC18  arm  arm9
 *   CLACT_RegisterCellAnim  0x0204AF28  arm  arm9
 *   CLACT_CreateActor  0x0204B294  arm  arm9
 *   CLACT_RestartActorAnim  0x0204B9A0  arm  arm9
 *   CLACT_SetActorDrawEnable  0x0204B3DC  arm  arm9
 *   CLACT_SetActorAutoAnim  0x0204B92C  arm  arm9
 *   ARC_TOOL_CreateHandle  0x020490F4  arm  arm9
 *   POKETRADE_DEMO_UP_CreateUnitActor 0x021D55AC thumb ov118
 *   POKETRADE_DEMO_UP_LoadUnitResources 0x021D5628 thumb ov118
 *   POKETRADE_DEMO_UP_PassThrough 0x021D56E0 thumb ov118
 *   POKETRADE_DEMO_UP_SetFrame 0x021D56E4 thumb ov118
 *   POKETRADE_DEMO_UP_StepReleaseUnit 0x021D56FC thumb ov118
 *   POKETRADE_DEMO_UP_DeleteSlide 0x021D572C thumb ov118
 *   POKETRADE_DEMO_UP_SetMonSlide 0x021D5748 thumb ov118
 *   POKETRADE_DEMO_UP_ResetMonSlide 0x021D5888 thumb ov118
 *   POKETRADE_DEMO_UP_SetupEmitterC 0x021D5930 thumb ov118
 *   POKETRADE_DEMO_UP_SetupEmitterD 0x021D5990 thumb ov118
 *   _dfix                        0x0209C508  arm
 *   _dflt                        0x0209B750  arm
 *   _dmul                        0x0209B2E8  arm
 */
#include "pokemontrade_demo_types.h"
#include "../sdk_ioreg.h"
#include "pokemontrade_demo_up_shared_types.h"


#include "../ov119/pokemontrade_2d.h"


#include "../ov119/pokemontrade_proc.h"

struct PokemonParam;

#include "../arm9/clact.h"
#include "../arm9/particle.h"
#include "../ov119/pokemontrade_mcss.h"
#include "../arm9/poke_tool.h"

#include "../arm9/gfl_heap_wrap.h"
struct McssWork;

#include "../arm9/mcss.h"

#include "../ov119/pokemontrade_save.h"

#include "../ov119/pokemontrade_3d.h"




struct ParticleManager;


#include "../arm9/wipe.h"


#include "../ov119/pokemontrade_nego.h"
struct McssSlide;


struct Entry;

struct Link;
struct PersonalData;

#include "../arm9/poke_personal.h"


struct MyStatus;

#include "../arm9/mystatus.h"

struct ClactActor;


#include "../arm9/arc_tool.h"








#include "../arm9/bg_sys.h"

#include "../arm9/g2.h"


struct GFLNetHandle;

#include "../arm9/net_handle.h"


#include "pokemontrade_demo_up.h"


void POKETRADE_DEMO_DOWN_StepSetup(TradeWork *p);

void POKETRADE_DEMO_DOWN_StepSetupParticles(TradeWork *p);

void POKETRADE_DEMO_DOWN_StepPlaySe(TradeWork *p);

void POKETRADE_DEMO_DOWN_UpdateScene(TradeWork *p);

void POKETRADE_DEMO_DOWN_StepFade(s8 *fade);

void POKETRADE_DEMO_DOWN_CompareSideMon(TradeWork *p, u8 *outSame, u8 *outFlag, struct MyStatus *key, int enemy);

void POKETRADE_DEMO_DOWN_CreateUnitActor(TradeWork *p);

void POKETRADE_DEMO_DOWN_LoadUnitResources(TradeWork *p);

void POKETRADE_DEMO_DOWN_ReleaseUnit(TradeWork *p);

int POKETRADE_DEMO_DOWN_PassThrough(int a);

void POKETRADE_DEMO_DOWN_SetFrame(TradeWork *p, u32 v);

void POKETRADE_DEMO_DOWN_SetFinishFlag(TradeWork *p);

void POKETRADE_DEMO_DOWN_StepStartPlayback(TradeWork *p);

void POKETRADE_DEMO_DOWN_StepWaitSync(TradeWork *p);

#include "pokemontrade_demo_common.h"

extern const char d_021D82A4[];


void POKETRADE_DEMO_DOWN_StepSetup(TradeWork *work)
{
    POKETRADE_PROC_DeleteAllResources(work);
    CLACT_ExitSystem();
    POKETRADE_2D_InitClactSystemMain(work);
    work->clactSystem = CLACT_CreateUnit(3, 0, work->heapId);
    work->particleManager = GFL_HEAP_Alloc(work->heapId, sizeof(ParticleManager), 1, d_021D82A4, 0xA8);
    work->particleManager->heap = work->heapId;
    POKETRADE_2D_SetupSummaryBgs(work, 0);
    *(volatile u16 *)REG_DB_BLDCNT_ADDR = 0;
    *(volatile u16 *)REG_BLDCNT_ADDR = 0;
    POKETRADE_3D_AddUnitAndInit(work, 5);
    POKETRADE_3D_AddPokemonMcssPlain(work, 1, 0, POKETRADE_PROC_GetSideMon(work, 1), 1);
    POKETRADE_3D_AddPokemonMcssPlain(work, 2, 0, POKETRADE_PROC_GetSideMon(work, 0), 1);
    POKETRADE_3D_AddPokemonMcssPlain(work, 3, 1, POKETRADE_PROC_GetSideMon(work, 1), 1);
    MCSS_SetVanishFlag(work->mcssPokemon[0]);
    MCSS_SetVanishFlag(work->mcssPokemon[1]);
    MCSS_SetVanishFlag(work->mcssPokemon[2]);
    MCSS_SetVanishFlag(work->mcssPokemon[3]);
    POKETRADE_3D_InitParticleSystems(work->particleManager);
    POKETRADE_3D_CreateIcaStreamsForMode(work->particleManager, 3);
    POKETRADE_3D_SetupParticleSystemsLow(work->particleManager);
    POKETRADE_DEMO_UP_SetFrame(work, 0x2B5);
    POKETRADE_NEGO_PlaySeByKeyA(work->waitCounter);
    POKETRADE_PROC_SetStep(work, POKETRADE_DEMO_DOWN_StepSetupParticles);
    BG_SYS_SetSubVisiblePlanes(0x18);
}


/*
 * Addresses are Black-image addresses.
 */
void POKETRADE_DEMO_DOWN_StepSetupParticles(TradeWork *work)
{
    POKETRADE_NEGO_PlaySeByKeyA(work->waitCounter);
    POKETRADE_3D_SetupParticleSystemsHigh(work->particleManager);
    POKETRADE_PROC_SetStep(work, POKETRADE_DEMO_DOWN_StepPlaySe);
}

void POKETRADE_DEMO_DOWN_StepPlaySe(TradeWork *work)
{
    POKETRADE_NEGO_PlaySeByKeyA(work->waitCounter);
    POKETRADE_PROC_SetStep(work, POKETRADE_DEMO_DOWN_UpdateScene);
}

void POKETRADE_DEMO_DOWN_UpdateScene(TradeWork *work)
{
    PokemontradeDemoVec ownVec, peerVec, slideBeginVec, swapVec, leftMonVec, rightMonVec, exitVec, copyPosVec;

    POKETRADE_NEGO_PlaySeByKeyA(work->waitCounter);
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(1)) {
        MCSS_SetPaletteFade(work->mcssPokemon[0], 8, 8, 0, 0xFFFF);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(2)) {
        MCSS_SetPaletteFade(work->mcssPokemon[0], 0x10, 0x10, 0, 0xFFFF);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(3)) {
        POKETRADE_DEMO_UP_LoadUnitResources(work);
        POKETRADE_DEMO_UP_CreateUnitActor(work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(4)) {
        POKETRADE_2D_ScheduleMainPlaneVisible(work, 0x11);
        POKETRADE_2D_ScheduleSubPlaneVisible(work, 0x18);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(4)) {
        MCSS_SetVanishFlag(work->mcssPokemon[0]);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x356)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[0], 10, 0, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x65)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[1], 1, 0, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x9A)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[2], 2, 0, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x356)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[8], 2, 0, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0xE)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[3], 3, 0, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x483)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[7], 3, 0, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x9A)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[4], 4, POKETRADE_DEMO_UP_SetupEmitterC, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x152)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[5], 5, 0, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x2BC)) {
        PARTICLE_StartEffectWithCallback((struct ParticleSys *)work->particleManager->system[6], 6, POKETRADE_DEMO_UP_SetupEmitterD, work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x47F)) {
        POKETRADE_DEMO_UP_LoadUnitResources(work);
        POKETRADE_DEMO_UP_CreateUnitActor(work);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x10A)) {
        WIPE_SYS_Start(0, 0, 0, 0x7FFF, (u32)POKETRADE_DEMO_UP_PassThrough(0x14), 1, work->heapId);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x12D)) {
        WIPE_SYS_Start(0, 1, 1, 0x7FFF, (u32)POKETRADE_DEMO_UP_PassThrough(0x19), 1, work->heapId);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x14A)) {
        MCSS_ResetVanishFlag(work->mcssPokemon[2]);
        ownVec.x = -0x32000;
        ownVec.y = -0x96000;
        ownVec.z = 0xA000;
        MCSS_SetPosition(work->mcssPokemon[2], (u32 *)(&ownVec));
        ownVec.x = -0x32000;
        ownVec.y = -0x37000;
        ownVec.z = 0xA000;
        POKETRADE_SAVE_FreeIfSet(work->slide[0]);
        work->slide[0] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[2]), (POKETRADE_DEMO_UP_PassThrough(0xF)), &ownVec, work->heapId);
        MCSS_SetAnmStopFlag(work->mcssPokemon[2]);
        MCSS_GetScale(work->mcssPokemon[2], (u32 *)(&ownVec));
        ownVec.x *= 1.2;
        ownVec.y *= 1.2;
        MCSS_SetScale(work->mcssPokemon[2], (u32 *)(&ownVec));
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x14B)) {
        MCSS_ResetVanishFlag(work->mcssPokemon[3]);
        peerVec.x = 0x3C000;
        peerVec.y = 0x50000;
        peerVec.z = -0xA000;
        MCSS_SetPosition(work->mcssPokemon[3], (u32 *)(&peerVec));
        peerVec.x = 0x3C000;
        peerVec.y = 0x5000;
        peerVec.z = -0xA000;
        POKETRADE_SAVE_FreeIfSet(work->slide[1]);
        work->slide[1] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[3]), (POKETRADE_DEMO_UP_PassThrough(0xF)), &peerVec, work->heapId);
        MCSS_SetAnmStopFlag(work->mcssPokemon[3]);
        MCSS_GetScale(work->mcssPokemon[3], (u32 *)(&peerVec));
        peerVec.x *= 1.2;
        peerVec.y *= 1.2;
        MCSS_SetScale(work->mcssPokemon[3], (u32 *)(&peerVec));
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x154)) {
        slideBeginVec.x = -0x32000;
        slideBeginVec.y = -0x37000;
        slideBeginVec.z = 0xA000;
        POKETRADE_MCSS_SlideBegin(work->slide[0], (POKETRADE_DEMO_UP_PassThrough(0x1C)), &slideBeginVec);
        slideBeginVec.x = 0x3C000;
        slideBeginVec.y = 0x5000;
        slideBeginVec.z = -0xA000;
        POKETRADE_MCSS_SlideBegin(work->slide[1], (POKETRADE_DEMO_UP_PassThrough(0x1C)), &slideBeginVec);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x170)) {
        POKETRADE_DEMO_UP_DeleteSlide(work, 0);
        POKETRADE_DEMO_UP_DeleteSlide(work, 1);
        swapVec.x = -0x96000;
        swapVec.y = -0x37000;
        swapVec.z = 0;
        POKETRADE_SAVE_FreeIfSet(work->slide[0]);
        work->slide[0] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[2]), (POKETRADE_DEMO_UP_PassThrough(0x2E)), &swapVec, work->heapId);
        swapVec.x = 0x96000;
        swapVec.y = 0x5000;
        swapVec.z = 0;
        POKETRADE_SAVE_FreeIfSet(work->slide[1]);
        work->slide[1] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[3]), (POKETRADE_DEMO_UP_PassThrough(0x2E)), &swapVec, work->heapId);
        work->slide[0]->wobbleEnabled = 1;
        work->slide[1]->wobbleEnabled = 1;
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x1B2)) {
        GFL_HEAP_Free(work->slide[0]);
        work->slide[0] = 0;
        MCSS_ResetVanishFlag(work->mcssPokemon[0]);
        MCSS_SetPaletteFade(work->mcssPokemon[0], 0, 0, 0, 0x7FFF);
        leftMonVec.x = -0x96000;
        leftMonVec.y = 0x5000;
        leftMonVec.z = -0xA000;
        MCSS_SetPosition(work->mcssPokemon[0], (u32 *)(&leftMonVec));
        leftMonVec.x = 0x3C000;
        leftMonVec.y = 0x5000;
        leftMonVec.z = -0xA000;
        POKETRADE_SAVE_FreeIfSet(work->slide[0]);
        work->slide[0] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[0]), (POKETRADE_DEMO_UP_PassThrough(0x67)), &leftMonVec, work->heapId);
        MCSS_GetScale(work->mcssPokemon[0], (u32 *)(&leftMonVec));
        leftMonVec.x *= 1.2;
        leftMonVec.y *= 1.2;
        MCSS_SetScale(work->mcssPokemon[0], (u32 *)(&leftMonVec));
        GFL_HEAP_Free(work->slide[1]);
        work->slide[1] = 0;
        MCSS_ResetVanishFlag(work->mcssPokemon[1]);
        rightMonVec.x = 0x96000;
        rightMonVec.y = -0x37000;
        rightMonVec.z = 0xA000;
        MCSS_SetPosition(work->mcssPokemon[1], (u32 *)(&rightMonVec));
        rightMonVec.x = -0x2D000;
        rightMonVec.y = -0x37000;
        rightMonVec.z = 0xA000;
        POKETRADE_SAVE_FreeIfSet(work->slide[1]);
        work->slide[1] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[1]), (POKETRADE_DEMO_UP_PassThrough(0x67)), &rightMonVec, work->heapId);
        MCSS_GetScale(work->mcssPokemon[1], (u32 *)(&rightMonVec));
        rightMonVec.x *= 1.2;
        rightMonVec.y *= 1.2;
        MCSS_SetScale(work->mcssPokemon[1], (u32 *)(&rightMonVec));
        work->slide[0]->wobbleEnabled = 1;
        work->slide[1]->wobbleEnabled = 1;
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x1F8)) {
        POKETRADE_MCSS_SlideBegin(work->slide[0], (POKETRADE_DEMO_UP_PassThrough(0x80)), &work->slide[0]->target);
        POKETRADE_MCSS_SlideBegin(work->slide[1], (POKETRADE_DEMO_UP_PassThrough(0x80)), &work->slide[1]->target);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x27D)) {
        POKETRADE_DEMO_UP_DeleteSlide(work, 0);
        POKETRADE_DEMO_UP_DeleteSlide(work, 1);
        exitVec.x = 0x3C000;
        exitVec.y = 0x64000;
        exitVec.z = -0xA000;
        POKETRADE_SAVE_FreeIfSet(work->slide[0]);
        work->slide[0] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[0]), (POKETRADE_DEMO_UP_PassThrough(7)), &exitVec, work->heapId);
        exitVec.x = -0x2D000;
        exitVec.y = -0xA0000;
        exitVec.z = 0xA000;
        POKETRADE_SAVE_FreeIfSet(work->slide[1]);
        work->slide[1] = POKETRADE_MCSS_SlideCreate((void *)(work->mcssPokemon[1]), (POKETRADE_DEMO_UP_PassThrough(7)), &exitVec, work->heapId);
    }
    POKETRADE_DEMO_UP_PassThrough(0x48B);
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x48B + 3)) {
        if (work->ownSameMon == 0) {
            POKETRADE_DEMO_UP_ResetMonSlide(work, 3);
            POKETRADE_DEMO_UP_SetMonSlide(work, 3);
            MCSS_SetPaletteFade(work->mcssPokemon[3], 0x10, 0x10, 0, 0x7FFF);
        } else {
            POKETRADE_DEMO_UP_ResetMonSlide(work, 3);
            MCSS_SetVanishFlag(work->mcssPokemon[3]);
            POKETRADE_DEMO_UP_ResetMonSlide(work, 1);
            POKETRADE_DEMO_UP_SetMonSlide(work, 3);
            MCSS_SetPaletteFade(work->mcssPokemon[1], 0x10, 0x10, 0, 0x7FFF);
        }
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x48F)) {
        MCSS_SetPaletteFade(work->mcssPokemon[3], 8, 8, 0, 0x7FFF);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x490)) {
        MCSS_SetPaletteFade(work->mcssPokemon[3], 0, 0, 0, 0x7FFF);
    }
    if (POKETRADE_DEMO_UP_PassThrough(0x48E) < work->waitCounter && work->ownSameMon != 0 && work->slide[3] != 0
        && work->slide[3]->frame == 9) {
        MCSS_GetPosition(work->mcssPokemon[1], (u32 *)(&copyPosVec));
        MCSS_SetPosition(work->mcssPokemon[3], (u32 *)(&copyPosVec));
        MCSS_ResetVanishFlag(work->mcssPokemon[3]);
        MCSS_SetVanishFlag(work->mcssPokemon[1]);
        *(void **)work->slide[3] = work->mcssPokemon[3];
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x4A0)) {
        MCSS_ResetAnmStopFlag(work->mcssPokemon[3]);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x28B)) {
        WIPE_SYS_Start(0, 0, 0, 0x7FFF, (u32)POKETRADE_DEMO_UP_PassThrough(0xA), 1, work->heapId);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x2B5)) {
        WIPE_SYS_Start(0, 1, 1, 0x7FFF, (u32)POKETRADE_DEMO_UP_PassThrough(0x19), 1, work->heapId);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x380)) {
        WIPE_SYS_Start(0, 0, 0, 0x7FFF, (u32)POKETRADE_DEMO_UP_PassThrough(0x1E), 1, work->heapId);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x3CA)) {
        WIPE_SYS_Start(0, 1, 1, 0x7FFF, (u32)POKETRADE_DEMO_UP_PassThrough(0x1E), 1, work->heapId);
    }
    if (work->waitCounter == POKETRADE_DEMO_UP_PassThrough(0x4C1)) {
        POKETRADE_DEMO_UP_DeleteSlide(work, 0);
        POKETRADE_DEMO_UP_DeleteSlide(work, 1);
        POKETRADE_3D_RemoveCurrentUnit(work);
        POKETRADE_PROC_SetStep(work, POKETRADE_DEMO_UP_StepReleaseUnit);
    }
    POKETRADE_MCSS_SlideUpdate(work->slide[0], work);
    POKETRADE_MCSS_SlideUpdate(work->slide[1], work);
    POKETRADE_MCSS_SlideUpdate(work->slide[2], work);
    POKETRADE_MCSS_SlideUpdate(work->slide[3], work);
}

void POKETRADE_DEMO_DOWN_StepFade(s8 *fade)
{
    s32 value;

    if (fade == 0) {
        return;
    }
    if (fade[0] >= fade[1]) {
        fade[1]++;
        value = ((fade[3] - fade[2]) << 12) / fade[0];
        value = value * fade[1] / 4096;
        G2x_SetBlendBrightness_(REG_BLDCNT_ADDR, 0x1E, value);
        G2x_SetBlendBrightness_(REG_DB_BLDCNT_ADDR, 0x1F, value);
    }
}

void POKETRADE_DEMO_DOWN_CompareSideMon(TradeWork *work, u8 *outSame, u8 *outFlag, struct MyStatus *key, int enemy)
{
    int which;
    void *mon;
    u32 id;
    u32 a;
    u32 b;
    u32 egg;
    struct PersonalData *h;
    u32 flag;

    if (enemy != 0) {
        if (POKETRADE_PROC_IsHostSide(work) != 0) {
            which = 1;
        } else {
            which = 0;
        }
    } else {
        if (POKETRADE_PROC_IsHostSide(work) != 0) {
            which = 0;
        } else {
            which = 1;
        }
    }
    mon = POKETRADE_PROC_GetSideMon(work, which);
    id = POKE_TOOL_GetPartyValue(mon, 7, 0);
    a = POKE_TOOL_GetPartyValue(mon, 0xAB, 0);
    b = POKE_TOOL_GetPartyValue(mon, 0x6F, 0);
    egg = POKE_TOOL_GetPartyValue(mon, 0x4C, 0);
    if (egg == 0) {
        h = POKE_PERSONAL_Create((u16)a, (u16)b, work->heapId);
        flag = POKE_PERSONAL_GetParam((struct PersonalData *)h, 0x10);
        POKE_PERSONAL_Delete((void *)h);
    }
    if (egg != 0) {
        *outFlag = 1;
    } else if (flag != 0) {
        *outFlag = 1;
    } else {
        *outFlag = 0;
    }
    if (id != MYSTATUS_GetId((struct MyStatus *)key)) {
        *outSame = 0;
    } else {
        *outSame = 1;
    }
}

void POKETRADE_DEMO_DOWN_CreateUnitActor(TradeWork *work)
{
    struct ClactActor *v = work->particleManager->actor;
    if (v == 0) {
        ClactActorPos s;
        s.x = 0x80;
        s.y = 0x63;
        s.animSeq = 0;
        s.drawPriority = 0;
        s.bgPriority = 0;
        work->particleManager->actor =
            (void *)CLACT_CreateActor(work->clactSystem,
                          work->cellAnimB,
                          work->paletteSpare,
                          work->cellAnimSpare,
                          (const struct ActorInitParam *)&s, 0, work->heapId);
        CLACT_SetActorAutoAnim((struct ClactActor *)work->particleManager->actor, 1);
        CLACT_SetActorDrawEnable((struct ClactActor *)work->particleManager->actor, 1);
    } else {
        CLACT_RestartActorAnim((struct ClactActor *)v);
    }
}

void POKETRADE_DEMO_DOWN_LoadUnitResources(TradeWork *work)
{
    void *h = ARC_TOOL_CreateHandle(0x67, work->heapId);
    work->cellAnimB = CLACT_RegisterCharacter(h, 2, 0, 0, work->heapId);
    work->paletteSpare = CLACT_RegisterPaletteEx(h, 3, 0, 0xE0, 0, 1, work->heapId);
    work->cellAnimSpare = CLACT_RegisterCellAnim(h, 1, 0, work->heapId);
    ARC_TOOL_DeleteHandle(h);
    work->particleManager->actor = 0;
}

/*
 * Releases the registered character, palette and cell animation
 * (CLACT_ReleaseCharacter / ReleasePalette / ReleaseCellAnim, ids at
 * +0x8a8/+0x88c/+0x8bc, base 0x8a8 the single pool word) and deletes the
 * actor at +0xb0 of the +0xc record; every slot clears to zero. Non-SDK deps are the matched ov118
 * POKETRADE_DEMO_DOWN_ReleaseUnit callers' targets; this is the first callee of POKETRADE_DEMO_MIDDLE_StepEndScene.
 *
 * Addresses are Black-image addresses.
 */
void POKETRADE_DEMO_DOWN_ReleaseUnit(TradeWork *work)
{
    TradeWork *b = work;

    if (b->particleManager->actor != 0)
        CLACT_DeleteActor(b->particleManager->actor);
    if (b->cellAnimB != 0) {
        CLACT_ReleaseCharacter((u32)b->cellAnimB);
        CLACT_ReleasePalette((u32)b->paletteSpare);
        CLACT_ReleaseCellAnim((u32)b->cellAnimSpare);
    }
    b->cellAnimB = 0;
    b->paletteSpare = 0;
    b->cellAnimSpare = 0;
    b->particleManager->actor = 0;
}

int POKETRADE_DEMO_DOWN_PassThrough(int value) { return value; }

void POKETRADE_DEMO_DOWN_SetFrame(TradeWork *work, u32 frame) { work->waitCounter = frame; }

void POKETRADE_DEMO_DOWN_SetFinishFlag(TradeWork *work) { work->repeatCounter = 1; }

void POKETRADE_DEMO_DOWN_StepStartPlayback(TradeWork *work)
{
    POKETRADE_3D_FadeTexturePalette(work);
    if (work->mcssAnimStopped == 1) {
        POKETRADE_DEMO_DOWN_CompareSideMon(work, &work->enemySameMon, &work->enemySpecialMon, (struct MyStatus *)work->playerStatus, 1);
        POKETRADE_DEMO_DOWN_CompareSideMon(work, &work->ownSameMon, &work->ownSpecialMon, (struct MyStatus *)work->trainerRecord, 0);
        POKETRADE_3D_RemoveCurrentUnit(work);
        if (POKETRADE_PROC_IsNetSession(work) != 0) {
            GFL_NET_HANDLE_SetTimingSyncRange((struct GFLNetHandle *)GFL_NET_HANDLE_GetCurrentHandle(), 0x11, 8);
            POKETRADE_PROC_SetStep(work, POKETRADE_DEMO_DOWN_StepWaitSync);
        } else {
            POKETRADE_PROC_SetStep(work, POKETRADE_DEMO_COMMON_StepBeginPlayback);
        }
    }
}

void POKETRADE_DEMO_DOWN_StepWaitSync(TradeWork *work)
{
    if (GFL_NET_HANDLE_IsTimingSyncRange((struct GFLNetHandle *)GFL_NET_HANDLE_GetCurrentHandle(), 0x11, 8) != 0) {
        POKETRADE_PROC_SetStep(work, POKETRADE_DEMO_COMMON_StepBeginPlayback);
    }
}

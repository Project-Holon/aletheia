/*
 * file:     egg_demo_graphic.c
 * unit:     yes
 * function: EGG_DEMO_GRAPHIC_Create, EGG_DEMO_GRAPHIC_Delete, EGG_DEMO_GRAPHIC_Draw, EGG_DEMO_GRAPHIC_Draw3d, EGG_DEMO_GRAPHIC_DrawEnd, EGG_DEMO_GRAPHIC_GetClactBank2, EGG_DEMO_GRAPHIC_VBlank, EGG_DEMO_GRAPHIC_InitBg, EGG_DEMO_GRAPHIC_DeleteBg, EGG_DEMO_GRAPHIC_Noop, EGG_DEMO_GRAPHIC_TickDisplay, EGG_DEMO_GRAPHIC_InitClact, EGG_DEMO_GRAPHIC_DeleteClact, EGG_DEMO_GRAPHIC_DrawClact, EGG_DEMO_GRAPHIC_VBlankClact, EGG_DEMO_GRAPHIC_GetClactBank, EGG_DEMO_GRAPHIC_InitG3d, EGG_DEMO_GRAPHIC_DeleteG3d, EGG_DEMO_GRAPHIC_DrawG3d, EGG_DEMO_GRAPHIC_DrawG3dEnd
 * address:  0x021F63CC
 * region:   ov215
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Cut from egg_demo_view.c by tools/splitfile.py.
 *
 * symbols:
 *   GFL_HEAP_Alloc 0x02030734 arm
 *   MI_CpuFill8 0x02082BCC arm
 *   BG_SYS_ClearGraphicsMemory 0x0204335C arm
 *   BG_SYS_SetVramBanks 0x020433E0 arm
 *   BG_SYS_SetLcdSwap 0x0204363C arm
 *   BG_SYS_ResetSubDisplay 0x0204361C arm
 *   BG_SYS_ClearMainPlanes 0x020434CC arm
 *   BG_SYS_ClearSubPlanes 0x02043588 arm
 *   GF_FONT_InitTextColor 0x0201DD60 thumb
 *   GFL_USE_AddMainTask 0x020056A0 thumb
 *   d_021F73E0 0x021F73E0 data a4
 *   d_021F71C4 0x021F71C4 data a4
 *   TCB_DeleteTask 0x02030EAC arm
 *   GF_FONT_SetDefaultTextColor 0x0201DD68 thumb
 *   GFL_HEAP_Free 0x020307B0 arm
 *   BG_SYS_Create 0x0203F8F4 arm
 *   BMP_WIN_Init 0x02045088 arm
 *   BG_SYS_SetGraphicsMode 0x0203FC28 arm
 *   BG_SYS_InitBgLayer 0x0203FCA0 arm
 *   BG_SYS_FreeSlot 0x020414AC arm
 *   BG_SYS_SetPlaneVisible 0x02040588 arm
 *   d_021F7178 0x021F7178 data a4
 *   d_021F71F4 0x021F71F4 data a4
 *   BG_SYS_FreeLayerBuf 0x020403F4 arm
 *   BMP_WIN_Exit 0x020450C8 arm
 *   BG_SYS_Delete 0x0203F9B4 arm
 *   BG_SYS_Update 0x020419E4 arm
 *   CLACT_InitSystem 0x0204A48C arm
 *   CLACT_CreateUnit 0x0204B100 arm
 *   CLACT_SetUnitDefaultRenderer 0x0204B270 arm
 *   BG_SYS_SetMainPlaneVisible 0x020434DC arm
 *   BG_SYS_SetSubPlaneVisible 0x02043598 arm
 *   CLACT_DeleteUnit 0x0204B1CC arm
 *   CLACT_ExitSystem 0x0204A5AC arm
 *   CLACT_DrawSystem 0x0204A600 arm
 *   CLACT_VBlankSystem 0x0204A648 arm
 *   G3D_SYSTEM_Init 0x02046440 arm
 *   G3D_CAMERA_Create 0x02048A24 arm
 *   EGG_DEMO_MENU_InitGraphics 0x021F6328 thumb ov215
 *   d_020A1EB8 0x020A1EB8 data a2
 *   d_021F7160 0x021F7160 data a4
 *   d_021F7154 0x021F7154 data a4
 *   d_021F716C 0x021F716C data a4
 *   G3D_CAMERA_Delete 0x02048AC4 arm
 *   G3D_SYSTEM_Exit 0x02046788 arm
 *   G3D_SYSTEM_DrawStart 0x02047964 arm
 *   G3D_CAMERA_Reset 0x02048AD0 arm
 *   G3D_SYSTEM_ApplyLookAt 0x020479D8 arm
 *   G3D_SYSTEM_DrawEnd 0x02047970 arm
 */
#include "../types.h"
#include "../arm9/clact.h"
#include "egg_demo_types.h"

#include "../arm9/bg_sys.h"

struct Cfg;

struct Bank;

struct Light;

struct BgConfig { unsigned layer; struct BgTemplate template; unsigned type,enable; };

struct EggDemoGraphicVec3 { unsigned x,y,z; };

/* Actor part of the EGG_DEMO_GRAPHIC work (the 16-byte work is struct EggDemoGraphic below). */
struct EggDemoClact {
    struct Bank *unit;
};

struct EggDemoG3d {
    void *camera;
};

struct EggDemoGraphic {
    u32 bgWork;
    struct EggDemoClact clact;
    struct EggDemoG3d g3d;
    struct Node *vblankTask;
};

struct TcbTask;
struct ClactSysInit;
struct DispVramCfg;
struct Unit;
struct G3dCamera;
#include "../arm9/tcb_list.h"
#include "../ov021/scrcmd_msgwin.h"
#include "../arm9/gfl_heap_wrap.h"

#include "../arm9/mi_memory.h"







#include "../arm9/gf_font.h"
struct TcbTask;

#include "../arm9/gfl_use.h"
struct TcbTask;





#include "../arm9/bmp_win.h"








struct DispVramCfg;
struct SysInit;










#include "egg_demo_menu.h"

/* The DS code was built against other parameter widths for G3D_SYSTEM_Init (the original prototypes); the header differs. The host build uses the header. */
#ifdef __MWERKS__
extern void G3D_SYSTEM_Init(unsigned,unsigned,unsigned,unsigned,u16,unsigned,void (*)(void));
#else
#include "../arm9/g3d_system.h"
#endif

#include "../arm9/g3d_camera.h"



struct G3dCamera;




char *EGG_DEMO_GRAPHIC_Create(unsigned mode,u16 heap);

void EGG_DEMO_GRAPHIC_Delete(char *p);

void EGG_DEMO_GRAPHIC_Draw(char *a);

void EGG_DEMO_GRAPHIC_Draw3d(char *p);

void EGG_DEMO_GRAPHIC_DrawEnd(char *p);

struct Bank *EGG_DEMO_GRAPHIC_GetClactBank2(char *p);

void EGG_DEMO_GRAPHIC_VBlank(struct TcbTask *unused, void *arg);

void EGG_DEMO_GRAPHIC_InitBg(void *out, u16 heap);

void EGG_DEMO_GRAPHIC_DeleteBg(void *p);

void EGG_DEMO_GRAPHIC_Noop(void *unused);

void EGG_DEMO_GRAPHIC_TickDisplay(void *unused);

void EGG_DEMO_GRAPHIC_InitClact(unsigned char *p, struct DispVramCfg *a, u32 b);

void EGG_DEMO_GRAPHIC_DeleteClact(char *p);

void EGG_DEMO_GRAPHIC_DrawClact(void *unused);

void EGG_DEMO_GRAPHIC_VBlankClact(void *unused);

struct Bank *EGG_DEMO_GRAPHIC_GetClactBank(void *p);

void EGG_DEMO_GRAPHIC_InitG3d(void **out,u16 heap);

void EGG_DEMO_GRAPHIC_DeleteG3d(int *p);

void EGG_DEMO_GRAPHIC_DrawG3d(void *p);

void EGG_DEMO_GRAPHIC_DrawG3dEnd(void *p);

extern const char d_021F73E0[];

extern const unsigned d_021F71C4[];

extern const unsigned d_021F7178[];

extern const struct BgConfig d_021F71F4[];

extern const s16 d_020A1EB8[];

extern const struct EggDemoGraphicVec3 d_021F7160,d_021F7154,d_021F716C;

/*
 * volatile: hardware 021F63F2,63F4,63F8,6400,6402,6406.
 */
char *EGG_DEMO_GRAPHIC_Create(unsigned mode,u16 heapId)
{
    char *work;
    work=GFL_HEAP_Alloc(heapId,sizeof(struct EggDemoGraphic),0,d_021F73E0,466);
    MI_CpuFill8(work,0,sizeof(struct EggDemoGraphic));
    *(volatile u16 *)0x04000050=0;
    *(volatile u16 *)0x04001050=0;
    *(volatile unsigned *)0x04000000 &=0xFFFF1FFF;
    *(volatile unsigned *)0x04001000 &=0xFFFF1FFF;
    BG_SYS_ClearGraphicsMemory(0);
    BG_SYS_SetVramBanks((const struct DispVram *)d_021F71C4);
    BG_SYS_SetLcdSwap(mode);
    BG_SYS_ResetSubDisplay();
    BG_SYS_ClearMainPlanes();
    BG_SYS_ClearSubPlanes();
    GF_FONT_InitTextColor();
    EGG_DEMO_GRAPHIC_InitBg(work,heapId);
    EGG_DEMO_GRAPHIC_InitClact((unsigned char *)&((struct EggDemoGraphic *)work)->clact,(struct DispVramCfg *)d_021F71C4,heapId);
    EGG_DEMO_GRAPHIC_InitG3d((void **)&((struct EggDemoGraphic *)work)->g3d,heapId);
    ((struct EggDemoGraphic *)work)->vblankTask=(struct Node *)GFL_USE_AddMainTask(EGG_DEMO_GRAPHIC_VBlank,(void *)work,0);
    return work;
}

void EGG_DEMO_GRAPHIC_Delete(char *work)
{
    TCB_DeleteTask((struct TcbTask *)(((struct EggDemoGraphic *)work)->vblankTask));
    EGG_DEMO_GRAPHIC_DeleteG3d((int *)&((struct EggDemoGraphic *)work)->g3d);
    EGG_DEMO_GRAPHIC_DeleteClact((char *)&((struct EggDemoGraphic *)work)->clact);
    EGG_DEMO_GRAPHIC_DeleteBg(work);
    GF_FONT_SetDefaultTextColor();
    *(volatile u16 *)0x04000050=0;
    *(volatile u16 *)0x04001050=0;
    *(volatile unsigned *)0x04000000 &= 0xFFFF1FFF;
    *(volatile unsigned *)0x04001000 &= 0xFFFF1FFF;
    MI_CpuFill8(work,0,sizeof(struct EggDemoGraphic));
    GFL_HEAP_Free(work);
}

void EGG_DEMO_GRAPHIC_Draw(char *work)
{
    EGG_DEMO_GRAPHIC_DrawClact((char *)&((struct EggDemoGraphic *)work)->clact);
    EGG_DEMO_GRAPHIC_Noop(work);
}

void EGG_DEMO_GRAPHIC_Draw3d(char *work){EGG_DEMO_GRAPHIC_DrawG3d((char *)&((struct EggDemoGraphic *)work)->g3d);}

void EGG_DEMO_GRAPHIC_DrawEnd(char *work){EGG_DEMO_GRAPHIC_DrawG3dEnd((char *)&((struct EggDemoGraphic *)work)->g3d);}

struct Bank *EGG_DEMO_GRAPHIC_GetClactBank2(char *work){return EGG_DEMO_GRAPHIC_GetClactBank((char *)&((struct EggDemoGraphic *)work)->clact);}

void EGG_DEMO_GRAPHIC_VBlank(struct TcbTask *unused, void *arg)
{
    char *work = arg;
    EGG_DEMO_GRAPHIC_TickDisplay(work);
    EGG_DEMO_GRAPHIC_VBlankClact((char *)&((struct EggDemoGraphic *)work)->clact);
}

void EGG_DEMO_GRAPHIC_InitBg(void *bgWork,u16 heapId)
{
    unsigned i;
    MI_CpuFill8(bgWork,0,4);
    BG_SYS_Create(heapId);
    BMP_WIN_Init(heapId);
    BG_SYS_SetGraphicsMode((struct DispConfig *)d_021F7178);
    for(i=0;i<6;i++) {
        BG_SYS_InitBgLayer((u8)d_021F71F4[i].layer,&d_021F71F4[i].template,(u8)d_021F71F4[i].type);
        BG_SYS_FreeSlot(d_021F71F4[i].layer);
        BG_SYS_SetPlaneVisible(d_021F71F4[i].layer,d_021F71F4[i].enable);
    }
}

/*
 * evidence: the caller truncates the 020403F4 argument with lsl/lsr #24,
 * so its extern is u8 although the callee's own source uses a word.
 * lever: a named unsigned byte-address base keeps the table in r4 and
 * index in r5; the inline address swaps them, and word indexing adds lsl #2.
 */
void EGG_DEMO_GRAPHIC_DeleteBg(void *bgWork){uptr base=(uptr)d_021F71F4;unsigned i;for(i=0;i<6;i++)BG_SYS_FreeLayerBuf((unsigned char)(*(const unsigned *)(base+i*44)));BMP_WIN_Exit();BG_SYS_Delete();MI_CpuFill8(bgWork,0,4);}

/*
 * extent: two-byte alignment padding follows the body.
 */
void EGG_DEMO_GRAPHIC_Noop(void *unused){}

void EGG_DEMO_GRAPHIC_TickDisplay(void *unused){BG_SYS_Update();}

void EGG_DEMO_GRAPHIC_InitClact(unsigned char *clact, struct DispVramCfg *resource, u32 heapId)
{
    MI_CpuFill8(clact, 0, sizeof(struct EggDemoClact));
    CLACT_InitSystem((const struct ClactSysInit *)((struct SysInit *)0x021F7188), (const struct DispVramCfg *)resource, heapId);
    ((struct EggDemoClact *)clact)->unit = (struct Bank *)CLACT_CreateUnit(0x80, 0, heapId);
    CLACT_SetUnitDefaultRenderer((struct Unit *)(((struct EggDemoClact *)clact)->unit));
    BG_SYS_SetMainPlaneVisible(0x10, 1);
    BG_SYS_SetSubPlaneVisible(0x10, 1);
}

void EGG_DEMO_GRAPHIC_DeleteClact(char *clact){CLACT_DeleteUnit((struct Unit *)(((struct EggDemoClact *)clact)->unit));CLACT_ExitSystem();MI_CpuFill8(clact,0,sizeof(struct EggDemoClact));}

void EGG_DEMO_GRAPHIC_DrawClact(void *unused){CLACT_DrawSystem();}

/*
 * extent: includes cleared tiny follower EGG_DEMO_GRAPHIC_GetClactBank; no further code included.
 */
void EGG_DEMO_GRAPHIC_VBlankClact(void *unused){CLACT_VBlankSystem();}

struct Bank *EGG_DEMO_GRAPHIC_GetClactBank(void *clact){return ((struct EggDemoClact *)clact)->unit;}

/*
 * evidence: 46440 heap extern widened; original stores full r1 at sp+4.
 */
void EGG_DEMO_GRAPHIC_InitG3d(void **g3d,u16 heapId)
{
    G3D_SYSTEM_Init(0,2,0,1,0,heapId,EGG_DEMO_MENU_InitGraphics);
    ((struct EggDemoG3d *)g3d)->camera=G3D_CAMERA_Create(0,d_020A1EB8[6],d_020A1EB8[7],0x1555,0,4096,4194304,0,(VecFx32 *)&d_021F7160,(VecFx32 *)&d_021F7154,(VecFx32 *)&d_021F716C,heapId);
}

void EGG_DEMO_GRAPHIC_DeleteG3d(int *g3d)
{
    G3D_CAMERA_Delete(((struct EggDemoG3d *)g3d)->camera);
    G3D_SYSTEM_Exit();
}

/*
 * extent: includes cleared tiny follower EGG_DEMO_GRAPHIC_DrawG3dEnd; no further code included.
 */
void EGG_DEMO_GRAPHIC_DrawG3d(void *g3d){G3D_SYSTEM_DrawStart();G3D_CAMERA_Reset(((struct EggDemoG3d *)g3d)->camera);G3D_SYSTEM_ApplyLookAt();}

void EGG_DEMO_GRAPHIC_DrawG3dEnd(void *unused){G3D_SYSTEM_DrawEnd();}

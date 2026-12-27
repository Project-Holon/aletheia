/*
 * function: BOX2_MAIN_StateMachineDrag
 * address:  0x021E0ABC
 * packet:   pkt_ov170_021E0ABC
 * region:   ov170
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Same state-machine family as src/matched/ov170_func_021DFA30.c.  The spill
 * slots of `first` and `flag` follow declaration order (later declaration,
 * lower address), and the two identical "fall back to p[0x16]" arms are an
 * if/else-if that the compiler tail-merges (bne then b), not one `||`.
 *
 * symbols:
 *   BOX2_UI_StepListMove 0x021EF5C4 thumb
 *   BOX2_UI_StepPartyFrame 0x021EF400 thumb
 *   BOX2_SEQ_SetActorAnim 0x021EA878 thumb
 *   BOX2_SEQ_SetActorAffineMode 0x021ED108 thumb
 *   BOX2_SEQ_SetActorAnimSeq 0x021EBFA8 thumb
 *   BOX2_SEQ_SetActorDrawEnable 0x021EC000 thumb
 *   BOX2_UI_SlideListIn 0x021EF534 thumb
 *   BOX2_SEQ_IsActorAnimActive 0x021EBFEC thumb
 *   BOX2_SEQ_ShowHandSlots 0x021ED2F4 thumb
 *   TOUCHPANEL_GetPointCont 0x02035CB8 arm
 *   BOX2_UI_IsPartyFrameRight 0x021EF45C thumb
 *   BOX2_MAIN_HitBoxGrid 0x021DF1DC thumb
 *   BOX2_MAIN_HitPartySlots 0x021DF228 thumb
 *   BOX2_MAIN_CompareSlots 0x021DDE80 thumb
 *   BOX2_MAIN_StartHandMotionToBoxSlot 0x021DEA3C thumb
 *   BOX2_MAIN_IsWrappedDistance 0x021DD210 thumb
 *   BOX2_SEQ_LoadMonIcon 0x021EC35C thumb
 *   BOX2_MAIN_GetBoxWallpaper 0x021DEDCC thumb
 *   BOX2_MAIN_SetBoxScroll 0x021DEC98 thumb
 *   BOX2_UI_GetBoxSlotPoint 0x021EF180 thumb
 *   BOX2_UI_PutPartyFrameRightLow 0x021EF35C thumb
 *   BOX2_UI_RaisePartyFrame 0x021EF36C thumb
 *   BOX2_SEQ_PlacePartyIconsLeftLow 0x021EC5A0 thumb
 *   BOX2_SEQ_SetSlotActors 0x021ECB20 thumb
 *   GFL_USE_PlaySeDefaultVolume 0x020061E4 thumb
 *   BOX2_UI_MoveCursor 0x021EE364 thumb
 *   CURSOR_MOVE_ClearSkipBit 0x02026124 thumb
 *   BOX2_UI_SetActors678Mode 0x021EE038 thumb
 *   BOX2_UI_GetCloseButtonHit 0x021EF1B4 thumb
 *   BOX2_MAIN_StepToAdjacentBox 0x021DD16C thumb
 *   BOX2_MAIN_MoveCursorTo 0x021E0FB0 thumb
 *   BOX2_MAIN_StepScrollToPrevBox 0x021E00C4 thumb
 *   BOX2_MAIN_StepScrollToNextBox 0x021E0128 thumb
 *   BOX2_MAIN_StepHandMotionToSlot 0x021DEAFC thumb
 *   BOX2_SEQ_ShowIconOutline 0x021ED6E4 thumb
 *   d_021EF79C 0x021EF79C data a1
 */

typedef struct {
    unsigned char pad[0xC];
    unsigned short state;
    unsigned short timer;
} Blk;

struct WinMgr;
extern int BOX2_UI_StepListMove(struct WinMgr *mgr);
extern int BOX2_UI_StepPartyFrame(unsigned char *p);
extern void BOX2_SEQ_SetActorAnim(unsigned char *p, int v);
extern void BOX2_SEQ_SetActorAffineMode(char *w, int on);
extern void BOX2_SEQ_SetActorAnimSeq(char *w, int i, int v);
extern void BOX2_SEQ_SetActorDrawEnable(char *w, int i, int v);
extern void BOX2_UI_SlideListIn(struct WinMgr *mgr);
extern unsigned int BOX2_SEQ_IsActorAnimActive(char *p, int i);
extern void BOX2_SEQ_ShowHandSlots(char *w);
extern unsigned TOUCHPANEL_GetPointCont(unsigned *outA, unsigned *outB);
extern int BOX2_UI_IsPartyFrameRight(struct WinMgr *mgr);
extern int BOX2_MAIN_HitBoxGrid(short x, int y);
extern int BOX2_MAIN_HitPartySlots(short x, short y, const unsigned char *r);
extern const unsigned char d_021EF79C[];
extern int BOX2_MAIN_CompareSlots(unsigned char *p, unsigned a, unsigned b);
extern void BOX2_MAIN_StartHandMotionToBoxSlot(int a, int b, int c, int d);
extern int BOX2_MAIN_IsWrappedDistance(unsigned char *p, unsigned a, unsigned b);
extern void BOX2_SEQ_LoadMonIcon(char **p, int box);
extern int BOX2_MAIN_GetBoxWallpaper(char *p, int box);
extern void BOX2_MAIN_SetBoxScroll(char *p, void *a, int dir);
extern int BOX2_UI_GetBoxSlotPoint(int a, int b);
extern void BOX2_UI_PutPartyFrameRightLow(struct WinMgr *mgr);
extern void BOX2_UI_RaisePartyFrame(struct WinMgr *mgr);
extern void BOX2_SEQ_PlacePartyIconsLeftLow(char **p, int flag);
extern void BOX2_SEQ_SetSlotActors(char *p, int f, int c);
extern void GFL_USE_PlaySeDefaultVolume(unsigned se);
extern void BOX2_UI_MoveCursor(char **p, int idx, int v);
typedef unsigned int   u32;
struct Sound;
extern void CURSOR_MOVE_ClearSkipBit(struct Sound *obj, u32 idx);
extern void BOX2_UI_SetActors678Mode(char *p, int a, int b, int c);
extern int BOX2_UI_GetCloseButtonHit(void);
extern void BOX2_MAIN_StepToAdjacentBox(unsigned char *p, int dir);
extern void BOX2_MAIN_MoveCursorTo(char *w, int x, int y);
extern int BOX2_MAIN_StepScrollToPrevBox(char *p);
extern int BOX2_MAIN_StepScrollToNextBox(char *p);
extern int BOX2_MAIN_StepHandMotionToSlot(int a);
extern void BOX2_SEQ_ShowIconOutline(char **p, int v);

#define WORK(p) (*(char **)((p) + 0x2C))
#define MGR(p) (*(struct WinMgr **)(WORK(p) + 0x74))
#define CNT(p) (*(unsigned short *)(WORK(p) + 0xA16C))

int BOX2_MAIN_StateMachineDrag(unsigned char *p)
{
    Blk *b = (Blk *)(WORK(p) + 0x58);
    int busy = BOX2_UI_StepListMove(MGR(p));
    int wait = BOX2_UI_StepPartyFrame(p);
    unsigned x;
    unsigned y;
    switch (b->state) {
    case 0:
        BOX2_SEQ_SetActorAnim(p, (short)CNT(p));
        if (CNT(p) != 0) {
            BOX2_SEQ_SetActorAffineMode(WORK(p), 1);
            BOX2_SEQ_SetActorAnimSeq(WORK(p), 10, 1);
            BOX2_SEQ_SetActorDrawEnable(WORK(p), 10, 1);
            b->state = 1;
        } else {
            BOX2_UI_SlideListIn(MGR(p));
            b->state = 11;
        }
        break;
    case 1:
        if (BOX2_SEQ_IsActorAnimActive(WORK(p), 10) == 1)
            break;
        BOX2_SEQ_SetActorAffineMode(WORK(p), 0);
        BOX2_SEQ_ShowHandSlots(WORK(p));
        b->state = 2;
    case 2:
        if (TOUCHPANEL_GetPointCont(&x, &y) == 0) {
            unsigned first;
            int flag;
            unsigned r;
            int back;
            if (wait == 1 || BOX2_UI_IsPartyFrameRight(MGR(p)) == 1)
                flag = 1;
            else
                flag = 0;
            r = (unsigned short)BOX2_MAIN_HitBoxGrid(*(int *)(WORK(p) + 0xA180), (short)(*(int *)(WORK(p) + 0xA184)));
            if (wait == 0 && BOX2_UI_IsPartyFrameRight(MGR(p)) == 1 && r == 0xFF)
                r = (unsigned short)BOX2_MAIN_HitPartySlots(*(int *)(WORK(p) + 0xA180), *(int *)(WORK(p) + 0xA184), d_021EF79C);
            back = 0;
            first = r;
            if (r == 0xFF) {
                r = p[0x16];
                back = 1;
            } else if (BOX2_MAIN_CompareSlots(p, p[0x16], r) == 0) {
                r = p[0x16];
                back = 1;
            }
            if (flag == 1) {
                BOX2_MAIN_StartHandMotionToBoxSlot((int)p, first, r, 2);
                if (back == 1 && p[0x17] != 0xFF && p[0x17] != p[0x14]) {
                    int dir = BOX2_MAIN_IsWrappedDistance(p, p[0x14], p[0x17]);
                    p[0x14] = p[0x17];
                    BOX2_SEQ_LoadMonIcon((char **)p, p[0x14]);
                    BOX2_MAIN_SetBoxScroll((char *)p, (void *)BOX2_MAIN_GetBoxWallpaper((char *)p, p[0x14]), dir);
                    if (dir == 0)
                        b->state = 5;
                    else
                        b->state = 6;
                } else {
                    b->state = 7;
                }
            } else {
                BOX2_MAIN_StartHandMotionToBoxSlot((int)p, first, r, 0);
                BOX2_UI_SlideListIn(MGR(p));
                b->state = 8;
            }
            b->timer = 0;
            break;
        }
        if (b->timer != 0)
            b->timer--;
        if (busy == 0 && wait == 0 && BOX2_UI_IsPartyFrameRight(MGR(p)) == 0 && p[0x16] != BOX2_UI_GetBoxSlotPoint(x, y)) {
            BOX2_UI_PutPartyFrameRightLow(MGR(p));
            BOX2_UI_RaisePartyFrame(MGR(p));
            BOX2_SEQ_PlacePartyIconsLeftLow((char **)p, 1);
            BOX2_SEQ_SetSlotActors((char *)p, 0x82, 1);
            GFL_USE_PlaySeDefaultVolume(0x669);
            BOX2_UI_MoveCursor((char **)p, 6, p[0x16]);
            CURSOR_MOVE_ClearSkipBit(*(void **)(WORK(p) + 0x70), 0x27);
            CURSOR_MOVE_ClearSkipBit(*(void **)(WORK(p) + 0x70), 0x28);
            BOX2_UI_SetActors678Mode((char *)p, 2, 1, 1);
            p[0x1E] = 0;
            *(unsigned char *)(WORK(p) + 0xA172) = 0;
            *(int *)(WORK(p) + 0xA168) = p[0x16];
            *(int *)(WORK(p) + 0x68) = 0x42;
        }
        if (b->timer == 0) {
            int dir = BOX2_UI_GetCloseButtonHit();
            if (dir == 0) {
                GFL_USE_PlaySeDefaultVolume(0x548);
                BOX2_MAIN_StepToAdjacentBox(p, 0);
                b->state = 3;
            } else if (dir == 1) {
                GFL_USE_PlaySeDefaultVolume(0x548);
                BOX2_MAIN_StepToAdjacentBox(p, 1);
                b->state = 4;
            }
        }
        BOX2_MAIN_MoveCursorTo(WORK(p), x, y);
        break;
    case 3:
        if (BOX2_MAIN_StepScrollToPrevBox((char *)p) == 0) {
            b->timer = 0x10;
            b->state = 2;
        }
        if (TOUCHPANEL_GetPointCont(&x, &y) == 1)
            BOX2_MAIN_MoveCursorTo(WORK(p), x, y);
        break;
    case 4:
        if (BOX2_MAIN_StepScrollToNextBox((char *)p) == 0) {
            b->timer = 0x10;
            b->state = 2;
        }
        if (TOUCHPANEL_GetPointCont(&x, &y) == 1)
            BOX2_MAIN_MoveCursorTo(WORK(p), x, y);
        break;
    case 5:
        if (BOX2_MAIN_StepScrollToPrevBox((char *)p) == 0)
            b->state = 7;
        break;
    case 6:
        if (BOX2_MAIN_StepScrollToNextBox((char *)p) == 0)
            b->state = 7;
        break;
    case 7:
        if (BOX2_MAIN_StepHandMotionToSlot((int)p) == 0) {
            GFL_USE_PlaySeDefaultVolume(0x667);
            b->state = 9;
        }
        break;
    case 8:
        if (BOX2_MAIN_StepHandMotionToSlot((int)p) == 0) {
            GFL_USE_PlaySeDefaultVolume(0x667);
            if (CNT(p) != 0) {
                BOX2_SEQ_SetActorAffineMode(WORK(p), 0);
                BOX2_SEQ_ShowHandSlots(WORK(p));
            }
            BOX2_UI_SetActors678Mode((char *)p, 0, 0, 1);
            b->state = 11;
        }
        break;
    case 9:
        BOX2_SEQ_SetActorAffineMode(WORK(p), 1);
        BOX2_SEQ_SetActorAnimSeq(WORK(p), 10, 2);
        BOX2_SEQ_ShowIconOutline((char **)p, 0);
        b->state = 10;
        break;
    case 10:
        if (BOX2_SEQ_IsActorAnimActive(WORK(p), 10) == 0) {
            BOX2_SEQ_SetActorDrawEnable(WORK(p), 10, 0);
            BOX2_SEQ_SetActorAffineMode(WORK(p), 0);
            b->state = 11;
        }
        break;
    case 11:
        if (busy == 0 && wait == 0) {
            b->state = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/*
 * A whole translation unit, matched as one byte range.
 *
 * unit:     yes
 * function: NNS_SndHandleSetChannelPriority, NNS_SndHandleSetTrackPause, NNS_SndHandleSetTrackMute, NNS_SndHandleSetTrackVolume, NNS_SndHandleSetTrackPitch, NNS_SndHandleSetTrackPan, NNS_SndHandleSetTrackModDepth, NNS_SndHandleSetTrackModSpeed, NNS_SndHandleSetTempoRatio
 * address:  0x2072F88
 * packet:   pkt_02072EA8
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 * blocker:  0x020893E8/0x02089580/0x020895B0/0x02089400/0x0208941C/0x02089438/0x02089454/0x02089470/0x020893B8 each have no witness outside this range: every one of them has exactly one caller and it is the member here that calls it (label-class refusal, and `--suggest-split` cannot help because the call is inside the only function that needs it)
 * symbols:
 *   g_020A5D08       0x20A5D08  data
 *   NNS_SndReadTrackInfo  0x02072894  arm
 *   SND_SetTrackMute  0x02089580  arm
 *   SND_SetTrackMuteEx  0x020895B0  arm
 *
 * Nine members of one dispatch family: a null guard on o->p, then a call that
 *  * passes the object's byte at +0x3c plus the member's own leftover argument
 *  * registers.
 *  *
 *  * The arity is read off the guard's scratch register, which is the only thing
 *  * that distinguishes the members: a two-argument member (r1 live) loads the
 *  * guard into r2, a three-argument one (r1 and r2 live) into r3. Writing the
 *  * unused parameters is what buys the byte:
 *  *
 *  *   struct Obj * volatile p  -> the guard's load and the use's load are two
 *  *   loads; a plain field folds them into one and the member is four bytes
 *  *   short.
 *  *
 *  * NNSi_SndHandleSetSeqNo (0x020730B8), an otherwise identical two-statement member of
 *  * the same family, is NOT in this unit: this front end if-converts a
 *  * two-statement arm and the original used `bxeq lr`, so it stays a DIFF near
 *  * miss. See docs/notes/pkt_02072EA8.c.txt.
 *  *
 *  * Verified with:
 *  *   python tools/match.py tu --src src/pending/unit_02072F88.c --addr 0x02072F88 --arm
 */

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

struct Sub { u8 pad00[0x2c]; u8 b2c; u8 pad2[0x3c - 0x2d]; u8 b3c; };
struct Obj { struct Sub * volatile p; };

extern short g_020A5D08[];
extern void func_020893E8(u8, u32);
extern void SND_SetTrackMute(int playerNo, u32 trackBitMask, int flag);
extern void SND_SetTrackMuteEx(int playerNo, u32 trackBitMask, int mute);
extern void func_02089400(u8, u32, int);
extern void func_0208941C(u8, u32, u32);
extern void func_02089438(u8, u32, u32);
extern void func_02089454(u8, u32, u32);
extern void func_02089470(u8, u32, u32);
extern void func_020893B8(u8, u32);
struct SNDTrackInfo;
extern int NNS_SndReadTrackInfo(int playerNo, int trackNo, struct SNDTrackInfo *trackInfo);

void NNS_SndHandleSetChannelPriority(struct Obj *o, u32 v)
{
    if (o->p == 0) return;
    func_020893E8(o->p->b3c, v);
}

void NNS_SndHandleSetTrackPause(struct Obj *o, u32 v, u32 w)
{
    if (o->p == 0) return;
    SND_SetTrackMute(o->p->b3c, v, w);
}

void NNS_SndHandleSetTrackMute(struct Obj *o, u32 v, u32 w)
{
    if (o->p == 0) return;
    SND_SetTrackMuteEx(o->p->b3c, v, w);
}

void NNS_SndHandleSetTrackVolume(struct Obj *o, u32 v, int a)
{
    if (o->p == 0) return;
    func_02089400(o->p->b3c, v, g_020A5D08[a]);
}

void NNS_SndHandleSetTrackPitch(struct Obj *o, u32 v, u32 w)
{
    if (o->p == 0) return;
    func_0208941C(o->p->b3c, v, w);
}

void NNS_SndHandleSetTrackPan(struct Obj *o, u32 v, u32 w)
{
    if (o->p == 0) return;
    func_02089438(o->p->b3c, v, w);
}

void NNS_SndHandleSetTrackModDepth(struct Obj *o, u32 v, u32 w)
{
    if (o->p == 0) return;
    func_02089454(o->p->b3c, v, w);
}

void NNS_SndHandleSetTrackModSpeed(struct Obj *o, u32 v, u32 w)
{
    if (o->p == 0) return;
    func_02089470(o->p->b3c, v, w);
}

void NNS_SndHandleSetTempoRatio(struct Obj *o, u32 v)
{
    if (o->p == 0) return;
    func_020893B8(o->p->b3c, v);
}

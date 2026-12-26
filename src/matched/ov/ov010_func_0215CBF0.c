/*
 * function: SCRCMD_PROC_CallStarterScreen
 * address:  0x0215CBF0
 * packet:   pkt_ov010_0215CBF0
 * region:   ov010
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * Script command: reads one word from the script stream, boxes it in a
 * 4-byte hand-off record and opens overlay 0xDF over it.
 *
 * 2026-10-05 (D9 lane 02): gPselProcData resolves with the ov223 token (the overlay it points into) on its data line; ov223_id resolves as an overlay id word.
 *
 * 2026-10-05 (wave D8): ov223_id and gPselProcData are data with no witness; not fixable in C. Source re-read against the listing, unchanged.
 *
 * symbols:
 *   SCRIPT_WORK_ReadWorkPointer  0x02159AE8  thumb  ov010
 *   func_02030734  0x02030734  arm
 *   SCRCMD_PROC_StartOverlayProc  0x0215C63C  thumb  ov010
 *   sAllocSiteScrcmdProc     0x021728F0  data  a1
 *   ov223_id       0x000000DF  data
 *   gPselProcData     0x021BC8C4  data  ov223
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u16 *SCRIPT_WORK_ReadWorkPointer(void *a0, void *a1);
extern void *func_02030734(u32 heapId, u32 size, int clear, const char *site, u16 tag);
extern void SCRCMD_PROC_StartOverlayProc(void *c, void *vm, u32 ovId, const void *proc, void *work, u32 arg0, u32 arg1);
extern const char sAllocSiteScrcmdProc[];
extern const u8 gPselProcData[];
extern u8 ov223_id[];

int SCRCMD_PROC_CallStarterScreen(void *c, void *vm)
{
    u32 v;
    u32 *w;

    v = (u32)SCRIPT_WORK_ReadWorkPointer(c, vm);
    w = func_02030734(4, 8, 1, sAllocSiteScrcmdProc, 0x254);
    w[0] = v;
    SCRCMD_PROC_StartOverlayProc(c, vm, (u32)ov223_id, gPselProcData, w, 0, 0);
    return 1;
}

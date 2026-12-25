/*
 * function: POKETRADE_SAVE_BackupSaveControl
 * address:  0x021E0138
 * packet:   pkt_ov119_021E0138
 * region:   ov119
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   GFL_HEAP_Alloc   0x02030734  arm
 *   MI_CpuCopy8    0x02082D44  arm
 *   GAME_DATA_GetSaveControl  0x02012EBC  thumb
 *   WIFI_HISTORY_GetBlockSize  0x02009454  thumb
 *   func_02009470  0x02009470  thumb
 *   gSaveControlAllocTag     0x021E8130  data  ov119
 *
 * Addresses are Black-image addresses.
 */

typedef unsigned short u16;
typedef unsigned int   u32;

struct Big;
struct Sub02009470Obj;
extern void *GFL_HEAP_Alloc(u32 heapId, u32 size, int clear, const char *site, u16 tag);
extern void MI_CpuCopy8(const void *src, void *dst, u32 size);

extern void *GAME_DATA_GetSaveControl(struct Big *p);
extern u32 WIFI_HISTORY_GetBlockSize(void);
extern struct Sub02009470Obj *func_02009470(void *sys);
extern const char gSaveControlAllocTag[];

static inline void GFL_STD_MemCopy(const void *src, void *dst, u32 size)
{
    MI_CpuCopy8(src, dst, size);
}

void *POKETRADE_SAVE_BackupSaveControl(void *sys, u16 heapId)
{
    void *h = GAME_DATA_GetSaveControl(sys);
    void *buf = GFL_HEAP_Alloc(heapId, WIFI_HISTORY_GetBlockSize(), 0, gSaveControlAllocTag, 0x1A0);

    GFL_STD_MemCopy(func_02009470(h), buf, WIFI_HISTORY_GetBlockSize());
    return buf;
}

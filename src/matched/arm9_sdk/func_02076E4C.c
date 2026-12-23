/*
 * function: CARDi_ReadRomWithCPU
 * address:  0x02076E4C
 * packet:   pkt_02076E4C
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 * notes:    reads one 512-byte ROM page per pass. A whole page that starts the
 *            request, lands on a word-aligned buffer and fits the length goes
 *            straight to the caller; anything else goes through CARDi_cache_buf,
 *            whose page number lives in CARDiEnableCacheInvalidationDC so a
 *            later call can reuse it. Each page is pulled word by word from
 *            MCD1 while MCCNT1 stays busy, then the card ID is read for the
 *            pulled-out check. Matched from the disassembly: the out pointer is
 *            declared before the page number so the two land in r5 and r6.
 *            CARDi_cache_buf is 32-byte aligned in the image; without that
 *            attribute on its declaration the compare against it differs.
 *
 * sdk:      CARDi_ReadRomWithCPU
 *
 * symbols:
 *   CARDi_StartRomPageTransfer  0x02076C88  arm
 *   MI_CpuCopy8  0x02082D44  arm
 *   CARDi_ReadRomIDCore  0x02076CD0  arm
 *   CARDi_CheckPulledOutCore  0x02077518  arm
 *   CARDiEnableCacheInvalidationDC  0x020A8498  data
 *   CARDi_cache_buf  0x02150900  data
 */

#include "../include/G_CARDiRomCacheState.h"

typedef unsigned char u8;
typedef unsigned long u32;
typedef volatile u32 vu32;
typedef int BOOL;

#define reg_MI_MCCNT1 (*(vu32 *)0x040001A4)
#define reg_MI_MCD1 (*(vu32 *)0x04100010)

typedef struct CARDiRomCacheState CARDiRomCacheState;

extern struct CARDiRomCacheState CARDiEnableCacheInvalidationDC;
extern u8 CARDi_cache_buf[512] __attribute__((aligned(32)));

extern void CARDi_StartRomPageTransfer(u32 offset);
extern void MI_CpuCopy8(const void *srcp, void *dstp, u32 size);
extern u32 CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(u32 id);

#define CARD_ROM_PAGE_SIZE 512
#define CARD_CTRL_WORD_READY 0x00800000
#define CARD_CTRL_BUSY 0x80000000

int CARDi_ReadRomWithCPU(void *userdata, void *buffer, u32 offset, u32 length)
{
    u32 total = length;
    u32 cachedPage = CARDiEnableCacheInvalidationDC.cached_page;

    while (length != 0)
    {
        u32 *out = (u32 *)buffer;
        u32 page = offset & ~(CARD_ROM_PAGE_SIZE - 1);
        u32 step = CARD_ROM_PAGE_SIZE;

        if (page == cachedPage)
        {
            out = (u32 *)CARDi_cache_buf;
        }
        else
        {
            u32 words;
            u32 ctrl;

            if (page != offset || ((u32)buffer & 3) != 0 || length < step)
            {
                out = (u32 *)CARDi_cache_buf;
                cachedPage = page;
            }
            CARDi_StartRomPageTransfer(page);
            words = 0;
            do
            {
                ctrl = reg_MI_MCCNT1;
                if ((ctrl & CARD_CTRL_WORD_READY) != 0)
                {
                    u32 word = reg_MI_MCD1;
                    if (words < 128)
                    {
                        out[words++] = word;
                    }
                }
            } while ((ctrl & CARD_CTRL_BUSY) != 0);
        }

        if (out == (u32 *)CARDi_cache_buf)
        {
            u32 skip = offset - page;
            step = CARD_ROM_PAGE_SIZE - skip;
            if (length <= step)
            {
                step = length;
            }
            MI_CpuCopy8(CARDi_cache_buf + skip, buffer, step);
        }
        buffer = (u8 *)buffer + step;
        offset += step;
        length -= step;
    }

    CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
    CARDiEnableCacheInvalidationDC.cached_page = cachedPage;
    return total;
}

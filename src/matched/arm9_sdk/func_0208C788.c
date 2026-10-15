/*
 * function: PMi_DeleteList
 * address:  0x0208C788
 * packet:   pkt_0208C788
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * sdk:      PMi_DeleteList (libspi.TWL.HYB.a pm.o)
 *
 * symbols:
 *   OS_DisableInterrupts           0x02087988  arm
 *   OS_RestoreInterrupts           0x0208799C  arm
 */

typedef struct PMiGenCallbackInfo {
    void (*callback)(void *);
    void *arg;
    int priority;
    struct PMiGenCallbackInfo *next;
} PMiGenCallbackInfo;

unsigned long OS_DisableInterrupts(void);
unsigned long OS_RestoreInterrupts(unsigned long state);

void PMi_DeleteList(PMiGenCallbackInfo **listp, PMiGenCallbackInfo *info)
{
    unsigned long intr;
    PMiGenCallbackInfo *cur;
    PMiGenCallbackInfo *prev;

    if (listp == 0) {
        return;
    }
    intr = OS_DisableInterrupts();
    cur = *listp;
    prev = cur;
    while (cur != 0) {
        if (cur == info) {
            if (cur == prev) {
                *listp = cur->next;
            } else {
                prev->next = cur->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    OS_RestoreInterrupts(intr);
}

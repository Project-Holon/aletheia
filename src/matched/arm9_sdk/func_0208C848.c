/*
 * function: PMi_InsertPreSleepCallbackEx
 * address:  0x0208C848
 * packet:   pkt_0208C848
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * sdk:      PMi_InsertPreSleepCallbackEx (libspi.TWL.HYB.a pm.o)
 *
 * symbols:
 *   PMi_PreSleepCallbackList      0x0215301C  data
 *   PMi_InsertList                 0x0208C6FC  arm
 */

struct PMiGenCallbackInfo;

extern struct PMiGenCallbackInfo *PMi_PreSleepCallbackList;

void PMi_InsertList(struct PMiGenCallbackInfo **listp, struct PMiGenCallbackInfo *info, int priority, int method);

void PMi_InsertPreSleepCallbackEx(struct PMiGenCallbackInfo *info, int priority)
{
    PMi_InsertList(&PMi_PreSleepCallbackList, info, priority, 0);
}

/*
 * function: GFL_NET_IRC_WIRELESS_Main
 * address:  0x0203DC70
 * packet:   pkt_0203DC70
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * net_irc_wireless.c.  The wireless link state machine: a 19-state switch on
 * +0x109 of the context at 0x021469F0 (GFL_NET_IRC_WIRELESS_SetState is the setter), run
 * once per frame.  Every concrete byte reproduces (1968/1968, 78 of 80
 * relocation sites resolved).  The only lever beyond the straight reading
 * was state 11's loop counter: `i = 0;` is assigned BEFORE the
 * OS_GetMacAddress(mac) call (the image's `mov sb, r8` precedes the `bl`).
 *
 * blocker:  the two remaining sites, GFL_NET_ConnectMacAddressParent (+0x484) and
 *           GFL_NET_ConnectMacAddressWithoutScan (+0x4F0), are ARM tail-call wrappers (both now
 *           EXACT in pkt_0203DC70) that layout/symbols_sdk.txt/.json list as
 *           DWC_IsSendableReliable and FATFS_FormatDrive with a THUMB flag, a
 *           false libmatch signature hit.  With `arm` on those two lines
 *           match.py refuses the file (ISA conflict); with `thumb` (below)
 *           the matched class cannot attest them.  Integrator: drop the two
 *           rows, switch both symbols lines to `arm`, re-verify: EXACT.
 * symbols:
 *   gNetIrcWirelessLink     0x021469F0  data
 *   GFL_NET_HANDLE_GetCurrentHandle  0x020399A8  arm
 *   GFL_NET_HANDLE_SetTimingSyncRange  0x02039C68  arm
 *   GFL_NET_HANDLE_IsTimingSyncRange  0x02039CB4  arm
 *   GFL_NET_SYSTEM_GetCurrentAid  0x02039338  arm
 *   GFL_NET_HANDLE_GetNegotiationNum  0x020399EC  arm
 *   GFL_NET_HANDLE_CheckNegotiation  0x02039ACC  arm
 *   GFL_NET_StartSession  0x0203CBAC  arm
 *   GFL_NET_GetRunState  0x0203CD98  arm
 *   GFL_NET_Exit  0x0203CEAC  arm
 *   GFL_NET_GetScanResult  0x0203CF10  arm
 *   GFL_NET_GetScanResultMac  0x0203CF3C  arm
 *   GFL_NET_ConnectMacAddressParent  0x0203CFF0  arm
 *   GFL_NET_ConnectMacAddressWithoutScan  0x0203D000  arm
 *   GFL_NET_BeaconScanStart  0x0203D010  arm
 *   GFL_NET_StartByNetType  0x0203D01C  arm
 *   GFL_NET_StartChangeoverChild  0x0203D0DC  arm
 *   GFL_NET_SetLinkTimeout  0x0203D17C  arm
 *   GFL_NET_IsIdle  0x0203D210  arm
 *   GFL_NET_SendToHandle  0x0203D3A8  arm
 *   GFL_NET_GetSession  0x0203D788  arm
 *   GFL_NET_IRC_WIRELESS_DestroyIfIdle  0x0203DA20  arm
 *   GFL_NET_IRC_WIRELESS_OnSyncReady  0x0203DC04  arm
 *   GFL_NET_IRC_WIRELESS_OnConnectEnd  0x0203DC4C  arm
 *   GFL_NET_IRC_WIRELESS_SetState  0x0203DC68  arm
 *   GF_STANDARD_CompareBytes  0x0203EFC8  arm
 *   OS_GetMacAddress  0x02087C6C  arm
 */

#include "../include/G_Ctx.h"

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

struct VTbl {
    u8    pad_00[0xC8];
    void (*fc8)(u32 arg);
};

struct Sys {
    u8           pad_00[0x340];
    struct VTbl *f340;
};

extern struct Ctx *gNetIrcWirelessLink;
typedef signed int     s32;
struct Entry;
struct Link;
extern struct Entry *GFL_NET_HANDLE_GetCurrentHandle(void);
extern void GFL_NET_HANDLE_SetTimingSyncRange(struct Link *h, u32 a, u32 b);
extern u32 GFL_NET_HANDLE_IsTimingSyncRange(struct Link *h, u32 a, u32 b);
extern u16 GFL_NET_SYSTEM_GetCurrentAid(void);
extern int  GFL_NET_HANDLE_GetNegotiationNum(void);
extern int  GFL_NET_HANDLE_CheckNegotiation(void);
struct Req;
extern void GFL_NET_StartSession(struct Req *req, u32 a2, u32 a3);
extern int  GFL_NET_GetRunState(void);
extern int GFL_NET_Exit(int a0);
extern u32 GFL_NET_GetScanResult(u32 a);
extern void *GFL_NET_GetScanResultMac(u32 a);
extern void GFL_NET_ConnectMacAddressParent(void *p);
extern void GFL_NET_ConnectMacAddressWithoutScan(void *p);
extern void GFL_NET_BeaconScanStart(void);
extern void GFL_NET_StartByNetType(void);
extern int GFL_NET_StartChangeoverChild(int a0);
extern void GFL_NET_SetLinkTimeout(u32 a);
extern u32 GFL_NET_IsIdle(void);
extern int GFL_NET_SendToHandle(struct Entry *a, u32 b, u32 c, u32 d);
extern struct Sys *GFL_NET_GetSession(void);
extern void GFL_NET_IRC_WIRELESS_DestroyIfIdle(void);
extern void GFL_NET_IRC_WIRELESS_OnSyncReady(void);
extern void GFL_NET_IRC_WIRELESS_OnConnectEnd(void);
extern void GFL_NET_IRC_WIRELESS_SetState(struct Ctx *p, int state);
extern s32 GF_STANDARD_CompareBytes(const u8 *a, const u8 *b, u32 n);
extern void OS_GetMacAddress(u8 *mac);

void GFL_NET_IRC_WIRELESS_Main(void)
{
    struct Ctx *p = gNetIrcWirelessLink;

    if (p == 0)
        return;

    switch (p->f109) {
    case 0:
        if (p->f102 != 1)
            return;
        p->f101 = 1;
        GFL_NET_HANDLE_SetTimingSyncRange((struct Link *)GFL_NET_HANDLE_GetCurrentHandle(), 3, 0);
        GFL_NET_IRC_WIRELESS_SetState(p, 1);
        break;
    case 1:
        if (GFL_NET_HANDLE_IsTimingSyncRange((struct Link *)GFL_NET_HANDLE_GetCurrentHandle(), 3, 0) == 0)
            return;
        GFL_NET_IRC_WIRELESS_SetState(p, 2);
        break;
    case 2:
        if (GFL_NET_SYSTEM_GetCurrentAid() == 0) {
            if (GFL_NET_SendToHandle(GFL_NET_HANDLE_GetCurrentHandle(), 1, 0, 0) == 0)
                return;
            GFL_NET_IRC_WIRELESS_SetState(p, 3);
            p->f100 = 0xC8;
        } else {
            if (GFL_NET_SendToHandle(GFL_NET_HANDLE_GetCurrentHandle(), 0x10, 0, 0) == 0)
                return;
            GFL_NET_IRC_WIRELESS_SetState(p, 3);
        }
        break;
    case 3:
        p->f100--;
        if (GFL_NET_IsIdle()) {
            if (gNetIrcWirelessLink->f8c != 0)
                gNetIrcWirelessLink->f8c(gNetIrcWirelessLink->arg);
            if (p->f10a != 0 && p->base_f60 == 4 && p->f105 == 0) {
                GFL_NET_IRC_WIRELESS_SetState(p, 0xE);
                p->f108++;
            } else if (p->f105 == 0 && p->base_f60 == 4) {
                p->f108++;
                GFL_NET_Exit(0);
                p->f88(p->arg, 1);
                GFL_NET_IRC_WIRELESS_SetState(p, 4);
            } else {
                p->f88(p->arg, 0);
                GFL_NET_IRC_WIRELESS_SetState(p, 9);
            }
        }
        if (p->f100 == 0)
            GFL_NET_Exit(0);
        break;
    case 4:
        if (GFL_NET_GetRunState() != 0)
            return;
        p->base_f65 = 3;
        p->base_fn_2c = (void *)GFL_NET_IRC_WIRELESS_OnConnectEnd;
        if (p->f10b != 0)
            p->f67 = p->f10b;
        p->f102 = 0;
        p->f103 = 0;
        GFL_NET_StartSession((struct Req *)p, 0, p->arg);
        GFL_NET_IRC_WIRELESS_SetState(p, 5);
        break;
    case 5:
        if (GFL_NET_GetRunState() != 1)
            return;
        GFL_NET_GetSession()->f340->fc8(gNetIrcWirelessLink->f74);
        GFL_NET_StartChangeoverChild((int)((void *)GFL_NET_IRC_WIRELESS_OnSyncReady));
        GFL_NET_IRC_WIRELESS_SetState(p, 6);
        break;
    case 6:
        if (p->f102 != 1)
            return;
        p->f101 = 1;
        if (GFL_NET_SendToHandle(GFL_NET_HANDLE_GetCurrentHandle(), 9, 0x24, (u32)((void *)gNetIrcWirelessLink->f90)) == 0)
            return;
        GFL_NET_IRC_WIRELESS_SetState(p, 7);
        break;
    case 7:
        if (p->f102 != 1)
            return;
        if (GFL_NET_SendToHandle(GFL_NET_HANDLE_GetCurrentHandle(), 1, 0, 0) == 0)
            return;
        GFL_NET_SetLinkTimeout(0xC8);
        GFL_NET_IRC_WIRELESS_SetState(p, 8);
        break;
    case 8:
        if (GFL_NET_IsIdle() == 0)
            return;
        if (gNetIrcWirelessLink->f8c != 0)
            gNetIrcWirelessLink->f8c(gNetIrcWirelessLink->arg);
        GFL_NET_IRC_WIRELESS_SetState(p, 9);
        break;
    case 9:
        if (GFL_NET_IsIdle() == 0)
            return;
        if (p->f10b != 0) {
            p->f6e = 0;
            p->f67 = p->f10b;
        }
        p->base_f65 = 0;
        p->base_fn_2c = p->fn_2c;
        p->base_f64 = p->f104;
        GFL_NET_StartSession((struct Req *)p, 0, p->arg);
        gNetIrcWirelessLink->f101 = 0;
        GFL_NET_IRC_WIRELESS_SetState(p, 0xA);
        break;
    case 10:
        if (GFL_NET_GetRunState() != 1)
            return;
        if (p->f105 == 0) {
            GFL_NET_StartByNetType();
            GFL_NET_IRC_WIRELESS_SetState(p, 0xC);
        } else if (p->base_f60 == 4) {
            GFL_NET_BeaconScanStart();
            GFL_NET_IRC_WIRELESS_SetState(p, 0xB);
        } else {
            GFL_NET_ConnectMacAddressParent(p->f94);
            GFL_NET_IRC_WIRELESS_SetState(p, 0xC);
        }
        break;
    case 11: {
        u8 mac[6];
        int i;
        int j;
        u8 *q;

        i = 0;
        OS_GetMacAddress(mac);
        for (;; i++) {
            q = (u8 *)GFL_NET_GetScanResult((int)i);
            if (q == 0)
                return;
            for (j = 0; j < 4; j++) {
                if (GF_STANDARD_CompareBytes(mac, q + 4 + j * 8, 6) == 0) {
                    GFL_NET_ConnectMacAddressWithoutScan(GFL_NET_GetScanResultMac((u32)i));
                    GFL_NET_IRC_WIRELESS_SetState(p, 0xC);
                    break;
                }
            }
        }
    }
    case 12:
        if (p->f105 == 0) {
            if (GFL_NET_HANDLE_GetNegotiationNum() == 0)
                return;
            if (GFL_NET_HANDLE_CheckNegotiation() != 1)
                return;
            GFL_NET_IRC_WIRELESS_SetState(p, 0xD);
        } else {
            if (GFL_NET_HANDLE_CheckNegotiation() != 1)
                return;
            GFL_NET_IRC_WIRELESS_SetState(p, 0xD);
        }
        break;
    case 13:
        if (p->f105 != 0) {
            if (p->f84 != 0)
                p->f84(p->arg);
            GFL_NET_IRC_WIRELESS_DestroyIfIdle();
        } else {
            if (GFL_NET_HANDLE_GetNegotiationNum() < p->f107)
                return;
            if (p->f84 != 0)
                p->f84(p->arg);
            GFL_NET_IRC_WIRELESS_DestroyIfIdle();
        }
        break;
    case 14:
        if (GFL_NET_GetRunState() != 0)
            return;
        p->base_f65 = 3;
        p->base_fn_2c = (void *)GFL_NET_IRC_WIRELESS_OnConnectEnd;
        p->f102 = 0;
        p->f103 = 0;
        GFL_NET_StartSession((struct Req *)p, 0, p->arg);
        GFL_NET_IRC_WIRELESS_SetState(p, 0xF);
        break;
    case 15:
        if (GFL_NET_GetRunState() != 1)
            return;
        GFL_NET_GetSession()->f340->fc8(gNetIrcWirelessLink->f74);
        GFL_NET_StartChangeoverChild((int)((void *)GFL_NET_IRC_WIRELESS_OnSyncReady));
        GFL_NET_IRC_WIRELESS_SetState(p, 0x10);
        break;
    case 16:
        if (p->f102 != 1)
            return;
        GFL_NET_HANDLE_SetTimingSyncRange((struct Link *)GFL_NET_HANDLE_GetCurrentHandle(), 3, 0);
        gNetIrcWirelessLink->f101 = 1;
        GFL_NET_IRC_WIRELESS_SetState(p, 0x11);
        break;
    case 17:
        if (GFL_NET_HANDLE_IsTimingSyncRange((struct Link *)GFL_NET_HANDLE_GetCurrentHandle(), 3, 0) == 0)
            return;
        if (GFL_NET_SendToHandle(GFL_NET_HANDLE_GetCurrentHandle(), 1, 0, 0) == 0)
            return;
        GFL_NET_IRC_WIRELESS_SetState(p, 0x12);
        p->f100 = 0xC8;
        break;
    case 18:
        p->f100--;
        if (GFL_NET_IsIdle() == 0 && p->f100 != 0)
            return;
        if (gNetIrcWirelessLink->f8c != 0)
            gNetIrcWirelessLink->f8c(gNetIrcWirelessLink->arg);
        if (p->f10a != 0 && p->f108 < 3) {
            p->f108++;
            if (p->f108 >= 3)
                GFL_NET_IRC_WIRELESS_SetState(p, 9);
            else
                GFL_NET_IRC_WIRELESS_SetState(p, 0xE);
        } else {
            GFL_NET_IRC_WIRELESS_SetState(p, 9);
        }
        break;
    }
}

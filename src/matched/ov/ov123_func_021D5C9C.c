/*
 * function: GSYNC_DOWNLOAD_ClearTimeout
 * address:  0x021D5C9C
 * packet:   pkt_021D5C9C
 * region:   ov123
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT*
 */
#include "../include/Obj13975.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

void GSYNC_DOWNLOAD_ClearTimeout(char *p)
{
    ((struct Obj13975 *)p)->fCC = 0;
    ((struct Obj13975 *)p)->fD0 = 0;
}

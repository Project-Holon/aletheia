/*
 * function: OSi_ReadCardRom32
 * address:  0x01FF8700
 * packet:   pkt_01FF8700
 * region:   arm9_autoload0_ITCM
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 */

typedef unsigned char u8;
typedef unsigned int u32;
typedef volatile u8 vu8;
typedef volatile u32 vu32;

void OSi_ReadCardRom32(u32 src, void *dst, int len)
{
    u32 ctrl_start = (*(vu32 *)OS_HEADER_CARD_CTRL & ~0x07000000) | 0xA1000000;
    int pos = -(int)(src & (OS_CARD_PAGE_SIZE - 1));

    while (*(vu32 *)REG_MCCNT1_ADDR & OS_CARD_CNT1_BUSY) {
    }
    *(vu8 *)(REG_MCCNT0_ADDR + 1) = 0x80;

    for (src += pos; pos < len; src += OS_CARD_PAGE_SIZE) {
        u32 ctrl;

        *(vu8 *)REG_MCCMD0_ADDR = 0xB7;
        *(vu8 *)(REG_MCCMD0_ADDR + 1) = (u8)(src >> 24);
        *(vu8 *)(REG_MCCMD0_ADDR + 2) = (u8)(src >> 16);
        *(vu8 *)(REG_MCCMD0_ADDR + 3) = (u8)(src >> 8);
        *(vu8 *)REG_MCCMD1_ADDR = (u8)src;
        *(vu8 *)(REG_MCCMD1_ADDR + 1) = 0;
        *(vu8 *)(REG_MCCMD1_ADDR + 2) = 0;
        *(vu8 *)(REG_MCCMD1_ADDR + 3) = 0;
        *(vu32 *)REG_MCCNT1_ADDR = ctrl_start;

        do {
            ctrl = *(vu32 *)REG_MCCNT1_ADDR;
            if (ctrl & OS_CARD_CNT1_DATA_READY) {
                u32 data = *(vu32 *)OS_CARD_DATA_PORT;
                if (pos >= 0 && pos < len) {
                    *(u32 *)((u8 *)dst + pos) = data;
                }
                pos += 4;
            }
        } while (ctrl & OS_CARD_CNT1_BUSY);
    }
}

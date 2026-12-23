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
 * sdk:      OSi_ReadCardRom32
 *
 * Reads card ROM into dst with the CPU, one 32-bit word at a time. It starts
 * at the 512-byte page that holds src, so the first words land at negative
 * offsets from dst; only words whose offset is inside [0, len) are stored.
 * The command control word is the ROM header copy's normal-command word
 * (+0x60) with bits 24-26 cleared and 0xA1000000 set. Per page it sends
 * command 0xB7 with the page address big-endian, starts the transfer and
 * takes a word from the data port each time the data-ready bit is set, until
 * the busy bit clears.
 *
 * Written from the ROM listing. The library's debug info names the locals
 * ctrl_start, pos, ctrl and data. The compiler bases every command byte store
 * on 0x040001A1, the byte it writes 0x80 to, which is why the stores show odd
 * offsets.
 */

typedef unsigned char u8;
typedef unsigned int u32;
typedef volatile u8 vu8;
typedef volatile u32 vu32;

#define REG_MCCNT0_ADDR 0x040001A0
#define REG_MCCNT1_ADDR 0x040001A4
#define REG_MCCMD0_ADDR 0x040001A8
#define REG_MCCMD1_ADDR 0x040001AC

/* card data word read port */
#define OS_CARD_DATA_PORT       0x04100010
/* normal-command card control word in the ROM header copy (+0x60) */
#define OS_HEADER_CARD_CTRL     0x02FFFE60

#define OS_CARD_PAGE_SIZE       0x200
#define OS_CARD_CNT1_BUSY       0x80000000
#define OS_CARD_CNT1_DATA_READY 0x00800000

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

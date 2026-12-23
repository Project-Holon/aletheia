/*
 * file:     os_reset.c
 * unit:     yes
 * function: OSi_VerifyStaticSegmentHash, OSi_VerifyStaticSegments, OSi_DoResetSystem, OSi_DoBoot, OSi_CpuClear32, OSi_ReloadRomData, OSi_ReadCardRom32
 * address:  0x01FF82A8
 * packet:   pkt_01FF82A8
 * region:   arm9_autoload0_ITCM
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      thumb
 * status:   EXACT
 *
 * symbols:
 *   OSi_VerifyStaticSegmentHash    0x01FF82A8  thumb
 *   OS_IsResetOccurred        0x02084A28  arm
 *   OS_IsRunOnTwl             0x02085D3C  arm
 *   OSi_ReloadRomData         0x01FF8540  arm
 *   OSi_VerifyStaticSegments  0x01FF836C  arm
 *   OSi_DoBoot                0x01FF8460  arm
 *   OSi_CpuClear32     0x01FF852C  arm
 */
#include "../types.h"
#include "../sdk_ioreg.h"

/*
 * Computes the HMAC-SHA1 of len bytes at src with the BIOS SHA-1 calls
 * (swi 0x24 init, 0x25 update, 0x26 final) and the 64-byte key that follows
 * the code, then compares the result with digest (swi 0x28). Returns TRUE
 * when they are equal.
 */
/* hand-written in the original: Thumb code built on swi calls, with its key in the code section */
asm BOOL OSi_VerifyStaticSegmentHash(const u8 *src, u32 len, const void *digest)
{
    PUSH    {R3, R4, R5, R6, R7, LR}
    SUB     SP, #0xB8
    MOV     R4, R1
    MOV     R5, R0
    MOV     R7, R2
    ADD     R0, SP, #0x54
    MOV     R3, #0x60
    ADD     R3, R0
    MOV     R2, #0
    STR     R2, [R3]
    SWI     0x24
    LDR     R0, =0x01FF8328
    ADD     R1, SP, #0x14
    MOV     R2, #0x0
    MOV     R3, #0x36
@0:
    LDRB    R6, [R0, R2]
    EOR     R6, R3
    STRB    R6, [R1, R2]
    ADD     R2, R2, #0x1
    CMP     R2, #0x40
    BLT     @0
    ADD     R0, SP, #0x54
    SWI     0x25
    ADD     R0, SP, #0x54
    MOV     R1, R5
    MOV     R2, R4
    SWI     0x25
    ADD     R0, SP, #0x0
    ADD     R1, SP, #0x54
    SWI     0x26
    ADD     R0, SP, #0x54
    MOV     R3, #0x60
    ADD     R3, R0
    MOV     R2, #0
    STR     R2, [R3]
    SWI     0x24
    LDR     R0, =0x01FF8328
    ADD     R1, SP, #0x14
    MOV     R2, #0x0
    MOV     R3, #0x5C
@1:
    LDRB    R6, [R0, R2]
    EOR     R6, R3
    STRB    R6, [R1, R2]
    ADD     R2, R2, #0x1
    CMP     R2, #0x40
    BLT     @1
    ADD     R0, SP, #0x54
    SWI     0x25
    ADD     R0, SP, #0x54
    ADD     R1, SP, #0x0
    MOV     R2, #0x14
    SWI     0x25
    ADD     R0, SP, #0x0
    ADD     R1, SP, #0x54
    SWI     0x26
    ADD     R0, SP, #0x0
    MOV     R1, R7
    SWI     0x28
    CMP     R0, #0x0
    BEQ     @2
    MOV     R0, #0x1
@2:
    ADD     SP, #0xB8
    POP     {R3, R4, R5, R6, R7, PC}
    NOP
    dcd 0xDEC00621
    dcd 0x3FCE98BA
    dcd 0x9DE392A6
    dcd 0x01EDF246
    dcd 0x08CCE376
    dcd 0xFA632356
    dcd 0xDFECD4CA
    dcd 0x3478629A
    dcd 0x3C636D8F
    dcd 0x92CA22FE
    dcd 0x23978820
    dcd 0xC2AECFD2
    dcd 0xFE8D6732
    dcd 0x986483CA
    dcd 0x373EFDAC
    dcd 0x24584687
}

#pragma thumb off

extern BOOL OSi_VerifyStaticSegmentHash(const u8 *src, u32 len, const void *digest);
extern int OS_IsResetOccurred(void);
extern int OS_IsRunOnTwl(void);
extern void OSi_ReloadRomData(int);
extern void OSi_VerifyStaticSegments(void);
extern void OSi_DoBoot(void);
void OSi_DoResetSystem(void);
asm void OSi_CpuClear32(u32 data, void *destp, u32 size);
void OSi_ReadCardRom32(u32 src, void *dst, int len);

/*
 * sdk:      OSi_VerifyStaticSegments
 *
 * When bit 0 of byte 0x1C of the TWL ROM header copy (0x02FFE000) is set, it
 * checks four static segments against their HMAC-SHA1 digests in the header
 * through OSi_VerifyStaticSegmentHash: the segments whose address/size pairs
 * sit at header +0x28, +0x38, +0x1C8 and +0x1D8, against the digests at
 * +0x3A0, +0x314, +0x350 and +0x364. The first segment skips its first 0x4000
 * bytes. If any check fails it spins forever.
 *
 * Written from the ROM listing. The library's debug info names the locals
 * result, header, compareDigests, table, i, size and address, and an 8-byte struct
 * Segment with address at +0 and size at +4 (the ldm {r0, r1} loads the pair).
 * Declaring table before compareDigests puts it at sp+0x10 above the digests
 * at sp+0, as in the image; the final spin is a loop that tests result == 0.
 */
/* the TWL ROM header copy in main memory */
#define OS_TWL_HEADER_ADDR  0x02FFE000

typedef struct Segment {
    u32 address;
    u32 size;
} Segment;

void OSi_VerifyStaticSegments(void)
{
    u8 *header = (u8 *)OS_TWL_HEADER_ADDR;
    BOOL result = 1;

    if (header[0x1C] & 1) {
        Segment *table[4];
        const void *compareDigests[4];
        int i;

        table[0] = (Segment *)(header + 0x28);
        table[1] = (Segment *)(header + 0x38);
        table[2] = (Segment *)(header + 0x1C8);
        table[3] = (Segment *)(header + 0x1D8);
        compareDigests[0] = header + 0x3A0;
        compareDigests[1] = header + 0x314;
        compareDigests[2] = header + 0x350;
        compareDigests[3] = header + 0x364;

        for (i = 0; i < 4; i++) {
            u32 address = table[i]->address;
            u32 size = table[i]->size;
            if (i == 0) {
                /* the first segment's first 0x4000 bytes are not covered */
                address += 0x4000;
                size -= 0x4000;
            }
            result &= OSi_VerifyStaticSegmentHash((const u8 *)address, size, compareDigests[i]);
        }
    }

    while (result == 0) {
    }
}

void OSi_DoResetSystem(void)
{
    while (!OS_IsResetOccurred()) {
    }
    *(volatile u16 *)REG_IME_ADDR = 0;
    if (OS_IsRunOnTwl() == 1) {
        OSi_ReloadRomData(1);
        OSi_VerifyStaticSegments();
    } else {
        OSi_ReloadRomData(0);
    }
    OSi_DoBoot();
}

/* Addresses the boot and reload code uses, named here from what the code does with them. */
#define IO_BASE                 0x04000000
#define IME_OFFSET              0x208
#define DTCM_BASE               0x02FE0000
#define DTCM_IRQ_SLOT_LOW       0x3FC0
#define DTCM_IRQ_SLOT_HIGH      0x3C
#define MAIN_EXCP_VECTOR        0x02FFFD9C
#define BIOS_EXCP_AREA          0x02FFFD80
#define BOOT_REGS_AREA          0x02FFFF80
#define SYS_HALF_FF98           0x02FFFF98
#define SYS_AREA_FF9C           0x02FFFF9C
#define SYNC_COUNT_THIS         0x02FFFC24
#define SYNC_COUNT_OTHER        0x02FFFC26
#define SYNC_STEP               0x02FFFC28
#define ROM_OFFSET_WORD         0x02FFFC2C
#define ROM_HEADER_COPY         0x02FFFE00
#define TWL_ROM_HEADER_COPY     0x02FFE000

/* Data cache clean loop: 32-byte lines, 0x400 bytes of index per way, way field in bits 30-31. */
#define DCACHE_LINE             32
#define DCACHE_INDEX_END        0x400
#define DCACHE_WAY_STEP         0x40000000

/*
 * OSi_DoBoot turns interrupts off, clears the DTCM interrupt handler slot,
 * waits for the other processor's sync value 1 on REG_SUBPINTF, answers it,
 * clears the shared boot areas (keeping the main exception vector word), waits
 * for the sync value to leave 1, then loads r0-r10 from the boot register area
 * and jumps to the entry address in the ROM header copy (+0x24) with lr set
 * to the same address.
 */
/* hand-written in the original: boot jump that runs with no stack and calls its fill helper by bl */
asm void OSi_DoBoot(void)
{
    mov     r12, #IO_BASE
    str     r12, [r12, #IME_OFFSET]
    ldr     r1, =DTCM_BASE
    add     r1, r1, #DTCM_IRQ_SLOT_LOW
    add     r1, r1, #DTCM_IRQ_SLOT_HIGH
    mov     r0, #0
    str     r0, [r1]
    ldr     r1, =REG_SUBPINTF_ADDR
@wait_other_ready:
    ldrh    r0, [r1]
    and     r0, r0, #0xF
    cmp     r0, #1
    bne     @wait_other_ready
    mov     r0, #0x100
    strh    r0, [r1]
    mov     r0, #0
    ldr     r3, =MAIN_EXCP_VECTOR
    ldr     r4, [r3]
    ldr     r1, =BIOS_EXCP_AREA
    mov     r2, #0x80
    bl      OSi_CpuClear32
    str     r4, [r3]
    ldr     r1, =BOOT_REGS_AREA
    mov     r2, #0x18
    bl      OSi_CpuClear32
    ldr     r1, =SYS_HALF_FF98
    strh    r0, [r1]
    ldr     r1, =SYS_AREA_FF9C
    mov     r2, #0x64
    bl      OSi_CpuClear32
    ldr     r1, =REG_SUBPINTF_ADDR
@wait_other_done:
    ldrh    r0, [r1]
    and     r0, r0, #0xF
    cmp     r0, #1
    beq     @wait_other_done
    mov     r0, #0
    strh    r0, [r1]
    ldr     r3, =ROM_HEADER_COPY
    ldr     r12, [r3, #0x24]
    mov     lr, r12
    ldr     r11, =BOOT_REGS_AREA
    ldmia   r11, {r0-r10}
    mov     r11, #0
    bx      r12
}

/* Stores the word data at destp, size bytes, one word per pass. */
/* hand-written in the original: a conditional stmltia fill loop that keeps r0 and r3 for its caller */
asm void OSi_CpuClear32(u32 data, void *destp, u32 size)
{
    add     ip, r1, r2
@fill:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     @fill
    bx      lr
}

/*
 * sdk:      OSi_ReloadRomData
 *
 * Reads the static code back from the card before a reset boot. With ontwl
 * set it first runs a sync step with the other processor (step value 1, then
 * bump this side's counter until the other side's counter moves). It reads
 * the ROM header again when the ROM offset is at least 0x8000 (offset 0 when
 * ontwl is set), then the two static segments from the header copy
 * (ROM offset +0x20/+0x30, load address +0x28/+0x38, size +0x2C/+0x3C). The
 * first segment is clipped so it starts no lower than ROM offset 0x8000. With
 * ontwl set it also reads the two extended static segments of the TWL header
 * copy (+0x1C0 and +0x1D0), skipping their first 0x4000 bytes, with the same
 * clip. It then cleans the whole data cache by index, invalidates both caches,
 * drains the write buffer and, with ontwl set, runs a second sync step (step
 * value 2).
 *
 * The library's debug info gives one parameter, ontwl (int), and no locals.
 * The body is an asm function taken from the ROM listing: it is cache
 * maintenance through mcr p15 and keeps the ROM offset on the stack between
 * conditional bl calls, which C does not give.
 * hand-written in the original: cache maintenance through mcr p15 with conditional bl reads
 */
asm void OSi_ReloadRomData(BOOL ontwl)
{
    stmfd   sp!, {r4, lr}
    mov     r4, r0
    cmp     r4, #0
    beq     @sync1_done
    ldr     r0, =SYNC_STEP
    mov     r1, #1
    strh    r1, [r0]
    ldr     r0, =SYNC_COUNT_THIS
    ldr     r1, =SYNC_COUNT_OTHER
    ldrh    r2, [r1]
    ldrh    r3, [r0]
@sync1_wait:
    add     r3, r3, #1
    strh    r3, [r0]
    ldrh    r12, [r1]
    cmp     r2, r12
    beq     @sync1_wait
    add     r3, r3, #1
    strh    r3, [r0]
@sync1_done:
    cmp     r4, #0
    movne   r0, #0
    ldreq   r0, =ROM_OFFSET_WORD
    ldreq   r0, [r0]
    stmfd   sp!, {r0}
    cmp     r0, #0x8000
    ldrcs   r1, =ROM_HEADER_COPY
    movcs   r2, #0x160
    blcs    OSi_ReadCardRom32
    ldr     r12, =ROM_HEADER_COPY
    ldr     r0, [r12, #0x20]
    ldr     r1, [r12, #0x28]
    ldr     r2, [r12, #0x2c]
    ldr     r3, [sp]
    add     r0, r0, r3
    subs    r3, r0, #0x8000
    movlt   r0, #0x8000
    sublt   r1, r1, r3
    addlt   r2, r2, r3
    cmp     r2, #0
    blgt    OSi_ReadCardRom32
    ldr     r12, =ROM_HEADER_COPY
    ldr     r0, [r12, #0x30]
    ldr     r1, [r12, #0x38]
    ldr     r2, [r12, #0x3c]
    ldr     r3, [sp]
    add     r0, r0, r3
    cmp     r2, #0
    blgt    OSi_ReadCardRom32
    ldmfd   sp!, {r0}
    cmp     r4, #0
    beq     @ext_done
    ldr     r12, =TWL_ROM_HEADER_COPY
    ldr     r0, [r12, #0x1c0]
    ldr     r1, [r12, #0x1c8]
    ldr     r2, [r12, #0x1cc]
    add     r0, r0, #0x4000
    add     r1, r1, #0x4000
    sub     r2, r2, #0x4000
    subs    r3, r0, #0x8000
    movlt   r0, #0x8000
    sublt   r1, r1, r3
    addlt   r2, r2, r3
    cmp     r2, #0
    blgt    OSi_ReadCardRom32
    ldr     r12, =TWL_ROM_HEADER_COPY
    ldr     r0, [r12, #0x1d0]
    ldr     r1, [r12, #0x1d8]
    ldr     r2, [r12, #0x1dc]
    add     r0, r0, #0x4000
    add     r1, r1, #0x4000
    sub     r2, r2, #0x4000
    subs    r3, r0, #0x8000
    movlt   r0, #0x8000
    sublt   r1, r1, r3
    addlt   r2, r2, r3
    cmp     r2, #0
    blgt    OSi_ReadCardRom32
@ext_done:
    mov     r1, #0
@clean_way:
    mov     r0, #0
@clean_line:
    orr     r2, r1, r0
    mcr     p15, 0, r2, c7, c10, 2
    add     r0, r0, #DCACHE_LINE
    cmp     r0, #DCACHE_INDEX_END
    blt     @clean_line
    adds    r1, r1, #DCACHE_WAY_STEP
    bne     @clean_way
    mov     r0, #0
    mcr     p15, 0, r0, c7, c6, 0
    mcr     p15, 0, r0, c7, c5, 0
    mcr     p15, 0, r0, c7, c10, 4
    cmp     r4, #0
    beq     @sync2_done
    mov     r3, #2
    ldr     r0, =SYNC_STEP
    strh    r3, [r0]
    ldr     r0, =SYNC_COUNT_THIS
    ldr     r1, =SYNC_COUNT_OTHER
    ldrh    r2, [r1]
    ldrh    r3, [r0]
@sync2_wait:
    add     r3, r3, #1
    strh    r3, [r0]
    ldrh    r12, [r1]
    cmp     r2, r12
    beq     @sync2_wait
    add     r3, r3, #1
    strh    r3, [r0]
@sync2_done:
    ldmfd   sp!, {r4, pc}
}

/*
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

#pragma thumb reset

/*
 * function: OSi_ReloadRomData
 * address:  0x01FF8540
 * packet:   pkt_01FF8540
 * region:   arm9_autoload0_ITCM
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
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
 * symbols:
 *   OSi_ReadCardRom32    0x01FF8700  arm
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

/* Addresses the reload code uses, named here from what the code does with them. */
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

extern void OSi_ReadCardRom32(u32 src, void *dst, int len);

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

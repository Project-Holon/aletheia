/*
 * function: OSi_DoBoot
 * address:  0x01FF8460
 * packet:   pkt_01FF8460
 * region:   arm9_autoload0_ITCM
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * OSi_DoBoot turns interrupts off, clears the DTCM interrupt handler slot,
 * waits for the other processor's sync value 1 on REG_SUBPINTF, answers it,
 * clears the shared boot areas (keeping the main exception vector word), waits
 * for the sync value to leave 1, then loads r0-r10 from the boot register area
 * and jumps to the entry address in the ROM header copy (+0x24) with lr set
 * to the same address.
 * symbols:
 *   OSi_CpuClear32    0x01FF852C  arm
 */

typedef unsigned int u32;

/* Addresses the boot code uses, named here from what the code does with them. */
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
#define ROM_HEADER_COPY         0x02FFFE00
#define REG_SUBPINTF_ADDR       0x04000180

extern void OSi_CpuClear32(u32 data, void *destp, u32 size);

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

/*
 * file:     os_irqhandler.c
 * unit:     yes
 * function: OS_IrqHandler, OS_IrqHandler_ThreadSwitch
 * address:  0x01FF80F0
 * region:   arm9_autoload0_ITCM
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * symbols:
 *   SHA1_HMAC_Init  0x02731754  thumb  twl
 *   d_02FE0020     0x02FE0020  data
 *   OSi_IrqThreadQueue  0x02FE00A0  data
 *   OSi_ThreadInfo      0x02150FEC  data
 *   CP_SaveContext      0x020775B8  arm
 *   CPi_RestoreContext  0x020775F8  arm
 */
extern void CP_SaveContext(void *context, void *thread);
extern void CPi_RestoreContext(void *context, void *thread);
asm void OS_IrqHandler(void);
asm void OS_IrqHandler_ThreadSwitch(void);
extern void *d_02FE0020[32];
extern void *OSi_IrqThreadQueue;
extern void *OSi_ThreadInfo;


/* hand-written in the original: interrupt dispatch with clz and a jump through the handler table */
asm void OS_IrqHandler(void)
{
    stmdb   sp!, {lr}
    mov     ip, #0x4000000
    add     ip, ip, #0x210
    ldr     r1, [ip, #-8]
    cmp     r1, #0
    ldmeqfd sp!, {pc}
    ldmia   ip, {r1, r2}
    ands    r1, r1, r2
    ldmeqfd sp!, {pc}
    mov     r3, #0x80000000
@loop:
    clz     r0, r1
    bics    r1, r1, r3, lsr r0
    bne     @loop
    mov     r1, r3, lsr r0
    str     r1, [ip, #4]
    rsbs    r0, r0, #0x1f
    ldr     r1, =d_02FE0020
    ldr     r0, [r1, r0, lsl #2]
    ldr     lr, =OS_IrqHandler_ThreadSwitch
    bx      r0
}


/*
 * sdk:      OS_IrqHandler_ThreadSwitch
 *
 * OS_IrqHandler sets lr to this function before it jumps to an interrupt
 * handler, so it runs when each handler returns. First it wakes every thread
 * waiting in OSi_IrqThreadQueue (state 1, links cleared), empties the queue
 * and sets the reschedule flag (the halfword at OSi_ThreadInfo+0). Then, if
 * that flag is set, it clears it and walks the thread list (OSi_ThreadInfo+8,
 * next link at +0x68) to the first thread in state 1. When that thread is not
 * the current one (OSi_ThreadInfo+4), it calls the switch callback at +0xC if
 * there is one, saves the current thread's context (CP_SaveContext, spsr, the
 * user registers and sp) and loads the new thread's context (CPi_RestoreContext)
 * before it returns from the interrupt.
 *
 * The library's debug info lists no parameters and no locals. The body is an
 * asm function taken from the ROM listing: it changes CPU mode with msr and
 * stores user-mode registers with stm ^, which C cannot express.
 *
 * Two assembler facts fix three spellings in the body. The mwccarm 1.1p1 inline
 * assembler has no conditional byte or halfword transfer (`ldrhne`, `ldrbne`
 * and `strhne` are all "unknown assembler instruction mnemonic", while the
 * word forms `ldrne`/`cmpne` assemble), so +0x7C is written as its encoding:
 * `dcd 0x11D106B4`, LDRHNE r0, [r1, #0x64]. And `blx rN` is 0xE12FFF3N while
 * `bx rN` is 0xE12FFF1N, so +0xC0, the callback call with lr set by
 * `mov lr, pc`, is `bx r3`.
 *
 * Verified with:
 *   python tools/match.py one --src src/matched/itcm_sdk/func_01FF8148.c \
 *       --func OS_IrqHandler_ThreadSwitch --addr 0x01FF8148 --cc 1.1p1 --arm \
 *       --region arm9_autoload0_ITCM
 * hand-written in the original: thread switch with msr mode changes and user-register stm/ldm
 */
asm void OS_IrqHandler_ThreadSwitch(void)
{
    ldr     ip, =OSi_IrqThreadQueue
    mov     r3, #0
    ldr     ip, [ip]
    mov     r2, #1
    cmp     ip, #0
    beq     @check_flag
@wake_waiter:
    str     r2, [ip, #0x64]
    str     r3, [ip, #0x78]
    str     r3, [ip, #0x7c]
    ldr     r0, [ip, #0x80]
    str     r3, [ip, #0x80]
    mov     ip, r0
    cmp     ip, #0
    bne     @wake_waiter
    ldr     ip, =OSi_IrqThreadQueue
    str     r3, [ip]
    str     r3, [ip, #4]
    ldr     ip, =OSi_ThreadInfo
    mov     r1, #1
    strh    r1, [ip]
@check_flag:
    ldr     ip, =OSi_ThreadInfo
    ldrh    r1, [ip]
    cmp     r1, #0
    ldreq   pc, [sp], #4
    mov     r1, #0
    strh    r1, [ip]
    mov     r3, #0xd2
    msr     cpsr_c, r3
    add     r2, ip, #8
    ldr     r1, [r2]
@find_ready:
    cmp     r1, #0
    dcd     0x11D106B4
    cmpne   r0, #1
    ldrne   r1, [r1, #0x68]
    bne     @find_ready
    cmp     r1, #0
    bne     @have_ready
@no_switch:
    mov     r3, #0x92
    msr     cpsr_c, r3
    ldr     pc, [sp], #4
@have_ready:
    ldr     r0, [ip, #4]
    cmp     r1, r0
    beq     @no_switch
    ldr     r3, [ip, #0xc]
    cmp     r3, #0
    beq     @save_current
    stmfd   sp!, {r0, r1, ip}
    mov     lr, pc
    bx      r3
    ldmfd   sp!, {r0, r1, ip}
@save_current:
    str     r1, [ip, #4]
    mrs     r2, spsr
    str     r2, [r0, #0]!
    stmfd   sp!, {r0, r1}
    add     r0, r0, #0
    add     r0, r0, #0x48
    ldr     r1, =CP_SaveContext
    blx     r1
    ldmfd   sp!, {r0, r1}
    ldmib   sp!, {r2, r3}
    stmib   r0!, {r2, r3}
    ldmib   sp!, {r2, r3, ip, lr}
    stmib   r0, {r2-r14}^
    add     r0, r0, #0x34
    stmib   r0!, {lr}
    mov     r3, #0xd3
    msr     cpsr_c, r3
    stmib   r0!, {sp}
    stmfd   sp!, {r1}
    add     r0, r1, #0
    add     r0, r0, #0x48
    ldr     r1, =CPi_RestoreContext
    blx     r1
    ldmfd   sp!, {r1}
    ldr     sp, [r1, #0x44]
    mov     r3, #0xd2
    msr     cpsr_c, r3
    ldr     r2, [r1, #0]!
    msr     spsr_fc, r2
    ldr     lr, [r1, #0x40]
    ldmib   r1, {r0-r14}^
    mov     r0, r0
    stmda   sp!, {r0, r1, r2, r3, ip, lr}
    ldmfd   sp!, {pc}
}

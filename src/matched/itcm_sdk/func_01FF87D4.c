/*
 * function: SCFGi_SwitchCpuSpeed
 * address:  0x01FF87D4
 * packet:   pkt_01FF87D4
 * region:   arm9_autoload0_ITCM
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 * sdk:      SCFGi_SwitchCpuSpeed
 *
 * Sets the CPU speed bit (bit 0) of the SCFG clock register to cpuSpeed, then
 * waits a short time in a count-down loop: 10 for 1x speed, 20 for 2x speed,
 * four per pass. The library's debug info shows one 4-byte enum parameter,
 * cpuSpeed, and no locals.
 *
 * The body is an asm function taken from the ROM listing. A C body cannot give
 * these bytes: mwccarm 1.1p1 -O4,p removes an empty delay loop (measured:
 * `u32 wait = (cpuSpeed ? 20 : 10); while (wait >= 4) wait -= 4;` gives 32
 * bytes with no loop), and -O2 keeps the loop as `sub; cmp r0, #4; bcs`, three
 * instructions where the image has two (`subs; bcs`).
 */

typedef unsigned int u32;

typedef enum
{
    SCFG_CPU_SPEED_1X = 0,
    SCFG_CPU_SPEED_2X = 1
} SCFGCpuSpeed;

/* SCFG clock register; bit 0 selects the CPU speed. */
#define SCFG_CLK_REG      0x04004004
#define CPU_SPEED_BIT     1

/* Delay counts after the switch, for 1x and 2x speed. */
#define SPEED_WAIT_1X     10
#define SPEED_WAIT_2X     20

/* hand-written in the original: the delay loop is a two-instruction subs/bcs count-down that mwccarm drops from C */
asm void SCFGi_SwitchCpuSpeed(SCFGCpuSpeed cpuSpeed)
{
    ldr     r2, =SCFG_CLK_REG
    ldrh    r1, [r2]
    bic     r1, r1, #CPU_SPEED_BIT
    orr     r1, r0, r1
    strh    r1, [r2]
    cmp     r0, #SCFG_CPU_SPEED_1X
    moveq   r0, #SPEED_WAIT_1X
    movne   r0, #SPEED_WAIT_2X
@delay:
    subs    r0, r0, #4
    bcs     @delay
    bx      lr
}

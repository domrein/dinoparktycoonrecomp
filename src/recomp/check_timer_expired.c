/*
 * check_timer_expired.c - cleaned body of fn_0C5DF (linear 0x0C5DF).
 *
 * Far, entry 0B29:1A4F; reached by near calls that push CS and 0xFFFF.
 * No arguments. Stack check.
 *
 * Checks the countdown timer set by fn_0C607 (deadline = tick count +
 * delay, stored as DX:AX order ds:[0x8E96]:ds:[0x8E94]):
 *   - DX:AX = fn_0C631() (the deadline);
 *   - signed 32-bit compare of the deadline with the BIOS tick count
 *     ds:[0x25A]:ds:[0x258]: if deadline < ticks, ds:[0x3D19] = 1;
 *   - returns AX = ds:[0x3D19] (the expired flag).
 * Callers fn_0C607 and fn_0C662 return 1 when this is non-zero and no
 * key/click was seen.
 *
 * The name check_timer_expired is inferred from behavior. fn_0C5DF is a
 * one-line shim.
 *
 * src/recomp/fn_0C5DF_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_TICKS_LO      0x258  /* BIOS tick count, low word */
#define DG_TICKS_HI      0x25A  /* BIOS tick count, high word */
#define DG_TIMER_EXPIRED 0x3D19 /* word: set to 1 when the deadline passed */


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C5DF(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C5DF");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C5DF_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C5DF_00000B:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C631(cpu);                           /* call 0x0052 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp dx, word ds:[0x25A] */
//     if (cc_g(cpu)) goto L_fn_0C5DF_000024;   /* jg 0x0024 */
//     if (cc_l(cpu)) goto L_fn_0C5DF_00001E;   /* jl 0x001E */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x258)); /* cmp ax, word ds:[0x258] */
//     if (cc_ae(cpu)) goto L_fn_0C5DF_000024;  /* jae 0x0024 */
// L_fn_0C5DF_00001E:;
//     mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x1)); /* mov word ds:[0x3D19], 0x1 */
// L_fn_0C5DF_000024:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3D19)); /* mov ax, word ds:[0x3D19] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void check_timer_expired(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C5DF");
    stack_check(cpu, SEG_0B29);

    /* DX:AX = deadline */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    near_call(cpu, fn_0C631);                /* call 0x0052 */

    /* Signed 32-bit compare: deadline < ticks -> expired */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, DG_TICKS_HI)); /* cmp dx, word ds:[0x25A] */
    if (cc_l(cpu)) {                         /* jg 0x0024 / jl 0x001E */
        mem_write16(cpu, cpu->ds, DG_TIMER_EXPIRED, (uint16_t)(0x1)); /* mov word ds:[0x3D19], 0x1 */
    } else if (!cc_g(cpu)) {
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_TICKS_LO)); /* cmp ax, word ds:[0x258] */
        if (!cc_ae(cpu))                     /* jae 0x0024 */
            mem_write16(cpu, cpu->ds, DG_TIMER_EXPIRED, (uint16_t)(0x1)); /* mov word ds:[0x3D19], 0x1 */
    }
    cpu->ax = mem_read16(cpu, cpu->ds, DG_TIMER_EXPIRED); /* mov ax, word ds:[0x3D19] */
    far_return(cpu);                         /* retf */
}

void fn_0C5DF(CPU *cpu) { check_timer_expired(cpu); }

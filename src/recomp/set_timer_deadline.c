/*
 * set_timer_deadline.c - cleaned body of fn_0C607 (linear 0x0C607).
 *
 * Far, entry 0B29:1377. Arguments: a 32-bit delay, low word [bp+6], high
 * word [bp+8]. BP saved. Stack check. Called by play_mecc_card.
 *
 * Starts the countdown timer that check_timer_expired (fn_0C5DF) tests:
 *   - deadline ds:[0x8E96]:ds:[0x8E94] (high:low) = BIOS tick count
 *     ds:[0x25A]:ds:[0x258] + delay (32-bit add);
 *   - expired flag ds:[0x3D19] = 0.
 *
 * The lifted body runs on past its retf into get_timer_deadline
 * (fn_0C631), an unreferenced routine at 0x0C643 that clears the
 * deadline, and poll_skip_or_timeout (fn_0C662). Nothing jumps there, so
 * that tail is unreachable and is kept only in the commented lifted copy.
 *
 * The name set_timer_deadline is inferred from behavior. fn_0C607 is a
 * one-line shim.
 *
 * src/recomp/fn_0C607_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C607(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C607");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C607_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C607_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* add dx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 16)); /* adc ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ds, 0x8E96, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E96], ax */
//     mem_write16(cpu, cpu->ds, 0x8E94, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E94], dx */
//     mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x0)); /* mov word ds:[0x3D19], 0x0 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C607_000035;   /* ja 0x0035 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C607_000035:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E96)); /* mov dx, word ds:[0x8E96] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E94)); /* mov ax, word ds:[0x8E94] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C607_000048;   /* ja 0x0048 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C607_000048:;
//     mem_write16(cpu, cpu->ds, 0x8E96, (uint16_t)(0x0)); /* mov word ds:[0x8E96], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x8E94, (uint16_t)(0x0)); /* mov word ds:[0x8E94], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x0)); /* mov word ds:[0x3D19], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C607_000067;   /* ja 0x0067 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C607_000067:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_0C607_00008C;   /* je 0x008C */
//     flags_cmp16(cpu, cpu->si, 0x39);         /* cmp si, 0x39 */
//     if (cc_e(cpu)) goto L_fn_0C607_00007C;   /* je 0x007C */
//     flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0C607_00008A;  /* jne 0x008A */
// L_fn_0C607_00007C:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0C607_00007C;  /* jne 0x007C */
//     cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
//     goto L_fn_0C607_00008C;                  /* jmp 0x008C */
// L_fn_0C607_00008A:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_0C607_00008C:;
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C5DF(cpu);                           /* call 0xFFD8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0C607_00009B;   /* je 0x009B */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_0C607_00009B;  /* jne 0x009B */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
// L_fn_0C607_00009B:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_DELAY_LO     0x6
#define ARG_DELAY_HI     0x8
#define DG_TICKS_LO      0x258  /* BIOS tick count, low word */
#define DG_TICKS_HI      0x25A  /* BIOS tick count, high word */
#define TIMER_DEADLINE_LO 0x8E94
#define TIMER_DEADLINE_HI 0x8E96
#define TIMER_EXPIRED    0x3D19

void set_timer_deadline(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C607");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0B29);
    cpu->ax = mem_read16(cpu, cpu->ds, DG_TICKS_HI); /* mov ax, word ds:[0x25A] */
    cpu->dx = mem_read16(cpu, cpu->ds, DG_TICKS_LO); /* mov dx, word ds:[0x258] */
    cpu->dx = flags_add16(cpu, cpu->dx, bp16(cpu, ARG_DELAY_LO)); /* add dx, word ss:[bp+0x6] */
    cpu->ax = flags_adc(cpu, cpu->ax, bp16(cpu, ARG_DELAY_HI), 16); /* adc ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ds, TIMER_DEADLINE_HI, cpu->ax); /* mov word ds:[0x8E96], ax */
    mem_write16(cpu, cpu->ds, TIMER_DEADLINE_LO, cpu->dx); /* mov word ds:[0x8E94], dx */
    mem_write16(cpu, cpu->ds, TIMER_EXPIRED, 0x0); /* mov word ds:[0x3D19], 0x0 */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0C607: address shim for existing call sites. */
void fn_0C607(CPU *cpu) { set_timer_deadline(cpu); }

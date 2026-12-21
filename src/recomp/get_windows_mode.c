/*
 * get_windows_mode.c - cleaned body of fn_0D75A (linear 0x0D75A).
 *
 * Far, entry 0C6A:10BA. No arguments. 0x10 bytes of locals (a Borland
 * REGS union).
 *
 * Asks Windows for its version and type: REGS.AX = 0x160A, then
 * int86(0x2F, &regs, &regs) (fn_02A04). If Windows answered (AL == 0),
 * AX = CX (2 = standard mode, 3 = enhanced mode); otherwise AX = 0.
 * Its callers (fn_0D6FD, fn_0D794, fn_0D825) are the Windows detection
 * checks.
 *
 * The name get_windows_mode is inferred from behavior. fn_0D75A is a
 * one-line shim.
 *
 * src/recomp/fn_0D75A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define LOCAL_REGS   (-0x10) /* REGS union passed to int86 */
#define REGS_AX      0x0
#define REGS_CX      0x4
#define WIN_IDENTIFY 0x160A  /* INT 2Fh AX=160Ah: identify Windows version and type */


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0D75A(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0D75A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D75A_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D75A_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x160A)); /* mov word ss:[bp+-0x10], 0x160A */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x0); /* cmp byte ss:[bp+-0x10], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0D75A_000033;   /* je 0x0033 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_0D75A_000036;                  /* jmp 0x0036 */
// L_fn_0D75A_000033:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
// L_fn_0D75A_000036:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void get_windows_mode(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D75A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x10); /* sub sp, 0x10 */
    stack_check(cpu, SEG_0C6A);

    /* REGS at [bp-0x10]: AX = 0x160A (identify Windows version and type); int86(0x2F, &r, &r) */
    set_bp16(cpu, LOCAL_REGS + REGS_AX, WIN_IDENTIFY); /* mov word ss:[bp+-0x10], 0x160A */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_REGS); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0C6A, fn_02A04);        /* call 0000:2A04 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    /* Windows running (AL == 0): AX = CX (mode); otherwise AX = 0 */
    flags_cmp8(cpu, bp8(cpu, LOCAL_REGS + REGS_AX), 0x0); /* cmp byte ss:[bp+-0x10], 0x0 */
    if (cc_e(cpu))                           /* je 0x0033 */
        cpu->ax = bp16(cpu, LOCAL_REGS + REGS_CX); /* mov ax, word ss:[bp+-0xC] */
    else {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    }
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0D75A(CPU *cpu) { get_windows_mode(cpu); }

/*
 * get_timer_deadline.c - cleaned body of fn_0C631 (linear 0x0C631).
 *
 * Far, entry 0B29:13A1; reached by a near call from check_timer_expired
 * (fn_0C5DF) and by draw_centred_image3. No arguments. No BP frame.
 * Stack check.
 *
 * Returns the countdown deadline set by set_timer_deadline (fn_0C607):
 * DX:AX = ds:[0x8E96]:ds:[0x8E94] (high:low).
 *
 * The lifted body runs on past its retf into an unreferenced routine at
 * 0x0C643 (stack check, then ds:[0x8E96] = ds:[0x8E94] = ds:[0x3D19] = 0,
 * retf; no call, jump or data pointer to 0B29:13B3 exists in
 * DINOPARK.EXE). Nothing jumps there, so that tail is unreachable and is
 * kept only in the commented lifted copy.
 *
 * The name get_timer_deadline is inferred from behavior. fn_0C631 is a
 * one-line shim.
 *
 * src/recomp/fn_0C631_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C631(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C631");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C631_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C631_00000B:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E96)); /* mov dx, word ds:[0x8E96] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E94)); /* mov ax, word ds:[0x8E94] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C631_00001E;   /* ja 0x001E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C631_00001E:;
//     mem_write16(cpu, cpu->ds, 0x8E96, (uint16_t)(0x0)); /* mov word ds:[0x8E96], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x8E94, (uint16_t)(0x0)); /* mov word ds:[0x8E94], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x0)); /* mov word ds:[0x3D19], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define TIMER_DEADLINE_LO 0x8E94
#define TIMER_DEADLINE_HI 0x8E96

void get_timer_deadline(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C631");
    stack_check(cpu, SEG_0B29);
    cpu->dx = mem_read16(cpu, cpu->ds, TIMER_DEADLINE_HI); /* mov dx, word ds:[0x8E96] */
    cpu->ax = mem_read16(cpu, cpu->ds, TIMER_DEADLINE_LO); /* mov ax, word ds:[0x8E94] */
    far_return(cpu);                         /* retf */
}

/* 0x0C631: address shim for existing call sites. */
void fn_0C631(CPU *cpu) { get_timer_deadline(cpu); }

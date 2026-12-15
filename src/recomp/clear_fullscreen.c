/*
 * clear_fullscreen.c - cleaned body of fn_0FD31 (linear 0x0FD31).
 *
 * Far, no arguments, no push bp. Entry 0F0B:0C81. fn_0CCD7 and fn_0CDDB
 * call it, then fn_0B299, and neither reads AX.
 *
 * The prologue calls fn_031FF when ds:[DG_STACK_LIM] is at or below SP.
 * ds:[0xA27E] != 0 stores 0 at ds:[0x4292], then calls slot ds:[0xA296]
 * three times. The words pushed, last first, are the window (0, then 1,
 * then 2), the row 0, and the row 0xC7. ds:[0xA27E] == 0 calls that slot
 * once, for window 0 and the same rows, then calls slot ds:[0xA292] with
 * the far pointer at ds:[0xA0C3]/ds:[0xA0C5] and the words 0 and 0xC7.
 * When ds:[0xA0BF] and ds:[0xA0C1] are not both zero, it calls ds:[0xA292]
 * again with that pointer and the same two words.
 *
 * 0xC7 is the image's bottom row. It was not widened. The slot targets
 * are whatever those words hold. This file does not name ds:[0xA292].
 *
 * AX is 2 on the nonzero-mode path and 0 on the zero-mode path. BX, CX,
 * DX, SI, DI, BP, ES, and DS are left alone. CS stays SEG_0F0B because
 * retf does not write cpu->cs. On the stack-check path the sentinel stays
 * until retf, so SP ends where it entered. Otherwise SP is entry + 4.
 *
 * src/recomp/fn_0FD31_test.c runs a verbatim lifted copy beside this body.
 *
 * The name clear_fullscreen is inferred from the row-clear calls of rows
 * 0 through 0xC7. fn_0FD31 stays as a one-line shim once the name lands;
 * until then this file still defines fn_0FD31.
 */
#include "gen/recomp_all.h"

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void call_slot(CPU *cpu, uint16_t slot)
{
    uint16_t s = cpu->ds;
    uint16_t off = mem_read16(cpu, s, slot);
    uint16_t seg = mem_read16(cpu, s, (uint16_t)(slot + 2));
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, seg, off);
}

/* Window, row 0, row 0xC7 through ds:[0xA296]. A window of 0 is the xor
 * result pushed again; the image has no extra mov on that call. */
static void clear_rows(CPU *cpu, uint16_t window)
{
    cpu->ax = 0xC7;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    if (window != 0)
        cpu->ax = window;
    push16(cpu, cpu->ax);
    call_slot(cpu, 0xA296);
    cpu->sp = (uint16_t)flags_add16(cpu, cpu->sp, 6);
}

/* Far pointer (segment pushed before offset) then 0 and 0xC7, through
 * ds:[0xA292]. */
static void call_buffer(CPU *cpu, uint16_t off, uint16_t seg)
{
    cpu->ax = 0xC7;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, seg);
    push16(cpu, off);
    call_slot(cpu, 0xA292);
    cpu->sp = (uint16_t)flags_add16(cpu, cpu->sp, 8);
}

void fn_0FD31(CPU *cpu)
{
    uint16_t combined;

    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FD31");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0F0B);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0);
    if (!cc_e(cpu)) {
        mem_write8(cpu, cpu->ds, 0x4292, 0);
        clear_rows(cpu, 0);
        clear_rows(cpu, 1);
        clear_rows(cpu, 2);
        retf_no_cs(cpu);
        return;
    }

    clear_rows(cpu, 0);
    call_buffer(cpu,
        mem_read16(cpu, cpu->ds, 0xA0C3),
        mem_read16(cpu, cpu->ds, 0xA0C5));
    cpu->ax = mem_read16(cpu, cpu->ds, 0xA0BF);
    combined = (uint16_t)(cpu->ax | mem_read16(cpu, cpu->ds, 0xA0C1));
    flags_logic16(cpu, combined);
    cpu->ax = combined;
    if (!cc_e(cpu)) {
        call_buffer(cpu,
            mem_read16(cpu, cpu->ds, 0xA0BF),
            mem_read16(cpu, cpu->ds, 0xA0C1));
    }
    retf_no_cs(cpu);
}

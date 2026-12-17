/*
 * sync_park_scroll.c - cleaned body of fn_27075 (linear 0x27075).
 *
 * Far, no arguments, no push bp. Screen entry 2619:0EE5. Nothing in the
 * image far-calls that address; dispatch is the way in.
 *
 * When ds:[0xBB3E] equals 0xFFFF, both scroll words become 0x140: DG_SCROLL
 * at ds:0x3DEE, then the mirror at ds:0x3C58. 0x140 is the image's. It is
 * the park scroll limit already traced on DG_SCROLL, and it is not widened.
 * Any other value of ds:[0xBB3E] leaves DG_SCROLL alone.
 *
 * Either way the mirror is then loaded from DG_SCROLL, ds:[0xA8B8] is set
 * to 1, and AX is cleared. Exit flags are that xor, so AF is still the
 * compare against 0xFFFF.
 *
 * The prologue compares ds:[DG_STACK_LIM] with SP and, when SP is not above
 * that word, calls fn_031FF. There is no `mov sp, bp`, so on that path the
 * final retf pops the sentinel instead of the caller's return. Callers that
 * hit the skip get SP at entry plus 4.
 *
 * CS stays SEG_2619. retf does not write cpu->cs.
 *
 * The image of fn_26E05 ends at the retf immediately before these bytes.
 * The lift pasted this body again after that retf. That paste is not a
 * second copy, and it is dropped with the move out of gen. fn_26C68 carries
 * a similar unreachable paste; this slice does not rewrite that function.
 *
 * src/recomp/fn_27075_test.c runs a verbatim lifted copy beside this body.
 *
 * The name sync_park_scroll is inferred from the writes to DG_SCROLL and
 * its mirror. fn_27075 stays as a one-line shim; the dispatch entry for
 * 0x27075 points at sync_park_scroll.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_27075(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_27075");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26E05_00027B;   /* ja 0x027B */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26E05_00027B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_26E05_00028B;  /* jne 0x028B */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
// L_fn_26E05_00028B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void sync_park_scroll(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("sync_park_scroll");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_2619);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF);
    if (cc_e(cpu)) {
        cpu->ax = SCROLL_MAX;
        mem_write16(cpu, cpu->ds, DG_SCROLL, cpu->ax);
        mem_write16(cpu, cpu->ds, 0x3C58, cpu->ax);
    }

    cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL);
    mem_write16(cpu, cpu->ds, 0x3C58, cpu->ax);
    mem_write16(cpu, cpu->ds, 0xA8B8, 1);
    flags_logic16(cpu, 0);
    cpu->ax = 0;
    retf_no_cs(cpu);
}

/* 0x27075: the address symbol, a one-line shim for the existing call sites. */
void fn_27075(CPU *cpu) { sync_park_scroll(cpu); }

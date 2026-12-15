/*
 * place_title_logo.c - cleaned body of fn_18952 (linear 0x18952).
 *
 * Far, no arguments, no push bp. Screen entry 17E5:0B02. Nothing in the
 * image far-calls that address; dispatch is the way in.
 *
 * ds:[0xBB1A] becomes 0, ds:[0xBB42] becomes 0x1E, and the slide word
 * ds:[0x5850] becomes 0xE. The font far pointer at DG_FONT is loaded, and
 * the word at that address is the width. Logo x at ds:[0xBA4C] is 0xA0
 * minus that width shifted right by one. Logo y at ds:[0xBA4E] is 0xBE.
 * 0xA0, 0xBE, 0x1E, and 0xE are the image's. They are not recentered.
 *
 * AX is then cleared. Exit flags are that xor, so AF is still the
 * subtract of the half-width from 0xA0. BX and ES are the font pointer.
 *
 * The prologue compares ds:[DG_STACK_LIM] with SP and, when SP is not above
 * that word, calls fn_031FF. There is no `mov sp, bp`, so on that path the
 * final retf pops the sentinel instead of the caller's return.
 *
 * CS stays SEG_17E5. retf does not write cpu->cs.
 *
 * The image of fn_18824 ends at the retf immediately before these bytes.
 * The lift pasted this body again after that retf. That paste is not a
 * second copy, and it is dropped with the move out of gen.
 *
 * src/recomp/fn_18952_test.c runs a verbatim lifted copy beside this body.
 *
 * The name place_title_logo is inferred from the writes to the title-logo
 * x and y words. fn_18952 is a one-line shim.
 */
#include "gen/recomp_all.h"

static void shr_ax_1(CPU *cpu)
{
    uint16_t v = cpu->ax;
    uint16_t result = (uint16_t)(v >> 1);
    int cfbit = v & 1;
    int ofbit = (v >> 15) & 1;

    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (cfbit ? FLAG_CF : 0) | (ofbit ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->ax = result;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void place_title_logo(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("place_title_logo");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_17E5);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    mem_write16(cpu, cpu->ds, 0xBB1A, 0);
    mem_write16(cpu, cpu->ds, 0xBB42, 0x1E);
    mem_write16(cpu, cpu->ds, 0x5850, 0xE);

    cpu->bx = mem_read16(cpu, cpu->ds, DG_FONT);
    cpu->es = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2));
    cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
    shr_ax_1(cpu);
    cpu->dx = 0xA0;
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
    mem_write16(cpu, cpu->ds, 0xBA4C, cpu->dx);
    mem_write16(cpu, cpu->ds, 0xBA4E, 0xBE);
    flags_logic16(cpu, 0);
    cpu->ax = 0;
    retf_no_cs(cpu);
}

/* 0x18952: the address symbol, a one-line shim for the existing call sites. */
void fn_18952(CPU *cpu) { place_title_logo(cpu); }

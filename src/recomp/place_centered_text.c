/*
 * place_centered_text.c - cleaned body of fn_18E2B (linear 0x18E2B).
 *
 * Far, no arguments, no push bp. Screen entry 17E5:0FDB. fn_19224 stores
 * that far pointer at ds:[0x97F1]:ds:[0x97EF]. Nothing in the image
 * far-calls the address with an immediate.
 *
 * ds:[0xBB42] becomes 0x168 and ds:[0xBA92] becomes 0. The font far pointer
 * at DG_FONT is loaded, and the word at that address is the width. AX
 * becomes 0x140 minus that width, then shifted right by one. That value is
 * stored to the centered-text x at ds:[0xBE54] and copied to the slide word
 * ds:[0x5850]. ds:[0xBE52] becomes 0x32, ds:[0xBE58] becomes 0xFFFF, and
 * ds:[0xBE4E] becomes 0. 0x140, 0x168, 0x32, and 0xFFFF are the image's.
 * 0x140 was not widened.
 *
 * AX is then cleared. Exit flags are that xor, so AF is still the subtract
 * of the width from 0x140. BX and ES are the font pointer. DX is left as
 * the caller had it.
 *
 * The prologue compares ds:[DG_STACK_LIM] with SP and, when SP is not above
 * that word, calls fn_031FF. There is no `mov sp, bp`, so on that path the
 * final retf pops the sentinel instead of the caller's return.
 *
 * CS stays SEG_17E5. retf does not write cpu->cs.
 *
 * The image of fn_18D26 ends at the retf immediately before these bytes.
 * The lift pasted this body again after that retf. That paste is not a
 * second copy, and it is dropped with the move out of gen.
 *
 * src/recomp/fn_18E2B_test.c runs a verbatim lifted copy beside this body.
 *
 * The name place_centered_text is inferred from the store of
 * (0x140 - font width) >> 1 to the centered-text x word. fn_18E2B is a
 * one-line shim.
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

void place_centered_text(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("place_centered_text");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_17E5);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    mem_write16(cpu, cpu->ds, 0xBB42, 0x168);
    mem_write16(cpu, cpu->ds, 0xBA92, 0);

    cpu->bx = mem_read16(cpu, cpu->ds, DG_FONT);
    cpu->es = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2));
    cpu->ax = 0x140;
    cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx));
    shr_ax_1(cpu);
    mem_write16(cpu, cpu->ds, 0xBE54, cpu->ax);
    mem_write16(cpu, cpu->ds, 0xBE52, 0x32);
    mem_write16(cpu, cpu->ds, 0x5850, cpu->ax);
    mem_write16(cpu, cpu->ds, 0xBE58, 0xFFFF);
    mem_write16(cpu, cpu->ds, 0xBE4E, 0);
    flags_logic16(cpu, 0);
    cpu->ax = 0;
    retf_no_cs(cpu);
}

/* 0x18E2B: the address symbol, a one-line shim for the existing call sites. */
void fn_18E2B(CPU *cpu) { place_centered_text(cpu); }

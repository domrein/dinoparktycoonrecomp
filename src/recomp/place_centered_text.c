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
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_18E2B(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18E2B");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18E2B_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18E2B_00000B:;
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x168)); /* mov word ds:[0xBB42], 0x168 */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE54], ax */
//     mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x32)); /* mov word ds:[0xBE52], 0x32 */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(cpu->ax)); /* mov word ds:[0x5850], ax */
//     mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0xFFFF)); /* mov word ds:[0xBE58], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(0x0)); /* mov word ds:[0xBE4E], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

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
    cpu->ax = SCREEN_W;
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

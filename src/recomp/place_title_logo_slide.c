/*
 * place_title_logo_slide.c - cleaned body of fn_18C2B (linear 0x18C2B).
 *
 * Far, no arguments, no push bp. Screen entry 17E5:0DDB. Nothing in the
 * image far-calls that address; dispatch is the way in.
 *
 * ds:[0xBB1A] becomes 0 and ds:[0xBB42] becomes 0x1E. The font far pointer
 * at DG_FONT is loaded, and the word at that address is the width. Logo x
 * at ds:[0xBA4C] is 0xA0 minus that width shifted right by one. Logo y at
 * ds:[0xBA4E] is 0x34. The slide word ds:[0x5850] is then set to 0x2.
 * 0xA0, 0x34, 0x2, and 0x1E are the image's. They are not recentered.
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
 * The image of fn_18B26 ends at the retf immediately before these bytes.
 * The lift pasted this body again after that retf. That paste is not a
 * second copy, and it is dropped with the move out of gen.
 *
 * src/recomp/fn_18C2B_test.c runs a verbatim lifted copy beside this body.
 *
 * The name place_title_logo_slide is inferred from the writes to the
 * title-logo x and y words and the following store to the slide word.
 * fn_18C2B is a one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_18C2B(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18C2B");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18B26_000110;   /* ja 0x0110 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18B26_000110:;
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x1E)); /* mov word ds:[0xBB42], 0x1E */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ds, 0xBA4C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA4C], dx */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(0x34)); /* mov word ds:[0xBA4E], 0x34 */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0x2)); /* mov word ds:[0x5850], 0x2 */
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

void place_title_logo_slide(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("place_title_logo_slide");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_17E5);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    mem_write16(cpu, cpu->ds, 0xBB1A, 0);
    mem_write16(cpu, cpu->ds, 0xBB42, 0x1E);

    cpu->bx = mem_read16(cpu, cpu->ds, DG_FONT);
    cpu->es = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2));
    cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
    shr_ax_1(cpu);
    cpu->dx = SCREEN_CX;
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
    mem_write16(cpu, cpu->ds, 0xBA4C, cpu->dx);
    mem_write16(cpu, cpu->ds, 0xBA4E, 0x34);
    mem_write16(cpu, cpu->ds, 0x5850, 0x2);
    flags_logic16(cpu, 0);
    cpu->ax = 0;
    retf_no_cs(cpu);
}

/* 0x18C2B: the address symbol, a one-line shim for the existing call sites. */
void fn_18C2B(CPU *cpu) { place_title_logo_slide(cpu); }

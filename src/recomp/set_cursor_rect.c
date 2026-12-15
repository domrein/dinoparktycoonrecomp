/*
 * set_cursor_rect.c - cleaned body of fn_0765B (linear 0x0765B).
 *
 * Far call, four words: left at bp+6, top at bp+8, right at bp+0xA,
 * bottom at bp+0xC. retf drops the return (SP += 4). Every caller then
 * adds 8.
 *
 * Stores them at ds:0x7BC8, ds:0x7BC6, ds:0x7BCC, and ds:0x7BCA. Those
 * are the cursor rectangle: fn_07793 clamps mouse x to the first and
 * third and mouse y to the other pair. The stored values are the
 * arguments. See docs/examples/fn_0765B.md.
 *
 * The stack check stays. cmp ds:[0x3DE4], sp; ja over the far call to
 * fn_031FF. Image bytes 39 26 E4 3D 77 05 9A FF 31 00 00.
 *
 * The name set_cursor_rect is inferred from the four stores and from
 * fn_07793 clipping the mouse to them. There is no symbol. fn_0765B
 * stays a one-line shim. The dispatch entry for 0x0765B points at
 * set_cursor_rect.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_0765B(CPU *cpu)
// {
//     cpu->cs = SEG_0693;
//     RECOMP_ENTER("fn_0765B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0765B_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0765B_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ds, 0x7BC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BC6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0x7BC8, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BC8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ds, 0x7BCA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BCA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ds, 0x7BCC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BCC], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void set_cursor_rect(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("set_cursor_rect");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0693);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    /* top, left, bottom, right. mov leaves the flags alone. */
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    mem_write16(cpu, cpu->ds, 0x7BC6, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    mem_write16(cpu, cpu->ds, 0x7BC8, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    mem_write16(cpu, cpu->ds, 0x7BCA, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    mem_write16(cpu, cpu->ds, 0x7BCC, cpu->ax);

    cpu->bp = pop16(cpu);
    retf(cpu);
}

void fn_0765B(CPU *cpu) { set_cursor_rect(cpu); }

/*
 * Fidelity test for find_heap_paragraphs (fn_2F041).
 * Near (ret). Register argument AX = paragraphs. No stack check.
 * alloc_heap_block (fn_2F33A) is a near stub that succeeds (ZF clear)
 * with probability 1/3 and otherwise fails (ZF set); on success it sets
 * AX to a scripted segment. compact_heap (fn_2F0CD) is a near recording
 * stub. discard_purgeable_blocks (fn_2F3C6) sets ZF clear (discarded
 * some) half the time. swap_out_heap_blocks (fn_2F87F) sets CF (failed)
 * with probability 1/4, so the retry loop runs 0, 1 or more times (a
 * case gives up after 64 swap attempts by forcing failure, so a run
 * always ends). All stubs clobber AX, BX, CX and DX, so the saved AX on
 * the stack is checked. The stack is at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against a verbatim
 * lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void find_heap_paragraphs(CPU *cpu);

static int g_swaps;

void fn_2F33A(CPU *cpu)
{
    fid_stub(cpu, 0x2F33A, 0);
    if (fid_input() % 3 == 0) {
        cpu->flags &= (uint16_t)~FLAG_ZF;
        cpu->ax = 0x4000;
    } else {
        cpu->flags |= FLAG_ZF;
    }
}
FID_NEAR_STUB(fn_2F0CD, 0x2F0CD)
void fn_2F3C6(CPU *cpu)
{
    fid_stub(cpu, 0x2F3C6, 0);
    if (fid_input() & 1)
        cpu->flags &= (uint16_t)~FLAG_ZF;
    else
        cpu->flags |= FLAG_ZF;
}
void fn_2F87F(CPU *cpu)
{
    fid_stub(cpu, 0x2F87F, 0);
    g_swaps++;
    if (fid_input() % 4 == 0 || g_swaps > 64)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= (uint16_t)~FLAG_CF;
}

static void fn_2F041_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F041");
L_fn_2F041_000000:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x02F9 */
    if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F0CD(cpu);                           /* call 0x008C */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x02F9 */
    if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F3C6(cpu);                           /* call 0x0385 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    if (cc_e(cpu)) goto L_fn_2F041_000025;   /* je 0x0025 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x02F9 */
    if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F0CD(cpu);                           /* call 0x008C */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x02F9 */
    if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
L_fn_2F041_000025:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F87F(cpu);                           /* call 0x083E */
    if (cc_b(cpu)) goto L_fn_2F041_00002E;   /* jb 0x002E */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F041_000000;                  /* jmp 0x0000 */
L_fn_2F041_00002E:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x2)); /* mov word ds:[0x7430], 0x2 */
    flags_cmp8(cpu, cpu->al, cpu->al);       /* cmp al, al */
L_fn_2F041_000037:;
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2F041001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ax = (uint16_t)(1 + fid_rand() % 0x400);
        fid_poke16(c.ds, 0x7430, fid_rand16());
        g_swaps = 0;
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2F041_lifted, find_heap_paragraphs, &c);
    }
    fid_done("fn_2F041");
    return 0;
}

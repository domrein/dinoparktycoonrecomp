/*
 * Fidelity test for alloc_heap_block (fn_2F33A).
 * Near function, argument AX = size in paragraphs. clear_block_header
 * fn_2F48A (near) is a recording stub.
 * A heap of 2..9 blocks is built from segment 0x3000; each block has a
 * size of 1..6 paragraphs and a flags byte from {0x80, 0xA0, 0x00, 0x20,
 * 0x81, 0x01}. ds:[0x742A] = 0x3000, ds:[0x742E] = the end, and the
 * rover ds:[0x742C] is 0x3000 or another block start, so the walk can
 * wrap. Every block size is at least 1, so the walk always advances and
 * ends. AX is 0..8, so exact fits, fits with one spare paragraph, splits
 * and failures all occur; the rover block can be the last one, so the
 * split remainder can end at ds:[0x742E]. The stack is at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

FID_NEAR_STUB(fn_2F48A, 0x2F48A)

void alloc_heap_block(CPU *cpu);
static void fn_2F33A_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F33A");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742C)); /* mov dx, word ds:[0x742C] */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
L_fn_2F33A_000008:;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
    if (cc_ne(cpu)) goto L_fn_2F33A_000017;  /* jne 0x0017 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
    if (cc_be(cpu)) goto L_fn_2F33A_00002E;  /* jbe 0x002E */
L_fn_2F33A_000017:;
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
    if (cc_ne(cpu)) goto L_fn_2F33A_000026;  /* jne 0x0026 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov dx, word ds:[0x742A] */
L_fn_2F33A_000026:;
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_e(cpu)) goto L_fn_2F33A_00008B;   /* je 0x008B */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    RECOMP_TICK(cpu);
    goto L_fn_2F33A_000008;                  /* jmp 0x0008 */
L_fn_2F33A_00002E:;
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
    if (cc_e(cpu)) goto L_fn_2F33A_000077;   /* je 0x0077 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
    if (cc_e(cpu)) goto L_fn_2F33A_000077;   /* je 0x0077 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->es);                    /* push es */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov bx, word es:[0x2] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F48A(cpu);                           /* call 0x0150 */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->bx)); /* mov word es:[0x2], bx */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    if (cc_e(cpu)) goto L_fn_2F33A_000070;   /* je 0x0070 */
    push16(cpu, cpu->es);                    /* push es */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
L_fn_2F33A_000070:;
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->cx)); /* mov word es:[0x2], cx */
L_fn_2F33A_000077:;
    mem_write16(cpu, cpu->es, 0x4, (uint16_t)(0x0)); /* mov word es:[0x4], 0x0 */
    mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x80)); /* mov byte es:[0x8], 0x80 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    { uint16_t _r = cpu->ax & cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, ax */
L_fn_2F33A_00008B:;
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    static const uint8_t fl[] = { 0x80, 0xA0, 0x00, 0x20, 0x81, 0x01 };
    fid_init(0x2F33A0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        int n = 2 + (int)(fid_rand() % 8);
        uint16_t seg = 0x3000, prev = 0x2FFF;
        uint16_t starts[16];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x742A, seg);
        for (int k = 0; k < n; k++) {
            uint16_t size = (uint16_t)(1 + fid_rand() % 6);
            starts[k] = seg;
            fid_poke16(seg, 0x0, prev);
            fid_poke16(seg, 0x2, size);
            fid_poke16(seg, 0x4, fid_rand16());
            fid_poke16(seg, 0x6, fid_rand16());
            fid_poke8(seg, 0x8, fl[fid_rand() % 6]);
            prev = seg;
            seg = (uint16_t)(seg + size);
        }
        fid_poke16(c.ds, 0x742E, seg);
        fid_poke16(c.ds, 0x742C, (i & 1) ? 0x3000 : starts[fid_rand() % (uint32_t)n]);
        c.ax = (uint16_t)(fid_rand() % 9);
        fid_near_frame(&c, NULL, 0, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_2F33A_lifted, alloc_heap_block, &c);
    }
    fid_done("fn_2F33A");
    return 0;
}

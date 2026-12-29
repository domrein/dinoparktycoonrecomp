/*
 * Fidelity test for discard_purgeable_blocks (fn_2F3C6).
 * Near routine, no arguments. Heap setup: DS 0x2000; blocks start at
 * segment 0x3000, chained by segment (next = segment + size), 1..8
 * blocks of 1..6 paragraphs (never 0, which would loop the chain on
 * itself). Block flags are drawn from 0x00, 0x40, 0x60, 0x80, 0xC0,
 * 0xE0, 0x20 so purgeable, locked and plain blocks all occur. The handle
 * table is segment 0x2800 (ds:[0x7424]); each block's +4 is a handle
 * offset.
 * Stub quirks: free_heap_block (fn_2F40B) is a near recording stub that
 * models a free that may merge neighbours: it keeps ES, AX, SI and DI;
 * on about 1/3 of calls it leaves the block purgeable (so the walk
 * discards it again), otherwise it clears bit 0x40 or sets bit 0x20 of
 * the block at ES, and sometimes changes the block size to another
 * later block boundary inside the heap so the walk continues from a
 * merged block. It never makes a size 0.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void discard_purgeable_blocks(CPU *cpu);

void fn_2F40B(CPU *cpu)
{
    uint16_t es = cpu->es, ax = cpu->ax, si = cpu->si, di = cpu->di;
    fid_stub(cpu, 0x2F40B, 0);
    cpu->es = es; cpu->ax = ax; cpu->si = si; cpu->di = di;
    uint32_t r = fid_input();
    if (r % 3 == 0)
        return; /* still purgeable: discarded again */
    uint8_t f = mem_read8(cpu, es, 0x8);
    if (r & 0x100)
        f = (uint8_t)(f & ~0x40);
    else
        f = (uint8_t)(f | 0x20);
    mem_write8(cpu, es, 0x8, f);
    if (r % 4 == 0) {
        /* merge with the following blocks up to a later boundary */
        uint16_t end = mem_read16(cpu, cpu->ds, 0x742E);
        uint16_t p = es;
        for (int k = 0; k < 8 && p != end; k++) {
            uint16_t sz = mem_read16(cpu, p, 0x2);
            if (sz == 0) break;
            p = (uint16_t)(p + sz);
            if (p == end || (fid_input() & 1))
                break;
        }
        if (p != es)
            mem_write16(cpu, es, 0x2, (uint16_t)(p - es));
    }
}

static void fn_2F3C6_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F3C6");
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
L_fn_2F3C6_000008:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x40); /* test byte es:[0x8], 0x40 */
    if (cc_e(cpu)) goto L_fn_2F3C6_000036;   /* je 0x0036 */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x20); /* test byte es:[0x8], 0x20 */
    if (cc_ne(cpu)) goto L_fn_2F3C6_000036;  /* jne 0x0036 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    push16(cpu, cpu->es);                    /* push es */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov dx, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x10; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x10 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F40B(cpu);                           /* call 0x0045 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    RECOMP_TICK(cpu);
    goto L_fn_2F3C6_000008;                  /* jmp 0x0008 */
L_fn_2F3C6_000036:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2F3C6_000008;  /* jne 0x0008 */
    flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
    cpu->sp += 2; return;                    /* ret */
}


int main(void)
{
    static const uint8_t fl[] = { 0x00, 0x40, 0x60, 0x80, 0xC0, 0xE0, 0x20, 0x41 };
    fid_init(0x2F3C6001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        int n = 1 + (int)(fid_rand() % 8);
        uint16_t seg = 0x3000, prev = 0x2FFF;
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x7424, 0x2800);
        fid_poke16(c.ds, 0x742A, seg);
        for (int k = 0; k < n; k++) {
            uint16_t size = (uint16_t)(1 + fid_rand() % 6);
            uint16_t h = (uint16_t)(k * 5);
            fid_poke16(seg, 0x0, prev);
            fid_poke16(seg, 0x2, size);
            fid_poke16(seg, 0x4, h);
            fid_poke8(seg, 0x8, fl[fid_rand() % 8]);
            prev = seg;
            seg = (uint16_t)(seg + size);
        }
        fid_poke16(c.ds, 0x742E, seg);
        fid_poke16(c.ds, 0x742C, fid_rand16());
        fid_near_frame(&c, NULL, 0, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_2F3C6_lifted, discard_purgeable_blocks, &c);
    }
    fid_done("fn_2F3C6");
    return 0;
}

/*
 * Fidelity test for find_free_table_slot (fn_2F9C0).
 * Near function, no stack arguments; BX points at a descriptor in DS
 * (0x2000:0x1000). The descriptor's table segment is 0x3000, its limit
 * is 0, 2, small even, odd or random; the slot words are random, with a
 * free (0xFFFF) slot placed at a random position in some cases and none
 * in others. No callees.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif

void find_free_table_slot(CPU *cpu);

static void fn_2F9C0_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F9C0");
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word ds:[bx+0xA] */
L_fn_2F9C0_00000F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->si), cpu->cx); /* cmp word es:[si], cx */
    if (cc_e(cpu)) goto L_fn_2F9C0_00001A;   /* je 0x001A */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, cpu->dx, cpu->si);      /* cmp dx, si */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2F9C0_00000F;  /* jne 0x000F */
L_fn_2F9C0_00001A:;
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0xC] */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2F9C0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.bx = 0x1000;
        uint16_t limit;
        switch (i % 6) {
        case 0: limit = 0; break;
        case 1: limit = 2; break;
        case 2: limit = (uint16_t)(2 * (fid_input() % 16)); break;
        case 3: limit = (uint16_t)(2 * (fid_input() % 16) + 1); break;
        case 4: limit = (uint16_t)(2 * (fid_input() % 200)); break;
        default: limit = fid_rand16(); break;
        }
        fid_poke16(c.ds, (uint16_t)(c.bx + 0xA), limit);
        fid_poke16(c.ds, (uint16_t)(c.bx + 0xC), fid_rand16());
        fid_poke16(c.ds, (uint16_t)(c.bx + 0xE), 0x3000);
        for (int k = 0; k < 256; k++) {
            uint16_t w = fid_rand16();
            if (w == 0xFFFF) w = 0xFFFE;
            fid_poke16(0x3000, (uint16_t)(2 * k), w);
        }
        if ((i % 3) != 0) {
            uint16_t pos = (uint16_t)(fid_input() % 40);
            fid_poke16(0x3000, (uint16_t)(2 * pos), 0xFFFF);
        }
        if ((i % 11) == 0)
            fid_poke16(0x3000, 0, 0xFFFF);
        fid_near_frame(&c, NULL, 0, fid_rand16());
        fid_run(fn_2F9C0_lifted, find_free_table_slot, &c);
    }
    fid_done("fn_2F9C0");
    return 0;
}

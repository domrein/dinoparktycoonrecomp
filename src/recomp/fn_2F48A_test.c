/*
 * Fidelity test for clear_block_header (fn_2F48A).
 * Near function, no arguments. ES points at a random block header
 * segment/offset area (mostly 0x3000:0000, sometimes other offsets so
 * the DF = 1 wrap is exercised). No callees.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif

void clear_block_header(CPU *cpu);

static void fn_2F48A_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F48A");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(0x8);               /* mov cx, 0x8 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2F48A001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.es = (i % 3) == 0 ? (uint16_t)fid_rand16() : 0x3000;
        if ((i % 5) != 0)
            c.di = fid_rand16();
        uint16_t ret_ip = fid_rand16();
        fid_near_frame(&c, NULL, 0, ret_ip);
        fid_run(fn_2F48A_lifted, clear_block_header, &c);
    }
    fid_done("fn_2F48A");
    return 0;
}

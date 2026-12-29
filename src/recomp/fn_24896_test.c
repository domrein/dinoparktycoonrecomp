/*
 * Fidelity test for fn_24896 (position_dinocity_banner).
 * DS = 0x2000. No arguments. Object table pointer ds:[0x91D1] points to
 * 3000:0200. ds:[0xBB22] and DG_SCROLL random. Only the stack check
 * fn_031FF is a stub. Stack limit low or high; return IP 0xFFFF, 0 and a
 * real IP. Stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases. The DINO_DYNAMIC_VGA hook is compiled in only with that
 * define (the game build); the test builds without it, as the lift does.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"



void position_dinocity_banner(CPU *cpu);

static void fn_24896_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24896");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_24896_00000B;   /* ja 0x000B */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_24896_00000B:;
#ifdef DINO_DYNAMIC_VGA
    /* Recompute Dino City centered banner X so live window resizes keep it
     * aligned with the shifted CURRENT CAPITAL text and blinking T. rex head. */
    {
        uint16_t _bx = mem_read16(cpu, cpu->ds, 0x97F9);
        uint16_t _es = mem_read16(cpu, cpu->ds, 0x97FB);
        if (_es || _bx) {
            uint16_t _w = mem_read16(cpu, _es, (uint16_t)(_bx + 0x258));
            mem_write16(cpu, cpu->ds, 0xBB22, (uint16_t)((uint16_t)(SCREEN_W - _w) >> 1));
        }
    }
#endif
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB22)); /* mov ax, word ds:[0xBB22] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6EF], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    CPU c;
    fid_init(0x24896001ull);
    for (int i = 0; i < 4000; i++) {
        c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0x91D1, 0x0200);
        fid_poke16(c.ds, 0x91D3, 0x3000);
        fid_poke16(c.ds, 0xBB22, fid_rand16());
        fid_poke16(c.ds, 0x3DEE, (i % 2) ? fid_rand16() : 0);
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_24896_lifted, position_dinocity_banner, &c);
    }
    fid_done("fn_24896");
    return 0;
}

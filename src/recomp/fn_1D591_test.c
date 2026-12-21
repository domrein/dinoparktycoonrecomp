/*
 * Fidelity test for draw_all_land_slots (fn_1D591).
 * No arguments. fn_031FF and draw_land_slot (fn_1D253, near call with
 * push cs) are recording stubs.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

FID_NEAR_STUB(fn_1D253, 0x1D253)
void draw_land_slot(CPU *cpu) { fn_1D253(cpu); } /* shim of fn_1D253, as in draw_land_slot.c */

void draw_all_land_slots(CPU *cpu);


static void fn_1D591_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D591");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D591_00000C;   /* ja 0x000C */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D591_00000C:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1D591_000019;                  /* jmp 0x0019 */
L_fn_1D591_000010:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D253(cpu);                           /* call 0xFCC2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1D591_000019:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1D591_000010;   /* jl 0x0010 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1D5910001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[1] = { 0 };
        (void)args;
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 0, 0x1111, ret_ip);
        fid_run(fn_1D591_lifted, draw_all_land_slots, &c);
    }
    fid_done("fn_1D591");
    return 0;
}

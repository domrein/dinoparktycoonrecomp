/*
 * Fidelity test for fn_229E8 (office_screen_draw_hook).
 * DS = 0x2000. No arguments read. BP saved. ds:[0x6338] is 0xFFFF or a
 * page; ds:[0xBFDB] and ds:[0x685E] are 0 or nonzero.
 * Callees fn_2220C, fn_0C596, fn_195ED, fn_13336, fn_1D11F and the stack
 * check fn_031FF are recording stubs. fn_2220C rewrites ds:[0xBFDB] and
 * ds:[0x685E] on some cases (read after it). Stack limit low or high;
 * return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

void fn_2220C(CPU *cpu)
{
    fid_stub(cpu, 0x2220C, 1);
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0xBFDB, (uint16_t)(fid_input() & 1));
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0x685E, (uint16_t)(fid_input() & 1));
}

FID_FAR_STUB(fn_0C596, 0x0C596)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_13336, 0x13336)
FID_FAR_STUB(fn_1D11F, 0x1D11F)

void office_screen_draw_hook(CPU *cpu);

static void fn_229E8_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_229E8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_229E8_00000E;   /* ja 0x000E */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_229E8_00000E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6338), 0xFFFF); /* cmp word ds:[0x6338], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_229E8_000026;   /* je 0x0026 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6338)); /* push word ds:[0x6338] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2220C(cpu);                           /* call 0xF824 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x6338, (uint16_t)(0xFFFF)); /* mov word ds:[0x6338], 0xFFFF */
L_fn_229E8_000026:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDB), 0x0); /* cmp word ds:[0xBFDB], 0x0 */
    if (cc_e(cpu)) goto L_fn_229E8_000055;   /* je 0x0055 */
    mem_write16(cpu, cpu->ds, 0xBFDB, (uint16_t)(0x0)); /* mov word ds:[0xBFDB], 0x0 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x4A);              /* mov ax, 0x4A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_229E8_000055:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_229E8_000061;   /* je 0x0061 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D11F(cpu);                           /* call 1D0A:007F */
L_fn_229E8_000061:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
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
    fid_init(0x229E80001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = (i & 1);
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0x6338, (i & 2) ? 0xFFFF : (uint16_t)(fid_rand() % 10));
        fid_poke16(c.ds, 0xBFDB, (i & 4) ? 0 : (uint16_t)(1 + (fid_rand() % 3)));
        fid_poke16(c.ds, 0x685E, (i & 8) ? 0 : (uint16_t)(1 + (fid_rand() % 3)));
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_229E8_lifted, office_screen_draw_hook, &c);
    }
    fid_done("fn_229E8");
    return 0;
}

/*
 * Fidelity test for fn_228FB (enter_office_screen).
 * DS = 0x2000. No arguments, no frame. ds:[0x6256] is 0, nonzero or random.
 * Callees fn_20A85, fn_08F75, fn_2220C, fn_1A4A6, fn_10F17 and the stack
 * check fn_031FF are recording stubs. fn_20A85 and fn_08F75 rewrite
 * ds:[0x6256] on some cases (read after them). Stack limit low or high;
 * return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

static void maybe_change_dirty(CPU *cpu)
{
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0x6256, (uint16_t)(fid_input() % 3));
}

void fn_20A85(CPU *cpu)
{
    fid_stub(cpu, 0x20A85, 1);
    maybe_change_dirty(cpu);
}

void fn_08F75(CPU *cpu)
{
    fid_stub(cpu, 0x08F75, 1);
    maybe_change_dirty(cpu);
}

FID_FAR_STUB(fn_2220C, 0x2220C)
FID_FAR_STUB(fn_1A4A6, 0x1A4A6)
FID_FAR_STUB(fn_10F17, 0x10F17)

void enter_office_screen(CPU *cpu);

static void fn_228FB_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_228FB");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_228FB_00000B;   /* ja 0x000B */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_228FB_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6254, (uint16_t)(0xFFFF)); /* mov word ds:[0x6254], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20A85(cpu);                           /* call 0xE18A */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6256), 0x0); /* cmp word ds:[0x6256], 0x0 */
    if (cc_e(cpu)) goto L_fn_228FB_000046;   /* je 0x0046 */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2220C(cpu);                           /* call 0xF911 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(0xB)); /* mov word ds:[0x3C5A], 0xB */
    mem_write16(cpu, cpu->ds, 0x6256, (uint16_t)(0x0)); /* mov word ds:[0x6256], 0x0 */
    goto L_fn_228FB_00004C;                  /* jmp 0x004C */
L_fn_228FB_000046:;
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
L_fn_228FB_00004C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A4A6(cpu);                           /* call 1984:0C66 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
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
    fid_init(0x228FB0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = (i & 1);
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        switch (i % 3) {
        case 0: fid_poke16(c.ds, 0x6256, 0); break;
        case 1: fid_poke16(c.ds, 0x6256, 1); break;
        default: fid_poke16(c.ds, 0x6256, fid_rand16()); break;
        }
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_228FB_lifted, enter_office_screen, &c);
    }
    fid_done("fn_228FB");
    return 0;
}

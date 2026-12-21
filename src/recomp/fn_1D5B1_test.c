/*
 * Fidelity test for fn_1D5B1 (warn_cart_overspent).
 * Stubs fn_031FF (stack check), fn_195ED (get_string) and fn_13336
 * (message box) with recording stubs.
 * Cases sweep working cash and committed cash through negative, zero,
 * positive and boundary values (high word 0, 0xFFFF, 0x7FFF, 0x8000) and
 * random values otherwise. Full CPU, full memory image, and event log
 * compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void warn_cart_overspent(CPU *cpu);
#define CLEANED warn_cart_overspent

FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_13336, 0x13336)


static void fn_1D5B1_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D5B1");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D5B1_00000B;   /* ja 0x000B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D5B1_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
    if (cc_g(cpu)) goto L_fn_1D5B1_00004B;   /* jg 0x004B */
    if (cc_l(cpu)) goto L_fn_1D5B1_00001B;   /* jl 0x001B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x0); /* cmp word ds:[0xBAD4], 0x0 */
    if (cc_ae(cpu)) goto L_fn_1D5B1_00004B;  /* jae 0x004B */
L_fn_1D5B1_00001B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
    if (cc_l(cpu)) goto L_fn_1D5B1_00004B;   /* jl 0x004B */
    if (cc_ne(cpu)) goto L_fn_1D5B1_00002B;  /* jne 0x002B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x0); /* cmp word ds:[0x5C3A], 0x0 */
    if (cc_b(cpu)) goto L_fn_1D5B1_00004B;   /* jb 0x004B */
L_fn_1D5B1_00002B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x99);              /* mov ax, 0x99 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1D5B1_00004B:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void poke32(uint16_t ds, uint16_t off, uint32_t v)
{
    fid_poke16(ds, off, (uint16_t)v);
    fid_poke16(ds, (uint16_t)(off + 2), (uint16_t)(v >> 16));
}

static const uint32_t k_cash[] = {
    0x00000000, 0x00000001, 0x0000FFFF, 0x00010000, 0x7FFFFFFF,
    0x80000000, 0x80000001, 0xFFFF0000, 0xFFFFFFFF, 0xFFFF8000,
};

int main(void)
{
    fid_init(0x1D5B1001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint32_t working = (i % 3) ? k_cash[fid_rand() % 10] : ((uint32_t)fid_rand16() << 16) | fid_rand16();
        uint32_t committed = ((i / 3) % 3) ? k_cash[fid_rand() % 10] : ((uint32_t)fid_rand16() << 16) | fid_rand16();
        if ((i % 7) == 0) working = committed;
        poke32(c.ds, 0xBAD4, working);
        poke32(c.ds, 0x5C3A, committed);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1D0A, ret_ip);
        fid_run(fn_1D5B1_lifted, CLEANED, &c);
    }
    printf("fn_1D5B1: 4000 cases ok\n");
    return 0;
}

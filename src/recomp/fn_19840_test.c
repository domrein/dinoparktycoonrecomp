/*
 * Fidelity test for fn_19840 (reset_all_object_records).
 * DS = 0x2000. No arguments. reset_object_record fn_19878 (recording stub,
 * pops the CS:IP frame of the near call with CS pushed) rewrites the count
 * ds:[0x580C] on some cases, which the loop compare re-reads each time; the
 * new count is bounded to -2..12 so the loop stays short. The count starts
 * at -3..12, so zero, negative and several iterations all occur. Stack
 * limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

void fn_19878(CPU *cpu)
{
    fid_stub(cpu, 0x19878, 1);
    if (g_mutate && (fid_input() & 3) == 0)
        mem_write16(cpu, 0x2000, 0x580C, (uint16_t)((int)(fid_input() % 15) - 2));
}

void reset_all_object_records(CPU *cpu);

static void fn_19840_lifted(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_19840");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19840_000012;   /* ja 0x0012 */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19840_000012:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xA8F8)); /* mov word ss:[bp+-0x4], 0xA8F8 */
    goto L_fn_19840_00002D;                  /* jmp 0x002D */
L_fn_19840_00001E:;
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_1984);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_19878(cpu);                           /* call 0x0038 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xEA))); /* add word ss:[bp+-0x4], 0xEA */
L_fn_19840_00002D:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x580C)); /* cmp si, word ds:[0x580C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_19840_00001E;   /* jl 0x001E */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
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
    fid_init(0x198400001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0x580C, (uint16_t)((int)(fid_rand() % 16) - 3));
        g_mutate = (i & 1) != 0;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_19840_lifted, reset_all_object_records, &c);
    }
    fid_done("fn_19840");
    return 0;
}

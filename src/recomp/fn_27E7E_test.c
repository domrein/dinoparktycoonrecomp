/*
 * Fidelity test for fn_27E7E (auction_bidding_continues).
 * DS = 0x2000. No arguments, no frame; half the cases use the (CS, 0xFFFF)
 * frame of its near caller. ds:[0x6C42] is 7 half the time, else random.
 * The bids ds:[0xBE60/62] and ds:[0xBE68/6A] are chosen equal, just above or
 * just below each other, or random, to cover every arm of the 32-bit
 * compare. ds:[0xBE66] is 0, 100 or random. rand (fn_01B4D) and the stack
 * check fn_031FF are recording stubs; rand returns a value in -300..300 so
 * both signs of the idiv are covered (the divisor 100 is never 0).
 * On odd cases rand rewrites ds:[0xBE66] sometimes (re-read after the call).
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "runtime16.h" /* recomp_div0 -> catz_div0 */
#include "test/callee_stub.h"

void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

static int g_mutate;

void fn_01B4D(CPU *cpu)
{
    fid_stub(cpu, 0x01B4D, 1);
    cpu->ax = (uint16_t)(int16_t)((int)(fid_input() % 601) - 300);
    if (g_mutate && (fid_input() & 1))
        mem_write16(cpu, 0x2000, 0xBE66, (uint16_t)fid_input());
}

void auction_bidding_continues(CPU *cpu);

static void fn_27E7E_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27E7E");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27E7E_00000B;   /* ja 0x000B */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27E7E_00000B:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x1)); /* mov word ds:[0xBE64], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_27E7E_000030;  /* jne 0x0030 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE66)); /* cmp dx, word ds:[0xBE66] */
    if (cc_l(cpu)) goto L_fn_27E7E_000030;   /* jl 0x0030 */
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_27E7E_000030:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE62)); /* cmp ax, word ds:[0xBE62] */
    if (cc_b(cpu)) goto L_fn_27E7E_00004B;   /* jb 0x004B */
    if (cc_a(cpu)) goto L_fn_27E7E_000045;   /* ja 0x0045 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE60)); /* cmp dx, word ds:[0xBE60] */
    if (cc_be(cpu)) goto L_fn_27E7E_00004B;  /* jbe 0x004B */
L_fn_27E7E_000045:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
L_fn_27E7E_00004B:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (call fn_031FF) or high (no stack check call). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x27E7E0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = i & 1;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0x6C42, (i & 1) ? 7 : fid_rand16());
        uint16_t slo = fid_rand16(), shi = fid_rand16();
        uint16_t clo = slo, chi = shi;
        switch ((i / 2) % 6) {
        case 0: break;
        case 1: clo = (uint16_t)(slo + 1); break;
        case 2: clo = (uint16_t)(slo - 1); break;
        case 3: chi = (uint16_t)(shi + 1); break;
        case 4: chi = (uint16_t)(shi - 1); break;
        default: clo = fid_rand16(); chi = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0xBE60, slo);
        fid_poke16(c.ds, 0xBE62, shi);
        fid_poke16(c.ds, 0xBE68, clo);
        fid_poke16(c.ds, 0xBE6A, chi);
        fid_poke16(c.ds, 0xBE66, (i % 3) == 0 ? 0 : ((i % 3) == 1 ? 100 : fid_rand16()));
        fid_poke16(c.ds, 0xBE64, fid_rand16());
        if (i & 1)
            fid_far_frame(&c, NULL, 0, 0x27B0, 0xFFFF);
        else
            fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_27E7E_lifted, auction_bidding_continues, &c);
    }
    fid_done("fn_27E7E");
    return 0;
}

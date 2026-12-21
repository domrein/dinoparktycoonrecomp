/*
 * Fidelity test for is_windows_enhanced_mode (fn_0D6C3).
 * Far routine, no arguments. Stub quirk: fn_02A04 (int86) writes outregs->ax
 * so outregs->al is 0 half the time and nonzero otherwise, exercising both
 * return paths. ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF.
 * DS is 0x2000, stack at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_02A04(CPU *cpu)
{
    uint16_t out_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint16_t out_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 12));
    fid_stub(cpu, 0x02A04, 1);
    uint32_t r = fid_input();
    uint16_t ax = (r & 1) ? (uint16_t)(r & 0xFF00u) : (uint16_t)((r >> 16) | 1u);
    mem_write16(cpu, out_seg, out_off, ax);
}

static void fn_0D6C3_lifted(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D6C3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D6C3_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D6C3_000011:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x1600)); /* mov word ss:[bp+-0x10], 0x1600 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x0); /* cmp byte ss:[bp+-0x10], 0x0 */
    if (cc_e(cpu)) goto L_fn_0D6C3_000034;   /* je 0x0034 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_0D6C3_000036;                  /* jmp 0x0036 */
L_fn_0D6C3_000034:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_0D6C3_000036:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void is_windows_enhanced_mode(CPU *cpu);

int main(void)
{
    fid_init(0x0D6C30001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0D6C3_lifted, is_windows_enhanced_mode, &c);
    }
    fid_done("fn_0D6C3");
    return 0;
}

/*
 * Fidelity test for is_dos_task_switcher (fn_0D6FD).
 * Far routine, no arguments. Stub quirks: fn_0D75A (get_windows_mode)
 * returns AX=0 on 2/3 of calls so the int86x path runs; fn_02A35 (int86x)
 * writes outregs->ax with AL=0 half the time and nonzero otherwise so both
 * switcher-detected (AX=1) and not-detected (AX=0) paths are exercised.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * stack at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_0D75A(CPU *cpu)
{
    fid_stub(cpu, 0x0D75A, 1);
    if ((fid_input() % 3) != 0)
        cpu->ax = 0;
}

void fn_02A35(CPU *cpu)
{
    uint16_t out_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint16_t out_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 12));
    fid_stub(cpu, 0x02A35, 1);
    uint32_t r = fid_input();
    uint16_t ax = (r & 1) ? (uint16_t)(r & 0xFF00u) : (uint16_t)((r >> 16) | 1u);
    mem_write16(cpu, out_seg, out_off, ax);
}

static void fn_0D6FD_lifted(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D6FD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D6FD_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D6FD_000011:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D75A(cpu);                           /* call 0x005D */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0D6FD_000020;   /* je 0x0020 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0D6FD_000020:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4B02)); /* mov word ss:[bp+-0x18], 0x4B02 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x0)); /* mov word ss:[bp+-0x16], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A35(cpu);                           /* call 0000:2A35 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x0); /* cmp byte ss:[bp+-0x18], 0x0 */
    if (cc_e(cpu)) goto L_fn_0D6FD_000056;   /* je 0x0056 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0D6FD_000059;                  /* jmp 0x0059 */
L_fn_0D6FD_000056:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_0D6FD_000059:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void is_dos_task_switcher(CPU *cpu);

int main(void)
{
    fid_init(0x0D6FD0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0D6FD_lifted, is_dos_task_switcher, &c);
    }
    fid_done("fn_0D6FD");
    return 0;
}

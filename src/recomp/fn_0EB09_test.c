/*
 * Fidelity test for copy_bytes_return_zero (fn_0EB09).
 * Far function, arguments far source [bp+6]:[bp+8] (3000:0200), far
 * destination [bp+0xA]:[bp+0xC] (3000:0400), count [bp+0xE] 0..63.
 * fn_031FF and fn_04FB8 are recording stubs; fn_04FB8 copies count bytes
 * from the source to the destination like the real copy and returns a
 * random AX, which the body replaces with 0. ds:[0x3DE4] is 0xFFFF or 0.
 * Return IP 0xFFFF, 0 or a real IP.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void copy_bytes_return_zero(CPU *cpu);

void fn_04FB8(CPU *cpu)
{
    uint16_t sp = cpu->sp;
    uint16_t doff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 4));
    uint16_t dseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 6));
    uint16_t soff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 8));
    uint16_t sseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 10));
    uint16_t n = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 12));
    fid_stub(cpu, 0x04FB8, 1);
    for (uint16_t k = 0; k < n; k++)
        mem_write8(cpu, dseg, (uint16_t)(doff + k), mem_read8(cpu, sseg, (uint16_t)(soff + k)));
}

static void fn_0EB09_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0EB09");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0EB09_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0EB09_00000E:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0EB09001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t args[5] = { 0x0200, 0x3000, 0x0400, 0x3000, (uint16_t)(fid_rand() % 64) };
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : (i & 7) == 1 ? 0 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x0D88, ret_ip);
        fid_run(fn_0EB09_lifted, copy_bytes_return_zero, &c);
    }
    fid_done("fn_0EB09");
    return 0;
}

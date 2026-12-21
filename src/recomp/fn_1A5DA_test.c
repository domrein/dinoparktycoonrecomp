/*
 * Fidelity test for is_script_cond_cmd (fn_1A5DA).
 * Far routine, argument cmd byte at ss:[bp+6]. Exhaustively tests all 256
 * byte values in the first 256 cases, then 3744 randomized cases.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * stack at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static void fn_1A5DA_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A5DA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1A5DA_000011;   /* ja 0x0011 */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1A5DA_000011:;
    flags_cmp8(cpu, cpu->dl, 0xD0);          /* cmp dl, 0xD0 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0xD1);          /* cmp dl, 0xD1 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x90);          /* cmp dl, 0x90 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x66);          /* cmp dl, 0x66 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x67);          /* cmp dl, 0x67 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x5E);          /* cmp dl, 0x5E */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x5F);          /* cmp dl, 0x5F */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x60);          /* cmp dl, 0x60 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x6C);          /* cmp dl, 0x6C */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x6E);          /* cmp dl, 0x6E */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x6B);          /* cmp dl, 0x6B */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x6D);          /* cmp dl, 0x6D */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0xD4);          /* cmp dl, 0xD4 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0xD3);          /* cmp dl, 0xD3 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0xD6);          /* cmp dl, 0xD6 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0xD5);          /* cmp dl, 0xD5 */
    if (cc_e(cpu)) goto L_fn_1A5DA_000066;   /* je 0x0066 */
    flags_cmp8(cpu, cpu->dl, 0x17);          /* cmp dl, 0x17 */
    if (cc_ne(cpu)) goto L_fn_1A5DA_00006B;  /* jne 0x006B */
L_fn_1A5DA_000066:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1A5DA_00006B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void is_script_cond_cmd(CPU *cpu);

int main(void)
{
    fid_init(0x1A5DA0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t cmd = (i < 256) ? (uint16_t)i : fid_rand16();
        uint16_t a[1] = { cmd };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_far_frame(&c, a, 1, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_1A5DA_lifted, is_script_cond_cmd, &c);
    }
    fid_done("fn_1A5DA");
    return 0;
}

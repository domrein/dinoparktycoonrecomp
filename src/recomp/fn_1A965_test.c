/*
 * Fidelity test for set_script_flag (fn_1A965).
 * Far routine, arguments flag_index (int8_t at ss:[bp+6]) and value
 * (uint16_t at ss:[bp+8]). Exhaustively covers all 256 byte values of
 * flag_index in the first 256 cases, then 3744 randomized cases.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * stack at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static void fn_1A965_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A965");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1A965_00000E;   /* ja 0x000E */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1A965_00000E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5748], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void set_script_flag(CPU *cpu);

int main(void)
{
    fid_init(0x1A9650001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t idx = (i < 256) ? (uint16_t)i : fid_rand16();
        uint16_t a[2] = { idx, fid_rand16() };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_far_frame(&c, a, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_1A965_lifted, set_script_flag, &c);
    }
    fid_done("fn_1A965");
    return 0;
}

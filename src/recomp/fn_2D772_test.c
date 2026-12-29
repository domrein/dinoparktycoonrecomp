/*
 * Fidelity test for add_species_to_pool (fn_2D772).
 * Far (retf). Argument: species. Stack check. The pool count ds:[0x6FDC]
 * is 0..24 (added), 25..40 (full, ignored), 0x7FFF (full), or negative
 * (-1..-5: signed compare passes, written before the pool). The pool
 * entries are random. ds:[0x3DE4] is 0xFFFF or 0x0100. The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void add_species_to_pool(CPU *cpu);


static void fn_2D772_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D772");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2D772_00000E;   /* ja 0x000E */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2D772_00000E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FDC), 0x19); /* cmp word ds:[0x6FDC], 0x19 */
    if (cc_ge(cpu)) goto L_fn_2D772_000026;  /* jge 0x0026 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FDC)); /* mov bx, word ds:[0x6FDC] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x409B), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x409B], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FDC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FDC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FDC] */
L_fn_2D772_000026:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2D772001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = fid_rand16();
        uint16_t count;
        switch (i % 5) {
        case 0: case 1: case 2: count = (uint16_t)(fid_rand() % 25); break;
        case 3: count = (uint16_t)(25 + fid_rand() % 16); break;
        default: count = (uint16_t)(0xFFFB + fid_rand() % 5); break;
        }
        if (i % 23 == 0) count = 0x7FFF;
        fid_poke16(c.ds, 0x6FDC, count);
        for (int k = 0; k < 26; k++)
            fid_poke16(c.ds, (uint16_t)(0xBF65 + 2 * k), fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x28FF, ret_ip);
        fid_run(fn_2D772_lifted, add_species_to_pool, &c);
    }
    fid_done("fn_2D772");
    return 0;
}

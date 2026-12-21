/*
 * Fidelity test for set_item_records_byte (fn_1A4A6).
 * Two arguments: id (FFFF = all, or 0..5) and a byte value. ds:[0x580C]
 * (item count) is 0..8, sometimes 0 or negative (loop skipped). Each
 * record's +0x9B word is 0..5 or random, so matches and misses both
 * happen. fn_031FF is the harness stub. ds:[0x3DE4] is 0 on a quarter
 * of the cases. The stack is at 8000:F000. Full CPU (including flags),
 * full memory image and event logs compared against a verbatim lifted
 * copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void set_item_records_byte(CPU *cpu);

static void fn_1A4A6_lifted(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_1A4A6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1A4A6_000012;   /* ja 0x0012 */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1A4A6_000012:;
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    goto L_fn_1A4A6_00003B;                  /* jmp 0x003B */
L_fn_1A4A6_000016:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x566D)), cpu->si); /* cmp word ds:[bx+-0x566D], si */
    if (cc_e(cpu)) goto L_fn_1A4A6_00002A;   /* je 0x002A */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1A4A6_00003A;  /* jne 0x003A */
L_fn_1A4A6_00002A:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dl, byte ss:[bp+0x8] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x561F], dl */
L_fn_1A4A6_00003A:;
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
L_fn_1A4A6_00003B:;
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x580C)); /* cmp cx, word ds:[0x580C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1A4A6_000016;   /* jl 0x0016 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1A4A60001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        int n = (int)(fid_rand() % 9);
        if ((i % 7) == 0) n = 0;
        if ((i % 11) == 0) n = -2;
        fid_poke16(c.ds, 0x580C, (uint16_t)n);
        uint16_t args[2];
        args[0] = (i % 3) == 0 ? 0xFFFF : (uint16_t)(fid_rand() % 6);
        args[1] = fid_rand16();
        for (int k = 0; k < 9; k++)
            fid_poke16(c.ds, (uint16_t)(0xA8F8 + k * 0xEA + 0x9B),
                       (k % 2) ? fid_rand16() : (uint16_t)(fid_rand() % 6));
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x1111, ret_ip);
        fid_run(fn_1A4A6_lifted, set_item_records_byte, &c);
    }
    fid_done("fn_1A4A6");
    return 0;
}

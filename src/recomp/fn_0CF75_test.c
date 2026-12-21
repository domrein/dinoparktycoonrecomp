/*
 * Fidelity test for read_be16 (fn_0CF75).
 * Far routine, argument const uint8_t far *ptr at ss:[bp+6]:[bp+8]
 * (pointed into segment 0x3000 with varying offsets including 0xFFFF
 * wrap-around). ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF.
 * DS is 0x2000, stack at 8000:F000. Full CPU (including flags), full
 * memory image and event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static void fn_0CF75_lifted(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0CF75");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0CF75_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0CF75_00000E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov dl, byte es:[bx+0x1] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    { uint16_t _r = cpu->dx & 0xFF; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xFF */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void read_be16(CPU *cpu);

int main(void)
{
    fid_init(0x0CF750001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t off = (i % 16 == 0) ? 0xFFFFu : (uint16_t)(fid_rand() & 0x0FFFu);
        uint16_t a[2] = { off, 0x3000 };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(0x3000, off, (uint8_t)fid_rand());
        fid_poke8(0x3000, (uint16_t)(off + 1), (uint8_t)fid_rand());
        fid_far_frame(&c, a, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0CF75_lifted, read_be16, &c);
    }
    fid_done("fn_0CF75");
    return 0;
}

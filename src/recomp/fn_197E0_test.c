/*
 * Fidelity test for get_file_length (fn_197E0).
 * Far routine, argument FILE far *fp at ss:[bp+6]:[bp+8] pointing into
 * segment 0x3000 with varying offsets (including wrap-around near 0xFFFF)
 * and random signed fd bytes at es:[bx+4]. Stubs fn_031FF and fn_041B8.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * stack at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_041B8, 0x041B8)

static void fn_197E0_lifted(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_197E0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_197E0_00000E;   /* ja 0x000E */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_197E0_00000E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_041B8(cpu);                           /* call 0000:41B8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void get_file_length(CPU *cpu);

int main(void)
{
    fid_init(0x197E00001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t off = (i % 16 == 0) ? (uint16_t)(0xFFFC + (i & 3)) : (uint16_t)(fid_rand() & 0x0FFFu);
        uint16_t a[2] = { off, 0x3000 };
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(0x3000, (uint16_t)(off + 4), (uint8_t)fid_rand());
        fid_far_frame(&c, a, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_197E0_lifted, get_file_length, &c);
    }
    fid_done("fn_197E0");
    return 0;
}

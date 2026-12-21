/*
 * Fidelity test for fn_122E6 (frame_control_handler).
 * Stubs fn_12E9A. Message cycles through 0x32 and other values, random in 1 of 8 cases.
 * Full CPU, memory, and event log compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void frame_control_handler(CPU *cpu);
#define CLEANED frame_control_handler

FID_FAR_STUB(fn_12E9A, 0x12E9A)

static void fn_122E6_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_122E6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_122E6_00000E;   /* ja 0x000E */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_122E6_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_122E6_000018;   /* je 0x0018 */
    goto L_fn_122E6_000033;                  /* jmp 0x0033 */
L_fn_122E6_000018:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_12E9A(cpu);                           /* call 0x0BB4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_122E6_000033:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t msgs[] = { 0x32, 0x0, 0x1, 0x2, 0x3, 0x35 };
    const int nmsg = (int)(sizeof msgs / sizeof msgs[0]);
    fid_init(0x122E6001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        /* Control record far pointer: keep it inside the image. */
        uint16_t rec_off = (uint16_t)(0x1000 + fid_rand() % 0x2000);
        uint16_t rec_seg = (uint16_t)(0x3000 + fid_rand() % 0x1000);
        uint16_t msg = (i % 8) == 7 ? fid_rand16() : msgs[i % nmsg];
        uint16_t args[5] = { rec_off, rec_seg, msg, fid_rand16(), fid_rand16() };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x10AE, ret_ip);
        fid_run(fn_122E6_lifted, CLEANED, &c);
    }
    printf("fn_122E6: 4000 cases ok\n");
    return 0;
}

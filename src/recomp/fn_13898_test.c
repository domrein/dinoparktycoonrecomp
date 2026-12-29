/*
 * Fidelity test for restore_dialog_palette (fn_13898).
 * Far function, no arguments, no saved registers. The saved palette pointer
 * ds:[0xA2CA]:ds:[0xA2CC] points into 4000:0100.. so the memcpy stub's
 * source is bounded; the handle ds:[0xA2CE]:ds:[0xA2D0] is random. The
 * memcpy (fn_04FB8), unlock (fn_2F5A7) and free (fn_2F28C) stubs record
 * their arguments; dispatch_far records the slot target and arguments and
 * pops the far frame. ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires). The stack
 * is at 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy across 4000 cases.
 */
#define dispatch_far unused_harness_dispatch_far
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"
#undef dispatch_far

void restore_dialog_palette(CPU *cpu);

FID_FAR_STUB(fn_04FB8, 0x04FB8)
FID_FAR_STUB(fn_2F5A7, 0x2F5A7)
FID_FAR_STUB(fn_2F28C, 0x2F28C)

/* Indirect far call through a driver slot: record target and arguments,
 * pop the far return frame the callee's retf would pop. */
void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    fid_rec(cpu, 'F', seg, off);
    for (int k = 0; k < 4; k++)
        fid_rec(cpu, 'a', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    (void)pop16(cpu);
    (void)pop16(cpu);
}

static void fn_13898_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_13898");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13898_00000B;   /* ja 0x000B */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13898_00000B:;
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CC)); /* push word ds:[0xA2CC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CA)); /* push word ds:[0xA2CA] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D0)); /* push word ds:[0xA2D0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CE)); /* push word ds:[0xA2CE] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D0)); /* push word ds:[0xA2D0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CE)); /* push word ds:[0xA2CE] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x13898001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0xA2CA, (uint16_t)(0x0100 + fid_rand() % 0x200));
        fid_poke16(c.ds, 0xA2CC, 0x4000);
        fid_poke16(c.ds, 0xA2CE, (uint16_t)fid_rand16());
        fid_poke16(c.ds, 0xA2D0, (uint16_t)fid_rand16());
        fid_poke16(c.ds, 0xA2AA, (uint16_t)fid_rand16());
        fid_poke16(c.ds, 0xA2AC, (uint16_t)fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x10AE, ret_ip);
        fid_run(fn_13898_lifted, restore_dialog_palette, &c);
    }
    fid_done("fn_13898");
    return 0;
}

/*
 * Fidelity test for fn_193F2 (fade_credits_palette).
 * DS = 0x2000. No arguments, no frame. step_palette_toward fn_26707 and the
 * stack check fn_031FF are recording stubs. Called as its caller does, by a
 * near call that pushed CS, so the frame is a far frame. Stack limit low or
 * high; return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases. Both stack-check paths covered.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_26707, 0x26707)

void fade_credits_palette(CPU *cpu);

static void fn_193F2_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_193F2");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_193F2_00000B;   /* ja 0x000B */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_193F2_00000B:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xEF);              /* mov ax, 0xEF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x27);              /* mov ax, 0x27 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_26707(cpu);                           /* call 2619:0577 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x193F20001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_far_frame(&c, NULL, 0, 0x17E5, ret_ip_for(i));
        fid_run(fn_193F2_lifted, fade_credits_palette, &c);
    }
    fid_done("fn_193F2");
    return 0;
}

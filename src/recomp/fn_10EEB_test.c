/*
 * Fidelity test for fn_10EEB (unlock_font_handles).
 * DS = 0x2000. No arguments, no frame. unlock_handle fn_2F5A7 and the
 * stack check fn_031FF are recording stubs (callee_stub.h). The first
 * unlock stub rewrites the font 1 handle ds:[0xA380]:[0xA382] on some
 * cases, which the function reads for its second call. Stack limit low or
 * high; return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"
static uint16_t g_h0_off, g_h0_seg;
static int g_mutate;

void fn_2F5A7(CPU *cpu)
{
    fid_stub(cpu, 0x2F5A7, 1);
    /* Only the first unlock (font 0 handle) rewrites the font 1 handle. */
    if (g_mutate &&
        mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp)) == g_h0_off &&
        mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2)) == g_h0_seg) {
        mem_write16(cpu, 0x2000, 0xA380, 0x1357);
        mem_write16(cpu, 0x2000, 0xA382, 0x2468);
    }
}

void unlock_font_handles(CPU *cpu);

static void fn_10EEB_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10EEB");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_10EEB_00000B;   /* ja 0x000B */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_10EEB_00000B:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2F0)); /* push word ds:[0xA2F0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EE)); /* push word ds:[0xA2EE] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA382)); /* push word ds:[0xA382] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA380)); /* push word ds:[0xA380] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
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
    fid_init(0x10EEB0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1] = {0};
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        (void)args;
        g_mutate = (i & 1) != 0;
        g_h0_off = fid_rand16();
        g_h0_seg = fid_rand16();
        fid_poke16(c.ds, 0xA2EE, g_h0_off);
        fid_poke16(c.ds, 0xA2F0, g_h0_seg);
        fid_poke16(c.ds, 0xA380, fid_rand16());
        fid_poke16(c.ds, 0xA382, fid_rand16());

        fid_far_frame(&c, args, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_10EEB_lifted, unlock_font_handles, &c);
    }
    fid_done("fn_10EEB");
    return 0;
}

/*
 * Fidelity test for fn_262A0 (unreferenced_noop_hook).
 * DS = 0x2000. No arguments used. Only the stack check fn_031FF is a
 * stub; the tail's callees fn_0FA1E, fn_0EC68 and fn_0C33E are stubbed
 * but never run. Stack limit low or high; return IP 0xFFFF, 0 and a real
 * IP. Stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases. The tail after the retf (redraw_picture_block) is
 * unreachable.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0FA1E, 0x0FA1E)
FID_FAR_STUB(fn_0EC68, 0x0EC68)
FID_FAR_STUB(fn_0C33E, 0x0C33E)

void unreferenced_noop_hook(CPU *cpu);

static void fn_262A0_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_262A0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_262A0_00000E;   /* ja 0x000E */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_262A0_00000E:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_262A0_00001B;   /* ja 0x001B */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_262A0_00001B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBE4A)); /* mov al, byte ds:[0xBE4A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E)); /* push word ds:[0xBE4E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE50)); /* push word ds:[0xBE50] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE4C)); /* mov ax, word ds:[0xBE4C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58))); /* add ax, word ds:[0xBE58] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE48)); /* push word ds:[0xBE48] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE46)); /* push word ds:[0xBE46] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EC68(cpu);                           /* call 0D88:13E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E)); /* push word ds:[0xBE4E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE50)); /* push word ds:[0xBE50] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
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
    CPU c;
    fid_init(0x262A0001ull);
    for (int i = 0; i < 4000; i++) {
        c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_262A0_lifted, unreferenced_noop_hook, &c);
    }
    fid_done("fn_262A0");
    return 0;
}

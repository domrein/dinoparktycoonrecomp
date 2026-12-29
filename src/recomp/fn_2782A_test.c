/*
 * Fidelity test for fn_2782A (enter_types_picture_screen).
 * DS = 0x2000. No arguments, no frame. Callees fn_0BF31, fn_0F5C8, fn_275D2
 * (show_picture_page, near call), fn_0C1F6 and the stack check fn_031FF are recording
 * stubs. Globals are random.
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"


FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_FAR_STUB(fn_0F5C8, 0x0F5C8)
FID_NEAR_STUB(fn_275D2, 0x275D2)
FID_FAR_STUB(fn_0C1F6, 0x0C1F6)

void enter_types_picture_screen(CPU *cpu);

static void fn_2782A_lifted(CPU *cpu)
{
    cpu->cs = SEG_2742;
    RECOMP_ENTER("fn_2782A");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27764_0000D1;   /* ja 0x00D1 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27764_0000D1:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
    mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BE3)); /* mov word ds:[0xBE46], 0x6BE3 */
    mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x7)); /* mov word ds:[0xBE56], 0x7 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0xFE6E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (call fn_031FF) or high (no stack check call). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x2782A0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));

        fid_poke16(c.ds, 0xA8B8, fid_rand16());
        fid_poke16(c.ds, 0xBE46, fid_rand16());
        fid_poke16(c.ds, 0x6BBC, fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_2782A_lifted, enter_types_picture_screen, &c);
    }
    fid_done("fn_2782A");
    return 0;
}

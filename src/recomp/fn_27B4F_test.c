/*
 * Fidelity test for fn_27B4F (clear_auction_removed_flags).
 * DS = 0x2000. No arguments, no frame. fn_05000 (memset of ds:0xBF10, 0x14 bytes)
 * and the stack check fn_031FF are recording stubs. fn_05000 writes the 0x14
 * bytes at the far pointer it is given with the value byte, as memset would,
 * so the cleared flags are compared.
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"


void fn_05000(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint16_t val = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    uint16_t cnt = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    fid_stub(cpu, 0x05000, 1);
    for (uint16_t k = 0; k < cnt && k < 0x40; k++)
        mem_write8(cpu, seg, (uint16_t)(off + k), (uint8_t)val);
}

void clear_auction_removed_flags(CPU *cpu);

static void fn_27B4F_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B4F");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27B4F_00000B;   /* ja 0x000B */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27B4F_00000B:;
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF10);            /* mov ax, 0xBF10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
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
    fid_init(0x27B4F0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));

        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_27B4F_lifted, clear_auction_removed_flags, &c);
    }
    fid_done("fn_27B4F");
    return 0;
}

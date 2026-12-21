/*
 * Fidelity test for get_windows_mode (fn_0D75A).
 * No arguments. fn_031FF and int86 fn_02A04 are recording stubs; the
 * int86 stub also writes a scripted AL (0, 0x0A or random) and CX into
 * the REGS local at ss:[bp-0x10], whose address it takes from the stack,
 * so both result paths run. The stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void fn_02A04(CPU *cpu)
{
    /* args: intno, in off, in seg, out off, out seg */
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    fid_stub(cpu, 0x02A04, 1);
    uint8_t al;
    switch (cpu->bx % 3) {
    case 0: al = 0; break;
    case 1: al = 0x0A; break;
    default: al = (uint8_t)cpu->bx; break;
    }
    mem_write8(cpu, seg, off, al);
    mem_write16(cpu, seg, (uint16_t)(off + 4), cpu->cx);
}

void get_windows_mode(CPU *cpu);

static void fn_0D75A_lifted(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D75A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D75A_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D75A_000011:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x160A)); /* mov word ss:[bp+-0x10], 0x160A */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x0); /* cmp byte ss:[bp+-0x10], 0x0 */
    if (cc_e(cpu)) goto L_fn_0D75A_000033;   /* je 0x0033 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0D75A_000036;                  /* jmp 0x0036 */
L_fn_0D75A_000033:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
L_fn_0D75A_000036:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0D75A0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_0D75A_lifted, get_windows_mode, &c);
    }
    fid_done("fn_0D75A");
    return 0;
}

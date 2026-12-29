/*
 * Fidelity test for fn_0BEEA (enable_dragged_icons).
 * DS = 0x2000. set_icon_state (fn_0BF31, near call with CS pushed, so a far
 * frame) and the stack check fn_031FF are recording stubs. The icon count
 * ds:[0x3C56] is 0..8 (sometimes 0xFFFF, negative, so the loop never runs);
 * the state word (+4) of each 10-byte record at ds:0x9139 is 2 half the
 * time, else random. The fn_0BF31 stub sometimes changes ds:[0x3C56] (to
 * 0..8) and the state words of the records, which the loop re-reads on the
 * following iterations. Stack limit low or high; return IP 0xFFFF, 0 and
 * a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_0BF31(CPU *cpu)
{
    fid_stub(cpu, 0x0BF31, 1);
    if (cpu->bx & 1)
        mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(cpu->cx % 9));
    if (cpu->bx & 2)
        for (int k = 0; k < 10; k++)
            mem_write16(cpu, cpu->ds, (uint16_t)(0x9139 + 10 * k + 4), (uint16_t)((cpu->dx + k) % 3));
}

void enable_dragged_icons(CPU *cpu);

static void fn_0BEEA_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BEEA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0BEEA_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0BEEA_000012:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9139)); /* mov word ss:[bp+-0x4], 0x9139 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_0BEEA_00003C;                  /* jmp 0x003C */
L_fn_0BEEA_00001E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x2); /* cmp word es:[bx+0x4], 0x2 */
    if (cc_ne(cpu)) goto L_fn_0BEEA_000037;  /* jne 0x0037 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0BF31(cpu);                           /* call 0x0047 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0BEEA_000037:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
L_fn_0BEEA_00003C:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3C56)); /* cmp si, word ds:[0x3C56] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0BEEA_00001E;   /* jl 0x001E */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0BEEA0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;

        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3C56, (i % 16 == 5) ? 0xFFFF : (uint16_t)(fid_rand() % 9));
        for (int k = 0; k < 10; k++) {
            fid_poke16(c.ds, (uint16_t)(0x9139 + 10 * k), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(0x9139 + 10 * k + 4), (fid_rand() & 1) ? 2 : fid_rand16());
        }
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF));
        fid_run(fn_0BEEA_lifted, enable_dragged_icons, &c);
    }
    fid_done("fn_0BEEA");
    return 0;
}

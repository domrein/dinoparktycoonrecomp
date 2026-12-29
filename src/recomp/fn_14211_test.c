/*
 * Fidelity test for draw_draw_list (fn_14211).
 * Near call with a far frame (push cs). No arguments. The draw list far
 * pointer ds:[0xA490]/ds:[0xA492] points at ds:0x6000 (or, every 7th case,
 * a segment that differs from ds). Each of the 0xDC 10-byte entries has
 * word +0 == 0xFFFF (free) about a third of the time. The
 * draw_shape_and_mark_dirty stub (fn_0C392) records its arguments and
 * sometimes rewrites the entry it was given; the clear_draw_list stub
 * (fn_141ED) records its call. ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP,
 * so the stack check fires). The stack is at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against a verbatim
 * lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void fn_0C392(CPU *cpu)
{
    uint16_t a0 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    fid_stub(cpu, 0x0C392, 1);
    (void)a0;
}

FID_FAR_STUB(fn_141ED, 0x141ED)

void draw_draw_list(CPU *cpu);

static void fn_14211_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_14211");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_14211_000012;   /* ja 0x0012 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_14211_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA492)); /* mov ax, word ds:[0xA492] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA490)); /* mov dx, word ds:[0xA490] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_14211_00004B;                  /* jmp 0x004B */
L_fn_14211_000023:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_14211_000046;   /* je 0x0046 */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_14211_000046:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
L_fn_14211_00004B:;
    flags_cmp16(cpu, cpu->si, 0xDC);         /* cmp si, 0xDC */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_14211_000023;   /* jl 0x0023 */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_141ED(cpu);                           /* call 0xFFDC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x14211001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t seg = (i % 7 == 0) ? 0x2400 : 0x2000;
        fid_poke16(c.ds, 0xA490, 0x6000);
        fid_poke16(c.ds, 0xA492, seg);
        for (int e = 0; e < 0xDC; e++) {
            uint16_t b = (uint16_t)(0x6000 + e * 0xA);
            fid_poke16(seg, b, (fid_rand() % 3 == 0) ? 0xFFFF : fid_rand16());
            fid_poke16(seg, (uint16_t)(b + 2), fid_rand16());
            fid_poke16(seg, (uint16_t)(b + 4), fid_rand16());
            fid_poke16(seg, (uint16_t)(b + 6), fid_rand16());
            fid_poke16(seg, (uint16_t)(b + 8), fid_rand16());
        }
        if (i % 11 == 0) /* all free */
            for (int e = 0; e < 0xDC; e++)
                fid_poke16(seg, (uint16_t)(0x6000 + e * 0xA), 0xFFFF);
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x13C5, ret_ip);
        fid_run(fn_14211_lifted, draw_draw_list, &c);
    }
    fid_done("fn_14211");
    return 0;
}

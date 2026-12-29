/*
 * Fidelity test for draw_pen_overlays (fn_140D1).
 * Near call with a far frame (push cs). One word argument [bp+6]: 0 on a
 * third of the cases, otherwise nonzero. ds:[0xBFB7] is below 6 on a
 * quarter of the cases, ds:[0xA4DA] is -100 on a quarter. ds:[0x49FC] is
 * 0..4 and ds:[0x49FE] 0..3 so the wrap paths are hit. The font pointer
 * ds:[0x97F9] points to 3800:0x0100. The draw_shape_and_mark_dirty stub
 * (fn_0C392) records its arguments and sometimes changes ds:[0xBFB7],
 * ds:[0xA4DA] and ds:[0x49FC], which are read after the first call.
 * ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires). The stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void draw_pen_overlays(CPU *cpu);

void fn_0C392(CPU *cpu)
{
    fid_stub(cpu, 0x0C392, 1);
    uint32_t r = fid_input();
    if (r % 11 == 0)
        mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(r >> 3));
    if (r % 13 == 0)
        mem_write16(cpu, cpu->ds, 0x49FC, (uint16_t)((r >> 5) % 4));
}

static void fn_140D1_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_140D1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_140D1_000015;   /* ja 0x0015 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_140D1_000015:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x6); /* cmp word ds:[0xBFB7], 0x6 */
    if (cc_l(cpu)) goto L_fn_140D1_00006E;   /* jl 0x006E */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_140D1_000025;   /* je 0x0025 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    goto L_fn_140D1_000028;                  /* jmp 0x0028 */
L_fn_140D1_000025:;
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
L_fn_140D1_000028:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x49FC))); /* add ax, word ds:[0x49FC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_140D1_000055;   /* je 0x0055 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x49FE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x49FE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x49FE] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x49FE), 0x3); /* cmp word ds:[0x49FE], 0x3 */
    if (cc_ne(cpu)) goto L_fn_140D1_000055;  /* jne 0x0055 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x49FC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x49FC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x49FC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x49FC), 0x4); /* cmp word ds:[0x49FC], 0x4 */
    if (cc_ne(cpu)) goto L_fn_140D1_00004F;  /* jne 0x004F */
    mem_write16(cpu, cpu->ds, 0x49FC, (uint16_t)(0x0)); /* mov word ds:[0x49FC], 0x0 */
L_fn_140D1_00004F:;
    mem_write16(cpu, cpu->ds, 0x49FE, (uint16_t)(0x0)); /* mov word ds:[0x49FE], 0x0 */
L_fn_140D1_000055:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1B3);             /* mov ax, 0x1B3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_140D1_00006E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
    if (cc_e(cpu)) goto L_fn_140D1_0000A1;   /* je 0x00A1 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_140D1_0000A1;   /* je 0x00A1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0B))); /* mov al, byte es:[bx+0xB0B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA4DA)); /* mov dx, word ds:[0xA4DA] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA4DC)); /* push word ds:[0xA4DC] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x71);              /* mov ax, 0x71 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_140D1_0000A1:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x140D1001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = (i % 3 == 0) ? 0 : (uint16_t)(1 + fid_rand() % 3);
        fid_poke16(c.ds, 0xBFB7, (i % 4 == 0) ? (uint16_t)(fid_rand() % 6) : (uint16_t)(6 + fid_rand() % 3));
        fid_poke16(c.ds, 0xA4DA, (i % 4 == 1) ? 0xFF9C : (uint16_t)(fid_rand() % 200));
        fid_poke16(c.ds, 0xA4DC, (uint16_t)(fid_rand() % 640));
        fid_poke16(c.ds, 0x49FC, (uint16_t)(fid_rand() % 5));
        fid_poke16(c.ds, 0x49FE, (uint16_t)(fid_rand() % 4));
        fid_poke16(c.ds, 0x97F9, 0x0100);
        fid_poke16(c.ds, 0x97FB, 0x3800);
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x13C5, ret_ip);
        fid_run(fn_140D1_lifted, draw_pen_overlays, &c);
    }
    fid_done("fn_140D1");
    return 0;
}

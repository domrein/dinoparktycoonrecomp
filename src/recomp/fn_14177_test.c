/*
 * Fidelity test for animate_pen_records (fn_14177).
 * Near call with a far frame (push cs). No arguments. ds:[0x4524] (record
 * count) is 0..8 mostly, sometimes negative (loop skipped) or 9..10. Each
 * 0xC-byte record at ds:0x4458 has word +8 zero on a third, and frame
 * word +0xA in 0..10 so the wrap past 8 is hit. byte ds:[0x4292] is 0 or
 * not. The draw_shape_and_mark_dirty stub (fn_0C392) records its arguments
 * and sometimes changes a record's +8 or +0xA word and ds:[0x4524], which
 * are re-read after the call. ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires). The stack
 * is at 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy across 4000 cases (the
 * unreachable copy of clear_draw_list after the retf is not executed).
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void animate_pen_records(CPU *cpu);

void fn_0C392(CPU *cpu)
{
    fid_stub(cpu, 0x0C392, 1);
    uint32_t r = fid_input();
    if (r % 9 == 0)
        mem_write16(cpu, cpu->ds, 0x4524, (uint16_t)(r % 9));
}

static void fn_14177_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_14177");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_14177_000012;   /* ja 0x0012 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_14177_000012:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x4458)); /* mov word ss:[bp+-0x4], 0x4458 */
    goto L_fn_14177_00006B;                  /* jmp 0x006B */
L_fn_14177_00001E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_14177_000066;   /* je 0x0066 */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov bx, word es:[bx+0xA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4A00))); /* mov ax, word ds:[bx+0x4A00] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x8); /* cmp word es:[bx+0xA], 0x8 */
    if (cc_le(cpu)) goto L_fn_14177_000066;  /* jle 0x0066 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
L_fn_14177_000066:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xC))); /* add word ss:[bp+-0x4], 0xC */
L_fn_14177_00006B:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4524)); /* cmp si, word ds:[0x4524] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_14177_00001E;   /* jl 0x001E */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_14177_000081;   /* ja 0x0081 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_14177_000081:;
    cpu->ax = (uint16_t)(0x960);             /* mov ax, 0x960 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA492)); /* push word ds:[0xA492] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA490)); /* push word ds:[0xA490] */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
}

int main(void)
{
    fid_init(0x14177001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t n = (uint16_t)(fid_rand() % 9);
        if (i % 9 == 0) n = (uint16_t)(0xFFFF - fid_rand() % 3);
        if (i % 10 == 0) n = (uint16_t)(9 + fid_rand() % 2);
        fid_poke16(c.ds, 0x4524, n);
        for (int p = 0; p < 10; p++) {
            uint16_t b = (uint16_t)(0x4458 + p * 0xC);
            fid_poke16(c.ds, b, fid_rand16());
            fid_poke16(c.ds, (uint16_t)(b + 2), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(b + 6), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(b + 8), (fid_rand() % 3 == 0) ? 0 : (uint16_t)(1 + fid_rand() % 5));
            fid_poke16(c.ds, (uint16_t)(b + 0xA), (uint16_t)(fid_rand() % 11));
        }
        for (int f = 0; f < 12; f++)
            fid_poke16(c.ds, (uint16_t)(0x4A00 + f * 2), fid_rand16());
        fid_poke8(c.ds, 0x4292, (uint8_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x13C5, ret_ip);
        fid_run(fn_14177_lifted, animate_pen_records, &c);
    }
    fid_done("fn_14177");
    return 0;
}

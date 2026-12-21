/*
 * Fidelity test for fn_093D2 (copy_buf_to_window_rect).
 * Arguments: x ss:[bp+6], y ss:[bp+8], width ss:[bp+0xA], height ss:[bp+0xC],
 * src ss:[bp+0xE..0x10], window ss:[bp+0x12..0x14].
 * Inputs: window in segment 0x2000, src in segment 0x3000 (away from stack
 * 8000:F000); exercises width 0..40, height 1..16, random stride 1..320,
 * x/y offsets, unnormalized far pointers, and both DF=0 and DF=1.
 * Full CPU (including flags), full memory image and event log compared against
 * a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

void copy_buf_to_window_rect(CPU *cpu);

static void fn_093D2_lifted(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_093D2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x12] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bp, word ss:[bp+0xA] */
L_fn_093D2_000046:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_093D2_000046;  /* jne 0x0046 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x093D20001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;

        uint16_t win_seg = (uint16_t)(0x2000 + (fid_rand16() & 0x00FF));
        uint16_t win_off = (uint16_t)(fid_rand16() & 0x0FFF);
        uint16_t src_seg = (uint16_t)(0x3000 + (fid_rand16() & 0x00FF));
        uint16_t src_off = (uint16_t)(0x0400 + (fid_rand16() & 0x0FFF));

        uint16_t stride = (uint16_t)(1 + (fid_rand16() % 320));
        uint16_t x = (uint16_t)(fid_rand16() % 128);
        uint16_t y = (uint16_t)(fid_rand16() % 64);
        uint16_t width = (i % 10 == 0) ? 0 : (uint16_t)(1 + (fid_rand16() % 40));
        uint16_t height = (uint16_t)(1 + (fid_rand16() % 16));

        fid_poke16(win_seg, win_off, stride);

        uint16_t args[8] = { x, y, width, height, src_off, src_seg, win_off, win_seg };
        fid_far_frame(&c, args, 8, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_093D2_lifted, copy_buf_to_window_rect, &c);
    }
    fid_done("fn_093D2");
    return 0;
}

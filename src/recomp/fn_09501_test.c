/*
 * Fidelity test for fn_09501 (set_mode_x_display_start).
 * Arguments: window ss:[bp+6], x_offset ss:[bp+8].
 * Stub quirk: port_in8 on VGA status port 0x3DA returns scripted pseudo-random
 * bytes from fid_input(), so all four retrace/display-enable polling loops
 * (bit 0 set/clear, bit 3 clear/set) terminate in a few iterations identically
 * on both runs while exercising multi-iteration waits.
 * Window indices 0..7 with random page segment bases at SEG_091D:[0x2E+2*w],
 * x_offset covering all 4 pixel-panning remainders (0..3) and 16-bit values.
 * Stack at 8000:F000. Full CPU (including flags), full memory image and
 * event log compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

void set_mode_x_display_start(CPU *cpu);

static void fn_09501_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09501");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    mem_write16(cpu, SEG_091D, 0x38, (uint16_t)(cpu->ax)); /* mov word cs:[0x38], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
L_fn_09501_000027:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x1);        /* test al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_09501_000027;   /* je 0x0027 */
L_fn_09501_00002C:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x1);        /* test al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09501_00002C;  /* jne 0x002C */
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    cpu->ah = (uint8_t)(cpu->ch);            /* mov ah, ch */
    cpu->al = (uint8_t)(0xC);                /* mov al, 0xC */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ah = (uint8_t)(cpu->cl);            /* mov ah, cl */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->flags |= FLAG_IF;                   /* sti */
L_fn_09501_000040:;
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09501_000040;  /* jne 0x0040 */
L_fn_09501_000048:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_09501_000048;   /* je 0x0048 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _r = cpu->bx & 0x3; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0x3 */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->al = (uint8_t)(0x33);               /* mov al, 0x33 */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    goto L_fn_09501_000061;                  /* jmp 0x0061 */
    /* nop */                                /* nop */
L_fn_09501_000061:;
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    goto L_fn_09501_000069;                  /* jmp 0x0069 */
    /* nop */                                /* nop */
L_fn_09501_000069:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x095010001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        if (i & 1) c.flags |= FLAG_IF;
        else c.flags &= ~FLAG_IF;

        uint16_t win = (uint16_t)(i & 7);
        fid_poke16(SEG_091D, (uint16_t)(0x2E + win * 2), fid_rand16());
        uint16_t x_off = (i % 5 == 4) ? fid_rand16() : (uint16_t)((i * 3) & 0x3FF);

        uint16_t args[2] = { win, x_off };
        fid_far_frame(&c, args, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_09501_lifted, set_mode_x_display_start, &c);
    }
    fid_done("fn_09501");
    return 0;
}

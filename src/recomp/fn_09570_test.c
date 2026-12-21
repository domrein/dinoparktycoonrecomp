/*
 * Fidelity test for fn_09570 (draw_mode_x_hline).
 * Arguments: window ss:[bp+6], x0 ss:[bp+8], x1 ss:[bp+0xA], y ss:[bp+0xC],
 * color ss:[bp+0xE]. Port reads return scripted bytes (recorded).
 * x0/x1 are random, equal, swapped, or chosen so the leading / trailing
 * partial planes and spans of 0..3 pixels are hit; x values near 0xFFFF
 * exercise the 16-bit span. y and the plane stride cs:[0x2C] are chosen so
 * the high word of y * stride is 0, 1 or more. Window index 0..7.
 * The stack is at 8000:F000. Full CPU (including flags), full memory image
 * and event log compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

void draw_mode_x_hline(CPU *cpu);

static void fn_09570_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09570");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_09570_000040;  /* jne 0x0040 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
L_fn_09570_000040:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_b(cpu)) goto L_fn_09570_000055;   /* jb 0x0055 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->di)); /* mov word ss:[bp+0x8], di */
L_fn_09570_000055:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0xA))); /* add di, word cs:[0xA] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    if (cc_e(cpu)) goto L_fn_09570_000088;   /* je 0x0088 */
    cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
    cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->cl)); /* sub ch, cl */
    cpu->cl = (uint8_t)(cpu->ch);            /* mov cl, ch */
    cpu->ch = (uint8_t)(0x0);                /* mov ch, 0x0 */
L_fn_09570_000074:;
    cpu->ax = (uint16_t)(0x1000);            /* mov ax, 0x1000 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_09570_000074; /* loopnz 0x0074 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_09570_000088:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_09570_0000AC:;
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x09570001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t window = (uint16_t)(fid_rand() % 8);
        uint16_t x0, x1;
        switch (i % 7) {
        case 0: x0 = (uint16_t)(fid_rand() % 320); x1 = (uint16_t)(fid_rand() % 320); break;
        case 1: x0 = (uint16_t)(fid_rand() % 320); x1 = x0; break;
        case 2: x0 = (uint16_t)(200 + fid_rand() % 120); x1 = (uint16_t)(fid_rand() % 200); break;
        case 3: x0 = (uint16_t)(fid_rand() % 4); x1 = (uint16_t)(x0 + fid_rand() % 4); break;
        case 4: x0 = (uint16_t)(0xFFFC + fid_rand() % 4); x1 = (uint16_t)(fid_rand() % 8); break;
        case 5: x0 = fid_rand16(); x1 = fid_rand16(); break;
        default: x0 = (uint16_t)(fid_rand() % 320); x1 = (uint16_t)(x0 + fid_rand() % 40); break;
        }
        uint16_t stride, y;
        switch (i % 4) {
        case 0: stride = 80; y = (uint16_t)(fid_rand() % 200); break;
        case 1: stride = 80; y = (uint16_t)(820 + fid_rand() % 400); break;
        case 2: stride = fid_rand16(); y = fid_rand16(); break;
        default: stride = 160; y = (uint16_t)(400 + fid_rand() % 20); break;
        }
        fid_poke16(SEG_091D, 0x2C, stride);
        for (int w = 0; w < 8; w++)
            fid_poke16(SEG_091D, (uint16_t)(0x2E + 2 * w), (uint16_t)(0xA000 + 0x100 * w));
        uint16_t color = fid_rand16();
        uint16_t args[5] = { window, x0, x1, y, color };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x091D, ret_ip);
        fid_run(fn_09570_lifted, draw_mode_x_hline, &c);
    }
    fid_done("fn_09570");
    return 0;
}

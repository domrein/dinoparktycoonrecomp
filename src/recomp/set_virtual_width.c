/*
 * set_virtual_width.c - cleaned body of fn_09429 (linear 0x09429).
 *
 * Far call, three words: width at bp+6, a window count at bp+8, height at
 * bp+0xA. retf drops the return (SP += 4). Every caller then adds 6.
 *
 * Always stores width >> 2 at cs:[0x2C] (plane stride) and programs CRTC
 * register 0x13 with width >> 3, the Mode X scanline offset. When height
 * is not zero it also programs the line-compare bits and sets bit 5 of
 * attribute mode 0x10. The four live callers all pass height 0, so they
 * skip that block.
 *
 * Then it fills the window-segment table at cs:[0x2E]: four segments
 * starting at a base, stepping by (stride * window count) rounded up to
 * a paragraph, and a fifth entry of 0xA000. Height 0, or a signed height
 * above 200, uses base 0xA000. A height from 1 through 200 starts below
 * A000 by the rounded (201 - height) rows. stosw follows DF.
 *
 * The formula is unchanged. See docs/examples/fn_09429.md.
 *
 * The name set_virtual_width is inferred from behavior (it writes the plane
 * stride at cs:[0x2C], programs CRTC offset 0x13, and fills the window
 * table at cs:[0x2E]); the game has no symbol for this address. fn_09429
 * stays a one-line shim for the four call sites. The dispatch entry for
 * 0x09429 points at set_virtual_width.
 */
#include "gen/recomp_all.h"
#include "vga_size.h"

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_09429(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09429");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     mem_write16(cpu, SEG_091D, 0x2C, (uint16_t)(cpu->ax)); /* mov word cs:[0x2C], ax */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
//     cpu->al = (uint8_t)(0x13);               /* mov al, 0x13 */
//     cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
//     if (cc_e(cpu)) goto L_fn_09429_000080;   /* je 0x0080 */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
//     cpu->al = (uint8_t)(0x18);               /* mov al, 0x18 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
//     { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
//     { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
//     { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
//     cpu->bl = (uint8_t)(cpu->bh);            /* mov bl, bh */
//     { uint8_t _r = cpu->bl & 0x10; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0x10 */
//     { uint8_t _r = cpu->al & 0xEF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xEF */
//     { uint8_t _r = cpu->al | cpu->bl; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, bl */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
//     { uint8_t _r = cpu->bh & 0x40; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* and bh, 0x40 */
//     { uint8_t _r = cpu->al & 0xBF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xBF */
//     { uint8_t _r = cpu->al | cpu->bh; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, bh */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
//     cpu->al = (uint8_t)(0x10);               /* mov al, 0x10 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al | 0x20; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x20 */
//     cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
//     cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
//     cpu->al = (uint8_t)(0x10);               /* mov al, 0x10 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
//     cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->cx, 0xC8);         /* cmp cx, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_09429_000089;  /* jle 0x0089 */
// L_fn_09429_000080:;
//     cpu->bx = (uint16_t)(0xA000);            /* mov bx, 0xA000 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     goto L_fn_09429_0000A9;                  /* jmp 0x00A9 */
// L_fn_09429_000089:;
//     cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov bx, word cs:[0x2C] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
//     flags_logic16(cpu, cpu->ax & 0xF);       /* test ax, 0xF */
//     if (cc_e(cpu)) goto L_fn_09429_00009D;   /* je 0x009D */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
// L_fn_09429_00009D:;
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA000)); /* add ax, 0xA000 */
//     { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
// L_fn_09429_0000A9:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     flags_logic16(cpu, cpu->ax & 0xF);       /* test ax, 0xF */
//     if (cc_e(cpu)) goto L_fn_09429_0000B6;   /* je 0x00B6 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
// L_fn_09429_0000B6:;
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     push16(cpu, SEG_091D);                   /* push cs */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->di = (uint16_t)(0x2E);              /* mov di, 0x2E */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
//     mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static uint16_t shr1_16(CPU *cpu, uint16_t value)
{
    uint16_t result = (uint16_t)(value >> 1);
    int carry = value & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
                            (carry ? FLAG_CF : 0) |
                            ((value & 0x8000) ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    return result;
}

static uint16_t shl1_16(CPU *cpu, uint16_t value)
{
    uint16_t result = (uint16_t)((value << 1) & 0xFFFF);
    int carry = (value >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
                            (carry ? FLAG_CF : 0) |
                            ((((result >> 15) & 1) ^ carry) ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    return result;
}

static uint8_t shl1_8(CPU *cpu, uint8_t value)
{
    uint8_t result = (uint8_t)(value << 1);
    int carry = (value >> 7) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
                            (carry ? FLAG_CF : 0) |
                            ((((result >> 7) & 1) ^ carry) ? FLAG_OF : 0));
    flags_shift8(cpu, result);
    return result;
}

/* inc/dec leave CF as it was. flags_add16/flags_sub16 write CF, so put it back. */
static uint16_t inc16(CPU *cpu, uint16_t value)
{
    int carry = (cpu->flags & FLAG_CF) != 0;
    value = flags_add16(cpu, value, 1);
    if (carry)
        cpu->flags = (uint16_t)(cpu->flags | FLAG_CF);
    else
        cpu->flags = (uint16_t)(cpu->flags & ~FLAG_CF);
    return value;
}

static uint16_t dec16(CPU *cpu, uint16_t value)
{
    int carry = (cpu->flags & FLAG_CF) != 0;
    value = flags_sub16(cpu, value, 1);
    if (carry)
        cpu->flags = (uint16_t)(cpu->flags | FLAG_CF);
    else
        cpu->flags = (uint16_t)(cpu->flags & ~FLAG_CF);
    return value;
}

/* mul r16: DX:AX = AX * operand. CF and OF set when DX is not zero. */
static void mul16(CPU *cpu, uint16_t by)
{
    uint32_t product = (uint32_t)cpu->ax * by;
    cpu->ax = (uint16_t)product;
    cpu->dx = (uint16_t)(product >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
                            (cpu->dx ? (FLAG_CF | FLAG_OF) : 0));
}

/* test ax, 0xF / add ax, 0x10 if the low nibble is set / shr ax, 4. */
static void paragraphs(CPU *cpu)
{
    flags_logic16(cpu, (uint16_t)(cpu->ax & 0xF));
    if ((cpu->ax & 0xF) != 0)
        cpu->ax = flags_add16(cpu, cpu->ax, 0x10);
    for (int i = 0; i < 4; i++)
        cpu->ax = shr1_16(cpu, cpu->ax);
}

static void stosw(CPU *cpu)
{
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
    cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -2 : 2));
}

static void retf(CPU *cpu)
{
    uint16_t ip = (uint16_t)pop16(cpu);
    uint16_t cs = (uint16_t)pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* Line compare for a nonzero height: CRTC 0x18 and overflow / max-scan bits,
 * then attribute mode 0x10 with bit 5 set. Reads of 0x3DA reset the
 * attribute index/data flip-flop. The last 0x20 write turns video back on. */
static void program_line_compare(CPU *cpu, uint16_t height)
{
    cpu->bx = dec16(cpu, height);
    cpu->bx = shl1_16(cpu, cpu->bx);
    cpu->ah = cpu->bl;
    cpu->al = 0x18;
    port_out16(cpu, cpu->dx, cpu->ax);

    cpu->al = 0x07;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->dx = inc16(cpu, cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    for (int i = 0; i < 4; i++)
        cpu->bh = shl1_8(cpu, cpu->bh);
    cpu->bl = cpu->bh;
    cpu->bl = (uint8_t)(cpu->bl & 0x10);
    flags_logic8(cpu, cpu->bl);
    cpu->al = (uint8_t)(cpu->al & 0xEF);
    flags_logic8(cpu, cpu->al);
    cpu->al = (uint8_t)(cpu->al | cpu->bl);
    flags_logic8(cpu, cpu->al);
    port_out8(cpu, cpu->dx, cpu->al);

    cpu->dx = dec16(cpu, cpu->dx);
    cpu->al = 0x09;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->dx = inc16(cpu, cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->bh = shl1_8(cpu, cpu->bh);
    cpu->bh = (uint8_t)(cpu->bh & 0x40);
    flags_logic8(cpu, cpu->bh);
    cpu->al = (uint8_t)(cpu->al & 0xBF);
    flags_logic8(cpu, cpu->al);
    cpu->al = (uint8_t)(cpu->al | cpu->bh);
    flags_logic8(cpu, cpu->al);
    port_out8(cpu, cpu->dx, cpu->al);

    cpu->dx = 0x3DA;
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->dx = 0x3C0;
    cpu->al = 0x10;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->dx = inc16(cpu, cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->al = (uint8_t)(cpu->al | 0x20);
    flags_logic8(cpu, cpu->al);
    cpu->ah = cpu->al;
    cpu->dx = 0x3DA;
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->dx = 0x3C0;
    cpu->al = 0x10;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->al = cpu->ah;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->dx = 0x3DA;
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->dx = 0x3C0;
    cpu->al = 0x20;
    port_out8(cpu, cpu->dx, cpu->al);
}

void set_virtual_width(CPU *cpu)
{
    uint16_t width, height, windows, stride, base;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("set_virtual_width");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->di);

    width = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    cpu->ax = width;
    cpu->ax = shr1_16(cpu, cpu->ax);
    cpu->ax = shr1_16(cpu, cpu->ax);
    stride = cpu->ax;
    mem_write16(cpu, SEG_091D, 0x2C, stride);
    cpu->ax = shr1_16(cpu, cpu->ax);
    cpu->ah = cpu->al;
    cpu->al = 0x13;
    cpu->dx = 0x3D4;
    port_out16(cpu, cpu->dx, cpu->ax);

    height = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    cpu->bx = height;
    flags_cmp16(cpu, cpu->bx, 0);
    if (height != 0)
        program_line_compare(cpu, height);

    /* Signed compare with 200. Height 0 skipped the ports and lands here
     * on the A000 base, same as a height above 200. */
    if (height == 0 || (int16_t)height > 200) {
        cpu->bx = 0xA000;
        cpu->ax = mem_read16(cpu, SEG_091D, 0x2C);
        base = cpu->bx;
    } else {
        cpu->ax = 0xC9;
        cpu->ax = flags_sub16(cpu, cpu->ax, height);
        cpu->bx = mem_read16(cpu, SEG_091D, 0x2C);
        mul16(cpu, cpu->bx);
        paragraphs(cpu);
        cpu->ax = flags_add16(cpu, cpu->ax, 0xA000);
        {
            uint16_t swap = cpu->ax;
            cpu->ax = cpu->bx;
            cpu->bx = swap;
        }
        base = cpu->bx;
    }

    windows = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
#ifdef DINO_DYNAMIC_VGA
    /* Space pages for VGA_MAX_W (640px) so Windows 0, 1 and 2 never overlap
     * and Window 2 (the 640px world map) stays put across dynamic resizes. */
    cpu->ax = (uint16_t)(VGA_MAX_W / 4);
#endif
    cpu->cx = windows;
    mul16(cpu, cpu->cx);
    paragraphs(cpu);
    cpu->cx = cpu->ax;

    push16(cpu, SEG_091D);
    cpu->es = (uint16_t)pop16(cpu);
    cpu->di = 0x2E;
    cpu->ax = base;
    for (int i = 0; i < 4; i++) {
        stosw(cpu);
        if (i < 3)
            cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx);
    }
    cpu->ax = 0xA000;
    stosw(cpu);

    cpu->di = (uint16_t)pop16(cpu);
    cpu->bp = (uint16_t)pop16(cpu);
    retf(cpu);
}

void fn_09429(CPU *cpu) { set_virtual_width(cpu); }

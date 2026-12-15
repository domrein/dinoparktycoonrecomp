/*
 * blit_transparent_to_mode_x.c - cleaned body of fn_09729 (linear 0x09729).
 *
 * Far, entry 091D:0559. Direct callers: fn_0EC68 and fn_1C6F8.
 *
 * Copies a rectangle of a linear bitmap into a Mode X window, skipping
 * source bytes of 0 (transparent):
 *   [bp+6]/[bp+8]  far pointer to the bitmap; its first word is the row
 *                  stride (stored at cs:[0x1C]); pixels start 4 bytes in
 *   [bp+0xA]       source x            [bp+0xC]  source row
 *   [bp+0xE]       destination x       [bp+0x10] destination y
 *   [bp+0x12]      width (0 returns at once)
 *   [bp+0x14]      row count (a byte; 0 means 256)
 *   [bp+0x16]      window index into the segment table cs:[0x2E]
 * Sets the Graphics Controller mode register (0x3CE index 5) to write
 * mode 0, snapshots the plane stride cs:[0x2C] into cs:[0x2A], and starts
 * at offset y * stride + x / 4 in the window segment. For each row it walks
 * the four planes starting at plane x & 3 (Map Mask via 0x3C4 index 2),
 * copying every 4th source byte; after plane 3 it wraps to plane 0 and the
 * destination moves one byte right. The next row is +stride on screen (a
 * carry moves ES by 0x1000) and +bitmap stride in the source, renormalized.
 *
 * The name blit_transparent_to_mode_x is inferred from behavior (no symbols or debug info).
 * fn_09729 is a one-line shim.
 *
 * src/recomp/fn_09729_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_09729(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09729");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)), 0x0); /* cmp word ss:[bp+0x12], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_09729_00001A;  /* jne 0x001A */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_09729_00001A:;
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     mem_write16(cpu, SEG_091D, 0x2A, (uint16_t)(cpu->ax)); /* mov word cs:[0x2A], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->di)); /* mov ax, word ds:[di] */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->di)); /* mov dx, word ds:[di] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_09729_000049:;
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_09729_000050;  /* jne 0x0050 */
//     goto L_fn_09729_00005A;                  /* jmp 0x005A */
//     /* nop */                                /* nop */
// L_fn_09729_000050:;
//     cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_09729_000049;                  /* jmp 0x0049 */
// L_fn_09729_00005A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov cx, word cs:[0x2A] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov bx, word ss:[bp+0x16] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
// L_fn_09729_000091:;
//     cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
//     { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
//     { uint8_t _v = cpu->ah; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, cl */
//     cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov bx, word ss:[bp+0x12] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
// L_fn_09729_0000A5:;
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
// L_fn_09729_0000AB:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_ne(cpu)) goto L_fn_09729_0000B3;  /* jne 0x00B3 */
//     goto L_fn_09729_0000B7;                  /* jmp 0x00B7 */
//     /* nop */                                /* nop */
// L_fn_09729_0000B3:;
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     goto L_fn_09729_0000B8;                  /* jmp 0x00B8 */
//     /* nop */                                /* nop */
// L_fn_09729_0000B7:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_09729_0000B8:;
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x3)); /* add si, 0x3 */
//     flags_cmp16(cpu, cpu->bx, cpu->si);      /* cmp bx, si */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_09729_0000AB;   /* ja 0x00AB */
//     { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp8(cpu, cpu->ah, 0x10);          /* cmp ah, 0x10 */
//     if (cc_e(cpu)) goto L_fn_09729_0000CE;   /* je 0x00CE */
//     goto L_fn_09729_0000D0;                  /* jmp 0x00D0 */
//     /* nop */                                /* nop */
// L_fn_09729_0000CE:;
//     cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
// L_fn_09729_0000D0:;
//     flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
//     if (cc_l(cpu)) goto L_fn_09729_0000D7;   /* jl 0x00D7 */
//     goto L_fn_09729_0000D8;                  /* jmp 0x00D8 */
//     /* nop */                                /* nop */
// L_fn_09729_0000D7:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_09729_0000D8:;
//     flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
//     if (cc_ne(cpu)) goto L_fn_09729_0000DF;  /* jne 0x00DF */
//     goto L_fn_09729_0000E1;                  /* jmp 0x00E1 */
//     /* nop */                                /* nop */
// L_fn_09729_0000DF:;
//     RECOMP_TICK(cpu);
//     goto L_fn_09729_0000A5;                  /* jmp 0x00A5 */
// L_fn_09729_0000E1:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->di = (uint16_t)(flags_adc(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x2A), 16)); /* adc di, word cs:[0x2A] */
//     if (cc_ae(cpu)) goto L_fn_09729_0000F5;  /* jae 0x00F5 */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1000)); /* add bx, 0x1000 */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
// L_fn_09729_0000F5:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x1C))); /* add si, word cs:[0x1C] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+0x14] */
//     if (cc_e(cpu)) goto L_fn_09729_000119;   /* je 0x0119 */
//     RECOMP_TICK(cpu);
//     goto L_fn_09729_000091;                  /* jmp 0x0091 */
// L_fn_09729_000119:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* DS:SI += the paragraphs in SI, leaving SI 0..15 (flags as the lift). */
static void normalize_ds_si(CPU *cpu)
{
    cpu->ax = and16(cpu, cpu->si, 0xFFF0);
    for (int k = 0; k < 4; k++)
        cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->bx = cpu->ds;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->ds = cpu->ax;
    cpu->si = and16(cpu, cpu->si, 0xF);
}

/* pop ds, di, si, es, bp; retf. */
static void leave_far(CPU *cpu)
{
    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void blit_transparent_to_mode_x(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("blit_transparent_to_mode_x");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    cpu->ax = 0x3020;                  /* AX survives the early return */
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    flags_cmp16(cpu, bp16(cpu, 0x12), 0x0);
    if (cc_e(cpu)) {                   /* width 0 */
        leave_far(cpu);
        return;
    }

    /* Graphics Controller mode register (index 5): write mode 0. */
    cpu->dx = 0x3CE;
    cpu->al = 0x5;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->dx = inc16(cpu, cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->al = and8(cpu, cpu->al, 0xFC);
    port_out8(cpu, cpu->dx, cpu->al);

    /* Snapshot the plane stride. */
    cpu->ax = mem_read16(cpu, SEG_091D, 0x2C);
    mem_write16(cpu, SEG_091D, 0x2A, cpu->ax);

    /* Source: bitmap + 4 + source x + source row * bitmap stride. */
    cpu->di = bp16(cpu, 0x6);
    cpu->ds = bp16(cpu, 0x8);
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->di);
    mem_write16(cpu, SEG_091D, 0x1C, cpu->ax);
    cpu->ax = bp16(cpu, 0xC);
    cpu->bx = bp16(cpu, 0xA);
    cpu->dx = mem_read16(cpu, cpu->ds, cpu->di);
    mul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->di);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x4);
    cpu->si = cpu->ax;
    for (;;) {                         /* high word: 0x1000 paragraphs each */
        flags_logic16(cpu, cpu->dx);
        if (cpu->dx == 0)
            break;
        cpu->ax = flags_add16(cpu, cpu->ds, 0x1000);
        cpu->dx = dec16(cpu, cpu->dx);
        cpu->ds = cpu->ax;
        RECOMP_TICK(cpu);
    }
    normalize_ds_si(cpu);

    /* Destination: window segment cs:[0x2E + 2 * window] : y * stride + x / 4. */
    cpu->bx = bp16(cpu, 0xE);
    cpu->bx = shr16(cpu, cpu->bx, 1);
    cpu->bx = shr16(cpu, cpu->bx, 1);
    cpu->ax = bp16(cpu, 0x10);
    cpu->cx = mem_read16(cpu, SEG_091D, 0x2A);
    mul16(cpu, cpu->cx);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    cpu->di = cpu->bx;
    cpu->bx = bp16(cpu, 0x16);
    cpu->bx = shl16(cpu, cpu->bx, 1);
    cpu->ax = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->es = cpu->ax;

    for (;;) {                         /* one row */
        cpu->ah = 0x1;
        cpu->cx = bp16(cpu, 0xE);
        cpu->cx = and16(cpu, cpu->cx, 0x3);
        cpu->ah = shl8(cpu, cpu->ah, cpu->cl);   /* first plane mask */
        cpu->ch = cpu->ah;
        push16(cpu, cpu->si);
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        cpu->bx = bp16(cpu, 0x12);
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->si);   /* source row end */

        for (;;) {                     /* one plane */
            cpu->dx = 0x3C4;
            cpu->al = 0x2;
            port_out16(cpu, cpu->dx, cpu->ax);         /* Map Mask = AH */
            do {
                cpu->al = mem_read8(cpu, cpu->ds, cpu->si);   /* lodsb */
                cpu->si += df(cpu) ? -1 : 1;
                flags_logic8(cpu, cpu->al);
                if (cpu->al != 0) {
                    mem_write8(cpu, cpu->es, cpu->di, cpu->al);   /* stosb */
                    cpu->di += df(cpu) ? -1 : 1;
                } else {
                    cpu->di = inc16(cpu, cpu->di);   /* transparent */
                }
                cpu->si = flags_add16(cpu, cpu->si, 0x3);
                flags_cmp16(cpu, cpu->bx, cpu->si);
                RECOMP_TICK(cpu);
            } while (cc_a(cpu));
            cpu->ah = shl8(cpu, cpu->ah, 1);
            cpu->si = pop16(cpu);
            cpu->si = inc16(cpu, cpu->si);
            cpu->di = pop16(cpu);
            push16(cpu, cpu->di);
            push16(cpu, cpu->si);
            flags_cmp8(cpu, cpu->ah, 0x10);
            if (cc_e(cpu))
                cpu->ah = 0x1;                       /* wrap to plane 0 */
            flags_cmp8(cpu, cpu->ah, cpu->ch);
            if (cc_l(cpu))
                cpu->di = inc16(cpu, cpu->di);       /* wrapped: next byte */
            flags_cmp8(cpu, cpu->ah, cpu->ch);
            if (cc_e(cpu))
                break;                               /* all four planes done */
            RECOMP_TICK(cpu);
        }

        cpu->si = pop16(cpu);
        cpu->di = pop16(cpu);
        cpu->flags &= ~FLAG_CF;                      /* clc; adc */
        cpu->di = flags_adc(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x2A), 16);
        if (cc_b(cpu)) {                             /* crossed 64 KB */
            push16(cpu, cpu->bx);
            cpu->bx = cpu->es;
            cpu->bx = flags_add16(cpu, cpu->bx, 0x1000);
            cpu->es = cpu->bx;
            cpu->bx = pop16(cpu);
        }
        cpu->si = pop16(cpu);
        cpu->si = flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x1C));
        normalize_ds_si(cpu);
        set_bp8(cpu, 0x14, dec8(cpu, bp8(cpu, 0x14)));
        if (cc_e(cpu))
            break;
        RECOMP_TICK(cpu);
    }
    leave_far(cpu);
}

void fn_09729(CPU *cpu) { blit_transparent_to_mode_x(cpu); }

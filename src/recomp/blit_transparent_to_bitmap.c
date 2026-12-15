/*
 * blit_transparent_to_bitmap.c - cleaned body of fn_0B0C3 (linear 0x0B0C3).
 *
 * Far, entry SEG_091D. No direct caller in the image; it is reached only
 * through the dispatch table (entry 0x0B0C3), so the test compares the
 * whole exit state.
 *
 * Arguments (far frame, [bp+6] onward):
 *   [bp+6]/[bp+8]   source pixels, far pointer, one byte per pixel,
 *                   read sequentially with lodsb (DF honored)
 *   [bp+0xA]/[bp+0xC] destination bitmap, far pointer. Its first word
 *                   is copied to cs:[0x1C]; pixels start 4 bytes in
 *   [bp+0xE]        x (added to the row offset)
 *   [bp+0x10]       y (multiplied by the plane stride cs:[0x2C])
 *   [bp+0x12]       row count (DX; 0 means 65536)
 *   [bp+0x14]       columns per row (CX for LOOP; 0 means 65536),
 *                   re-read from the stack every row
 *   [bp+0x16]       width, used only when mirroring
 *   [bp+0x18]       mirror flag: 0 copies left to right; non-zero starts
 *                   at x + width - 1 and walks DI down
 *
 * Both far pointers are normalized to a paragraph (segment += offset >> 4,
 * offset &= 0xF). y * cs:[0x2C] is a real MUL; if the high word is not 0
 * ES gains 0x1000 once (not high word * 0x1000). Each row starts at BX,
 * then BX += cs:[0x2C] (re-read every row) with ADC after CLC; a carry
 * adds 0x1000 to ES. Source byte 0 is transparent: it is skipped and DI
 * still moves.
 *
 * Widescreen: the row step is the global plane stride cs:[0x2C] (set by
 * set_plane_stride / set_virtual_width), not a hardcoded 320 or 640, so
 * this blit follows whatever stride the setter chose. No screen-size
 * constant appears in the body.
 *
 * The opening mov ax, 0x3020 / mov ds, ax / mov es, ax is dead: AX, DS
 * and ES are all overwritten before any use, so it is not repeated.
 * Flags and every register end as the lift leaves them: flags from the
 * last DEC DX (CF kept from the ADC), AX/BX/CX/DX as computed, SI, DI,
 * DS, ES, BP popped back.
 *
 * src/recomp/fn_0B0C3_test.c runs a verbatim lifted copy beside this body.
 *
 * The name blit_transparent_to_bitmap is inferred from behavior.
 * fn_0B0C3 is a one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B0C3(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0B0C3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov cx, word ds:[si] */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->cx)); /* mov word cs:[0x1C], cx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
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
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov cx, word ss:[bp+0x10] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_0B0C3_00005D;  /* jne 0x005D */
//     goto L_fn_0B0C3_000065;                  /* jmp 0x0065 */
//     /* nop */                                /* nop */
// L_fn_0B0C3_00005D:;
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
// L_fn_0B0C3_000065:;
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add bx, word ss:[bp+0xE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov dx, word ss:[bp+0x12] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)), 0x0); /* cmp word ss:[bp+0x18], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B0C3_000078;   /* je 0x0078 */
//     goto L_fn_0B0C3_0000A3;                  /* jmp 0x00A3 */
//     /* nop */                                /* nop */
// L_fn_0B0C3_000078:;
//     cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov cx, word ss:[bp+0x14] */
// L_fn_0B0C3_00007D:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_e(cpu)) goto L_fn_0B0C3_000085;   /* je 0x0085 */
//     mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
// L_fn_0B0C3_000085:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0B0C3_00008A; /* loop 0x008A */
//     goto L_fn_0B0C3_00008C;                  /* jmp 0x008C */
// L_fn_0B0C3_00008A:;
//     RECOMP_TICK(cpu);
//     goto L_fn_0B0C3_00007D;                  /* jmp 0x007D */
// L_fn_0B0C3_00008C:;
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, mem_read16(cpu, SEG_091D, 0x2C), 16)); /* adc bx, word cs:[0x2C] */
//     if (cc_ae(cpu)) goto L_fn_0B0C3_00009B;  /* jae 0x009B */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
// L_fn_0B0C3_00009B:;
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     if (cc_e(cpu)) goto L_fn_0B0C3_0000A0;   /* je 0x00A0 */
//     RECOMP_TICK(cpu);
//     goto L_fn_0B0C3_000078;                  /* jmp 0x0078 */
// L_fn_0B0C3_0000A0:;
//     goto L_fn_0B0C3_0000CF;                  /* jmp 0x00CF */
//     /* nop */                                /* nop */
// L_fn_0B0C3_0000A3:;
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)))); /* add bx, word ss:[bp+0x16] */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
// L_fn_0B0C3_0000A7:;
//     cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov cx, word ss:[bp+0x14] */
// L_fn_0B0C3_0000AC:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_e(cpu)) goto L_fn_0B0C3_0000B4;   /* je 0x00B4 */
//     mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
// L_fn_0B0C3_0000B4:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0B0C3_0000B9; /* loop 0x00B9 */
//     goto L_fn_0B0C3_0000BB;                  /* jmp 0x00BB */
// L_fn_0B0C3_0000B9:;
//     RECOMP_TICK(cpu);
//     goto L_fn_0B0C3_0000AC;                  /* jmp 0x00AC */
// L_fn_0B0C3_0000BB:;
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, mem_read16(cpu, SEG_091D, 0x2C), 16)); /* adc bx, word cs:[0x2C] */
//     if (cc_ae(cpu)) goto L_fn_0B0C3_0000CA;  /* jae 0x00CA */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
// L_fn_0B0C3_0000CA:;
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     if (cc_e(cpu)) goto L_fn_0B0C3_0000CF;   /* je 0x00CF */
//     RECOMP_TICK(cpu);
//     goto L_fn_0B0C3_0000A7;                  /* jmp 0x00A7 */
// L_fn_0B0C3_0000CF:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
static void shr1(CPU *cpu, uint16_t *reg)
{
    uint16_t v = *reg;
    uint16_t result = (uint16_t)(v >> 1);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((v & 1) ? FLAG_CF : 0) | (((v >> 15) & 1) ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    *reg = result;
}

/* seg:off -> (seg + (off >> 4)):(off & 0xF), with the flags the
 * and/shr/add/and sequence leaves. AX ends as the new segment. */
static void normalize(CPU *cpu, uint16_t *seg, uint16_t *off)
{
    cpu->ax = (uint16_t)(*off & 0xFFF0);
    flags_logic16(cpu, cpu->ax);
    for (int i = 0; i < 4; i++)
        shr1(cpu, &cpu->ax);
    cpu->bx = *seg;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    *seg = cpu->ax;
    *off = (uint16_t)(*off & 0xF);
    flags_logic16(cpu, *off);
}

/* INC/DEC: like ADD/SUB 1 but CF is kept. */
static uint16_t step16(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void blit_transparent_to_bitmap(CPU *cpu)
{
    uint16_t stride, y;
    uint32_t product;
    int mirror;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("blit_transparent_to_bitmap");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    /* Destination header word -> cs:[0x1C]. */
    cpu->ds = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    cpu->cx = mem_read16(cpu, cpu->ds, cpu->si);
    mem_write16(cpu, SEG_091D, 0x1C, cpu->cx);

    /* Source in DS:SI, destination pixels (header + 4) in ES:DI. */
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    cpu->ds = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->di = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    cpu->di = flags_add16(cpu, cpu->di, 4);
    normalize(cpu, &cpu->ds, &cpu->si);
    normalize(cpu, &cpu->es, &cpu->di);

    /* Row offset y * stride (real MUL), ES += 0x1000 once on overflow. */
    stride = mem_read16(cpu, SEG_091D, 0x2C);
    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    cpu->cx = y;
    product = (uint32_t)stride * y;
    cpu->ax = (uint16_t)product;
    cpu->dx = (uint16_t)(product >> 16);
    flags_logic16(cpu, cpu->dx);
    if (cpu->dx != 0) {
        cpu->dx = flags_add16(cpu, cpu->es, 0x1000);
        cpu->es = cpu->dx;
    }

    cpu->bx = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->di);
    cpu->dx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12));
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)), 0);
    mirror = !zf(cpu);
    if (mirror) {
        /* Start at the right edge: x + width - 1. */
        cpu->bx = flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)));
        cpu->bx = step16(cpu, cpu->bx, 0);
    }

    do {
        cpu->di = cpu->bx;
        cpu->cx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14));
        do {
            cpu->al = mem_read8(cpu, cpu->ds, cpu->si);
            cpu->si += df(cpu) ? -1 : 1;
            flags_logic8(cpu, cpu->al);
            if (cpu->al != 0)               /* 0 is transparent */
                mem_write8(cpu, cpu->es, cpu->di, cpu->al);
            cpu->di = step16(cpu, cpu->di, !mirror);
            cpu->cx--;
            RECOMP_TICK(cpu);
        } while (cpu->cx != 0);

        /* Next row: BX += stride; a carry moves ES up 64 KB. */
        cpu->flags &= ~FLAG_CF;
        cpu->bx = (uint16_t)flags_adc(cpu, cpu->bx, mem_read16(cpu, SEG_091D, 0x2C), 16);
        if (cf(cpu)) {
            cpu->ax = flags_add16(cpu, cpu->es, 0x1000);
            cpu->es = cpu->ax;
        }
        cpu->dx = step16(cpu, cpu->dx, 0);
    } while (cpu->dx != 0);

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0B0C3(CPU *cpu) { blit_transparent_to_bitmap(cpu); }

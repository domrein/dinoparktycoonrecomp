/*
 * copy_wide_to_mode_x.c - cleaned body of fn_09A10 (linear 0x09A10).
 *
 * Far. Entry 091D:0840. One far call of that entry is in the image,
 * from fn_10176. That caller stores 0x280 through fn_0B099, then pushes
 * source x, source y, a destination window, destination x, destination
 * y, width, and height. It drops those seven words and does not read a
 * register. It calls this only when ds:[0xA27E] is not zero.
 *
 * Source DS starts as cs:[0x32], window index 2. SI is (source x >> 2)
 * plus the low 16 bits of source y * cs:[0x2C]. The high half of that
 * multiply is added to the segment. A carry out of the x add is not.
 * Destination ES is cs:[(window << 1) + 0x2E]. DI is (dest x >> 2) plus
 * the low 16 bits of dest y * 0x50. 0x50 is the image's row step, not
 * the plane stride.
 *
 * Height is stored at cs:[0x1E]. When the signed sum of that height and
 * dest y is greater than 0xC8, the stored height becomes 0xC8 minus
 * dest y. 0xC8 is the image's. Width >> 2 is stored at cs:[0x1C].
 *
 * Each row copies that many bytes. DI then advances by 0x50 plus the
 * incoming carry, CF is cleared, and SI advances by the stride. If that
 * add carries, DS increases by 0x1000. A height of 0 does not terminate.
 * DF is honored. The stride, 0x50, 0xC8, and 0x1000 were not changed.
 *
 * Before the copy, sequencer port 0x3C4 is written with 0x0F02. Graphics
 * controller index 5 is read from 0x3CF and written back with bits 0 and
 * 1 cleared (mask 0xFC) and then bit 0 set.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 *
 * AX is 0x0F00 plus the masked graphics-controller byte. BX is 0. DX is
 * 0x3CF. CX is 0, or the bumped source segment when the last row's
 * stride add carried. SI, DI, ES, DS, and BP are popped back. CS stays
 * SEG_091D. retf does not write cpu->cs.
 *
 * src/recomp/fn_09A10_test.c runs a verbatim lifted copy beside this body.
 *
 * The name copy_wide_to_mode_x is inferred from the caller and from this
 * copy. fn_09A10 is a one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_09A10(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09A10");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     mem_write16(cpu, SEG_091D, 0x1E, (uint16_t)(cpu->ax)); /* mov word cs:[0x1E], ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_09A10_000032;  /* jle 0x0032 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* sub ax, word ss:[bp+0xE] */
//     mem_write16(cpu, SEG_091D, 0x1E, (uint16_t)(cpu->ax)); /* mov word cs:[0x1E], ax */
// L_fn_09A10_000032:;
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->cx = (uint16_t)(cpu->ds);           /* mov cx, ds */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->cx)); /* add dx, cx */
//     cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->cx = (uint16_t)(0x50);              /* mov cx, 0x50 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
//     { uint8_t _r = cpu->al | 0x1; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x1 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1E)); /* mov bx, word cs:[0x1E] */
// L_fn_09A10_000094:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->di = (uint16_t)(flags_adc(cpu, cpu->di, 0x50, 16)); /* adc di, 0x50 */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->si = (uint16_t)(flags_adc(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x2C), 16)); /* adc si, word cs:[0x2C] */
//     if (cc_ae(cpu)) goto L_fn_09A10_0000B2;  /* jae 0x00B2 */
//     cpu->cx = (uint16_t)(cpu->ds);           /* mov cx, ds */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 0x1000)); /* add cx, 0x1000 */
//     cpu->ds = (uint16_t)(cpu->cx);           /* mov ds, cx */
// L_fn_09A10_0000B2:;
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_09A10_000094;  /* jne 0x0094 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void shl_bx_1(CPU *cpu)
{
    uint16_t v = cpu->bx;
    uint16_t result = (uint16_t)(v << 1);
    int carry = (v >> 15) & 1;
    int overflow = ((result >> 15) & 1) ^ carry;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->bx = result;
}

static void shr_ax_1(CPU *cpu)
{
    uint16_t v = cpu->ax;
    uint16_t result = (uint16_t)(v >> 1);
    int carry = v & 1;
    int overflow = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->ax = result;
}

static void mul_ax(CPU *cpu, uint16_t by)
{
    uint32_t product = (uint32_t)cpu->ax * by;
    cpu->ax = (uint16_t)product;
    cpu->dx = (uint16_t)(product >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (cpu->dx ? (FLAG_CF | FLAG_OF) : 0));
}

static void inc_keep_cf(CPU *cpu, uint16_t *reg)
{
    int saved_cf = cf(cpu);
    *reg = flags_add16(cpu, *reg, 1);
    if (saved_cf)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
}

static void dec_keep_cf(CPU *cpu, uint16_t *reg)
{
    int saved_cf = cf(cpu);
    *reg = flags_sub16(cpu, *reg, 1);
    if (saved_cf)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void movsb(CPU *cpu)
{
    int step = df(cpu) ? -1 : 1;
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si));
    cpu->si = (uint16_t)(cpu->si + step);
    cpu->di = (uint16_t)(cpu->di + step);
}

void copy_wide_to_mode_x(CPU *cpu)
{
    uint8_t mode;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("copy_wide_to_mode_x");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    mem_write16(cpu, SEG_091D, 0x1C, cpu->ax);

    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12));
    mem_write16(cpu, SEG_091D, 0x1E, cpu->ax);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
    flags_cmp16(cpu, cpu->ax, SCREEN_H);
    if (!cc_le(cpu)) {
        cpu->ax = SCREEN_H;
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
        mem_write16(cpu, SEG_091D, 0x1E, cpu->ax);
    }

    cpu->bx = 2;
    shl_bx_1(cpu);
    cpu->ds = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->si = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->cx = mem_read16(cpu, SEG_091D, 0x2C);
    mul_ax(cpu, cpu->cx);
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
    cpu->cx = cpu->ds;
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->cx);
    cpu->ds = cpu->dx;

    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    shl_bx_1(cpu);
    cpu->es = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->di = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->cx = (uint16_t)(SCREEN_W / 4);
    mul_ax(cpu, cpu->cx);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->di);
    cpu->di = cpu->ax;

    cpu->dx = 0x3C4;
    cpu->al = 2;
    cpu->ah = 0xF;
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->dx = 0x3CE;
    cpu->al = 5;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_keep_cf(cpu, &cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    mode = (uint8_t)(cpu->al & 0xFC);
    flags_logic8(cpu, mode);
    cpu->al = mode;
    mode = (uint8_t)(cpu->al | 1);
    flags_logic8(cpu, mode);
    cpu->al = mode;
    port_out8(cpu, cpu->dx, cpu->al);

    cpu->bx = mem_read16(cpu, SEG_091D, 0x1E);
    do {
        push16(cpu, cpu->si);
        push16(cpu, cpu->di);
        cpu->cx = mem_read16(cpu, SEG_091D, 0x1C);
        while (cpu->cx != 0) {
            cpu->cx--;
            movsb(cpu);
        }
        cpu->di = pop16(cpu);
        cpu->si = pop16(cpu);
        cpu->di = (uint16_t)flags_adc(cpu, cpu->di, (uint16_t)(SCREEN_W / 4), 16);
        cpu->flags = (uint16_t)(cpu->flags & ~FLAG_CF);
        cpu->si = (uint16_t)flags_adc(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x2C), 16);
        if (!cc_ae(cpu)) {
            cpu->cx = cpu->ds;
            cpu->cx = flags_add16(cpu, cpu->cx, 0x1000);
            cpu->ds = cpu->cx;
        }
        dec_keep_cf(cpu, &cpu->bx);
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_09A10(CPU *cpu) { copy_wide_to_mode_x(cpu); }

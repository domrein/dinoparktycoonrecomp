/*
 * copy_mode_x_rect.c - cleaned body of fn_0995A (linear 0x0995A).
 *
 * Far. Entry 091D:078A. No far call of that entry is in the image.
 * fn_0F033 and fn_0F0C5 store 091D:078A at ds:[0xA29E] when ds:[0x3C4A]
 * is 4. fn_0FDC1 calls that slot with nine words: source window 2, x, y,
 * a destination window of 0 or 1, the same x and y, the width, the row
 * count, and a zero mode word. It then drops those words and does not
 * read a register.
 *
 * Both windows come from cs:[(index << 1) + 0x2E]. Each offset is the
 * low 16 bits of y * cs:[0x2C] plus x shifted right twice. The stride is
 * copied to cs:[0x2A]. The width shifted right twice is stored at
 * cs:[0x1C], and the row count at cs:[0x1E]. The high half of each
 * multiply is not added into the segment.
 *
 * Before the copy, sequencer port 0x3C4 is written with 0x0F02. Graphics
 * controller index 5 is read from 0x3CF and written back with bits 0 and
 * 1 cleared (mask 0xFC) and then bit 0 set. The mask, the OR, and the
 * port words are the image's. The stride is not rewritten.
 *
 * Bit 0 of [bp+0x16] selects the copy. Set: one rep movsb of the low 16
 * bits of row_count * stride, ignoring the width. Clear: each row copies
 * width >> 2 bytes, then SI and DI advance by stride minus that count.
 * A row count of 0 on the clear path does not terminate. DF is honored.
 * The slot caller always pushes a clear bit, so it takes the row path.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 *
 * On the packed path AX:DX is row_count * stride, BX is the destination
 * index shifted left one, and CX is 0. On the row path AX is the stride
 * gap, BX and CX are 0, and DX is width >> 2. SI, DI, ES, DS, and BP are
 * popped back. CS stays SEG_091D. retf does not write cpu->cs.
 *
 * src/recomp/fn_0995A_test.c runs a verbatim lifted copy beside this body.
 *
 * The name copy_mode_x_rect is inferred from the slot caller and from
 * this copy. fn_0995A is a one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0995A(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0995A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     mem_write16(cpu, SEG_091D, 0x2A, (uint16_t)(cpu->ax)); /* mov word cs:[0x2A], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
//     mem_write16(cpu, SEG_091D, 0x1E, (uint16_t)(cpu->ax)); /* mov word cs:[0x1E], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov cx, word cs:[0x2A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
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
//     flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)) & 0x1); /* test byte ss:[bp+0x16], 0x1 */
//     if (cc_e(cpu)) goto L_fn_0995A_000095;   /* je 0x0095 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov cx, word cs:[0x2A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1E)); /* mov ax, word cs:[0x1E] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0995A_000095:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov dx, word cs:[0x1C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1E)); /* mov bx, word cs:[0x1E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov ax, word cs:[0x2A] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
// L_fn_0995A_0000A5:;
//     cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0995A_0000A5;  /* jne 0x00A5 */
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

void copy_mode_x_rect(CPU *cpu)
{
    uint16_t stride;
    uint8_t mode;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("copy_mode_x_rect");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    stride = mem_read16(cpu, SEG_091D, 0x2C);
    mem_write16(cpu, SEG_091D, 0x2A, stride);

    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    mem_write16(cpu, SEG_091D, 0x1C, cpu->ax);

    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14));
    mem_write16(cpu, SEG_091D, 0x1E, cpu->ax);

    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    shl_bx_1(cpu);
    cpu->ds = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->cx = stride;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    mul_ax(cpu, cpu->cx);
    cpu->si = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);

    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    shl_bx_1(cpu);
    cpu->es = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    mul_ax(cpu, cpu->cx);
    cpu->di = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);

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

    flags_logic8(cpu, (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)) & 1));
    if (!cc_e(cpu)) {
        cpu->cx = mem_read16(cpu, SEG_091D, 0x2A);
        cpu->ax = mem_read16(cpu, SEG_091D, 0x1E);
        mul_ax(cpu, cpu->cx);
        cpu->cx = cpu->ax;
        while (cpu->cx != 0) {
            cpu->cx--;
            movsb(cpu);
        }
    } else {
        cpu->dx = mem_read16(cpu, SEG_091D, 0x1C);
        cpu->bx = mem_read16(cpu, SEG_091D, 0x1E);
        cpu->ax = mem_read16(cpu, SEG_091D, 0x2A);
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
        do {
            cpu->cx = cpu->dx;
            while (cpu->cx != 0) {
                cpu->cx--;
                movsb(cpu);
            }
            cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
            cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
            dec_keep_cf(cpu, &cpu->bx);
            RECOMP_TICK(cpu);
        } while (cc_ne(cpu));
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0995A(CPU *cpu) { copy_mode_x_rect(cpu); }

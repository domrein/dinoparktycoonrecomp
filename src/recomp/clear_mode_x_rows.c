/*
 * clear_mode_x_rows.c - cleaned body of fn_096C6 (linear 0x096C6).
 *
 * Far. [bp+6] selects a window-segment word at cs:[index << 1 + 0x2E].
 * [bp+8] and [bp+0xA] are the two row words. Nothing in the image
 * far-calls 091D:04F6. fn_0F033 stores 091D:04F6 at ds:[0xA296], and
 * 091D:0FF5 (fn_0A1C5) on another path.
 *
 * The signed-lower row is the start. The inclusive span is
 * (higher - lower) + 1. cs:[0x2C] is read twice. The byte count is the
 * low 16 bits of stride * span. Those bytes are cleared at the window
 * segment, at the low 16 bits of stride * start row. rep stosb honors DF.
 *
 * Before the clear, graphics-controller index 5 is read from port 0x3CF
 * and written back with bits 0 and 1 cleared (mask 0xFC). The sequencer
 * map mask is written as 0x0F02 and the bit mask as 0xFF08. The mask, the
 * port words, and the stride are the image's. None was changed.
 *
 * The image's jl lands on a nop and then the xchg. The nop changes no
 * register or flag, so the cleaned compare swaps directly.
 *
 * AX is 0. CX is 0 after rep stosb. BX is the signed-lower row. DX is
 * 0x3CE. SI, DI, ES, DS, and BP are popped back. CS stays SEG_091D.
 * retf does not write cpu->cs.
 *
 * src/recomp/fn_096C6_test.c runs a verbatim lifted copy beside this body.
 *
 * The name clear_mode_x_rows is inferred from clearing that span in the
 * window segment. fn_096C6 is a one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_096C6(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_096C6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
//     if (cc_l(cpu)) goto L_fn_096C6_00002A;   /* jl 0x002A */
//     goto L_fn_096C6_00002C;                  /* jmp 0x002C */
//     /* nop */                                /* nop */
// L_fn_096C6_00002A:;
//     { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg bx, cx */
// L_fn_096C6_00002C:;
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->bx)); /* sub cx, bx */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->ax = (uint16_t)(0xFF08);            /* mov ax, 0xFF08 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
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

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void clear_mode_x_rows(CPU *cpu)
{
    uint8_t masked;
    uint16_t swapped;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("clear_mode_x_rows");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->ax = 0x3020;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;
    cpu->dx = 0x3CE;
    cpu->al = 0x5;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_keep_cf(cpu, &cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    masked = (uint8_t)(cpu->al & 0xFC);
    flags_logic8(cpu, masked);
    cpu->al = masked;
    port_out8(cpu, cpu->dx, cpu->al);

    cpu->ax = mem_read16(cpu, SEG_091D, 0x2C);
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->cx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    flags_cmp16(cpu, cpu->cx, cpu->bx);
    if (cc_l(cpu)) {
        swapped = cpu->bx;
        cpu->bx = cpu->cx;
        cpu->cx = swapped;
    }
    cpu->cx = flags_sub16(cpu, cpu->cx, cpu->bx);
    inc_keep_cf(cpu, &cpu->cx);
    mul_ax(cpu, cpu->cx);
    cpu->cx = cpu->ax;
    push16(cpu, cpu->bx);
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    shl_bx_1(cpu);
    cpu->ax = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->es = cpu->ax;
    cpu->ax = mem_read16(cpu, SEG_091D, 0x2C);
    cpu->bx = pop16(cpu);
    mul_ax(cpu, cpu->bx);
    cpu->di = cpu->ax;
    cpu->ah = 0xF;
    cpu->al = 0x2;
    cpu->dx = 0x3C4;
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->dx = 0x3CE;
    cpu->ax = 0xFF08;
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->ax = 0;
    while (cpu->cx != 0) {
        cpu->cx--;
        mem_write8(cpu, cpu->es, cpu->di, cpu->al);
        cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

/* 0x096C6: the address symbol, a one-line shim for the existing call sites. */
void fn_096C6(CPU *cpu) { clear_mode_x_rows(cpu); }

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

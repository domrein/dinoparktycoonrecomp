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
    flags_cmp16(cpu, cpu->ax, 0xC8);
    if (!cc_le(cpu)) {
        cpu->ax = 0xC8;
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
    cpu->cx = 0x50;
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
        cpu->di = (uint16_t)flags_adc(cpu, cpu->di, 0x50, 16);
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

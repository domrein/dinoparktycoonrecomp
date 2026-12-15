/*
 * copy_vga_to_window.c - cleaned body of fn_09283 (linear 0x09283).
 *
 * Far. Entry 091D:00B3. No far call of that entry is in the image.
 * fn_0F033 stores 091D:00B3 at ds:[0xA2C2] on the Mode X path. Cursor
 * save calls that slot with six words: window index, x, y, width,
 * row count, and the source offset in segment 0xA000.
 *
 * Destination ES is the window segment cs:[(index << 1) + 0x2E]. The
 * destination offset is the low 16 bits of y * cs:[0x2C] plus x >> 2.
 * Each row copies the low 16 bits of the width, plus 4 when the low two
 * bits are set, then shifted right by 2. The next destination row starts
 * one stride later. Source DS is 0xA000 and SI is the offset argument.
 * Those rows are packed: SI follows movsb and is not advanced by the
 * stride. DF is honored. A row count of 0 does not terminate.
 *
 * Before the copy, sequencer port 0x3C4 is written with 0x0F02. Graphics
 * controller index 5 is read from 0x3CF and written back with bits 0 and
 * 1 cleared (mask 0xFC) and then bit 0 set. The mask, the OR, the port
 * words, 0xA000, and the stride are the image's.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 *
 * AX is the stride minus the bytes copied per row. BX and CX are 0. DX
 * is the destination offset. SI, DI, ES, DS, and BP are popped back. CS
 * stays SEG_091D. retf does not write cpu->cs.
 *
 * src/recomp/fn_09283_test.c runs a verbatim lifted copy beside this body.
 *
 * The name copy_vga_to_window is inferred from that copy. fn_09283 is a
 * one-line shim.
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

void copy_vga_to_window(CPU *cpu)
{
    uint8_t masked;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("copy_vga_to_window");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->cx = mem_read16(cpu, SEG_091D, 0x2C);
    push16(cpu, cpu->cx);
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    shl_bx_1(cpu);
    cpu->ax = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E));
    cpu->es = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    mul_ax(cpu, cpu->cx);
    cpu->di = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    cpu->ax = 0xA000;
    cpu->ds = cpu->ax;
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));

    cpu->dx = 0x3C4;
    cpu->al = 0x2;
    cpu->ah = 0xF;
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->dx = 0x3CE;
    cpu->al = 0x5;
    port_out8(cpu, cpu->dx, cpu->al);
    inc_keep_cf(cpu, &cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    masked = (uint8_t)(cpu->al & 0xFC);
    flags_logic8(cpu, masked);
    cpu->al = masked;
    masked = (uint8_t)(cpu->al | 0x1);
    flags_logic8(cpu, masked);
    cpu->al = masked;
    port_out8(cpu, cpu->dx, cpu->al);

    cpu->dx = cpu->di;
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    flags_logic16(cpu, (uint16_t)(cpu->ax & 0x3));
    if (!cc_e(cpu))
        cpu->ax = flags_add16(cpu, cpu->ax, 4);
    shr_ax_1(cpu);
    shr_ax_1(cpu);
    cpu->bp = cpu->ax;
    cpu->ax = pop16(cpu);
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->bp);

    do {
        cpu->cx = cpu->bp;
        while (cpu->cx != 0) {
            cpu->cx--;
            movsb(cpu);
        }
        cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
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

void fn_09283(CPU *cpu) { copy_vga_to_window(cpu); }

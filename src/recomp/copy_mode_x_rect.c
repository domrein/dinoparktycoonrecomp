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
 * this copy. fn_0995A stays as a one-line shim once the name lands; until
 * then this file still defines fn_0995A.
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

void fn_0995A(CPU *cpu)
{
    uint16_t stride;
    uint8_t mode;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0995A");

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

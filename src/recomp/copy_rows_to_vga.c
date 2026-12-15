/*
 * copy_rows_to_vga.c - cleaned body of fn_0933A (linear 0x0933A).
 *
 * Far. [bp+6] is the x offset, [bp+8] the destination row, [bp+0xA] the
 * bytes copied into each row, [bp+0xC] the row count, and [bp+0xE] the
 * source far pointer. Nothing in the image far-calls 091D:016A; dispatch
 * is the way in.
 *
 * The destination is segment 0xA000. The first byte is at
 * cs:[0x2C] * row + x, low 16 bits. Each row copies [bp+0xA] bytes with
 * rep movsb, then the destination advances by the plane stride. The source
 * is packed; SI just follows movsb. 0xA000 and the stride are the image's.
 * Neither was widened.
 *
 * A row count of 0 does not terminate: dec bx wraps and jne is taken.
 * That is the image.
 *
 * AX ends as the stride. BX and CX are 0. DX is the destination row
 * pointer after the last stride add. SI, DI, ES, DS, and BP are popped
 * back. CS stays SEG_091D. retf does not write cpu->cs.
 *
 * src/recomp/fn_0933A_test.c runs a verbatim lifted copy beside this body.
 *
 * The name copy_rows_to_vga is inferred from copying those row spans into
 * segment 0xA000. fn_0933A is a one-line shim.
 */
#include "gen/recomp_all.h"

static void mul_ax(CPU *cpu, uint16_t by)
{
    uint32_t product = (uint32_t)cpu->ax * by;
    cpu->ax = (uint16_t)product;
    cpu->dx = (uint16_t)(product >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (cpu->dx ? (FLAG_CF | FLAG_OF) : 0));
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void copy_rows_to_vga(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("copy_rows_to_vga");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->ax = 0x3020;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;
    cpu->cx = mem_read16(cpu, SEG_091D, 0x2C);
    push16(cpu, cpu->cx);
    cpu->ax = 0xA000;
    cpu->es = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    mul_ax(cpu, cpu->cx);
    cpu->di = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->ds = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    cpu->dx = cpu->di;
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    cpu->ax = pop16(cpu);
    cpu->bp = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));

    do {
        cpu->cx = cpu->bp;
        while (cpu->cx != 0) {
            cpu->cx--;
            mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si));
            cpu->si = (uint16_t)(cpu->si + (df(cpu) ? -1 : 1));
            cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
        }
        cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
        cpu->di = cpu->dx;
        {
            int saved_cf = cf(cpu);
            cpu->bx = flags_sub16(cpu, cpu->bx, 1);
            if (saved_cf)
                cpu->flags |= FLAG_CF;
            else
                cpu->flags &= ~FLAG_CF;
        }
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

/* 0x0933A: the address symbol, a one-line shim for the existing call sites. */
void fn_0933A(CPU *cpu) { copy_rows_to_vga(cpu); }

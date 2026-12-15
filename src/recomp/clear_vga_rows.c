/*
 * clear_vga_rows.c - cleaned body of fn_0A1C5 (linear 0x0A1C5).
 *
 * Far, two row words at [bp+8] and [bp+0xA]. The word at [bp+6] is not
 * read. Nothing in the image far-calls 091D:0FF5; dispatch is the way in.
 *
 * The signed-lower row is the start. The inclusive span is (higher - lower)
 * + 1. cs:[0x2C], the plane stride, is read twice. The word count is the
 * low 16 bits of stride * span, shifted right by one. Those words are
 * cleared at ES:DI, with ES set to 0xA000 and DI the low 16 bits of
 * stride * start row. 0xA000 and the stride are the image's. Neither was
 * widened.
 *
 * The image's jl lands on a nop and then the xchg. The nop changes no
 * register or flag, so the cleaned compare swaps directly.
 *
 * AX is 0. CX is 0 after rep stosw. BX is the signed-lower row. DX is the
 * high half of stride * start row. Exit flags are the second mul's CF and
 * OF, the shr's SZP, and the inc's AF. SI, DI, ES, DS, and BP are popped
 * back. CS stays SEG_091D. retf does not write cpu->cs.
 *
 * src/recomp/fn_0A1C5_test.c runs a verbatim lifted copy beside this body.
 *
 * The name clear_vga_rows is inferred from clearing that word span in
 * segment 0xA000. fn_0A1C5 is a one-line shim.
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

static void shr_cx_1(CPU *cpu)
{
    uint16_t v = cpu->cx;
    uint16_t result = (uint16_t)(v >> 1);
    int cfbit = v & 1;
    int ofbit = (v >> 15) & 1;

    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (cfbit ? FLAG_CF : 0) | (ofbit ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->cx = result;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void clear_vga_rows(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("clear_vga_rows");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->ax = 0x3020;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;
    cpu->ax = mem_read16(cpu, SEG_091D, 0x2C);
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->cx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    flags_cmp16(cpu, cpu->cx, cpu->bx);
    if (cc_l(cpu)) {
        uint16_t tmp = cpu->bx;
        cpu->bx = cpu->cx;
        cpu->cx = tmp;
    }
    cpu->cx = flags_sub16(cpu, cpu->cx, cpu->bx);
    {
        int saved_cf = cf(cpu);
        cpu->cx = flags_add16(cpu, cpu->cx, 1);
        if (saved_cf)
            cpu->flags |= FLAG_CF;
        else
            cpu->flags &= ~FLAG_CF;
    }
    mul_ax(cpu, cpu->cx);
    cpu->cx = cpu->ax;
    shr_cx_1(cpu);

    cpu->ax = 0xA000;
    cpu->es = cpu->ax;
    cpu->ax = mem_read16(cpu, SEG_091D, 0x2C);
    mul_ax(cpu, cpu->bx);
    cpu->di = cpu->ax;
    cpu->ax = 0;
    while (cpu->cx != 0) {
        cpu->cx--;
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
        cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -2 : 2));
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

/* 0x0A1C5: the address symbol, a one-line shim for the existing call sites. */
void fn_0A1C5(CPU *cpu) { clear_vga_rows(cpu); }

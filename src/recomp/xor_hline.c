/*
 * xor_hline.c - cleaned body of fn_0A41E (linear 0x0A41E).
 *
 * Far. Entry 091D:124E. No far call of that entry is in the image, and
 * no direct caller writes the address into a slot.
 *
 * [bp+0xA] and [bp+0xC] are the two x endpoints. They are ordered as
 * unsigned values. The inclusive span is (higher - lower) + 1 in 16
 * bits, so the pair 0 and 0xFFFF has span 0 and draws nothing.
 * [bp+0xE] is y. [bp+0x10] is a pattern word; only its low byte is used,
 * and that byte is written into both bytes of BX.
 *
 * [bp+6]/[bp+8] is a far pointer. When the segment is 0 this is a screen
 * line: DS is the first window segment at cs:[0x2E], and SI is the lower
 * x plus the low 16 bits of y * 0x140. That multiply is a real MUL.
 * cs:[0x1C] is left alone. 0x140 was not widened.
 *
 * When the segment is not 0 this is a bitmap line. The word at the far
 * pointer is the stride. SI starts 4 bytes past that pointer. y times the
 * stride is a real MUL. If the high word is not 0, DS gains 0x1000 once.
 * It does not gain the high word times 0x1000. The low word is then
 * normalized to a paragraph, and the lower x plus the pointer offset is
 * added to the nibble with a 16-bit add that is not normalized again.
 * The span is stored at cs:[0x1C]. AX and BX are pushed around that
 * normalize so the words they leave below SP match the lift.
 *
 * The span is then XORed at DS:SI, low byte first, as words and one
 * trailing byte when the span is odd. The walk is two INC SI steps. DF
 * does not change the direction.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 * An unreachable nop between the high-word test and the DS bump is
 * omitted. Both branches jump over it.
 *
 * On the screen path AX ends as the window segment. On the bitmap path
 * AX is the low 16 bits of y * stride. BX is the duplicated pattern
 * byte. CX is the odd bit of the span. DX is the span shifted right by
 * 1. SI, DI, ES, DS, and BP are popped back. CS stays SEG_091D. retf
 * does not write cpu->cs.
 *
 * src/recomp/fn_0A41E_test.c runs a verbatim lifted copy beside this body.
 *
 * The name xor_hline is inferred from XORing a horizontal span.
 * fn_0A41E stays as a one-line shim once the name lands; until then this
 * file still defines fn_0A41E.
 */
#include "gen/recomp_all.h"

static void shr1(CPU *cpu, uint16_t *reg)
{
    uint16_t v = *reg;
    uint16_t result = (uint16_t)(v >> 1);
    int carry = v & 1;
    int overflow = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    *reg = result;
}

static void rcl_cx_1(CPU *cpu)
{
    uint64_t val = (uint64_t)cpu->cx | (cf(cpu) ? 0x10000ull : 0ull);
    uint64_t rotated = ((val << 1) | (val >> 16)) & 0x1FFFFull;
    int carry = (int)((rotated >> 16) & 1);
    int overflow = (int)(((rotated >> 15) ^ (rotated >> 16)) & 1);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    cpu->cx = (uint16_t)rotated;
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

static void xor_span(CPU *cpu)
{
    uint16_t pattern = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    uint16_t word;
    uint8_t byte;

    cpu->bl = (uint8_t)pattern;
    cpu->bh = cpu->bl;
    cpu->dx = cpu->cx;
    shr1(cpu, &cpu->cx);
    if (cpu->cx != 0) {
        do {
            word = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si) ^ cpu->bx);
            flags_logic16(cpu, word);
            mem_write16(cpu, cpu->ds, cpu->si, word);
            inc_keep_cf(cpu, &cpu->si);
            inc_keep_cf(cpu, &cpu->si);
            RECOMP_TICK(cpu);
            cpu->cx--;
        } while (cpu->cx != 0);
    }
    shr1(cpu, &cpu->dx);
    rcl_cx_1(cpu);
    if (cpu->cx != 0) {
        byte = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si) ^ cpu->bl);
        flags_logic8(cpu, byte);
        mem_write8(cpu, cpu->ds, cpu->si, byte);
    }
}

void fn_0A41E(CPU *cpu)
{
    uint16_t x0, x1, lower, span, y, far_seg, far_off, stride;
    uint32_t product;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A41E");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    x0 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    x1 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    if (x0 < x1) {
        lower = x0;
        span = (uint16_t)(x1 - x0 + 1);
    } else {
        lower = x1;
        span = (uint16_t)(x0 - x1 + 1);
    }

    far_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    if (far_seg == 0) {
        cpu->si = lower;
        cpu->ax = (uint16_t)((uint32_t)y * 0x140);
        cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
        cpu->ax = mem_read16(cpu, SEG_091D, 0x2E);
        cpu->ds = cpu->ax;
        cpu->cx = span;
    } else {
        mem_write16(cpu, SEG_091D, 0x1C, span);
        far_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
        cpu->ds = far_seg;
        cpu->si = far_off;
        stride = mem_read16(cpu, cpu->ds, cpu->si);
        cpu->si = (uint16_t)(cpu->si + 4);
        product = (uint32_t)y * stride;
        cpu->ax = (uint16_t)product;
        if ((uint16_t)(product >> 16) != 0)
            cpu->ds = (uint16_t)(cpu->ds + 0x1000);
        cpu->bx = (uint16_t)(lower + cpu->si);
        cpu->si = cpu->ax;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->bx);
        cpu->ds = (uint16_t)(cpu->ds + (uint16_t)((cpu->si & 0xFFF0) >> 4));
        cpu->si = (uint16_t)(cpu->si & 0xF);
        cpu->bx = pop16(cpu);
        cpu->ax = pop16(cpu);
        cpu->si = flags_add16(cpu, cpu->si, cpu->bx);
        cpu->cx = mem_read16(cpu, SEG_091D, 0x1C);
    }

    xor_span(cpu);

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

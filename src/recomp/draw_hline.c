/*
 * draw_hline.c - cleaned body of fn_0A379 (linear 0x0A379).
 *
 * Far. Entry 091D:11A9. Two far calls of that entry are in the image,
 * from fn_0F7A8 and fn_0F905. Each pushes six words, calls, then adds
 * 0xC to SP. Neither reads a register after the call.
 *
 * [bp+0xA] and [bp+0xC] are the two x endpoints. They are ordered as
 * unsigned values. The inclusive span is (higher - lower) + 1 in 16
 * bits, so the pair 0 and 0xFFFF has span 0 and draws nothing.
 * [bp+0xE] is y. [bp+0x10] supplies the color. Only its low byte is
 * used.
 *
 * [bp+6]/[bp+8] is a far pointer. When the segment is 0 this is a
 * screen line: ES is the first window segment at cs:[0x2E], and DI is
 * the lower x plus the low 16 bits of y * 0x140. That multiply is a
 * real MUL. The span is then rep stosb of the color byte. cs:[0x1C]
 * is left alone. 0x140 was not widened. The screen path does not
 * hardcode 0xA000.
 *
 * When the segment is not 0 this is a bitmap line. The word at the far
 * pointer is the stride. DI starts 4 bytes past that pointer. y times
 * the stride is a real MUL. If the high word is not 0, ES gains 0x1000
 * once. It does not gain the high word times 0x1000. The low word is
 * then normalized to a paragraph, and the lower x plus the pointer
 * offset is added to the nibble with a 16-bit add that is not
 * normalized again. The span is stored at cs:[0x1C]. AX and BX are
 * pushed around that normalize so the words they leave below SP match
 * the lift. An odd span writes one leading byte with stosb, then the
 * remaining pairs are rep stosw of the color byte in both halves of AX.
 *
 * stosb and stosw honor DF. A word store still writes its high byte at
 * the next higher address; DF only changes DI afterwards.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 * An unreachable nop between the high-word test and the ES bump is
 * omitted. Both branches jump over it.
 *
 * On the screen path AX ends as the color with AH cleared, BX is the
 * span, and DX is the high 16 bits of y * 0x140. On the bitmap path AX
 * is the color byte in both halves, BX is the lower x plus the pointer
 * offset, and DX is 0 or the bitmap segment plus 0x1000. CX ends 0.
 * SI, DI, ES, DS, and BP are popped back. CS stays SEG_091D. retf does
 * not write cpu->cs.
 *
 * src/recomp/fn_0A379_test.c runs a verbatim lifted copy beside this body.
 *
 * The name draw_hline is inferred from painting a horizontal span.
 * fn_0A379 stays as a one-line shim once the name lands; until then this
 * file still defines fn_0A379.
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

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void stosb(CPU *cpu)
{
    mem_write8(cpu, cpu->es, cpu->di, cpu->al);
    cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
}

static void stosw(CPU *cpu)
{
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
    cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -2 : 2));
}

static void rep_stosb(CPU *cpu)
{
    while (cpu->cx != 0) {
        cpu->cx--;
        stosb(cpu);
    }
}

static void rep_stosw(CPU *cpu)
{
    while (cpu->cx != 0) {
        cpu->cx--;
        stosw(cpu);
    }
}

void fn_0A379(CPU *cpu)
{
    uint16_t x0, x1, lower, span, y, far_seg, far_off, stride;
    uint32_t product;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A379");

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
    cpu->bx = span;

    far_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    if (far_seg == 0) {
        product = (uint32_t)y * 0x140;
        cpu->di = lower;
        cpu->di = flags_add16(cpu, cpu->di, (uint16_t)product);
        cpu->dx = (uint16_t)(product >> 16);
        cpu->ax = mem_read16(cpu, SEG_091D, 0x2E);
        cpu->es = cpu->ax;
        cpu->cx = span;
        cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
        cpu->ah = 0;
        flags_logic8(cpu, cpu->ah);
        rep_stosb(cpu);
    } else {
        mem_write16(cpu, SEG_091D, 0x1C, span);
        far_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
        cpu->es = far_seg;
        cpu->di = far_off;
        stride = mem_read16(cpu, cpu->es, cpu->di);
        cpu->di = (uint16_t)(cpu->di + 4);
        product = (uint32_t)y * stride;
        cpu->ax = (uint16_t)product;
        if ((uint16_t)(product >> 16) != 0) {
            cpu->dx = (uint16_t)(cpu->es + 0x1000);
            cpu->es = cpu->dx;
        } else {
            cpu->dx = 0;
        }
        cpu->bx = (uint16_t)(lower + cpu->di);
        cpu->di = cpu->ax;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->bx);
        cpu->es = (uint16_t)(cpu->es + (uint16_t)((cpu->di & 0xFFF0) >> 4));
        cpu->di = (uint16_t)(cpu->di & 0xF);
        cpu->bx = pop16(cpu);
        cpu->ax = pop16(cpu);
        cpu->di = flags_add16(cpu, cpu->di, cpu->bx);
        cpu->cx = mem_read16(cpu, SEG_091D, 0x1C);
        cpu->al = (uint8_t)mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
        cpu->ah = cpu->al;
        if (cpu->cx & 1)
            stosb(cpu);
        shr1(cpu, &cpu->cx);
        rep_stosw(cpu);
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

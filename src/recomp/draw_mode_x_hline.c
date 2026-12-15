/*
 * draw_mode_x_hline.c - cleaned body of fn_09570 (linear 0x09570).
 *
 * Far. Entry 091D:03A0. No far call of that entry is in the image.
 * When ds:[0x3C4A] is 4, fn_0F033 and fn_0F0C5 store 091D:03A0 at
 * ds:[0xA258]. Another path in those installers stores 091D:11A9,
 * which is draw_hline. fn_0F905 and fn_0FA1E call the slot. Each
 * pushes the window, two x endpoints, y, and the color, then adds
 * 0xA to SP. Neither reads a register after the call.
 *
 * [bp+6] is the window. [bp+8] and [bp+0xA] are the x endpoints. They
 * are ordered as unsigned values, and when the first is not below the
 * second the lower one is written back to [bp+8]. The inclusive span
 * is (higher - lower) + 1 in 16 bits, so the pair 0 and 0xFFFF has
 * span 0. [bp+0xC] is y. [bp+0xE] supplies the color. Only its low
 * byte is used. This primitive does not compare y with 0xC8.
 *
 * ES is cs:[(window << 1) + 0x2E]. The byte offset is (lower x >> 2)
 * plus the low 16 bits of y * cs:[0x2C]. That multiply is a real MUL.
 * The low half is stored at cs:[0xA]. If the high half is exactly 1,
 * ES gains 0x1000 once. A high half of 0 or of 2 or more does not.
 * The stride is not rewritten, and 0xA000 is not hardcoded.
 *
 * Before the pixels, sequencer port 0x3C4 is written with 0x0F02.
 * Graphics controller index 5 is read from 0x3CF and written back with
 * bits 0 and 1 cleared (mask 0xFC). Unlike the rectangle copy, bit 0
 * is not then set. The mask and the port words are the image's.
 *
 * Pixels that share the first plane byte are written at one address,
 * one map-mask bit at a time, from plane (x & 3) through plane 3.
 * The mask word is 0x1000 shifted right by the remaining count in that
 * group, with AL forced to 2. A span that ends inside that group
 * returns before DI advances. Otherwise DI advances by 1, then full
 * groups of four pixels are rep stosb with map mask 0x0F, and a
 * leftover of 1, 2, or 3 pixels is one byte under mask 0x01, 0x03, or
 * 0x07 (0x00F0 shifted left by that count, AL forced to 2). rep stosb
 * honors DF. The single-byte writes do not move DI. Map mask 0x0F is
 * written again on the way out.
 *
 * The only inclusive span of 0 is the pair 0 and 0xFFFF. That lower x
 * is on plane 0, so the leading loop is skipped and nothing is drawn.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment
 * is used for a load or a store, so the cleaned body does not repeat
 * it. ES, DS, SI, DI, and BP are popped back. AX ends as 0x0F02 and
 * DX as 0x3C4. CS stays SEG_091D. retf does not write cpu->cs.
 *
 * src/recomp/fn_09570_test.c runs a verbatim lifted copy beside this body.
 *
 * The name draw_mode_x_hline is inferred from the slot pairing with
 * draw_hline and from painting this span. fn_09570 is a one-line shim.
 */
#include "gen/recomp_all.h"

static void shr_ax_cl(CPU *cpu)
{
    uint16_t v = cpu->ax;
    unsigned c = (unsigned)(cpu->cl & 0x1F);

    if (c == 0)
        return;
    {
        uint16_t result = (c >= 16) ? 0 : (uint16_t)(v >> c);
        int carry = (c <= 16) ? ((v >> (c - 1)) & 1) : 0;
        int overflow = (v >> 15) & 1;

        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
            (carry ? FLAG_CF : 0) |
            (overflow ? FLAG_OF : 0));
        flags_shift16(cpu, result);
        cpu->ax = result;
    }
}

static void shl_ax_cl(CPU *cpu)
{
    uint16_t v = cpu->ax;
    unsigned c = (unsigned)(cpu->cl & 0x1F);

    if (c == 0)
        return;
    {
        uint16_t result = (c >= 16) ? 0 : (uint16_t)(v << c);
        int carry = (c <= 16) ? ((v >> (16 - c)) & 1) : 0;
        int overflow = ((result >> 15) & 1) ^ carry;

        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
            (carry ? FLAG_CF : 0) |
            (overflow ? FLAG_OF : 0));
        flags_shift16(cpu, result);
        cpu->ax = result;
    }
}

static void dec_bx_keep_cf(CPU *cpu)
{
    int carry = (cpu->flags & FLAG_CF) != 0;

    cpu->bx = flags_sub16(cpu, cpu->bx, 1);
    if (carry)
        cpu->flags = (uint16_t)(cpu->flags | FLAG_CF);
    else
        cpu->flags = (uint16_t)(cpu->flags & ~FLAG_CF);
}

static void inc_di_keep_cf(CPU *cpu)
{
    int carry = (cpu->flags & FLAG_CF) != 0;

    cpu->di = flags_add16(cpu, cpu->di, 1);
    if (carry)
        cpu->flags = (uint16_t)(cpu->flags | FLAG_CF);
    else
        cpu->flags = (uint16_t)(cpu->flags & ~FLAG_CF);
}

static void rep_stosb(CPU *cpu)
{
    while (cpu->cx != 0) {
        cpu->cx--;
        mem_write8(cpu, cpu->es, cpu->di, cpu->al);
        cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
    }
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);

    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void draw_mode_x_hline(CPU *cpu)
{
    uint16_t x0, x1, lower, y, stride, window, color, seg;
    uint32_t product;
    int early = 0;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("draw_mode_x_hline");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    /* All planes, then graphics mode with the write-mode bits cleared. */
    port_out16(cpu, 0x3C4, 0x0F02);
    port_out8(cpu, 0x3CE, 0x05);
    cpu->al = port_in8(cpu, 0x3CF);
    cpu->al = (uint8_t)(cpu->al & 0xFC);
    flags_logic8(cpu, cpu->al);
    port_out8(cpu, 0x3CF, cpu->al);

    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    stride = mem_read16(cpu, SEG_091D, 0x2C);
    product = (uint32_t)y * (uint32_t)stride;
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)product);

    window = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    seg = mem_read16(cpu, SEG_091D, (uint16_t)((uint16_t)(window << 1) + 0x2E));
    if ((uint16_t)(product >> 16) == 1)
        seg = (uint16_t)(seg + 0x1000);
    cpu->es = seg;

    x0 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    x1 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    if (x0 < x1) {
        lower = x0;
        cpu->bx = (uint16_t)(x1 - x0 + 1);
    } else {
        lower = x1;
        cpu->bx = (uint16_t)(x0 - x1 + 1);
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8), lower);
    }

    cpu->di = (uint16_t)(lower >> 2);
    cpu->di = flags_add16(cpu, cpu->di, (uint16_t)product);
    cpu->dx = 0x3C4;
    color = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));

    if ((lower & 3) != 0) {
        cpu->cx = (uint16_t)(4 - (lower & 3));
        for (;;) {
            cpu->ax = 0x1000;
            shr_ax_cl(cpu);
            cpu->al = 0x02;
            port_out16(cpu, cpu->dx, cpu->ax);
            cpu->al = (uint8_t)color;
            mem_write8(cpu, cpu->es, cpu->di, cpu->al);
            dec_bx_keep_cf(cpu);
            if (cpu->bx == 0) {
                early = 1;
                break;
            }
            RECOMP_TICK(cpu);
            cpu->cx--;
            if (cpu->cx == 0 || (cpu->flags & FLAG_ZF) != 0)
                break;
        }
        if (!early)
            inc_di_keep_cf(cpu);
    }

    if (!early) {
        cpu->cx = (uint16_t)(cpu->bx >> 2);
        cpu->ax = 0x0F02;
        port_out16(cpu, cpu->dx, cpu->ax);
        cpu->al = (uint8_t)color;
        rep_stosb(cpu);
        cpu->cx = (uint16_t)(cpu->bx & 3);
        flags_logic16(cpu, cpu->cx);
        if (cpu->cx != 0) {
            cpu->ax = 0x00F0;
            shl_ax_cl(cpu);
            cpu->al = 0x02;
            port_out16(cpu, cpu->dx, cpu->ax);
            cpu->al = (uint8_t)color;
            mem_write8(cpu, cpu->es, cpu->di, cpu->al);
        }
    }

    cpu->ax = 0x0F02;
    cpu->dx = 0x3C4;
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_09570(CPU *cpu) { draw_mode_x_hline(cpu); }

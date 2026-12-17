/*
 * blit_bitmap_clipped.c - cleaned body of fn_0A207 (linear 0x0A207).
 *
 * Far. Entry 091D:1037. No far call of that entry is in the image.
 * fn_0F033 and fn_0F0C5 store 091D:1037 at ds:[0xA2A2] when ds:[0x3C4A]
 * is 3. The mode-4 install stores 091D:0678 (fn_09848) there instead.
 * fn_0FB30 and fn_1005A call the slot and drop the nine argument words
 * with add sp, 0x12. They do not read a register afterwards.
 *
 * [bp+6]/[bp+8] is the source far pointer. The word at that pointer is
 * the stride, stored at cs:[0x1C]. The copy starts 4 bytes past the
 * pointer, plus the low half of [bp+0xC] times the stride, plus
 * [bp+0xA]. Those are 16-bit adds, so a carry out of SI is dropped.
 * The high half of the multiply is then applied by adding 0x1000 to DS
 * once per unit. SI is normalized to 0..15 after that.
 *
 * Destination ES is 0xA000. DI is [bp+0x10] shifted left six times, plus
 * that word with its bytes swapped, plus [bp+0xE]. When the y word is
 * below 256 that offset is y * 0x140. It is not a multiply: y 0xFFFF
 * lands at 0xFFBF, not at the low half of 0xFFFF * 0x140.
 *
 * [bp+0x12] is the byte width. An odd width copies one leading byte,
 * then the remaining pairs as words. DF is honored. [bp+0x14] is the
 * row count. The signed sum of [bp+0xC] and the row count is compared
 * with 0xC8. A sum that is signed-less stays. Otherwise the row count
 * becomes 0xC8 minus [bp+0xC], which is 0 when [bp+0xC] is 0xC8 and
 * wraps when [bp+0xC] is larger. A row count of 0 copies nothing.
 * The next source row advances by the whole stride. The next
 * destination row advances by 0x140. Each of those adds is applied to
 * the pointers saved before the copy, then the source is normalized
 * again.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 * Three nops sit between a conditional jump and the jump that skips
 * them. Both branches jump over each nop, so they are omitted.
 *
 * BX ends 0. DX ends 0. CX is the unclipped sum when no row is copied,
 * and 0 when the row loop ran. AX is the destination x when no row is
 * copied, and the source segment after the last normalize when it ran.
 * SI, DI, ES, DS, and BP are popped back. CS stays SEG_091D. retf does
 * not write cpu->cs. 0xA000, 0xC8, 0x140, and the per-unit 0x1000 bump
 * are the image's.
 *
 * The name blit_bitmap_clipped is inferred from that copy. fn_0A207 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

static void normalize_si(CPU *cpu)
{
    uint16_t para = (uint16_t)((cpu->si & 0xFFF0) >> 4);
    cpu->ax = flags_add16(cpu, para, cpu->ds);
    cpu->ds = cpu->ax;
    cpu->si = (uint16_t)(cpu->si & 0xF);
}

static void movsb(CPU *cpu)
{
    int step = df(cpu) ? -1 : 1;
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si));
    cpu->si = (uint16_t)(cpu->si + step);
    cpu->di = (uint16_t)(cpu->di + step);
}

static void movsw(CPU *cpu)
{
    int step = df(cpu) ? -2 : 2;
    mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si));
    cpu->si = (uint16_t)(cpu->si + step);
    cpu->di = (uint16_t)(cpu->di + step);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void blit_bitmap_clipped(CPU *cpu)
{
    uint16_t src_y, src_x, dest_x, dest_y, width, stride;
    uint32_t prod;
    uint16_t base;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("blit_bitmap_clipped");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    cpu->ds = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    src_y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    stride = mem_read16(cpu, cpu->ds, cpu->si);
    mem_write16(cpu, SEG_091D, 0x1C, stride);
    prod = (uint32_t)src_y * stride;
    cpu->dx = (uint16_t)(prod >> 16);
    cpu->si = (uint16_t)(cpu->si + 4);
    cpu->si = (uint16_t)(cpu->si + (uint16_t)prod);
    src_x = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    cpu->si = (uint16_t)(cpu->si + src_x);
    while (cpu->dx != 0) {
        cpu->ds = (uint16_t)(cpu->ds + 0x1000);
        cpu->dx--;
        RECOMP_TICK(cpu);
    }
    normalize_si(cpu);

    cpu->es = 0xA000;
    dest_y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    base = (uint16_t)((uint16_t)(dest_y << 6) +
        (uint16_t)((dest_y << 8) | (dest_y >> 8)));
    dest_x = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->ax = dest_x;
    cpu->di = (uint16_t)(base + dest_x);

    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14));
    cpu->cx = src_y;
    cpu->cx = flags_add16(cpu, cpu->cx, cpu->bx);
    flags_cmp16(cpu, cpu->cx, SCREEN_H);
    if (!cc_l(cpu)) {
        cpu->bx = SCREEN_H;
        cpu->bx = flags_sub16(cpu, cpu->bx, src_y);
    }

    for (;;) {
        flags_logic16(cpu, cpu->bx);
        if (cpu->bx == 0)
            break;
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        width = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12));
        cpu->cx = width;
        if (cpu->cx & 1)
            movsb(cpu);
        cpu->cx = (uint16_t)(cpu->cx >> 1);
        while (cpu->cx != 0) {
            cpu->cx--;
            movsw(cpu);
        }
        cpu->si = pop16(cpu);
        cpu->si = (uint16_t)(cpu->si + mem_read16(cpu, SEG_091D, 0x1C));
        cpu->di = pop16(cpu);
        cpu->di = (uint16_t)(cpu->di + SCREEN_W);
        cpu->bx = (uint16_t)(cpu->bx - 1);
        push16(cpu, cpu->bx);
        normalize_si(cpu);
        cpu->bx = pop16(cpu);
        RECOMP_TICK(cpu);
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0A207(CPU *cpu) { blit_bitmap_clipped(cpu); }

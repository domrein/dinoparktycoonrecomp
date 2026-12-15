/*
 * set_control (linear 0x13712).
 *
 * Far call. The frame dispatch_far pushed is:
 *   sp+0 return IP, sp+2 return CS,
 *   sp+4 control id, sp+6 value low, sp+8 value high.
 * The caller drops those six argument bytes.
 *
 * SI and BP come back. DI is left alone. A missing id returns AX:DX
 * of 0. Otherwise AX:DX is whatever the control handler returned.
 * The handler is the far pointer at ds:[type * 4 + DG_CTRLS], and the
 * message it receives is 0x35, the set-value message. The value is
 * the dword the caller pushed: a count for a checkbox, a string for
 * the volume readout.
 *
 * The eight-byte frame holds the control pointer and the handler's
 * AX:DX. Nothing reads them back. They stay so the stack matches
 * while the handler runs.
 *
 * Deviations from the lifted body are in docs/examples/set_control.md.
 * Auxiliary carry is left alone. The bytes after this function's retf
 * belong to the next routine.
 */
#include "gen/recomp_all.h"

#define MSG_SET 0x35

static void dialog_retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* shl bx, 2. Count 2 shifts bit 14 into CF. The lift also sets OF
 * from the result's top bit, and that is what the handler sees. */
static uint16_t shl2(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)(v << 2);
    int cf = (v >> 14) & 1;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF))
        | (cf ? FLAG_CF : 0)
        | ((((r >> 15) & 1) ^ cf) ? FLAG_OF : 0);
    flags_shift16(cpu, r);
    return r;
}

void set_control(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("set_control");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 8));
    push16(cpu, cpu->si);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6)));
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_1273E(cpu);
    cpu->sp = (uint16_t)(cpu->sp + 2);

    cpu->si = cpu->ax;
    if (cpu->si == 0xFFFF) {
        cpu->dx = 0;
        cpu->ax = 0;
        flags_logic16(cpu, 0);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        dialog_retf(cpu);
        return;
    }

    /* Control records are 0x16 bytes, starting 0xE into the dialog. */
    uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(DG_DIALOG + 2));
    uint16_t off = mem_read16(cpu, cpu->ds, DG_DIALOG);
    off = (uint16_t)(off + (uint16_t)(cpu->si * 0x16) + 0x0E);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), seg);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), off);

    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8)));
    cpu->ax = MSG_SET;
    cpu->dx = seg;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    push16(cpu, off);

    cpu->es = seg;
    cpu->bx = mem_read16(cpu, cpu->es, off);
    cpu->cl = 2;
    cpu->bx = shl2(cpu, cpu->bx);

    uint16_t slot = (uint16_t)(cpu->bx + DG_CTRLS);
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu,
        mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2)),
        mem_read16(cpu, cpu->ds, slot));

    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA));
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 6), cpu->dx);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 8), cpu->ax);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    dialog_retf(cpu);
}

/*
 * checkbox (linear 0x115FC), control type 2.
 *
 * Far call. The frame the handler table pushed is:
 *   sp+0 return IP, sp+2 return CS,
 *   sp+4 control offset, sp+6 control segment,
 *   sp+8 message, sp+10 value low, sp+12 value high.
 * SI, DI, and BP come back. AX:DX is 0 on every path. Nothing was
 * subtracted from SP, so the exit pops DI, SI, and BP and does not
 * reload SP from BP.
 *
 * Message 3 forwards the value, the message, and the control id to
 * the dialog callback. Message 0x32 sizes the label, records the hit
 * rectangle, and paints the glyph. Message 0x35 paints the glyph
 * only, which is how set_control shows a new value. Any other message
 * returns without drawing.
 *
 * The low two bits of the control's flags word place the label.
 * 0 centers a wide label over the box and leaves a narrow one at the
 * control's x. 1, the placement escape_menu writes for Music, Sound
 * FX, and Animation, puts the label to the left of the box. 2 and 3
 * leave the label at the control's x and y. A missing label skips
 * that and still records the hit rectangle.
 *
 * The glyph is 0x4B when the value dword is zero and 0x4C when it is
 * not. The box around it is that check glyph's own width and height,
 * in color 0xF5. While run_dialog is walking controls, ds:DG_PAINTING
 * is set and the cursor restore is skipped.
 *
 * Fidelity against the lifted body is docs/examples/checkbox.md.
 * AX:DX is 0 and the retf adds 4 to SP. Two argument words keep only
 * the low byte the callees load: the lift's `mov al, imm` leaves AH,
 * and the host pushes the byte alone. ES and auxiliary carry are
 * left as the host wrote them. Callers reload ES and replace the
 * flags with `add sp`.
 */

#define MSG_DRAW 0x32

#define CTRL_ID    0x2
#define CTRL_X     0x4
#define CTRL_Y     0x6
#define CTRL_W     0x8
#define CTRL_H     0xA
#define CTRL_FLAGS 0xC
#define CTRL_LABEL 0x12

#define GLYPH_EMPTY  0x4B
#define GLYPH_CHECK  0x4C
#define GLYPH_STRIDE 0x19

static uint16_t frame_arg(CPU *cpu, uint16_t off)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off));
}

static uint16_t ctrl_get(CPU *cpu, uint16_t field)
{
    uint16_t off = frame_arg(cpu, 6);
    uint16_t seg = frame_arg(cpu, 8);
    return mem_read16(cpu, seg, (uint16_t)(off + field));
}

static void ctrl_set(CPU *cpu, uint16_t field, uint16_t value)
{
    uint16_t off = frame_arg(cpu, 6);
    uint16_t seg = frame_arg(cpu, 8);
    mem_write16(cpu, seg, (uint16_t)(off + field), value);
}

static void call10(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

static void drop_sp(CPU *cpu, uint16_t bytes)
{
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, bytes));
}

/* cwd, then sub ax,dx, then sar ax,1. Halves a positive width. */
static uint16_t half_toward_zero(uint16_t v)
{
    return (uint16_t)((int16_t)v / 2);
}

static uint16_t font_word(CPU *cpu, uint16_t at)
{
    uint16_t off = mem_read16(cpu, cpu->ds, DG_FONT);
    uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2));
    return mem_read16(cpu, seg, (uint16_t)(off + at));
}

static uint16_t font_byte(CPU *cpu, uint16_t at)
{
    uint16_t off = mem_read16(cpu, cpu->ds, DG_FONT);
    uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2));
    return mem_read8(cpu, seg, (uint16_t)(off + at));
}

static uint16_t label_len(CPU *cpu)
{
    push16(cpu, ctrl_get(cpu, (uint16_t)(CTRL_LABEL + 2)));
    push16(cpu, ctrl_get(cpu, CTRL_LABEL));
    call10(cpu, fn_10FD9);
    drop_sp(cpu, 4);
    return cpu->ax;
}

static void at_least_10(CPU *cpu, uint16_t field)
{
    uint16_t v = ctrl_get(cpu, field);
    if ((int16_t)v < 10)
        ctrl_set(cpu, field, 0xA);
}

/* Flags 0. A label wider than the check glyph shifts left by half
 * the difference. A narrower one stays on the control's x. The label
 * moves up by the line size plus two. */
static void place_over(CPU *cpu)
{
    uint16_t n = label_len(cpu);
    uint16_t w = ctrl_get(cpu, CTRL_W);
    if ((int16_t)n <= (int16_t)w)
        n = w;
    else
        n = label_len(cpu);
    ctrl_set(cpu, CTRL_W, n);

    call10(cpu, fn_10F4A);
    uint16_t box = (uint16_t)(GLYPH_CHECK * GLYPH_STRIDE);
    uint16_t h = (uint16_t)(cpu->ax + font_byte(cpu, (uint16_t)(box + 2)) + 2);
    ctrl_set(cpu, CTRL_H, h);

    uint16_t x = ctrl_get(cpu, CTRL_X);
    uint16_t shifted = (uint16_t)(x + (font_word(cpu, box) >> 1) - half_toward_zero(n));
    cpu->di = shifted < x ? shifted : x;

    call10(cpu, fn_10F4A);
    cpu->si = (uint16_t)(cpu->si - (uint16_t)(cpu->ax + 2));
}

/* Flags 1. The label sits to the left of the box. The hit width
 * grows by the check glyph so the rectangle covers both. */
static void place_left(CPU *cpu)
{
    cpu->si = ctrl_get(cpu, CTRL_Y);
    uint16_t n = (uint16_t)(label_len(cpu) + 4);
    ctrl_set(cpu, CTRL_W, n);
    cpu->di = (uint16_t)(ctrl_get(cpu, CTRL_X) - n);

    uint16_t box = (uint16_t)(GLYPH_CHECK * GLYPH_STRIDE);
    ctrl_set(cpu, CTRL_W, (uint16_t)(n + font_word(cpu, box)));
    call10(cpu, fn_10F4A);
    ctrl_set(cpu, CTRL_H, (uint16_t)(cpu->ax + 2));
}

static void draw_label(CPU *cpu)
{
    push16(cpu, 0);
    push16(cpu, 0);
    push16(cpu, (uint16_t)(cpu->si + 1));
    push16(cpu, cpu->di);
    push16(cpu, ctrl_get(cpu, (uint16_t)(CTRL_LABEL + 2)));
    push16(cpu, ctrl_get(cpu, CTRL_LABEL));
    call10(cpu, fn_1101A);
    drop_sp(cpu, 0xC);
}

static void record_hit(CPU *cpu)
{
    uint16_t scroll = mem_read16(cpu, cpu->ds, DG_SCROLL);
    push16(cpu, 0);
    push16(cpu, 0);
    push16(cpu, ctrl_get(cpu, CTRL_ID));
    push16(cpu, (uint16_t)(cpu->si + ctrl_get(cpu, CTRL_H)));
    push16(cpu, (uint16_t)(cpu->di + ctrl_get(cpu, CTRL_W) + scroll));
    push16(cpu, cpu->si);
    push16(cpu, (uint16_t)(cpu->di + scroll));
    call10(cpu, fn_0B977);
    drop_sp(cpu, 0xE);
}

static void paint_glyph(CPU *cpu)
{
    call10(cpu, fn_06A12);
    push16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_ID));
    call10(cpu, fn_0DC3F);
    drop_sp(cpu, 2);

    uint16_t box = (uint16_t)(GLYPH_CHECK * GLYPH_STRIDE);
    push16(cpu, 0xF5);
    push16(cpu, font_byte(cpu, (uint16_t)(box + 2)));
    push16(cpu, font_word(cpu, box));
    push16(cpu, ctrl_get(cpu, CTRL_Y));
    push16(cpu, ctrl_get(cpu, CTRL_X));
    push16(cpu, 0);
    call10(cpu, fn_0FA1E);
    drop_sp(cpu, 0xC);

    uint16_t value = (uint16_t)(frame_arg(cpu, 0xC) | frame_arg(cpu, 0xE));
    push16(cpu, 0);
    push16(cpu, ctrl_get(cpu, CTRL_Y));
    push16(cpu, ctrl_get(cpu, CTRL_X));
    push16(cpu, 0);
    push16(cpu, (uint16_t)(GLYPH_EMPTY + (value != 0)));
    call10(cpu, fn_10224);
    drop_sp(cpu, 0xA);

    call10(cpu, fn_0DC76);
    if (mem_read16(cpu, cpu->ds, DG_PAINTING) == 0)
        call10(cpu, fn_06939);
}

static void checkbox_ret(CPU *cpu)
{
    cpu->dx = 0;
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    dialog_retf(cpu);
}

void checkbox(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("checkbox");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    cpu->si = ctrl_get(cpu, CTRL_Y);
    cpu->di = ctrl_get(cpu, CTRL_X);
    uint16_t msg = frame_arg(cpu, 0xA);

    if (msg == 3) {
        push16(cpu, frame_arg(cpu, 0xE));
        push16(cpu, frame_arg(cpu, 0xC));
        push16(cpu, frame_arg(cpu, 0xA));
        push16(cpu, ctrl_get(cpu, CTRL_ID));
        call10(cpu, fn_127BB);
        drop_sp(cpu, 8);
        checkbox_ret(cpu);
        return;
    }

    if (msg != MSG_DRAW && msg != MSG_SET) {
        checkbox_ret(cpu);
        return;
    }

    if (msg == MSG_DRAW) {
        at_least_10(cpu, CTRL_H);
        at_least_10(cpu, CTRL_W);

        uint16_t label = (uint16_t)(ctrl_get(cpu, CTRL_LABEL) | ctrl_get(cpu, (uint16_t)(CTRL_LABEL + 2)));
        if (label != 0) {
            uint16_t place = (uint16_t)(ctrl_get(cpu, CTRL_FLAGS) & 3);
            if (place == 0)
                place_over(cpu);
            else if (place == 1)
                place_left(cpu);
            draw_label(cpu);
        }
        record_hit(cpu);
    }

    paint_glyph(cpu);
    checkbox_ret(cpu);
}

/*
 * run_dialog (linear 0x129CD).
 *
 * Far call. The frame is:
 *   sp+0 return IP, sp+2 return CS,
 *   sp+4 dialog offset, sp+6 dialog segment.
 * The caller drops those four argument bytes.
 *
 * SI, DI, and BP come back. AX is the chosen control id, the word at
 * ds:DG_RESULT. A call that arrives while ds:DG_IN_DIALOG is already
 * set returns AX 0 and leaves that word set. The sixteen-byte frame
 * stays allocated the whole time: fn_01D09 writes a record through
 * bp-0xC, and the park loop runs nested inside this frame.
 *
 * The dialog record is count, a title far pointer, then x, y, width,
 * and height. Controls start at byte 0xE, stride 0x16. Each one gets
 * message 0x32 with a zero value. After the last control, the dialog
 * callback gets that same message with id 0xFFFF. fn_13638 then runs
 * the park until a control sets DG_RESULT.
 *
 * Fidelity against the lifted body is docs/examples/run_dialog.md.
 * AX is DG_RESULT and the retf adds 4 to SP. The word the lift pushes
 * with `mov al, 0` before fn_10FD9 keeps AH from fn_12F32; the host
 * pushes 0, and fn_1101A loads the low byte. ES and auxiliary carry
 * are left as the host wrote them. Callers read AX after `add sp, 4`.
 */

#define DLG_COUNT 0x0
#define DLG_TITLE 0x2
#define DLG_X     0x6
#define DLG_Y     0x8
#define DLG_W     0xA
#define DLG_H     0xC

static uint16_t dlg_get(CPU *cpu, uint16_t field)
{
    uint16_t off = frame_arg(cpu, 6);
    uint16_t seg = frame_arg(cpu, 8);
    return mem_read16(cpu, seg, (uint16_t)(off + field));
}

static void dlg_set(CPU *cpu, uint16_t field, uint16_t value)
{
    uint16_t off = frame_arg(cpu, 6);
    uint16_t seg = frame_arg(cpu, 8);
    mem_write16(cpu, seg, (uint16_t)(off + field), value);
}

static void put_far(CPU *cpu, uint16_t at, uint16_t off, uint16_t seg)
{
    mem_write16(cpu, cpu->ds, at, off);
    mem_write16(cpu, cpu->ds, (uint16_t)(at + 2), seg);
}

static void dialog_leave(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    dialog_retf(cpu);
}

/* A title wider than the dialog grows the width to strlen + 6. */
static void fit_title(CPU *cpu)
{
    uint16_t off = dlg_get(cpu, DLG_TITLE);
    uint16_t seg = dlg_get(cpu, (uint16_t)(DLG_TITLE + 2));
    if ((uint16_t)(off | seg) == 0)
        return;

    push16(cpu, seg);
    push16(cpu, off);
    call10(cpu, fn_10FD9);
    drop_sp(cpu, 4);

    uint16_t need = (uint16_t)(cpu->ax + 6);
    if ((int16_t)dlg_get(cpu, DLG_W) < (int16_t)need)
        dlg_set(cpu, DLG_W, need);
}

/* fn_01B4D returns a non-negative random word. Glyphs land on
 * 0x3F..0x49. A record whose words at +6 and +8 are 0x19 and 0xB
 * uses 0x4A instead. */
static void pick_mark(CPU *cpu)
{
    push16(cpu, cpu->ss);
    push16(cpu, (uint16_t)(cpu->bp - 0xC));
    call10(cpu, fn_01D09);
    drop_sp(cpu, 4);

    push16(cpu, cpu->ss);
    push16(cpu, (uint16_t)(cpu->bp - 0xC));
    call10(cpu, fn_037A4);
    drop_sp(cpu, 4);

    uint16_t rec = cpu->ax;
    uint16_t rec_seg = cpu->dx;
    uint16_t at6 = mem_read16(cpu, rec_seg, (uint16_t)(rec + 6));
    uint16_t at8 = mem_read16(cpu, rec_seg, (uint16_t)(rec + 8));
    if (at8 == 0xB && at6 == 0x19) {
        cpu->di = 0x4A;
        return;
    }

    call10(cpu, fn_01B4D);
    cpu->di = (uint16_t)((int16_t)cpu->ax % 11 + 0x3F);
}

/* Glyph 0x43 is a 10-by-10 hit target, id 0x41A, which fn_1280E
 * handles. The string at ds:0x42D9 becomes the pointer at ds:0xA2D2. */
static void place_mark_hit(CPU *cpu)
{
    uint16_t x = dlg_get(cpu, DLG_X);
    uint16_t y = dlg_get(cpu, DLG_Y);
    uint16_t w = dlg_get(cpu, DLG_W);
    uint16_t scroll = mem_read16(cpu, cpu->ds, DG_SCROLL);
    uint16_t x1 = (uint16_t)(scroll + x + half_toward_zero(w));

    push16(cpu, 0);
    push16(cpu, 0);
    push16(cpu, 0x41A);
    push16(cpu, (uint16_t)(y - 14));
    push16(cpu, (uint16_t)(x1 + 10));
    push16(cpu, (uint16_t)(y - 24));
    push16(cpu, x1);
    call10(cpu, fn_0B977);
    drop_sp(cpu, 0xE);

    push16(cpu, cpu->ds);
    push16(cpu, 0x42D9);
    call10(cpu, fn_08DB7);
    drop_sp(cpu, 4);
    mem_write16(cpu, cpu->ds, 0xA2D4, cpu->dx);
    mem_write16(cpu, cpu->ds, 0xA2D2, cpu->ax);
}

static void draw_title(CPU *cpu)
{
    uint16_t off = dlg_get(cpu, DLG_TITLE);
    uint16_t seg = dlg_get(cpu, (uint16_t)(DLG_TITLE + 2));
    if ((uint16_t)(off | seg) == 0)
        return;

    push16(cpu, seg);
    push16(cpu, off);
    call10(cpu, fn_10FD9);
    drop_sp(cpu, 4);
    uint16_t half_text = half_toward_zero(cpu->ax);

    uint16_t x = dlg_get(cpu, DLG_X);
    uint16_t y = dlg_get(cpu, DLG_Y);
    uint16_t tx = (uint16_t)(x + half_toward_zero(dlg_get(cpu, DLG_W)) - half_text);

    push16(cpu, 0);
    push16(cpu, 0);
    push16(cpu, (uint16_t)(y - 9));
    push16(cpu, tx);
    push16(cpu, seg);
    push16(cpu, off);
    call10(cpu, fn_1101A);
    drop_sp(cpu, 0xC);
}

static void draw_mark(CPU *cpu)
{
    uint16_t x = dlg_get(cpu, DLG_X);
    uint16_t y = dlg_get(cpu, DLG_Y);
    uint16_t w = dlg_get(cpu, DLG_W);
    uint16_t gw = font_word(cpu, (uint16_t)(cpu->di * GLYPH_STRIDE));
    uint16_t mx = (uint16_t)(x + half_toward_zero(w) - (uint16_t)(gw >> 1));
    uint16_t my = (uint16_t)(y - 46);

    push16(cpu, 0);
    push16(cpu, my);
    push16(cpu, mx);
    push16(cpu, 0);
    push16(cpu, cpu->di);
    call10(cpu, fn_10224);
    drop_sp(cpu, 0xA);
}

static void paint_controls(CPU *cpu)
{
    cpu->si = 0;
    for (;;) {
        flags_cmp16(cpu, dlg_get(cpu, DLG_COUNT), cpu->si);
        RECOMP_TICK(cpu);
        if (!cc_g(cpu))
            break;

        uint16_t seg = frame_arg(cpu, 8);
        uint16_t off = frame_arg(cpu, 6);
        off = (uint16_t)(off + (uint16_t)(cpu->si * 0x16) + 0x0E);
        mem_write16(cpu, cpu->ds, DG_SCAN, 0);

        push16(cpu, 0);
        push16(cpu, 0);
        cpu->ax = MSG_DRAW;
        push16(cpu, cpu->ax);
        push16(cpu, seg);
        push16(cpu, off);

        cpu->es = seg;
        cpu->bx = mem_read16(cpu, cpu->es, off);
        cpu->cl = 2;
        cpu->bx = shl2(cpu, cpu->bx);
        uint16_t slot = (uint16_t)(cpu->bx + DG_CTRLS);
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        dispatch_far(cpu,
            mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2)),
            mem_read16(cpu, cpu->ds, slot));
        drop_sp(cpu, 0xA);
        cpu->si = (uint16_t)(cpu->si + 1);
    }
}

void run_dialog(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("run_dialog");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10));
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    if (mem_read16(cpu, cpu->ds, DG_IN_DIALOG) != 0) {
        cpu->ax = 0;
        flags_logic16(cpu, 0);
        dialog_leave(cpu);
        return;
    }

    call10(cpu, fn_0BEEA);
    mem_write16(cpu, cpu->ds, 0x98, 0);
    mem_write16(cpu, cpu->ds, DG_IN_DIALOG, 1);
    cpu->ax = frame_arg(cpu, 8);
    cpu->dx = frame_arg(cpu, 6);
    mem_write16(cpu, cpu->ds, (uint16_t)(DG_DIALOG + 2), cpu->ax);
    mem_write16(cpu, cpu->ds, DG_DIALOG, cpu->dx);
    mem_write16(cpu, cpu->ds, 0x42C8, 0xFFFF);

    call10(cpu, fn_06A12);
    call10(cpu, fn_0C1F6);
    push16(cpu, 3);
    call10(cpu, fn_0B6CD);
    drop_sp(cpu, 2);

    /* 0 becomes 1 and any other byte becomes 0. */
    uint8_t flipped = mem_read8(cpu, cpu->ds, 0x4292);
    mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(flipped ? 0 : 1));

    call10(cpu, fn_0C0D9);
    push16(cpu, 0);
    call10(cpu, fn_0B354);
    drop_sp(cpu, 2);
    call10(cpu, fn_0BB0B);

    put_far(cpu, 0xA2D2, 0, 0);
    put_far(cpu, 0x97E3, 0x2ACA, SEG_10AE); /* fn_135AA */
    put_far(cpu, 0x97DF, 0x4112, SEG_13C5); /* fn_17D62 */
    put_far(cpu, 0x97E7, 0x0CD6, SEG_1B5D); /* park_frame */
    put_far(cpu, 0x97EB, 0x1D2E, SEG_10AE); /* fn_1280E */
    put_far(cpu, 0x97EF, 0x1D0A, SEG_10AE); /* fn_127EA */
    put_far(cpu, 0x97F3, 0, 0);

    push16(cpu, 0xF9);
    call10(cpu, fn_10D19);
    drop_sp(cpu, 2);

    fit_title(cpu);
    pick_mark(cpu);

    push16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_ID));
    call10(cpu, fn_0DC3F);
    drop_sp(cpu, 2);

    if (cpu->di == 0x41)
        cpu->di = 0x42;
    if (cpu->di == 0x43)
        place_mark_hit(cpu);

    push16(cpu, dlg_get(cpu, DLG_H));
    push16(cpu, dlg_get(cpu, DLG_W));
    push16(cpu, dlg_get(cpu, DLG_Y));
    push16(cpu, dlg_get(cpu, DLG_X));
    call10(cpu, fn_12F32);
    drop_sp(cpu, 8);

    draw_title(cpu);
    draw_mark(cpu);

    mem_write16(cpu, cpu->ds, DG_PAINTING, 1);
    mem_write16(cpu, cpu->ds, 0x95F9,
        (uint16_t)(dlg_get(cpu, DLG_Y) + dlg_get(cpu, DLG_H) - 4));
    paint_controls(cpu);

    push16(cpu, 0);
    push16(cpu, 0);
    push16(cpu, MSG_DRAW);
    push16(cpu, 0xFFFF);
    call10(cpu, fn_127BB);
    drop_sp(cpu, 8);

    mem_write16(cpu, cpu->ds, DG_PAINTING, 0);
    call10(cpu, fn_0DC76);
    call10(cpu, fn_13780);
    call10(cpu, fn_13638);

    uint16_t mark = mem_read16(cpu, cpu->ds, 0xA2D2);
    uint16_t mark_seg = mem_read16(cpu, cpu->ds, 0xA2D4);
    if ((uint16_t)(mark | mark_seg) != 0) {
        push16(cpu, mark_seg);
        push16(cpu, mark);
        call10(cpu, fn_08D01);
        drop_sp(cpu, 4);
    }

    call10(cpu, fn_0C2EF);
    call10(cpu, fn_13898);
    call10(cpu, fn_0C15D);
    mem_write16(cpu, cpu->ds, DG_IN_DIALOG, 0);
    call10(cpu, fn_0C1F6);
    push16(cpu, 3);
    call10(cpu, fn_0B6CD);
    drop_sp(cpu, 2);
    call10(cpu, fn_06939);

    cpu->ax = mem_read16(cpu, cpu->ds, DG_RESULT);
    dialog_leave(cpu);
}

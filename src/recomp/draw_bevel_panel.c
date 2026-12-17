/*
 * draw_bevel_panel.c - cleaned body of fn_12D5F (linear 0x12D5F).
 *
 * Far, entry 10AE:227F. Callers: recomp_008.c:4856 (push cs / near call),
 * recomp_011.c:6751, recomp_012.c:1155 and :4569 (far calls), and the
 * dispatch table; the test compares everything.
 *
 * Arguments ([bp+6] onward): page, x, y, width, height. Draws a raised
 * panel on that page with the page-aware primitives:
 *
 *   fill_rect_on_page (fn_0FA1E)  (page, x, y, w, h, 0xF7)        face
 *   vline (fn_0F7E9)              (page, x+w-1, y, y+h-1, 0xF8)    right edge,
 *                                 (page, x+w-2, y, y+h-1, 0xF8)    two wide
 *   hline (fn_0F905)              (page, x, x+w-1, y+h-1, 0xF8)    bottom edge,
 *                                 (page, x, x+w-1, y+h-2, 0xF8)    two high
 *   vline                         (page, x,   y, y+h-1, 0xF6)      left edge
 *                                 (page, x+1, y, y+h-2, 0xF6)
 *   hline                         (page, x, x+w-1, y,   0xF6)      top edge
 *                                 (page, x, x+w-2, y+1, 0xF6)
 *
 * For page 2 the plane stride is set to 0x280 (640) first and to 0x140
 * (320) afterwards with fn_0B099 (set_plane_stride).
 *
 * The colour and page words are pushed with mov al, imm / push ax, so
 * their high byte is whatever AH held. The cleaned body pushes the same
 * words (the callees read only the low byte, but the stack bytes match).
 *
 * Widescreen: page 2 is drawn under stride 0x280 and the stride is then
 * forced to the literal 0x140, not to its previous value (same pattern as
 * fill_rect_on_page). Left unchanged.
 *
 * src/recomp/fn_12D5F_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_0B099, fn_0FA1E, fn_0F7E9 and fn_0F905 stubbed.
 *
 * The name draw_bevel_panel is inferred from behavior. fn_12D5F is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_12D5F(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_12D5F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_12D5F_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_12D5F_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp word ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_12D5F_000028;  /* jne 0x0028 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_12D5F_000028:;
//     cpu->al = (uint8_t)(0xF7);               /* mov al, 0xF7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF8);               /* mov al, 0xF8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF8);               /* mov al, 0xF8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF8);               /* mov al, 0xF8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF8);               /* mov al, 0xF8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF6);               /* mov al, 0xF6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF6);               /* mov al, 0xF6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF6);               /* mov al, 0xF6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF6);               /* mov al, 0xF6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp word ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_12D5F_000137;  /* jne 0x0137 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_12D5F_000137:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static uint16_t arg(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }

/* INC/DEC: ADD/SUB 1 with CF kept. */
static uint16_t step16(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

/* mov al, imm8 / push ax (AH kept). */
static void push_al(CPU *cpu, uint8_t v)
{
    cpu->al = v;
    push16(cpu, cpu->ax);
}

static void push_page(CPU *cpu)
{
    push_al(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 6)));
}

/* mov ax, base / add ax, [bp+arg] / then -1 (dec), -2 (add 0xFFFE) or 0. */
static void push_edge(CPU *cpu, uint16_t base, int argoff, int minus)
{
    cpu->ax = flags_add16(cpu, base, arg(cpu, argoff));
    if (minus == 1)
        cpu->ax = step16(cpu, cpu->ax, 0);
    else if (minus == 2)
        cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE);
    push16(cpu, cpu->ax);
}

/* mov ax, base / inc ax / push ax */
static void push_plus1(CPU *cpu, uint16_t base)
{
    cpu->ax = step16(cpu, base, 1);
    push16(cpu, cpu->ax);
}

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void set_stride(CPU *cpu, uint16_t width)
{
    cpu->ax = width;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B099, 2);
}

static int page_is_2(CPU *cpu)
{
    flags_cmp16(cpu, arg(cpu, 6), 2);
    return zf(cpu);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

enum { WIDTH = 0xC, HEIGHT = 0xE };

void draw_bevel_panel(CPU *cpu)
{
    uint16_t x, y;

    cpu->cs = SEG_10AE;
    RECOMP_ENTER("draw_bevel_panel");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = x = arg(cpu, 8);
    cpu->di = y = arg(cpu, 0xA);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    if (page_is_2(cpu))
        set_stride(cpu, WORLD_STRIDE);                    /* 640-wide page */

    /* Face. */
    push_al(cpu, 0xF7);
    push16(cpu, arg(cpu, HEIGHT));
    push16(cpu, arg(cpu, WIDTH));
    push16(cpu, y);
    push16(cpu, x);
    push_page(cpu);
    far_call(cpu, fn_0FA1E, 0xC);

    /* Right edge, two pixels wide (0xF8). */
    push_al(cpu, 0xF8);
    push_edge(cpu, y, HEIGHT, 1);
    push16(cpu, y);
    push_edge(cpu, x, WIDTH, 1);
    push_page(cpu);
    far_call(cpu, fn_0F7E9, 0xA);

    push_al(cpu, 0xF8);
    push_edge(cpu, y, HEIGHT, 1);
    push16(cpu, y);
    push_edge(cpu, x, WIDTH, 2);
    push_page(cpu);
    far_call(cpu, fn_0F7E9, 0xA);

    /* Bottom edge, two pixels high (0xF8). */
    push_al(cpu, 0xF8);
    push_edge(cpu, y, HEIGHT, 1);
    push_edge(cpu, x, WIDTH, 1);
    push16(cpu, x);
    push_page(cpu);
    far_call(cpu, fn_0F905, 0xA);

    push_al(cpu, 0xF8);
    push_edge(cpu, y, HEIGHT, 2);
    push_edge(cpu, x, WIDTH, 1);
    push16(cpu, x);
    push_page(cpu);
    far_call(cpu, fn_0F905, 0xA);

    /* Left edge (0xF6). */
    push_al(cpu, 0xF6);
    push_edge(cpu, y, HEIGHT, 1);
    push16(cpu, y);
    push16(cpu, x);
    push_page(cpu);
    far_call(cpu, fn_0F7E9, 0xA);

    push_al(cpu, 0xF6);
    push_edge(cpu, y, HEIGHT, 2);
    push16(cpu, y);
    push_plus1(cpu, x);
    push_page(cpu);
    far_call(cpu, fn_0F7E9, 0xA);

    /* Top edge (0xF6). */
    push_al(cpu, 0xF6);
    push16(cpu, y);
    push_edge(cpu, x, WIDTH, 1);
    push16(cpu, x);
    push_page(cpu);
    far_call(cpu, fn_0F905, 0xA);

    push_al(cpu, 0xF6);
    push_plus1(cpu, y);
    push_edge(cpu, x, WIDTH, 2);
    push16(cpu, x);
    push_page(cpu);
    far_call(cpu, fn_0F905, 0xA);

    if (page_is_2(cpu))
        set_stride(cpu, SCREEN_STRIDE);                    /* back to 320, not the old value */

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_12D5F(CPU *cpu) { draw_bevel_panel(cpu); }

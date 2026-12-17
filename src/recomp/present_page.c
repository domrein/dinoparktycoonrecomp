/*
 * present_page.c - cleaned body of fn_1005A (linear 0x1005A).
 *
 * Far, entry 0F0B:0FAA, one byte argument (page) at [bp+6]. 11 far call
 * sites (recomp_006.c, recomp_009.c, recomp_011.c) and the dispatch table;
 * the test compares everything.
 *
 * Shows a drawn page on screen, bracketed by fn_06A8D (before) and
 * restore_cursor_flip (fn_06B67, after):
 *
 * Mode X driver (ds:[0xA27E] != 0): window = dirty-map byte ds:[0x4292]
 * for page 0; for page 3 the byte is flipped (1 if it was 0, else 0),
 * stored back and used; 2 for page 2; the page number otherwise. Then far
 * ds:[0xA2A6](window, ds:[0xA26C]).
 *
 * Linear driver, through the copy slot far ds:[0xA2A2](src lo, src hi,
 * sx, sy, dx, dy, w, h, 0):
 *   page 2: the whole screen from ds:[0xA0BF]:[0xA0C1], 0,0 -> 0,0,
 *           SCREEN_W x SCREEN_H;
 *   page 3: every 16x16 tile of a TILE_COLS x TILE_ROWS grid whose byte in
 *           either dirty map (ds:0x91DB, ds:0x93E3, row-major, one byte per
 *           tile) is nonzero, from ds:[0xA0C3]:[0xA0C5], same x/y;
 *   other pages: nothing.
 *
 * The maps are not cleared here. The unreachable second "jmp 0x0111" at
 * offset 0x7E (right after another jmp) has no counterpart in the cleaned
 * body; it cannot run, so nothing observable changes.
 *
 * Widescreen: the full-screen copy uses the literal 0x140 x 0xC8 and the
 * dirty-tile grid is 0x14 x 0xD tiles of 16 px (320 / 16 and 200 / 16
 * rounded up). Named SCREEN_W / SCREEN_H / TILE_COLS / TILE_ROWS below,
 * values unchanged. The dirty maps' 20-byte row length is the same 20.
 *
 * src/recomp/fn_1005A_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_06A8D and fn_06B67 stubbed and the driver slots
 * recorded through dispatch_far.
 *
 * The name present_page is inferred from behavior. fn_1005A is a one-line
 * shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1005A(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_1005A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1005A_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1005A_000013:;
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A8D(cpu);                           /* call 0693:015D */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1005A_00006B;   /* je 0x006B */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1005A_00002D;  /* jne 0x002D */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_1005A_000057;                  /* jmp 0x0057 */
// L_fn_1005A_00002D:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp byte ss:[bp+0x6], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_1005A_000045;  /* jne 0x0045 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_1005A_000057;                  /* jmp 0x0057 */
// L_fn_1005A_000045:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1005A_000051;  /* jne 0x0051 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x2)); /* mov byte ss:[bp+-0x1], 0x2 */
//     goto L_fn_1005A_000057;                  /* jmp 0x0057 */
// L_fn_1005A_000051:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
// L_fn_1005A_000057:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA26C)); /* push word ds:[0xA26C] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2A6; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2A6] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1005A_000111;                  /* jmp 0x0111 */
// L_fn_1005A_00006B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_1005A_000080;   /* je 0x0080 */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_1005A_0000A2;   /* je 0x00A2 */
//     goto L_fn_1005A_000111;                  /* jmp 0x0111 */
//     goto L_fn_1005A_000111;                  /* jmp 0x0111 */
// L_fn_1005A_000080:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _o=0xA2A2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2A2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     goto L_fn_1005A_000111;                  /* jmp 0x0111 */
// L_fn_1005A_0000A2:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x4], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x91DB)); /* mov word ss:[bp+-0x6], 0x91DB */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x93E3)); /* mov word ss:[bp+-0xA], 0x93E3 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
//     goto L_fn_1005A_00010B;                  /* jmp 0x010B */
// L_fn_1005A_0000BE:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1005A_0000FF;                  /* jmp 0x00FF */
// L_fn_1005A_0000C4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1005A_0000D6;  /* jne 0x00D6 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1005A_0000F5;   /* je 0x00F5 */
// L_fn_1005A_0000D6:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _o=0xA2A2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2A2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
// L_fn_1005A_0000F5:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x10)); /* add si, 0x10 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1005A_0000FF:;
//     flags_cmp16(cpu, cpu->di, 0x14);         /* cmp di, 0x14 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1005A_0000C4;   /* jl 0x00C4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x10))); /* add word ss:[bp+-0xE], 0x10 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
// L_fn_1005A_00010B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0xD); /* cmp word ss:[bp+-0xC], 0xD */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1005A_0000BE;   /* jl 0x00BE */
// L_fn_1005A_000111:;
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06B67(cpu);                           /* call 0693:0237 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    SCREEN_W  = 0x140,  /* screen width 320: full-screen copy width (step 3: screen.h) */
    SCREEN_H  = 0xC8,   /* screen height 200: full-screen copy height (step 3: screen.h) */
    TILE      = 0x10,   /* dirty-tile size in pixels */
    TILE_COLS = 0x14,   /* 20 = SCREEN_W / 16: dirty-tile columns (and map row length) */
    TILE_ROWS = 0xD,    /* 13 = SCREEN_H / 16 rounded up: dirty-tile rows */

    MODE_X = 0xA27E, DIRTY_MAP = 0x4292,
    MAP0 = 0x91DB, MAP1 = 0x93E3,
    SLOT_SHOW = 0xA2A6, SLOT_COPY = 0xA2A2, SHOW_ARG = 0xA26C,
    FULL_SRC_LO = 0xA0BF, FULL_SRC_HI = 0xA0C1,
    TILE_SRC_LO = 0xA0C3, TILE_SRC_HI = 0xA0C5,
    STACK_LIMIT = 0x3DE4,

    PAGE = 0x6, WINDOW = -0x1,
    Y_LOCAL = -0xE, ROW = -0xC, MAP1_PTR = -0xA, MAP0_PTR = -0x6
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }
static uint8_t local8(CPU *cpu, int off) { return mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local8(CPU *cpu, int off, uint8_t v) { mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

/* INC: ADD 1 with CF kept. */
static uint16_t inc16(CPU *cpu, uint16_t v)
{
    int carry = cf(cpu);
    v = flags_add16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

static void call_slot(CPU *cpu, uint16_t slot, uint16_t drop)
{
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, g(cpu, (uint16_t)(slot + 2)), g(cpu, slot));
    cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static int page_is(CPU *cpu, uint8_t v)
{
    flags_cmp8(cpu, local8(cpu, PAGE), v);
    return zf(cpu);
}

/* les bx, [bp+ptr] / cmp byte es:[bx], 0: true when the tile is dirty. */
static int map_byte_set(CPU *cpu, int ptr)
{
    cpu->bx = local(cpu, ptr);
    cpu->es = local(cpu, ptr + 2);
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0);
    return !zf(cpu);
}

static void show_window(CPU *cpu)
{
    if (page_is(cpu, 0)) {
        cpu->al = mem_read8(cpu, cpu->ds, DIRTY_MAP);
        set_local8(cpu, WINDOW, cpu->al);
    } else if (page_is(cpu, 3)) {
        cpu->al = mem_read8(cpu, cpu->ds, DIRTY_MAP);
        cpu->ah = 0;
        cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg ax */
        cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16);     /* sbb ax, ax */
        cpu->ax = inc16(cpu, cpu->ax);                      /* inc ax */
        mem_write8(cpu, cpu->ds, DIRTY_MAP, cpu->al);
        set_local8(cpu, WINDOW, cpu->al);
    } else if (page_is(cpu, 2)) {
        set_local8(cpu, WINDOW, 2);
    } else {
        cpu->al = local8(cpu, PAGE);
        set_local8(cpu, WINDOW, cpu->al);
    }
    push16(cpu, g(cpu, SHOW_ARG));
    cpu->al = local8(cpu, WINDOW);
    cpu->ah = 0;
    push16(cpu, cpu->ax);
    call_slot(cpu, SLOT_SHOW, 0x4);
}

static void copy_full_screen(CPU *cpu)
{
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_H;                     /* copy height: screen height */
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_W;                     /* copy width: screen width */
    push16(cpu, cpu->ax);
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, g(cpu, FULL_SRC_HI));
    push16(cpu, g(cpu, FULL_SRC_LO));
    call_slot(cpu, SLOT_COPY, 0x12);
}

static void copy_dirty_tiles(CPU *cpu)
{
    set_local(cpu, Y_LOCAL, 0);
    set_local(cpu, MAP0_PTR + 2, cpu->ds);
    set_local(cpu, MAP0_PTR, MAP0);
    set_local(cpu, MAP1_PTR + 2, cpu->ds);
    set_local(cpu, MAP1_PTR, MAP1);
    set_local(cpu, ROW, 0);

    for (;;) {
        flags_cmp16(cpu, local(cpu, ROW), TILE_ROWS);       /* rows: screen height / 16 */
        if (!cc_l(cpu))
            break;
        flags_logic16(cpu, 0);              /* xor si, si */
        cpu->si = 0;                        /* x */
        flags_logic16(cpu, 0);              /* xor di, di */
        cpu->di = 0;                        /* column */
        for (;;) {
            flags_cmp16(cpu, cpu->di, TILE_COLS);           /* columns: screen width / 16 */
            if (!cc_l(cpu))
                break;
            if (map_byte_set(cpu, MAP0_PTR) || map_byte_set(cpu, MAP1_PTR)) {
                flags_logic16(cpu, 0);      /* xor ax, ax */
                cpu->ax = 0;
                push16(cpu, cpu->ax);
                cpu->ax = TILE;
                push16(cpu, cpu->ax);       /* h */
                push16(cpu, cpu->ax);       /* w */
                push16(cpu, local(cpu, Y_LOCAL));
                push16(cpu, cpu->si);
                push16(cpu, local(cpu, Y_LOCAL));
                push16(cpu, cpu->si);
                push16(cpu, g(cpu, TILE_SRC_HI));
                push16(cpu, g(cpu, TILE_SRC_LO));
                call_slot(cpu, SLOT_COPY, 0x12);
            }
            set_local(cpu, MAP0_PTR, inc16(cpu, local(cpu, MAP0_PTR)));
            set_local(cpu, MAP1_PTR, inc16(cpu, local(cpu, MAP1_PTR)));
            cpu->si = flags_add16(cpu, cpu->si, TILE);
            cpu->di = inc16(cpu, cpu->di);
        }
        set_local(cpu, Y_LOCAL, flags_add16(cpu, local(cpu, Y_LOCAL), TILE));
        set_local(cpu, ROW, inc16(cpu, local(cpu, ROW)));
    }
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void present_page(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("present_page");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xE);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        far_call(cpu, fn_031FF);

    far_call(cpu, fn_06A8D);

    flags_cmp16(cpu, g(cpu, MODE_X), 0);
    if (!zf(cpu)) {
        show_window(cpu);
    } else {
        cpu->al = local8(cpu, PAGE);
        cpu->ah = 0;
        flags_cmp16(cpu, cpu->ax, 2);
        if (zf(cpu)) {
            copy_full_screen(cpu);
        } else {
            flags_cmp16(cpu, cpu->ax, 3);
            if (zf(cpu))
                copy_dirty_tiles(cpu);
        }
    }

    far_call(cpu, fn_06B67);                /* restore_cursor_flip */
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_1005A(CPU *cpu) { present_page(cpu); }

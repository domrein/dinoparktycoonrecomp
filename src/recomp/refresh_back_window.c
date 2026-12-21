/*
 * refresh_back_window.c - cleaned body of fn_0C1F6 (linear 0x0C1F6).
 *
 * Far, no arguments. Entry 0B29:0906. Works on the Mode X window that is
 * not selected: w = 1 when ds:[0x4292] is 0, else 0 (neg / sbb / inc), kept
 * in the local [bp-0xA]. The plane stride is set to 0x280 (640, the world
 * width) on entry and back to 0x140 (320, the screen width) on exit.
 *
 * ds:[0x3D13 + 2w] is the scroll the window was last drawn at.
 * - Differs from DG_SCROLL: fn_0C2C3(w) (called as push cs / call near),
 *   then copy_wide_rect_to_screen (fn_10176) with
 *   (DG_SCROLL, 0, w, 0, 0, 0x140, 0xC8), i.e. the whole 320x200 screen
 *   from world x = DG_SCROLL; then ds:[0x3D13 + 2w] = DG_SCROLL.
 * - Same: for tile row y = 0 .. 0xC (13 rows of 16 px, 208 >= 200) and tile
 *   column x = DG_SCROLL >> 4 (sar) .. min(that + 0x15, 0x28) - 1 (21
 *   columns of 16 px cover 320 plus a partial tile; 0x28 = 40 columns is the
 *   640-wide world), far slot ds:[0x97DF] with (AX = w in AL, AH as left,
 *   x, y).
 *
 * 0x280, 0x140, 0xC8, 0x15, 0xD and 0x28 are all screen- or world-size
 * constants and are kept as in the image.
 *
 * The name refresh_back_window is inferred from behavior (no symbols or debug info).
 * fn_0C1F6 is a one-line shim.
 *
 * src/recomp/fn_0C1F6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C1F6(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C1F6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C1F6_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C1F6_000013:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3D13))); /* mov ax, word ds:[bx+0x3D13] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE)); /* cmp ax, word ds:[0x3DEE] */
//     if (cc_e(cpu)) goto L_fn_0C1F6_000070;   /* je 0x0070 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C2C3(cpu);                           /* call 0x00CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10176(cpu);                           /* call 0F0B:10C6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3D13), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x3D13], ax */
//     goto L_fn_0C1F6_0000BB;                  /* jmp 0x00BB */
// L_fn_0C1F6_000070:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x15)); /* add ax, 0x15 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xD)); /* mov word ss:[bp+-0x8], 0xD */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x28); /* cmp word ss:[bp+-0x6], 0x28 */
//     if (cc_ge(cpu)) goto L_fn_0C1F6_000092;  /* jge 0x0092 */
//     goto L_fn_0C1F6_000095;                  /* jmp 0x0095 */
// L_fn_0C1F6_000092:;
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
// L_fn_0C1F6_000095:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
//     goto L_fn_0C1F6_0000B6;                  /* jmp 0x00B6 */
// L_fn_0C1F6_00009D:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov si, word ss:[bp+-0x2] */
//     goto L_fn_0C1F6_0000B0;                  /* jmp 0x00B0 */
// L_fn_0C1F6_0000A2:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov al, byte ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0x97DF; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97DF] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0C1F6_0000B0:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp si, word ss:[bp+-0x6] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0C1F6_0000A2;   /* jl 0x00A2 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0C1F6_0000B6:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp di, word ss:[bp+-0x8] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0C1F6_00009D;   /* jl 0x009D */
// L_fn_0C1F6_0000BB:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

#define DG_WINDOW_SEL    0x4292   /* byte: the window shown */
#define DG_WINDOW_SCROLL 0x3D13   /* word[2]: scroll each window was drawn at */
#define DG_TILE_SLOT     0x97DF   /* far slot: per-tile update (window, x, y) */

#define SCREEN_WIDTH     SCREEN_W /* 320 */
#define SCREEN_HEIGHT    SCREEN_H /* 200 */
#define TILE_ROWS_SHOWN  SCREEN_TILE_ROWS /* 13 = ceil(200 / 16) */

static void call_set_plane_stride(CPU *cpu, uint16_t stride)
{
    cpu->ax = stride;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0B29);
    push16(cpu, 0xFFFF);
    fn_0B099(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);
}

/* sar r16, cl with the lift's flags (CF, OF cleared, then SF/ZF/PF of the
 * result); a count of 0 leaves value and flags alone. */
static uint16_t sar16_cl(CPU *cpu, uint16_t value, uint8_t count)
{
    int16_t v = (int16_t)value;
    uint8_t c = count & 0x1F;
    if (c) {
        uint8_t sh = (c >= 16) ? 15 : c;
        int16_t r = (int16_t)(v >> sh);
        int cf = (c >= 16) ? (v < 0) : ((v >> (sh - 1)) & 1);
        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (cf ? FLAG_CF : 0));
        flags_shift16(cpu, (uint16_t)r);
        value = (uint16_t)r;
    }
    return value;
}

static uint16_t local16(CPU *cpu, uint16_t neg)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg));
}

static void set_local16(CPU *cpu, uint16_t neg, uint16_t v)
{
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v);
}

void refresh_back_window(CPU *cpu)
{
    uint16_t sv;

    cpu->cs = SEG_0B29;
    RECOMP_ENTER("refresh_back_window");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xA);   /* locals: see below */
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_0B29);

    /* [bp-0xA] = the window not shown. */
    cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
    cpu->ah = 0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);                 /* neg */
    cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
    cpu->ax = inc16(cpu, cpu->ax);
    set_local16(cpu, 0xA, cpu->ax);
#ifdef DINO_DYNAMIC_VGA
    wide_wings_sync_scroll((int16_t)mem_read16(cpu, cpu->ds, DG_SCROLL));
    if (wide_wings_active())
        wide_wings_reset_page((int)local16(cpu, 0xA));
#endif

    call_set_plane_stride(cpu, WORLD_STRIDE);

    cpu->bx = shl16(cpu, local16(cpu, 0xA), 1);
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_WINDOW_SCROLL));
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_SCROLL));
    if (cpu->ax != mem_read16(cpu, cpu->ds, DG_SCROLL)) {
        /* Drawn at another scroll: redraw the whole screen from the world. */
        push16(cpu, local16(cpu, 0xA));
        push16(cpu, SEG_0B29);                  /* push cs / call near */
        push16(cpu, 0xFFFF);
        fn_0C2C3(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 2);
        cpu->ax = SCREEN_HEIGHT;
        push16(cpu, cpu->ax);
        cpu->ax = SCREEN_WIDTH;
        push16(cpu, cpu->ax);
        cpu->ax = 0;
        flags_logic16(cpu, 0);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, local16(cpu, 0xA));
        push16(cpu, cpu->ax);
        push16(cpu, mem_read16(cpu, cpu->ds, DG_SCROLL));
        push16(cpu, SEG_0B29);
        push16(cpu, 0xFFFF);
        fn_10176(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 0xE);
        cpu->bx = shl16(cpu, local16(cpu, 0xA), 1);
        cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL);
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_WINDOW_SCROLL), cpu->ax);
    } else {
        /* Same scroll: per-tile pass over the visible tiles.
         * [bp-2] first column, [bp-4] first row, [bp-6] column end,
         * [bp-8] row end. */
        cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL);
        cpu->cl = 4;
        cpu->ax = sar16_cl(cpu, cpu->ax, cpu->cl);
        set_local16(cpu, 0x2, cpu->ax);
        set_local16(cpu, 0x4, 0);
        cpu->ax = flags_add16(cpu, cpu->ax, TILE_COLS_SHOWN);
        set_local16(cpu, 0x6, cpu->ax);
        set_local16(cpu, 0x8, TILE_ROWS_SHOWN);
        flags_cmp16(cpu, local16(cpu, 0x6), WORLD_TILE_COLS);
        if (cc_ge(cpu))
            cpu->ax = WORLD_TILE_COLS;
        set_local16(cpu, 0x6, cpu->ax);

        cpu->di = local16(cpu, 0x4);
        for (;;) {
            flags_cmp16(cpu, cpu->di, local16(cpu, 0x8));
            RECOMP_TICK(cpu);
            if (!cc_l(cpu))
                break;
            cpu->si = local16(cpu, 0x2);
            for (;;) {
                flags_cmp16(cpu, cpu->si, local16(cpu, 0x6));
                RECOMP_TICK(cpu);
                if (!cc_l(cpu))
                    break;
                push16(cpu, cpu->di);
                push16(cpu, cpu->si);
                cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA));
                push16(cpu, cpu->ax);           /* AH is whatever AX held */
                push16(cpu, cpu->cs);
                push16(cpu, 0xFFFF);
                sv = mem_read16(cpu, cpu->ds, DG_TILE_SLOT + 2);
                dispatch_far(cpu, sv, mem_read16(cpu, cpu->ds, DG_TILE_SLOT));
                cpu->sp = flags_add16(cpu, cpu->sp, 6);
                cpu->si = inc16(cpu, cpu->si);
            }
            cpu->di = inc16(cpu, cpu->di);
        }
    }

    call_set_plane_stride(cpu, SCREEN_STRIDE);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0C1F6(CPU *cpu) { refresh_back_window(cpu); }

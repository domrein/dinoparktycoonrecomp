/*
 * redraw_dirty_tile.c - cleaned body of fn_17D62 (linear 0x17D62).
 *
 * Far. Entry 13C5:4112 (linear 0x17D62). Arguments: map byte [bp+6] (low
 * byte of the word), column [bp+8], row [bp+0xA].
 *
 * The dirty flag is the byte at ds:0x91DB + map*0x208 + row*0x28 + column
 * (two 40x13 maps, see GLOBALS.md "dirty tiles"; the products are IMUL,
 * 16-bit). If it is 0 nothing is drawn. Otherwise it is cleared and the
 * 16x16 tile is copied from the 640-wide buffer to the screen with
 * copy_wide_rect_to_screen (fn_10176): source x = column*16, source y =
 * row*16, map, screen x = column*16 - DG_SCROLL, screen y = row*16,
 * width 16, height 16. A tile left of the viewport is clipped (source x
 * moves right, screen x 0); a tile crossing x 0x140 gets width 0x140 - x.
 * The pointer is kept in the locals [bp-4]/[bp-2] and reloaded with les
 * bx, so ES ends as DS on the no-draw path.
 *
 * Returns AL = 0 (AH, BX, CX, DX as the path leaves them). Flags: from
 * cmp byte es:[bx], 0 on the no-draw path, from add sp, 0xE after the
 * copy.
 *
 * Widescreen: 0x140 is the viewport right edge (VIEWPORT_W); DG_SCROLL
 * is the park scroll; 16 is the tile size. Unchanged.
 *
 * The name redraw_dirty_tile is inferred from behavior (no symbols or debug info).
 * fn_17D62 is a one-line shim.
 *
 * src/recomp/fn_17D62_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17D62(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17D62");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17D62_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17D62_000013:;
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x208);             /* mov dx, 0x208 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->dx = (uint16_t)(0x28);              /* mov dx, 0x28 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)))); /* add dx, word ss:[bp+0x8] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x91DB)); /* add dx, 0x91DB */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17D62_0000A3;   /* je 0x00A3 */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_17D62_000075;  /* jge 0x0075 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_17D62_000075:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* add ax, word ss:[bp+-0xA] */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_l(cpu)) goto L_fn_17D62_000087;   /* jl 0x0087 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
// L_fn_17D62_000087:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10176(cpu);                           /* call 0F0B:10C6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
// L_fn_17D62_0000A3:;
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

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

/* Viewport right edge in pixels. Widescreen: unchanged. */
#define VIEWPORT_W SCREEN_W

static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

void redraw_dirty_tile(CPU *cpu)
{
    uint16_t map, map_off;
    int16_t screen_x;

    cpu->cs = SEG_13C5;
    RECOMP_ENTER("redraw_dirty_tile");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xC);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_13C5);

    set_local(cpu, -0xC, 0x10);                 /* height */
    set_local(cpu, -0xA, 0x10);                 /* width */

    /* Dirty flag address: 0x91DB + map * 0x208 + row * 0x28 + column. */
    map = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    map_off = (uint16_t)(map * 0x208);
    push16(cpu, map_off);                       /* the lift parks it on the stack */
    {
        int32_t p = (int32_t)(int16_t)local(cpu, 0xA) * 0x28;
        cpu->ax = (uint16_t)p;
    }
    cpu->dx = pop16(cpu);
    cpu->dx = (uint16_t)(cpu->dx + cpu->ax + local(cpu, 8) + 0x91DB);
    set_local(cpu, -2, cpu->ds);
    set_local(cpu, -4, cpu->dx);
    cpu->bx = local(cpu, -4);
    cpu->es = local(cpu, -2);

    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0);
    if (mem_read8(cpu, cpu->es, cpu->bx) != 0) {
        mem_write8(cpu, cpu->es, cpu->bx, 0);
        cpu->cl = 4;
        set_local(cpu, -6, (uint16_t)(local(cpu, 0xA) << 4));      /* source y = row * 16 */
        cpu->di = (uint16_t)(local(cpu, 8) << 4);                  /* source x = column * 16 */
        cpu->si = (uint16_t)(cpu->di - mem_read16(cpu, cpu->ds, DG_SCROLL));   /* screen x */
        set_local(cpu, -8, local(cpu, -6));                         /* screen y */
        screen_x = (int16_t)cpu->si;
        if (screen_x < 0) {                     /* clip on the left */
            cpu->di = (uint16_t)(cpu->di - cpu->si);
            cpu->si = 0;
        }
        cpu->ax = (uint16_t)(cpu->si + local(cpu, -0xA));
        if (!((int16_t)cpu->ax < (int16_t)VIEWPORT_W)) {           /* clip on the right */
            cpu->ax = (uint16_t)(VIEWPORT_W - cpu->si);
#ifdef DINO_DYNAMIC_VGA
            if ((int16_t)cpu->ax <= 0)
                goto done;
#endif
            set_local(cpu, -0xA, cpu->ax);
        }

        /* copy_wide_rect_to_screen(src_x, src_y, map, x, y, w, h) */
        push16(cpu, local(cpu, -0xC));
        push16(cpu, local(cpu, -0xA));
        push16(cpu, local(cpu, -8));
        push16(cpu, cpu->si);
        cpu->ax = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
        push16(cpu, cpu->ax);
        push16(cpu, local(cpu, -6));
        push16(cpu, cpu->di);
        push16(cpu, SEG_13C5);
        push16(cpu, 0xFFFF);
        fn_10176(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 0xE);
    }

#ifdef DINO_DYNAMIC_VGA
done:
#endif
    cpu->al = 0;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_17D62(CPU *cpu) { redraw_dirty_tile(cpu); }

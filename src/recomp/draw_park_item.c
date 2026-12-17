/*
 * draw_park_item.c - cleaned body of fn_0BDD6 (linear 0x0BDD6).
 *
 * Far, entry 0B29:0B46. Callers: fn_0BF31 (twice) and fn_0C029.
 *
 * Arguments: [bp+6] map select (byte), [bp+8] item id, [bp+0xA] x (SI),
 * [bp+0xC] y (DI), [bp+0xE] mode. Locals: [bp-2] item index, [bp-4]
 * picture.
 *
 * index = fn_0BBB0(id); picture = ds:[0x913B + index * 10], + 1 when the
 * mode is 2. fn_0DC3F(ds:[0x9AAB]) runs first and fn_0DC76 last. The
 * picture is drawn on screen with fn_10224(picture, 0, x - ds:[0x3DEE], y,
 * 0) when ds:[0x429E] is nonzero or the map select is 0; otherwise into the
 * map with fn_0C392(picture, select, x, y, 0). In mode 0 the stride is set
 * to 0x140 and picture 0x20 is drawn the same way on top. The push cs /
 * call near pairs are far calls within segment 0B29 (written far_call).
 *
 * The name draw_park_item is inferred from behavior (no symbols or debug info).
 * fn_0BDD6 is a one-line shim.
 *
 * src/recomp/fn_0BDD6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BDD6(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BDD6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BDD6_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BDD6_000019:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BBB0(cpu);                           /* call 0xFDDA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6EC5))); /* mov ax, word ds:[bx+-0x6EC5] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x2); /* cmp word ss:[bp+0xE], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0BDD6_000049;  /* jne 0x0049 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_0BDD6_000049:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0); /* cmp word ds:[0x429E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0BDD6_000056;  /* jne 0x0056 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0BDD6_000071;  /* jne 0x0071 */
// L_fn_0BDD6_000056:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_0BDD6_000085;                  /* jmp 0x0085 */
// L_fn_0BDD6_000071:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x05BC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_0BDD6_000085:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x0); /* cmp word ss:[bp+0xE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0BDD6_0000D5;  /* jne 0x00D5 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0); /* cmp word ds:[0x429E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0BDD6_0000A4;  /* jne 0x00A4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0BDD6_0000C0;  /* jne 0x00C0 */
// L_fn_0BDD6_0000A4:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_0BDD6_0000D5;                  /* jmp 0x00D5 */
// L_fn_0BDD6_0000C0:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x05BC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_0BDD6_0000D5:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Draw picture p at (SI, DI): on screen (x - scroll) or into map [bp+6]. */
static void draw_picture(CPU *cpu, int use_ax_picture, uint16_t picture_word)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0);
    int to_screen = !cc_e(cpu);
    if (!to_screen) {
        flags_cmp16(cpu, bp16(cpu, 0x6), 0x0);
        to_screen = cc_e(cpu);
    }
    cpu->ax = logic16(cpu, 0);                     /* xor ax, ax */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->di);
    if (to_screen) {
        cpu->ax = cpu->si;
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE));
        push16(cpu, cpu->ax);
        cpu->ax = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        if (use_ax_picture) { cpu->ax = picture_word; push16(cpu, cpu->ax); }
        else push16(cpu, picture_word);
        far_call(cpu, SEG_0B29, fn_10224);
    } else {
        push16(cpu, cpu->si);
        cpu->al = bp8(cpu, 0x6);
        push16(cpu, cpu->ax);
        if (use_ax_picture) { cpu->ax = picture_word; push16(cpu, cpu->ax); }
        else push16(cpu, picture_word);
        far_call(cpu, SEG_0B29, fn_0C392);
    }
    pop_args(cpu, 0xA);
}

void draw_park_item(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("draw_park_item");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, 0xA);                 /* x */
    cpu->di = bp16(cpu, 0xC);                 /* y */
    stack_check(cpu, SEG_0B29);

    push16(cpu, bp16(cpu, 0x8));
    far_call(cpu, SEG_0B29, fn_0BBB0);        /* item id -> index */
    pop_args(cpu, 0x2);
    set_bp16(cpu, -0x2, cpu->ax);
    cpu->dx = 0xA;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x913B));
    set_bp16(cpu, -0x4, cpu->ax);             /* picture */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB));
    far_call(cpu, SEG_0B29, fn_0DC3F);
    pop_args(cpu, 0x2);
    flags_cmp16(cpu, bp16(cpu, 0xE), 0x2);
    if (cc_e(cpu))
        set_bp16(cpu, -0x4, inc16(cpu, bp16(cpu, -0x4)));   /* mode 2: next picture */

    draw_picture(cpu, 0, bp16(cpu, -0x4));

    flags_cmp16(cpu, bp16(cpu, 0xE), 0x0);
    if (cc_e(cpu)) {                          /* mode 0: overlay picture 0x20 */
        cpu->ax = SCREEN_W;                             /* screen: SCREEN_W 320 stride */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_0B29, fn_0B099);    /* set_plane_stride */
        pop_args(cpu, 0x2);
        draw_picture(cpu, 1, 0x20);
    }
    far_call(cpu, SEG_0B29, fn_0DC76);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0BDD6(CPU *cpu) { draw_park_item(cpu); }

/*
 * save_under_cursor.c - cleaned body of fn_06939 (linear 0x06939).
 *
 * Far, entry 0693:0009, no arguments. 15 far call sites (recomp_006.c,
 * recomp_008.c, recomp_009.c, recomp_010.c, recomp_012.c, dialog.c), one
 * push cs / near call in recomp_004.c, and the dispatch table; the test
 * compares everything.
 *
 * The counterpart of restore_cursor (fn_06A12). If DG_CURSOR_SAVED is
 * already set it returns. Otherwise:
 *
 *   y = mouse y ds:[0x7BBC] - hotspot y ds:[0x7BC0], h = DG_CURSOR_H;
 *   if y + h > SCREEN_H (signed): h = SCREEN_H - y     (bottom clip, 200)
 *   settings_paint_under_cursor()   (host hook already in the lifted code)
 *   ds:[0x7B88] = 0xFC80, ds:[0x7B86] = 0xFDE8
 *   x = mouse x ds:[0x7BBA] - hotspot x ds:[0x7BBE], w = byte ds:[0x7BC2];
 *   if x + w >= ds:[0x7BCC] (pointer rect right, signed): w = [0x7BCC] - x
 *   if x < 0: x = 0     (w is not adjusted)
 *   Mode X (ds:[0xA27E] != 0): far ds:[0xA2C6](map, x, y, w + 3, h, [0x7B88])
 *   linear: far ds:[0xA250](x, y, w, h, [0x428E], [0x4290])
 *   DG_CURSOR_X/Y/W = x, y, w; fn_072B0(0); DG_CURSOR_SAVED = 1.
 *
 * The height clip is computed before the saved test, as in the original.
 * The host hook settings_paint_under_cursor (settings.c) was added to the
 * lifted body by an earlier host change; it stays at the same point.
 *
 * Widescreen: the bottom clip uses the literal screen height 0xC8 (named
 * SCREEN_H below, value unchanged). The right clip comes from ds:[0x7BCC],
 * the pointer rectangle fn_0765B stores, not from a literal.
 *
 * The lifted body runs past its retf into restore_cursor (fn_06A12), a
 * separate dispatch entry already cleaned; it stays separate (playbook
 * section 4, case b).
 *
 * src/recomp/fn_06939_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_072B0, settings_paint_under_cursor and dispatch_far
 * (the two driver slots) stubbed or recorded.
 *
 * The name save_under_cursor is inferred from behavior. fn_06939 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_06939(CPU *cpu)
// {
//     cpu->cs = SEG_0693;
//     RECOMP_ENTER("fn_06939");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06939_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06939_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06939_000039;  /* jle 0x0039 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_06939_000039:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06939_000043;   /* je 0x0043 */
//     goto L_fn_06939_0000D3;                  /* jmp 0x00D3 */
// L_fn_06939_000043:;
//     /* Capture the hamburger with the background, so a later restore
//      * puts the plaque back instead of the park that was under it. */
//     { extern void settings_paint_under_cursor(CPU *cpu);
//       settings_paint_under_cursor(cpu); }
//     mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(0xFC80)); /* mov word ds:[0x7B88], 0xFC80 */
//     mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(0xFDE8)); /* mov word ds:[0x7B86], 0xFDE8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
//     if (cc_l(cpu)) goto L_fn_06939_000070;   /* jl 0x0070 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_06939_000070:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_06939_000076;  /* jge 0x0076 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_06939_000076:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06939_00009D;   /* je 0x009D */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_06939_0000B4;                  /* jmp 0x00B4 */
// L_fn_06939_00009D:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _o=0xA250; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA250] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_06939_0000B4:;
//     mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->si)); /* mov word ds:[0xA9], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
//     mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->di)); /* mov word ds:[0xAD], di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_072B0(cpu);                           /* call 0x0977 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x1)); /* mov word ds:[0xAF], 0x1 */
// L_fn_06939_0000D3:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06939_0000E5;   /* ja 0x00E5 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06939_0000E5:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06939_0000FF;  /* jle 0x00FF */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_06939_0000FF:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06939_000152;   /* je 0x0152 */
//     mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x0)); /* mov word ds:[0xAF], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06939_000136;   /* je 0x0136 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_06939_000136:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_06939_000152:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

extern void settings_paint_under_cursor(CPU *cpu);

enum {

    MOUSE_X = 0x7BBA, MOUSE_Y = 0x7BBC,
    HOT_X = 0x7BBE, HOT_Y = 0x7BC0,
    CURSOR_W_BYTE = 0x7BC2, PTR_RIGHT = 0x7BCC,
    BLIT_ARG = 0x7B88, BLIT_ARG2 = 0x7B86,
    MODE_X = 0xA27E, DIRTY_MAP = 0x4292,
    LIN_BUF_LO = 0x428E, LIN_BUF_HI = 0x4290,
    SLOT_MODEX_SAVE = 0xA2C6, SLOT_LINEAR_SAVE = 0xA250,
    STACK_LIMIT = 0x3DE4,
    Y_LOCAL = -0x4, H_LOCAL = -0x2
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

static void call_slot(CPU *cpu, uint16_t slot)
{
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, g(cpu, (uint16_t)(slot + 2)), g(cpu, slot));
    cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void save_under_cursor(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("save_under_cursor");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0693);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    /* y and height, clipped at the bottom of the screen */
    cpu->ax = flags_sub16(cpu, g(cpu, MOUSE_Y), g(cpu, HOT_Y));
    set_local(cpu, Y_LOCAL, cpu->ax);
    cpu->al = mem_read8(cpu, cpu->ds, DG_CURSOR_H);
    cpu->ah = 0;
    set_local(cpu, H_LOCAL, cpu->ax);
    cpu->ax = flags_add16(cpu, local(cpu, Y_LOCAL), local(cpu, H_LOCAL));
    flags_cmp16(cpu, cpu->ax, SCREEN_H);                /* bottom edge: screen height */
    if (!cc_le(cpu)) {
        cpu->ax = flags_sub16(cpu, SCREEN_H, local(cpu, Y_LOCAL));
        set_local(cpu, H_LOCAL, cpu->ax);
    }

    flags_cmp16(cpu, g(cpu, DG_CURSOR_SAVED), 0);
    if (zf(cpu)) {
        settings_paint_under_cursor(cpu);
        mem_write16(cpu, cpu->ds, BLIT_ARG, 0xFC80);
        mem_write16(cpu, cpu->ds, BLIT_ARG2, 0xFDE8);

        /* x and width, clipped at the pointer rectangle's right edge */
        cpu->ax = flags_sub16(cpu, g(cpu, MOUSE_X), g(cpu, HOT_X));
        cpu->si = cpu->ax;
        cpu->al = mem_read8(cpu, cpu->ds, CURSOR_W_BYTE);
        cpu->ah = 0;
        cpu->di = cpu->ax;
        cpu->ax = flags_add16(cpu, cpu->si, cpu->di);
        flags_cmp16(cpu, cpu->ax, g(cpu, PTR_RIGHT));
#ifdef DINO_DYNAMIC_VGA
        if (!wide_wings_active())
#endif
        {
            if (!cc_l(cpu)) {
                cpu->ax = flags_sub16(cpu, g(cpu, PTR_RIGHT), cpu->si);
                cpu->di = cpu->ax;
            }
            flags_logic16(cpu, cpu->si);                    /* or si, si */
            if (!cc_ge(cpu)) {
                flags_logic16(cpu, 0);                      /* xor si, si */
                cpu->si = 0;
            }
        }

        {
            uint16_t blit_x = cpu->si, blit_w = cpu->di;
            int do_blit = 1;
#ifdef DINO_DYNAMIC_VGA
            do_blit = wide_wings_clip_guest_rect(&blit_x, &blit_w);
#endif
            if (do_blit) {
                flags_cmp16(cpu, g(cpu, MODE_X), 0);
                if (!zf(cpu)) {
                    push16(cpu, g(cpu, BLIT_ARG));
                    push16(cpu, local(cpu, H_LOCAL));
                    cpu->ax = flags_add16(cpu, blit_w, 0x3);
                    push16(cpu, cpu->ax);
                    push16(cpu, local(cpu, Y_LOCAL));
                    push16(cpu, blit_x);
                    cpu->al = mem_read8(cpu, cpu->ds, DIRTY_MAP);
                    cpu->ah = 0;
                    push16(cpu, cpu->ax);
                    call_slot(cpu, SLOT_MODEX_SAVE);
                } else {
                    push16(cpu, g(cpu, LIN_BUF_HI));
                    push16(cpu, g(cpu, LIN_BUF_LO));
                    push16(cpu, local(cpu, H_LOCAL));
                    push16(cpu, blit_w);
                    push16(cpu, local(cpu, Y_LOCAL));
                    push16(cpu, blit_x);
                    call_slot(cpu, SLOT_LINEAR_SAVE);
                }
            }
        }

        mem_write16(cpu, cpu->ds, DG_CURSOR_X, cpu->si);
        cpu->ax = local(cpu, Y_LOCAL);
        mem_write16(cpu, cpu->ds, DG_CURSOR_Y, cpu->ax);
        mem_write16(cpu, cpu->ds, DG_CURSOR_W, cpu->di);
        flags_logic16(cpu, 0);                          /* xor ax, ax */
        cpu->ax = 0;
        push16(cpu, cpu->ax);
        push16(cpu, SEG_0693);                          /* push cs + near call */
        push16(cpu, 0xFFFF);
        fn_072B0(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 0x2);
        mem_write16(cpu, cpu->ds, DG_CURSOR_SAVED, 1);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_06939(CPU *cpu) { save_under_cursor(cpu); }

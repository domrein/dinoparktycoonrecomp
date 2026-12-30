/*
 * restore_cursor_flip.c - cleaned body of fn_06B67 (linear 0x06B67).
 *
 * Far. Entry 0693:05D7 area (linear 0x06B67); called by fn_1005A.
 *
 * Height = DG_CURSOR_H (byte), cut to 0xC8 - DG_CURSOR_Y when
 * DG_CURSOR_Y + height is signed-greater than 0xC8 (200, the screen height;
 * kept as in the image). When a cursor background is saved (DG_CURSOR_SAVED,
 * not cleared here):
 * - with the Mode X driver (ds:[0xA27E]): slot ds:[0xA2C2] with window
 *   (ds:[0x4292] == 0), x, y, width + 3, height and ds:[0x7B88]; then
 *   ds:[0x7B86] and ds:[0x7B88] are swapped (two saved backgrounds,
 *   alternated);
 * - without it, and only when ds:[0x4295] is 0: slot ds:[0xA244] with x, y,
 *   width, height, the buffer ds:[0x428E]:[0x4290] and the destination
 *   ds:[0xA0C3]:[0xA0C5].
 * Then the pending rectangle ds:[0xB1/0xB3/0xB5] becomes the saved one
 * (0xA9/0xAB/0xAD), ds:[0xB7] = ds:[0x4295], and ds:[0x4295] becomes 1 when
 * ds:[0x5913]:[0x5915] is non-null, fn_07A43 returns non-zero and ds:[0x5911]
 * is non-zero; otherwise 0. With nothing saved it returns after the height
 * computation.
 *
 * The name restore_cursor_flip is inferred from behavior (no symbols or debug info).
 * fn_06B67 is a one-line shim.
 *
 * src/recomp/fn_06B67_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_06B67(CPU *cpu)
// {
//     cpu->cs = SEG_0693;
//     RECOMP_ENTER("fn_06B67");
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06B67_00000D;   /* ja 0x000D */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06B67_00000D:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06B67_000027;  /* jle 0x0027 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_06B67_000027:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06B67_000031;  /* jne 0x0031 */
//     goto L_fn_06B67_0000D9;                  /* jmp 0x00D9 */
// L_fn_06B67_000031:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06B67_00006E;   /* je 0x006E */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B88)); /* mov si, word ds:[0x7B88] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B86)); /* mov ax, word ds:[0x7B86] */
//     mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B88], ax */
//     mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(cpu->si)); /* mov word ds:[0x7B86], si */
//     goto L_fn_06B67_000099;                  /* jmp 0x0099 */
// L_fn_06B67_00006E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06B67_000099;  /* jne 0x0099 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     { uint16_t _o=0xA244; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA244] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
// L_fn_06B67_000099:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
//     mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
//     mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
//     mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4295)); /* mov ax, word ds:[0x4295] */
//     mem_write16(cpu, cpu->ds, 0xB7, (uint16_t)(cpu->ax)); /* mov word ds:[0xB7], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
//     if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_07A43(cpu);                           /* call 0x0EDC */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5911), 0x0); /* cmp word ds:[0x5911], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
//     mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x1)); /* mov word ds:[0x4295], 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_06B67_0000D3:;
//     mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
// L_fn_06B67_0000D9:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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

#define DG_CURSOR_H      0x7BC3   /* byte */
#define DG_MODEX_DRIVER  0xA27E
#define DG_WINDOW_SEL    0x4292   /* byte */
#define DG_CURSOR_HELD   0x4295
#define SCREEN_HEIGHT    SCREEN_H /* 200 */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void call_slot(CPU *cpu, uint16_t slot)
{
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, dsw(cpu, (uint16_t)(slot + 2)), dsw(cpu, slot));
}

static void finish(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void restore_cursor_flip(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("restore_cursor_flip");
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_0693);

    /* Height, cut at the bottom of the screen. */
    cpu->al = mem_read8(cpu, cpu->ds, DG_CURSOR_H);
    cpu->ah = 0;
    cpu->di = cpu->ax;
    cpu->ax = flags_add16(cpu, dsw(cpu, DG_CURSOR_Y), cpu->di);
    flags_cmp16(cpu, cpu->ax, SCREEN_HEIGHT);
    if (!cc_le(cpu)) {
        cpu->ax = flags_sub16(cpu, SCREEN_HEIGHT, dsw(cpu, DG_CURSOR_Y));
        cpu->di = cpu->ax;
    }

    flags_cmp16(cpu, dsw(cpu, DG_CURSOR_SAVED), 0);
    if (dsw(cpu, DG_CURSOR_SAVED) == 0) {
        finish(cpu);
        return;
    }

    flags_cmp16(cpu, dsw(cpu, DG_MODEX_DRIVER), 0);
    if (dsw(cpu, DG_MODEX_DRIVER) != 0) {
        uint16_t blit_x = dsw(cpu, DG_CURSOR_X);
        uint16_t blit_w = dsw(cpu, DG_CURSOR_W);
        int do_blit = 1;
#ifdef DINO_DYNAMIC_VGA
        do_blit = wide_wings_clip_guest_rect(&blit_x, &blit_w);
#endif
        if (do_blit) {
            push16(cpu, dsw(cpu, 0x7B88));
            push16(cpu, cpu->di);
            cpu->ax = flags_add16(cpu, blit_w, 3);
            push16(cpu, cpu->ax);
            push16(cpu, dsw(cpu, DG_CURSOR_Y));
            push16(cpu, blit_x);
            cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
            cpu->ah = 0;
            cpu->ax = flags_sub16(cpu, 0, cpu->ax);                 /* neg */
            cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
            cpu->ax = inc16(cpu, cpu->ax);                          /* the other window */
            push16(cpu, cpu->ax);
            call_slot(cpu, 0xA2C2);
            cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
        }
        /* Swap the two saved backgrounds. */
        cpu->si = dsw(cpu, 0x7B88);
        cpu->ax = dsw(cpu, 0x7B86);
        mem_write16(cpu, cpu->ds, 0x7B88, cpu->ax);
        mem_write16(cpu, cpu->ds, 0x7B86, cpu->si);
    } else {
        flags_cmp16(cpu, dsw(cpu, DG_CURSOR_HELD), 0);
        if (dsw(cpu, DG_CURSOR_HELD) == 0) {
            uint16_t blit_x = dsw(cpu, DG_CURSOR_X);
            uint16_t blit_w = dsw(cpu, DG_CURSOR_W);
            int do_blit = 1;
#ifdef DINO_DYNAMIC_VGA
            do_blit = wide_wings_clip_guest_rect(&blit_x, &blit_w);
#endif
            if (do_blit) {
                push16(cpu, dsw(cpu, 0xA0C5));
                push16(cpu, dsw(cpu, 0xA0C3));
                push16(cpu, dsw(cpu, 0x4290));
                push16(cpu, dsw(cpu, 0x428E));
                push16(cpu, cpu->di);
                push16(cpu, blit_w);
                push16(cpu, dsw(cpu, DG_CURSOR_Y));
                push16(cpu, blit_x);
                call_slot(cpu, 0xA244);
                cpu->sp = flags_add16(cpu, cpu->sp, 0x10);
            }
        }
    }

    /* The pending rectangle becomes the saved one. */
    cpu->ax = dsw(cpu, 0xB1);
    mem_write16(cpu, cpu->ds, DG_CURSOR_X, cpu->ax);
    cpu->ax = dsw(cpu, 0xB3);
    mem_write16(cpu, cpu->ds, DG_CURSOR_Y, cpu->ax);
    cpu->ax = dsw(cpu, 0xB5);
    mem_write16(cpu, cpu->ds, DG_CURSOR_W, cpu->ax);
    cpu->ax = dsw(cpu, DG_CURSOR_HELD);
    mem_write16(cpu, cpu->ds, 0xB7, cpu->ax);

    cpu->ax = or16(cpu, dsw(cpu, 0x5913), dsw(cpu, 0x5915));
    if (cpu->ax != 0) {
        push16(cpu, SEG_0693);
        push16(cpu, 0xFFFF);
        fn_07A43(cpu);
        flags_logic16(cpu, cpu->ax);
        if (cpu->ax != 0) {
            flags_cmp16(cpu, dsw(cpu, 0x5911), 0);
            if (dsw(cpu, 0x5911) != 0) {
                mem_write16(cpu, cpu->ds, DG_CURSOR_HELD, 1);
                finish(cpu);
                return;
            }
        }
    }
    mem_write16(cpu, cpu->ds, DG_CURSOR_HELD, 0);
    finish(cpu);
}

void fn_06B67(CPU *cpu) { restore_cursor_flip(cpu); }

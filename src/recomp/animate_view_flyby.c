/*
 * animate_view_flyby (inferred) - linear 0x0B40A (0B29:017A).
 *
 * Near call (push cs / call near) from run_view_event_loop (fn_0B73A),
 * which calls it once per frame while ds:[0x3C62] (redraw flag) != 0.
 * No arguments. SI is saved. Stack check.
 *
 * Steps and draws the flyby animation (inferred: init_view_entry seeds the
 * countdown ds:[0x91CF] with rand() % 500 + 1 and run_view_event_loop sets
 * the frame ds:[0x3C64] to 0x33 on entry):
 *   ds:[0x685E] (store busy) != 0: nothing to do;
 *   x = 0x89 (+ DG_SCROLL ds:[0x3DEE] when the screen ds:[0x3C5A] is 8 or 3);
 *   countdown ds:[0x91CF] != 0:
 *     countdown--; if it reached 0:
 *       frame == 0x33: direction ds:[0x3C66] = 1
 *       else:          direction = -1, frame = 0x35
 *   countdown == 0:
 *     frame += direction;
 *     frame == 0x36: frame = rand() % 9 + 0x36, countdown = 10
 *     frame == 0x33: countdown = rand() % 500 + 1
 *   push_font fn_0DC3F(ds:[0x9AAB]);
 *   draw_shape_and_mark_dirty fn_0C392(frame, 3, x, 0, 0);
 *   pop_font fn_0DC76().
 *
 * Widescreen: the lift's x constant is 0x89 + ((SCREEN_W - 320) >> 1),
 * kept unchanged.
 *
 * The lifted body has a second "jmp 0x009B" right after the first one at
 * 0x0059; nothing jumps to it, so it is unreachable and stays only in the
 * commented lifted copy.
 */
#include "clean_ops.h"
#include "screen.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0B40A(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B40A");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B40A_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B40A_00000C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B40A_000016;   /* je 0x0016 */
//     goto L_fn_0B40A_0000C0;                  /* jmp 0x00C0 */
// L_fn_0B40A_000016:;
//     cpu->si = (uint16_t)(0x89 + ((SCREEN_W - 320) >> 1)); /* mov si, 0x89 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x8); /* cmp word ds:[0x3C5A], 0x8 */
//     if (cc_e(cpu)) goto L_fn_0B40A_000027;   /* je 0x0027 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x3); /* cmp word ds:[0x3C5A], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0B40A_00002B;  /* jne 0x002B */
// L_fn_0B40A_000027:;
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add si, word ds:[0x3DEE] */
// L_fn_0B40A_00002B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 0x0); /* cmp word ds:[0x91CF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B40A_00005C;   /* je 0x005C */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x91CF] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 0x0); /* cmp word ds:[0x91CF], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0B40A_00009B;  /* jne 0x009B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x33); /* cmp word ds:[0x3C64], 0x33 */
//     if (cc_e(cpu)) goto L_fn_0B40A_000052;   /* je 0x0052 */
//     mem_write16(cpu, cpu->ds, 0x3C66, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C66], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(0x35)); /* mov word ds:[0x3C64], 0x35 */
//     goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
// L_fn_0B40A_000052:;
//     mem_write16(cpu, cpu->ds, 0x3C66, (uint16_t)(0x1)); /* mov word ds:[0x3C66], 0x1 */
//     goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
//     goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
// L_fn_0B40A_00005C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C66)); /* mov ax, word ds:[0x3C66] */
//     mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), cpu->ax))); /* add word ds:[0x3C64], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x36); /* cmp word ds:[0x3C64], 0x36 */
//     if (cc_ne(cpu)) goto L_fn_0B40A_000084;  /* jne 0x0084 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0073; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x36)); /* add dx, 0x36 */
//     mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(cpu->dx)); /* mov word ds:[0x3C64], dx */
//     mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(0xA)); /* mov word ds:[0x91CF], 0xA */
//     goto L_fn_0B40A_00009B;                  /* jmp 0x009B */
// L_fn_0B40A_000084:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x33); /* cmp word ds:[0x3C64], 0x33 */
//     if (cc_ne(cpu)) goto L_fn_0B40A_00009B;  /* jne 0x009B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0094; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(cpu->dx)); /* mov word ds:[0x91CF], dx */
// L_fn_0B40A_00009B:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3C64)); /* push word ds:[0x3C64] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x0F88 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
// L_fn_0B40A_0000C0:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define STORE_BUSY          0x685E  /* word: store busy */
#define FLYBY_X             0x89   /* x of the flyby; widescreen hook adds (SCREEN_W - 320) / 2 */
#define DG_SCREEN_ID        0x3C5A  /* word: current screen (inferred) */
#define DG_SCROLL           0x3DEE  /* word: park view scroll x */
#define DG_FLYBY_COUNTDOWN  0x91CF  /* word: countdown */
#define DG_FLYBY_FRAME      0x3C64  /* word: current shape, 0x33 at rest */
#define DG_FLYBY_DIR        0x3C66  /* word: +1 or -1 */
#define DG_FONT_ID          0x9AAB
#define FRAME_REST          0x33
#define FRAME_TURN          0x35
#define FRAME_RANDOM        0x36
#define HOLD_TICKS          0xA
#define RAND_MODULUS        0x1F4   /* 500 */

/* DX:AX / BX, signed; the quotient stays in AX, the remainder in DX. */
#define IDIV_BX(fail_ip) do { \
    int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; \
    if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } \
    else { cpu->cs = SEG_0B29; cpu->ip = fail_ip; recomp_div0("idiv16"); } \
} while (0) /* idiv bx */

/* Linear 0x0B40A. */
void animate_view_flyby(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B40A");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_0B29);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0);
    if (cc_e(cpu)) {
        /* x position of the flyby. */
        cpu->si = (uint16_t)(FLYBY_X + ((SCREEN_W - 320) >> 1)); /* mov si, 0x89 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_SCREEN_ID), 0x8);
        if (cc_e(cpu) || (flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_SCREEN_ID), 0x3), cc_e(cpu)))
            cpu->si = flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, DG_SCROLL));

        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_COUNTDOWN), 0x0);
        if (!cc_e(cpu)) {
            /* Counting down to the next change of direction. */
            mem_write16(cpu, cpu->ds, DG_FLYBY_COUNTDOWN, dec16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_COUNTDOWN)));
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_COUNTDOWN), 0x0);
            if (cc_e(cpu)) {
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_FRAME), FRAME_REST);
                if (cc_e(cpu)) {
                    mem_write16(cpu, cpu->ds, DG_FLYBY_DIR, 0x1);
                } else {
                    mem_write16(cpu, cpu->ds, DG_FLYBY_DIR, 0xFFFF);
                    mem_write16(cpu, cpu->ds, DG_FLYBY_FRAME, FRAME_TURN);
                }
            }
        } else {
            /* Animating: advance the frame. */
            cpu->ax = mem_read16(cpu, cpu->ds, DG_FLYBY_DIR);
            mem_write16(cpu, cpu->ds, DG_FLYBY_FRAME, flags_add16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_FRAME), cpu->ax));
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_FRAME), FRAME_RANDOM);
            if (cc_e(cpu)) {
                far_call(cpu, SEG_0B29, fn_01B4D);
                cpu->bx = 0x9;
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                IDIV_BX(0x0073);
                cpu->dx = flags_add16(cpu, cpu->dx, FRAME_RANDOM);
                mem_write16(cpu, cpu->ds, DG_FLYBY_FRAME, cpu->dx);
                mem_write16(cpu, cpu->ds, DG_FLYBY_COUNTDOWN, HOLD_TICKS);
            } else {
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_FRAME), FRAME_REST);
                if (cc_e(cpu)) {
                    far_call(cpu, SEG_0B29, fn_01B4D);
                    cpu->bx = RAND_MODULUS;
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    IDIV_BX(0x0094);
                    cpu->dx = inc16(cpu, cpu->dx);
                    mem_write16(cpu, cpu->ds, DG_FLYBY_COUNTDOWN, cpu->dx);
                }
            }
        }

        /* Draw the current frame. */
        push16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_ID));
        far_call(cpu, SEG_0B29, fn_0DC3F);
        pop_args(cpu, 0x2);
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->si);
        cpu->al = 0x3;
        push16(cpu, cpu->ax);
        push16(cpu, mem_read16(cpu, cpu->ds, DG_FLYBY_FRAME));
        push16(cpu, SEG_0B29);                   /* push cs */
        near_call(cpu, fn_0C392);
        pop_args(cpu, 0xA);
        far_call(cpu, SEG_0B29, fn_0DC76);
    }

    cpu->si = pop16(cpu);
    far_return(cpu);
}

/* 0x0B40A: address shim for existing call sites. */
void fn_0B40A(CPU *cpu) { animate_view_flyby(cpu); }

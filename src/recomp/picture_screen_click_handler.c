/*
 * picture_screen_click_handler.c - cleaned body of fn_261C0 (linear 0x261C0).
 *
 * Far, entry 2619:0030. Two word arguments: id ss:[bp+6], event
 * ss:[bp+8]. BP and SI (id) saved. Stack check. Returns 0.
 * Click handler installed as ds:[0x97EB] = 2619:0030 by
 * start_picture_screen, enter_text_screen and enter_theories_screen.
 *
 *   key ds:[0x9AB3] == 0x1C: ds:[0x9AAF] = 1; id = 2
 *   event != 3: nothing
 *   id 2: ds:[0x3C5C] = 1 (leave)
 *   id 6 (previous): if picture index ds:[0xBE58] != 0:
 *     if it == ds:[0xBE56] - 1: set_icon_state(7, 1)
 *     index--; redraw_picture_block()
 *     if index == 0: set_icon_state(6, 0)
 *   id 7 (next): if index < ds:[0xBE56] - 1 (signed):
 *     if index == 0: set_icon_state(6, 1)
 *     index++; redraw_picture_block()
 *     if index == ds:[0xBE56] - 1: set_icon_state(7, 0)
 *
 * The duplicate jmps in the lifted body are kept only in the comment.
 *
 * Name inferred from behavior. fn_261C0 is a one-line shim.
 *
 * src/recomp/fn_261C0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_261C0(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_261C0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_261C0_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_261C0_000012:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x1C); /* cmp word ds:[0x9AB3], 0x1C */
//     if (cc_ne(cpu)) goto L_fn_261C0_000022;  /* jne 0x0022 */
//     mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
//     cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
// L_fn_261C0_000022:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_261C0_00002B;   /* je 0x002B */
//     goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
// L_fn_261C0_00002B:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_261C0_00003F;   /* je 0x003F */
//     flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
//     if (cc_e(cpu)) goto L_fn_261C0_000048;   /* je 0x0048 */
//     flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
//     if (cc_e(cpu)) goto L_fn_261C0_000089;   /* je 0x0089 */
//     goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
// L_fn_261C0_00003F:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
// L_fn_261C0_000048:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x0); /* cmp word ds:[0xBE58], 0x0 */
//     if (cc_e(cpu)) goto L_fn_261C0_0000CB;   /* je 0x00CB */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58)); /* cmp ax, word ds:[0xBE58] */
//     if (cc_ne(cpu)) goto L_fn_261C0_000069;  /* jne 0x0069 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_261C0_000069:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBE58] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_262B0(cpu);                           /* call 0x00F0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x0); /* cmp word ds:[0xBE58], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_261C0_0000CB;  /* jne 0x00CB */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
//     goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
// L_fn_261C0_000089:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58)); /* cmp ax, word ds:[0xBE58] */
//     if (cc_le(cpu)) goto L_fn_261C0_0000CB;  /* jle 0x00CB */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 0x0); /* cmp word ds:[0xBE58], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_261C0_0000AA;  /* jne 0x00AA */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_261C0_0000AA:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_262B0(cpu);                           /* call 0x00F0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58)); /* cmp ax, word ds:[0xBE58] */
//     if (cc_ne(cpu)) goto L_fn_261C0_0000CB;  /* jne 0x00CB */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_261C0_0000CB;                  /* jmp 0x00CB */
// L_fn_261C0_0000CB:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID          0x6
#define ARG_EVENT       0x8
#define KEY_CODE        0x9AB3
#define MOUSE_BUTTON    0x9AAF
#define NEXT_SCREEN     0x3C5C
#define PICTURE_INDEX   0xBE58
#define PICTURE_COUNT   0xBE56

static void set_icon(CPU *cpu, uint16_t icon, uint16_t state)
{
    push16(cpu, state);
    push16(cpu, icon);
    far_call(cpu, SEG_234B, fn_0BF31);                /* set_icon_state */
    pop_args(cpu, 0x4);
}

static void redraw(CPU *cpu)
{
    push16(cpu, SEG_234B);                           /* push cs */
    near_call(cpu, fn_262B0);                        /* redraw_picture_block */
}

/* Linear 0x261C0. */
void picture_screen_click_handler(CPU *cpu)
{

    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_261C0");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, ARG_ID);
    stack_check(cpu, SEG_234B);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, KEY_CODE), 0x1C);
    if (cc_e(cpu)) {
        mem_write16(cpu, cpu->ds, MOUSE_BUTTON, 0x1);
        cpu->si = 0x2;
    }
    flags_cmp16(cpu, bp16(cpu, ARG_EVENT), 0x3);
    if (cc_e(cpu)) {
        cpu->ax = cpu->si;
        flags_cmp16(cpu, cpu->ax, 0x2);
        if (cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, NEXT_SCREEN, 0x1);
        } else {
            flags_cmp16(cpu, cpu->ax, 0x6);
            if (cc_e(cpu)) {
                /* previous picture */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PICTURE_INDEX), 0x0);
                if (!cc_e(cpu)) {
                    cpu->ax = mem_read16(cpu, cpu->ds, PICTURE_COUNT);
                    cpu->ax = dec16(cpu, cpu->ax);
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, PICTURE_INDEX));
                    if (cc_e(cpu))
                        set_icon(cpu, 0x7, 0x1);
                    mem_write16(cpu, cpu->ds, PICTURE_INDEX,
                                dec16(cpu, mem_read16(cpu, cpu->ds, PICTURE_INDEX)));
                    redraw(cpu);
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PICTURE_INDEX), 0x0);
                    if (cc_e(cpu))
                        set_icon(cpu, cpu->si, 0x0);
                }
            } else {
                flags_cmp16(cpu, cpu->ax, 0x7);
                if (cc_e(cpu)) {
                    /* next picture */
                    cpu->ax = mem_read16(cpu, cpu->ds, PICTURE_COUNT);
                    cpu->ax = dec16(cpu, cpu->ax);
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, PICTURE_INDEX));
                    if (!cc_le(cpu)) {
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PICTURE_INDEX), 0x0);
                        if (cc_e(cpu))
                            set_icon(cpu, 0x6, 0x1);
                        mem_write16(cpu, cpu->ds, PICTURE_INDEX,
                                    inc16(cpu, mem_read16(cpu, cpu->ds, PICTURE_INDEX)));
                        redraw(cpu);
                        cpu->ax = mem_read16(cpu, cpu->ds, PICTURE_COUNT);
                        cpu->ax = dec16(cpu, cpu->ax);
                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, PICTURE_INDEX));
                        if (cc_e(cpu)) {
                            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
                            set_icon(cpu, cpu->si, cpu->ax);
                        }
                    }
                }
            }
        }
    }
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);       /* return 0 */
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x261C0: address shim for existing call sites. */
void fn_261C0(CPU *cpu) { picture_screen_click_handler(cpu); }

/*
 * enter_evol_screen.c - cleaned body of fn_274F1 (linear 0x274F1, 2742:00D1).
 *
 * Far, no arguments, no frame. Stack check.
 * Called far from office_report_handler (fn_22A6D), jump table case for
 * office control 0x98 (Guide to Dinosaurs: evolution).
 *
 *   ds:[0xBE44] = ds:[0x3C5E]
 *   reset_object_tables() (fn_0BB0B); ds:[0x3C69] = 2
 *   load_view_level(ds:0x6BBF "evol.act") (fn_0D885)
 *   load_picture_slot(ds:0x6BC8 "evol.pic", 0, 0) and (..., 1, 1) (fn_0F033)
 *   fade_out_palette() (fn_0F5C8); fn_071EF(1, 0) (AL only, AH kept)
 *   handlers: ds:[0x97E3] 2742:002B (fn_2744B), ds:[0x97DF] 13C5:4112,
 *     ds:[0x97E7] 1B5D:0CD6, ds:[0x97EB] 2742:003B, ds:[0x97EF] 2742:000F
 *     (fn_2742F), ds:[0x97F3] 2619:0189
 *   layout_bottom_icon_bar(2, -1) (fn_0BCB4)
 *   run_view_event_loop(0xB, ds:[0x3F60] - 1) (fn_0B73A)
 *   fn_08F75(); release_view_levels(ds:[0x3F60] - 1) (fn_0E659)
 *   ds:[0x3C5C] = ds:[0xBE44]
 *
 * The name enter_evol_screen is inferred from the evol.act / evol.pic names.
 * fn_274F1 is a one-line shim.
 *
 * src/recomp/fn_274F1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_274F1(CPU *cpu)
// {
//     cpu->cs = SEG_2742;
//     RECOMP_ENTER("fn_274F1");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_274F1_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_274F1_00000B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BBF);            /* mov ax, 0x6BBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2B)); /* mov word ds:[0x97E3], 0x2B */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x3B)); /* mov word ds:[0x97EB], 0x3B */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xF)); /* mov word ds:[0x97EF], 0xF */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define PREV_STATE  0x3C5E
#define SAVED_STATE 0xBE44
#define MODE_3C69   0x3C69
#define VAL_3F60    0x3F60
#define GAME_STATE  0x3C5C
#define EVOL_ACT    0x6BBF  /* "evol.act" */
#define EVOL_PIC    0x6BC8  /* "evol.pic" */

static void set_handler(CPU *cpu, uint16_t seg_at, uint16_t seg, uint16_t off_at, uint16_t off)
{
    mem_write16(cpu, cpu->ds, seg_at, seg);
    mem_write16(cpu, cpu->ds, off_at, off);
}

/* Linear 0x274F1. */
void enter_evol_screen(CPU *cpu)
{
    cpu->cs = SEG_2742;
    RECOMP_ENTER("fn_274F1");
    stack_check(cpu, SEG_2742);

    cpu->ax = mem_read16(cpu, cpu->ds, PREV_STATE);
    mem_write16(cpu, cpu->ds, SAVED_STATE, cpu->ax);
    far_call(cpu, SEG_2742, fn_0BB0B);        /* reset_object_tables */
    mem_write16(cpu, cpu->ds, MODE_3C69, 0x2);
    push16(cpu, cpu->ds);
    cpu->ax = EVOL_ACT;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2742, fn_0D885);        /* load_view_level */
    pop_args(cpu, 0x4);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = EVOL_PIC;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2742, fn_0F033);        /* load_picture_slot */
    pop_args(cpu, 0x8);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = EVOL_PIC;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2742, fn_0F033);        /* load_picture_slot */
    pop_args(cpu, 0x8);
    far_call(cpu, SEG_2742, fn_0F5C8);        /* fade_out_palette */
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2742, fn_071EF);
    pop_args(cpu, 0x4);

    set_handler(cpu, 0x97E5, 0x2742, 0x97E3, 0x2B);
    set_handler(cpu, 0x97E1, 0x13C5, 0x97DF, 0x4112);
    set_handler(cpu, 0x97E9, 0x1B5D, 0x97E7, 0xCD6);
    set_handler(cpu, 0x97ED, 0x2742, 0x97EB, 0x3B);
    set_handler(cpu, 0x97F1, 0x2742, 0x97EF, 0xF);
    set_handler(cpu, 0x97F5, 0x2619, 0x97F3, 0x189);

    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2742, fn_0BCB4);        /* layout_bottom_icon_bar */
    pop_args(cpu, 0x4);
    cpu->ax = mem_read16(cpu, cpu->ds, VAL_3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0xB;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2742, fn_0B73A);        /* run_view_event_loop */
    pop_args(cpu, 0x4);
    far_call(cpu, SEG_2742, fn_08F75);
    cpu->ax = mem_read16(cpu, cpu->ds, VAL_3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2742, fn_0E659);        /* release_view_levels */
    pop_args(cpu, 0x2);
    cpu->ax = mem_read16(cpu, cpu->ds, SAVED_STATE);
    mem_write16(cpu, cpu->ds, GAME_STATE, cpu->ax);
    far_return(cpu);
}

/* 0x274F1: address shim for existing call sites. */
void fn_274F1(CPU *cpu) { enter_evol_screen(cpu); }

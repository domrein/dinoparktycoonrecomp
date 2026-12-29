/*
 * start_title_screen.c - cleaned body of fn_19224 (linear 0x19224, 17E5:13D4).
 *
 * Far, no arguments, no frame. Stack check. State 0x12 of
 * run_game_state_machine (the initial state), called as fn_19224.
 *
 * Sets up the title screen:
 *   ds:[0x3C69] = 3; fn_0D885(ds:0x5776 "credits.act")
 *   preamble: fn_071EF(1, 0) (byte pushes, AH kept); fn_0C2C3(sel);
 *     fn_0C2C3(!sel) with sel = byte ds:[0x4292]; fn_0BB0B()
 *   add_hotspot(0x32, 0x8E, 0x65, 0xB7, 0x64, ds:0x5782 "Start new game")
 *   add_hotspot(0x88, 0x8E, 0xBB, 0xB7, 0x65, ds:0x5791 "Continue a saved game")
 *   add_hotspot(0xDB, 0x8E, 0x10E, 0xB7, 0x66, ds:0x57A7 "Exit to DOS")
 *   handler far pointers: ds:[0x97E3] = 17E5:1308 (step_title_screen),
 *     [0x97DF] = 1B5D:0C0C, [0x97E7] = 1B5D:0CD6, [0x97EB] = 17E5:1019
 *     (title_button_handler), [0x97EF] = 17E5:0FDB, [0x97F3] = 0:0
 *   load_picture_slot(ds:0x568B "credits.pic", 2, 0); fn_0C2EF(); fn_08F75()
 *   ds:[0xBA98]:[0xBA9A] = fn_08DB7(ds:0x57B3 "crashsym.abt")
 *   ds:[0xBA9C]:[0xBA9E] = fn_08DB7(ds:0x57C0 "comet.abt")
 *   DG_SCROLL ds:[0x3DEE] = 0
 *   fn_0B354(0); run_view_event_loop(0x12, ds:[0x3F60] - 1); fn_0B354(1);
 *   fn_08F75(); release_view_levels(ds:[0x3F60] - 1)
 *
 * The widescreen hook at entry (intro_card_wide_end, under
 * DINO_DYNAMIC_VGA) is kept unchanged.
 *
 * The lifted body continued past its retf into a copy of fn_193A8
 * (enter_credits_screen), which has its own entry. Nothing jumps there,
 * so the cleaned body stops at the retf; the copy stays in the comment.
 *
 * The name start_title_screen is inferred from behavior. fn_19224 is a
 * one-line shim.
 *
 * src/recomp/fn_19224_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_19224(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_19224");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19224_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19224_00000B:;
// #ifdef DINO_DYNAMIC_VGA
//     /* The title picture (credits.pic index 2) is 320x200 painted art: stay centred 4:3. */
//     { extern void intro_card_wide_end(CPU *cpu); intro_card_wide_end(cpu); }
// #endif
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5776);            /* mov ax, 0x5776 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5782);            /* mov ax, 0x5782 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5791);            /* mov ax, 0x5791 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xBB);              /* mov ax, 0xBB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57A7);            /* mov ax, 0x57A7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB7);              /* mov ax, 0xB7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x10E);             /* mov ax, 0x10E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xDB);              /* mov ax, 0xDB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x1308)); /* mov word ds:[0x97E3], 0x1308 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1019)); /* mov word ds:[0x97EB], 0x1019 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xFDB)); /* mov word ds:[0x97EF], 0xFDB */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x568B);            /* mov ax, 0x568B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57B3);            /* mov ax, 0x57B3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57C0);            /* mov ax, 0x57C0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19224_00018F;   /* ja 0x018F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19224_00018F:;
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x5)); /* mov word ds:[0xBB42], 0x5 */
//     mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* The screen-enter preamble shared with the other screen setups:
 * fn_071EF(1, 0), fn_0C2C3(byte ds:[0x4292]), fn_0C2C3(!byte ds:[0x4292]),
 * fn_0BB0B(). The ! is the lift's neg / sbb / inc (AH 0 first). */
static void enter_preamble(CPU *cpu)
{
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_071EF);
    pop_args(cpu, 0x4);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0C2C3);
    pop_args(cpu, 0x2);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);         /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax);                  /* 1 if the byte was 0, else 0 */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0C2C3);
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_17E5, fn_0BB0B);
}

/* add_hotspot(x1, y1, x2, y2, id, ds:text): pushes text seg, text off,
 * id, y2, x2, y1, x1 in that order. */
static void add_title_hotspot(CPU *cpu, uint16_t text, uint16_t id,
                              uint16_t y2, uint16_t x2, uint16_t y1, uint16_t x1)
{
    push16(cpu, cpu->ds);
    cpu->ax = text;
    push16(cpu, cpu->ax);
    cpu->ax = id;
    push16(cpu, cpu->ax);
    cpu->ax = y2;
    push16(cpu, cpu->ax);
    cpu->ax = x2;
    push16(cpu, cpu->ax);
    cpu->ax = y1;
    push16(cpu, cpu->ax);
    cpu->ax = x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B977);
    pop_args(cpu, 0xE);
}

/* ds:0x97DF..0x97F6: far pointers (offset, segment) of screen handlers. */
static void set_handlers(CPU *cpu, const uint16_t w[12])
{
    static const uint16_t at[12] = { 0x97E5, 0x97E3, 0x97E1, 0x97DF, 0x97E9, 0x97E7,
                                     0x97ED, 0x97EB, 0x97F1, 0x97EF, 0x97F5, 0x97F3 };
    for (int k = 0; k < 12; k++)
        mem_write16(cpu, cpu->ds, at[k], w[k]);
}

/* Linear 0x19224. */
void start_title_screen(CPU *cpu)
{
    static const uint16_t handlers[12] = { 0x17E5, 0x1308, 0x1B5D, 0xC0C, 0x1B5D, 0xCD6,
                                           0x17E5, 0x1019, 0x17E5, 0xFDB, 0x0, 0x0 };
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_19224");
    stack_check(cpu, SEG_17E5);
#ifdef DINO_DYNAMIC_VGA
    /* The title picture (credits.pic index 2) is 320x200 painted art: stay centred 4:3. */
    { extern void intro_card_wide_end(CPU *cpu); intro_card_wide_end(cpu); }
#endif
    mem_write16(cpu, cpu->ds, 0x3C69, 0x3);
    push16(cpu, cpu->ds);
    cpu->ax = 0x5776;                       /* "credits.act" */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0D885);
    pop_args(cpu, 0x4);
    enter_preamble(cpu);

    add_title_hotspot(cpu, 0x5782, 0x64, 0xB7, 0x65, 0x8E, 0x32);    /* Start new game */
    add_title_hotspot(cpu, 0x5791, 0x65, 0xB7, 0xBB, 0x8E, 0x88);    /* Continue a saved game */
    add_title_hotspot(cpu, 0x57A7, 0x66, 0xB7, 0x10E, 0x8E, 0xDB);   /* Exit to DOS */
    set_handlers(cpu, handlers);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);   /* xor ax, ax */
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x568B;                       /* "credits.pic" */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0F033);       /* load_picture_slot */
    pop_args(cpu, 0x8);
    far_call(cpu, SEG_17E5, fn_0C2EF);
    far_call(cpu, SEG_17E5, fn_08F75);
    push16(cpu, cpu->ds);
    cpu->ax = 0x57B3;                       /* "crashsym.abt" */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_08DB7);
    pop_args(cpu, 0x4);
    mem_write16(cpu, cpu->ds, 0xBA9A, cpu->dx);
    mem_write16(cpu, cpu->ds, 0xBA98, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x57C0;                       /* "comet.abt" */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_08DB7);
    pop_args(cpu, 0x4);
    mem_write16(cpu, cpu->ds, 0xBA9E, cpu->dx);
    mem_write16(cpu, cpu->ds, 0xBA9C, cpu->ax);
    mem_write16(cpu, cpu->ds, 0x3DEE, 0x0);  /* DG_SCROLL */

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B354);
    pop_args(cpu, 0x2);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x12;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B73A);       /* run_view_event_loop */
    pop_args(cpu, 0x4);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B354);
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_17E5, fn_08F75);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0E659);       /* release_view_levels */
    pop_args(cpu, 0x2);
    far_return(cpu);
}

/* 0x19224: address shim for existing call sites. */
void fn_19224(CPU *cpu) { start_title_screen(cpu); }

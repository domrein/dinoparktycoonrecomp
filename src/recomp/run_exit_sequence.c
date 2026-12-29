/*
 * run_exit_sequence.c - cleaned body of fn_19509 (linear 0x19509, 17E5:16B9).
 *
 * Far, no arguments, no frame. Stack check. State 0x13 (Exit to DOS) of
 * run_game_state_machine, called as fn_19509.
 *
 * The enhancements switch at entry is kept unchanged: with enhancements on
 * it quits at once; off, the original sequence runs.
 *
 *   ds:[0x3C69] = 3
 *   preamble: fn_071EF(1, 0) (byte pushes, AH kept); fn_0C2C3(sel);
 *     fn_0C2C3(!sel) with sel = byte ds:[0x4292]; fn_0BB0B()
 *   handler far pointers: ds:[0x97E3] = 17E5:15CC (step_credits_slide),
 *     [0x97DF] = 1B5D:0C0C, [0x97E7] = 1B5D:0CD6, [0x97EB] = 17E5:157E
 *     (credits_click_handler), [0x97EF] = 17E5:1558 (enter_credits_screen),
 *     [0x97F3] = 0:0
 *   fn_0C2EF(); fn_08F75(); DG_SCROLL ds:[0x3DEE] = 0; fn_0B354(0)
 *   if fn_07A43() != 0: run_view_event_loop(0x13, ds:[0x3F60] - 1)
 *   fn_08A72(); play_mecc_card(); fade_out_palette(); play_manley_card();
 *   fade_out_palette(); fn_08F75(); exit_with_farewell()
 *
 * The name run_exit_sequence is inferred from behavior. fn_19509 is a
 * one-line shim.
 *
 * src/recomp/fn_19509_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_19509(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_19509");
//     /* State 0x13, Exit to DOS. What follows replays the MECC card (fn_17E58)
//      * and the Manley card (fn_180AF) and only then reaches INT 21h AH=4C.
//      * Skipping that replay is the enhancements switch. Off plays the cards
//      * and then terminates, which is what the game did. */
//     { extern int settings_enhanced(void);
//       if (settings_enhanced()) dino_quit(); }
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19509_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19509_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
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
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x15CC)); /* mov word ds:[0x97E3], 0x15CC */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x157E)); /* mov word ds:[0x97EB], 0x157E */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x1558)); /* mov word ds:[0x97EF], 0x1558 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A43(cpu);                           /* call 0693:1113 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_19509_0000C2;   /* je 0x00C2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_19509_0000C2:;
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08A72(cpu);                           /* call 0862:0452 */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17E58(cpu);                           /* call 0xE94F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_180AF(cpu);                           /* call 0xEBA6 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CC2C(cpu);                           /* call 0C6A:058C */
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

/* ds:0x97DF..0x97F6: far pointers (offset, segment) of screen handlers. */
static void set_handlers(CPU *cpu, const uint16_t w[12])
{
    static const uint16_t at[12] = { 0x97E5, 0x97E3, 0x97E1, 0x97DF, 0x97E9, 0x97E7,
                                     0x97ED, 0x97EB, 0x97F1, 0x97EF, 0x97F5, 0x97F3 };
    for (int k = 0; k < 12; k++)
        mem_write16(cpu, cpu->ds, at[k], w[k]);
}

/* Linear 0x19509. */
void run_exit_sequence(CPU *cpu)
{
    static const uint16_t handlers[12] = { 0x17E5, 0x15CC, 0x1B5D, 0xC0C, 0x1B5D, 0xCD6,
                                           0x17E5, 0x157E, 0x17E5, 0x1558, 0x0, 0x0 };
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_19509");
    /* State 0x13, Exit to DOS. What follows replays the MECC card (fn_17E58)
     * and the Manley card (fn_180AF) and only then reaches INT 21h AH=4C.
     * Skipping that replay is the enhancements switch. Off plays the cards
     * and then terminates, which is what the game did. */
    { extern int settings_enhanced(void);
      if (settings_enhanced()) dino_quit(); }
    stack_check(cpu, SEG_17E5);

    mem_write16(cpu, cpu->ds, 0x3C69, 0x3);
    enter_preamble(cpu);
    set_handlers(cpu, handlers);
    far_call(cpu, SEG_17E5, fn_0C2EF);
    far_call(cpu, SEG_17E5, fn_08F75);
    mem_write16(cpu, cpu->ds, 0x3DEE, 0x0);  /* DG_SCROLL */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_0B354);
    pop_args(cpu, 0x2);

    far_call(cpu, SEG_17E5, fn_07A43);
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);   /* or ax, ax */
    if (!cc_e(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
        cpu->ax = dec16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        cpu->ax = 0x13;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_17E5, fn_0B73A);   /* run_view_event_loop */
        pop_args(cpu, 0x4);
    }

    far_call(cpu, SEG_17E5, fn_08A72);
    push16(cpu, SEG_17E5);                  /* push cs */
    near_call(cpu, fn_17E58);               /* play_mecc_card */
    far_call(cpu, SEG_17E5, fn_0F5C8);       /* fade_out_palette */
    push16(cpu, SEG_17E5);                  /* push cs */
    near_call(cpu, fn_180AF);               /* play_manley_card */
    far_call(cpu, SEG_17E5, fn_0F5C8);       /* fade_out_palette */
    far_call(cpu, SEG_17E5, fn_08F75);
    far_call(cpu, SEG_17E5, fn_0CC2C);       /* exit_with_farewell */
    far_return(cpu);
}

/* 0x19509: address shim for existing call sites. */
void fn_19509(CPU *cpu) { run_exit_sequence(cpu); }

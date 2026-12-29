/*
 * whatare_screen_click_handler.c - cleaned body of fn_279A7 (linear 0x279A7, 2742:0587).
 *
 * Far, entry 2742:0587. Two word arguments: id ss:[bp+6], event ss:[bp+8].
 * BP saved. Stack check. Returns 0.
 * Click handler installed as ds:[0x97EB] = 2742:0587 by enter_whatare_screen
 * (fn_27A52).
 *
 *   event != 3: nothing
 *   id 2: ds:[0x3C5C] = ds:[0xBE44] (leave)
 *   id 6 (previous): page ds:[0x6BBC]--; draw_types_page() (fn_27925);
 *     if page == 0: set_icon_state(6, 0); if page != 4: set_icon_state(7, 1)
 *   id 7 (next): page ds:[0x6BBC]++; draw_types_page() (fn_27925);
 *     if page == 4: set_icon_state(7, 0); if page != 0: set_icon_state(6, 1)
 *
 * The lifted body sets cpu->cs = SEG_2619 although the entry is in segment
 * 2742; kept as lifted (cs is pushed for the stack check and near calls).
 * Two unreachable duplicate jmps after the id 6 and id 7 branches stay only
 * in the commented lifted copy. The lifted body runs past its retf into
 * enter_whatare_screen (fn_27A52) and then reset_auction_state (fn_27B0F);
 * nothing before the retf jumps there, so the cleaned body stops at the retf.
 *
 * The name whatare_screen_click_handler is inferred from the screen that
 * installs it. fn_279A7 is a one-line shim.
 *
 * src/recomp/fn_279A7_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_279A7(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_279A7");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_279A7_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_279A7_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_279A7_000019;   /* je 0x0019 */
//     goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
// L_fn_279A7_000019:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_279A7_00002D;   /* je 0x002D */
//     flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
//     if (cc_e(cpu)) goto L_fn_279A7_000035;   /* je 0x0035 */
//     flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
//     if (cc_e(cpu)) goto L_fn_279A7_00006E;   /* je 0x006E */
//     goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
// L_fn_279A7_00002D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
// L_fn_279A7_000035:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6BBC] */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27925(cpu);                           /* call 0xFF7E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x0); /* cmp word ds:[0x6BBC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_279A7_000053;  /* jne 0x0053 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_279A7_000053:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x4); /* cmp word ds:[0x6BBC], 0x4 */
//     if (cc_e(cpu)) goto L_fn_279A7_0000A7;   /* je 0x00A7 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
//     goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
// L_fn_279A7_00006E:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BBC] */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27925(cpu);                           /* call 0xFF7E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x4); /* cmp word ds:[0x6BBC], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_279A7_00008C;  /* jne 0x008C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_279A7_00008C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x0); /* cmp word ds:[0x6BBC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_279A7_0000A7;   /* je 0x00A7 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
//     goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
// L_fn_279A7_0000A7:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_279A7_0000B6;   /* ja 0x00B6 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_279A7_0000B6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BED);            /* mov ax, 0x6BED */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x587)); /* mov word ds:[0x97EB], 0x587 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x54E)); /* mov word ds:[0x97EF], 0x54E */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_279A7_000173;   /* ja 0x0173 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_279A7_000173:;
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C42], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID       0x6
#define ARG_EVENT    0x8
#define SAVED_STATE  0xBE44
#define GAME_STATE   0x3C5C
#define PAGE         0x6BBC  /* current whatare.pic page, 0-based */

static void set_icon(CPU *cpu, uint16_t icon, uint16_t state)
{
    cpu->ax = state;
    push16(cpu, cpu->ax);
    cpu->ax = icon;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0BF31);        /* set_icon_state */
    pop_args(cpu, 0x4);
}

/* Linear 0x279A7. */
void whatare_screen_click_handler(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_279A7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_2619);

    cpu->ax = bp16(cpu, ARG_EVENT);
    flags_cmp16(cpu, cpu->ax, 0x3);
    if (cc_e(cpu)) {
        cpu->ax = bp16(cpu, ARG_ID);
        flags_cmp16(cpu, cpu->ax, 0x2);
        if (cc_e(cpu)) {
            /* Leave: restore the saved game state. */
            cpu->ax = mem_read16(cpu, cpu->ds, SAVED_STATE);
            mem_write16(cpu, cpu->ds, GAME_STATE, cpu->ax);
        } else {
            flags_cmp16(cpu, cpu->ax, 0x6);
            if (cc_e(cpu)) {
                /* Previous page. */
                mem_write16(cpu, cpu->ds, PAGE, dec16(cpu, mem_read16(cpu, cpu->ds, PAGE)));
                push16(cpu, SEG_2619);       /* push cs */
                near_call(cpu, fn_27925);    /* draw_types_page */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PAGE), 0x0);
                if (cc_e(cpu))
                    set_icon(cpu, 0x6, 0x0);
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PAGE), 0x4);
                if (!cc_e(cpu))
                    set_icon(cpu, 0x7, 0x1);
            } else {
                flags_cmp16(cpu, cpu->ax, 0x7);
                if (cc_e(cpu)) {
                    /* Next page. */
                    mem_write16(cpu, cpu->ds, PAGE, inc16(cpu, mem_read16(cpu, cpu->ds, PAGE)));
                    push16(cpu, SEG_2619);   /* push cs */
                    near_call(cpu, fn_27925); /* draw_types_page */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PAGE), 0x4);
                    if (cc_e(cpu))
                        set_icon(cpu, 0x7, 0x0);
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PAGE), 0x0);
                    if (!cc_e(cpu))
                        set_icon(cpu, 0x6, 0x1);
                }
            }
        }
    }
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);
}

/* 0x279A7: address shim for existing call sites. */
void fn_279A7(CPU *cpu) { whatare_screen_click_handler(cpu); }

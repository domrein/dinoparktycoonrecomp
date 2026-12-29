/*
 * disable_auction_icons.c - cleaned body of fn_28025 (linear 0x28025, 27B0:0525).
 *
 * Near call (push cs / call), no arguments, no frame. Stack check.
 * Called from setup_auction_scene (fn_2873B) when there is no auction dino,
 * and from animate_auction_scene (fn_28063) when the auction closes.
 *
 *   set_icon_state(1, 0); set_icon_state(5, 0); set_icon_state(8, 0)
 *   reset_click_state() (fn_1C27D)
 *
 * The name disable_auction_icons is inferred from behavior. fn_28025 is a
 * one-line shim.
 *
 * src/recomp/fn_28025_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_28025(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_28025");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_28025_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_28025_00000B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1C27D(cpu);                           /* call 1B5D:0CAD */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void disable_icon(CPU *cpu, uint16_t icon)
{
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);                    /* state 0 */
    cpu->ax = icon;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_27B0, fn_0BF31);        /* set_icon_state */
    pop_args(cpu, 0x4);
}

/* Linear 0x28025. */
void disable_auction_icons(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28025");
    stack_check(cpu, SEG_27B0);
    disable_icon(cpu, 0x1);
    disable_icon(cpu, 0x5);
    disable_icon(cpu, 0x8);
    far_call(cpu, SEG_27B0, fn_1C27D);        /* reset_click_state */
    far_return(cpu);
}

/* 0x28025: address shim for existing call sites. */
void fn_28025(CPU *cpu) { disable_auction_icons(cpu); }

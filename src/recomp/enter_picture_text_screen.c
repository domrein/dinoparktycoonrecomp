/*
 * enter_picture_text_screen.c - cleaned body of fn_26197 (linear 0x26197).
 *
 * Far, entry 2619:0007. No arguments, no frame. Stack check. Returns 0.
 * Screen enter hook installed as ds:[0x97EF] = 2619:0007 by
 * start_picture_screen and enter_text_screen. The lifter left it after
 * fn_25FE2's retf.
 *
 *   ds:[0xA8B8] = 1; ds:[0xA8BA] = 1; set_icon_state(6, 0)
 *
 * Name inferred from behavior. fn_26197 is a one-line shim.
 *
 * src/recomp/fn_26197_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_26197(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_26197");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25FE2_0001C0;   /* ja 0x01C0 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25FE2_0001C0:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xA8BA, (uint16_t)(0x1)); /* mov word ds:[0xA8BA], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define REDRAW_FLAG     0xA8B8
#define REDRAW_FLAG_2   0xA8BA

/* Linear 0x26197. */
void enter_picture_text_screen(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_26197");
    stack_check(cpu, SEG_234B);

    mem_write16(cpu, cpu->ds, REDRAW_FLAG, 0x1);
    mem_write16(cpu, cpu->ds, REDRAW_FLAG_2, 0x1);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);                            /* 0 */
    cpu->ax = 0x6;
    push16(cpu, cpu->ax);                            /* icon 6 */
    far_call(cpu, SEG_234B, fn_0BF31);                /* set_icon_state */
    pop_args(cpu, 0x4);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);       /* return 0 */
    far_return(cpu);
}

/* 0x26197: address shim for existing call sites. */
void fn_26197(CPU *cpu) { enter_picture_text_screen(cpu); }

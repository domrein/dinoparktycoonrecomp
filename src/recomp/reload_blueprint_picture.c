/*
 * reload_blueprint_picture.c - cleaned body of fn_24626 (linear 0x24626).
 *
 * Far, entry 234B:1176. No arguments, no frame. Stack check.
 * Called from open_item_screen (fn_24646, push cs / near call).
 *
 *   load_picture_slot("blueprnt.pic" (ds:0x68F2), 0, 1)
 *
 * Name inferred from behavior. fn_24626 is a one-line shim.
 *
 * src/recomp/fn_24626_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_24626(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24626");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24626_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24626_00000B:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68F2);            /* mov ax, 0x68F2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define BLUEPRNT_PIC    0x68F2

/* Linear 0x24626. */
void reload_blueprint_picture(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24626");
    stack_check(cpu, SEG_234B);

    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = BLUEPRNT_PIC;
    push16(cpu, cpu->ax);                            /* "blueprnt.pic" */
    far_call(cpu, SEG_234B, fn_0F033);                /* load_picture_slot */
    pop_args(cpu, 0x8);
    far_return(cpu);
}

/* 0x24626: address shim for existing call sites. */
void fn_24626(CPU *cpu) { reload_blueprint_picture(cpu); }

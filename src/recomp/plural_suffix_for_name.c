/*
 * plural_suffix_for_name.c - cleaned body of fn_2D34A (linear 0x2D34A).
 *
 * Far (retf), entry 28FF:435A. Called by check_dino_escapes (fn_2D380) with
 * push cs / near call, three times, only when the dino count > 1. Argument:
 * species name far pointer [bp+6]:[bp+8]. Stack check.
 *
 * len = far_strlen_or_zero(name); look at name[len - 1]. If it is 's',
 * DX:AX = ds:0x709B ("es"), else ds:0x708F ("s"). The caller appends it to
 * the species name.
 *
 * Original quirk: an empty name gives len 0, dec ax = 0xFFFF, so the byte
 * before the name is tested (kept as is).
 *
 * The name plural_suffix_for_name is inferred from behavior.
 *
 * fn_2D34A is a one-line shim.
 *
 * src/recomp/fn_2D34A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_NAME_OFF 0x6   /* far pointer to the species name */
#define ARG_NAME_SEG 0x8
#define STR_S        0x708F   /* "s" (last letter of " has") */
#define STR_ES       0x709B   /* "es" */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2D34A(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D34A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D34A_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D34A_00000E:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x73); /* cmp byte es:[bx], 0x73 */
//     if (cc_ne(cpu)) goto L_fn_2D34A_00002F;  /* jne 0x002F */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x709B);            /* mov ax, 0x709B */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2D34A_00002F:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x708F);            /* mov ax, 0x708F */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void plural_suffix_for_name(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D34A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_28FF);

    push16(cpu, bp16(cpu, ARG_NAME_SEG));     /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF));     /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_05EE3);        /* call 0000:5EE3 far_strlen_or_zero */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    cpu->ax = dec16(cpu, cpu->ax);           /* dec ax */
    { uint16_t _o = bp16(cpu, ARG_NAME_OFF); uint16_t _s = bp16(cpu, ARG_NAME_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 's'); /* cmp byte es:[bx], 0x73 */
    cpu->dx = cpu->ds;                       /* mov dx, ds */
    if (cc_e(cpu))                           /* jne 0x002F */
        cpu->ax = STR_ES;                    /* mov ax, 0x709B "es" */
    else
        cpu->ax = STR_S;                     /* mov ax, 0x708F "s" */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2D34A: address shim for existing call sites. */
void fn_2D34A(CPU *cpu) { plural_suffix_for_name(cpu); }

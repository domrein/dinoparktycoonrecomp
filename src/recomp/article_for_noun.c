/*
 * article_for_noun.c - cleaned body of fn_17E0D (linear 0x17E0D).
 *
 * Far (retf), entry 13C5:41BD. Argument: ss:[bp+0x6]:[bp+0x8] far
 * pointer to a string (a species name). ES is not saved. Stack check.
 *
 * Picks the indefinite article for the string: the first character is
 * sign-extended and passed to fn_01D61 (toupper). If the upper-case
 * letter is A, E, I, O or U, DX:AX = ds:0x567B ("an"), otherwise
 * DX:AX = ds:0x567E ("a"). Message builders (dino_births,
 * carnivore_eats_neighbour, ...) put the result in front of the name.
 *
 * The name article_for_noun is inferred from behavior. fn_17E0D is a
 * one-line shim.
 *
 * src/recomp/fn_17E0D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_STR_OFF 0x6
#define ARG_STR_SEG 0x8
#define STR_AN      0x567B   /* "an" */
#define STR_A       0x567E   /* "a" */

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17E0D(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17E0D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17E0D_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17E0D_00000E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D61(cpu);                           /* call 0000:1D61 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, cpu->ax, 0x49);         /* cmp ax, 0x49 */
//     if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
//     if (cc_g(cpu)) goto L_fn_17E0D_000031;   /* jg 0x0031 */
//     flags_cmp16(cpu, cpu->ax, 0x41);         /* cmp ax, 0x41 */
//     if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
//     flags_cmp16(cpu, cpu->ax, 0x45);         /* cmp ax, 0x45 */
//     if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
//     goto L_fn_17E0D_000044;                  /* jmp 0x0044 */
// L_fn_17E0D_000031:;
//     flags_cmp16(cpu, cpu->ax, 0x4F);         /* cmp ax, 0x4F */
//     if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
//     flags_cmp16(cpu, cpu->ax, 0x55);         /* cmp ax, 0x55 */
//     if (cc_e(cpu)) goto L_fn_17E0D_00003D;   /* je 0x003D */
//     goto L_fn_17E0D_000044;                  /* jmp 0x0044 */
// L_fn_17E0D_00003D:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x567B);            /* mov ax, 0x567B */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_17E0D_000044:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x567E);            /* mov ax, 0x567E */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void article_for_noun(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17E0D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_13C5);

    /* AX = toupper(first character) */
    { uint16_t _o = bp16(cpu, ARG_STR_OFF); uint16_t _s = bp16(cpu, ARG_STR_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_01D61); /* call 0000:1D61 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */

    /* Vowel? A, E, I, O, U -> "an"; anything else -> "a" */
    int vowel;
    flags_cmp16(cpu, cpu->ax, 'I');         /* cmp ax, 0x49 */
    if (cc_e(cpu)) {
        vowel = 1;
    } else if (cc_g(cpu)) {
        flags_cmp16(cpu, cpu->ax, 'O');         /* cmp ax, 0x4F */
        if (cc_ne(cpu))
            flags_cmp16(cpu, cpu->ax, 'U');         /* cmp ax, 0x55 */
        vowel = cc_e(cpu);
    } else {
        flags_cmp16(cpu, cpu->ax, 'A');         /* cmp ax, 0x41 */
        if (cc_ne(cpu))
            flags_cmp16(cpu, cpu->ax, 'E');         /* cmp ax, 0x45 */
        vowel = cc_e(cpu);
    }
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(vowel ? STR_AN : STR_A); /* mov ax, 0x567B / 0x567E */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_17E0D(CPU *cpu) { article_for_noun(cpu); }

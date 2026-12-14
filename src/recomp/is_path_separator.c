/*
 * is_path_separator.c - cleaned body of fn_04801 (linear 0x04801), named
 * is_path_separator.
 *
 * Near call with one word argument, callee-popped. Returns 1 in AX if the
 * argument is 0x5C ('\\') or 0x2F ('/'), else 0. BP is saved and restored;
 * BX, CX, DX, SI, DI, DS, ES, SS are unchanged. SP += 4 (ret 2). The flags
 * are left as the compares and xor ax,ax leave them, AF included. All seven
 * direct calls are in fn_0481C, which does "or ax, ax" right after each one.
 *
 * This replaces the lifted body that was in src/recomp/gen/recomp_003.c. It is
 * the cleaned copy first written as a demo in
 * src/recomp/examples/fn_04801_clean.c, landed in the game on Paul's decision
 * of 2026-12-14; it stays the worked example in docs/examples/fn_04801.md.
 * Each change from the lift is justified there. src/recomp/fn_04801_test.c runs
 * a verbatim copy of the lifted body beside it.
 *
 * The name is_path_separator is inferred from behavior (it returns 1 for the
 * backslash 0x5C or the forward slash 0x2F); the game has no symbols or debug
 * info. Inferred names are standard practice since Paul's decision of
 * 2026-12-14. fn_04801 stays as a one-line shim for the existing call sites;
 * the dispatch entry for 0x04801 points at is_path_separator.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_003.c), kept for review:
//
// void fn_04801(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_04801");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
//     flags_cmp16(cpu, cpu->ax, 0x5C);         /* cmp ax, 0x5C */
//     if (cc_e(cpu)) goto L_fn_04801_000010;   /* je 0x0010 */
//     flags_cmp16(cpu, cpu->ax, 0x2F);         /* cmp ax, 0x2F */
//     if (cc_ne(cpu)) goto L_fn_04801_000015;  /* jne 0x0015 */
// L_fn_04801_000010:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_04801_000017;                  /* jmp 0x0017 */
// L_fn_04801_000015:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_04801_000017:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     cpu->sp += 0x4; return;                  /* ret 0x2 */
// }

/* 1 if the word is 0x5C ('\') or 0x2F ('/'), else 0. */
uint16_t is_path_separator_word(uint16_t word)
{
    return (word == 0x5C || word == 0x2F) ? 1 : 0;
}

void is_path_separator(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("is_path_separator");

    /* push bp / mov bp, sp. Kept: the push writes the caller's BP into the
     * stack word below the return address, and that byte pair stays there. */
    push16(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);

    /* mov ax, word ss:[bp+4]: the one argument. */
    uint16_t word = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4));
    cpu->ax = word;

    /* cmp ax, 0x5C. The second compare runs only when the first was not equal,
     * exactly as the je skips it, so the flags left behind are the original's. */
    flags_cmp16(cpu, cpu->ax, 0x5C);
    if (word != 0x5C)
        flags_cmp16(cpu, cpu->ax, 0x2F);   /* cmp ax, 0x2F */

    if (is_path_separator_word(word)) {
        cpu->ax = 0x1;                     /* mov ax, 0x1: flags unchanged */
    } else {
        /* xor ax, ax. Clears CF and OF, sets SF/ZF/PF from 0, leaves AF. */
        uint16_t r = (uint16_t)(cpu->ax ^ cpu->ax);
        flags_logic16(cpu, r);
        cpu->ax = r;
    }

    /* pop bp */
    cpu->bp = (uint16_t)(pop16(cpu));
    /* ret 0x2: drops the return word and the one argument word. */
    cpu->sp = (uint16_t)(cpu->sp + 0x4);
}

/* 0x04801: the address symbol, a one-line shim for the existing call sites. */
void fn_04801(CPU *cpu) { is_path_separator(cpu); }

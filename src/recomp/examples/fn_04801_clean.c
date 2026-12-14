/*
 * fn_04801_clean.c - readable form of fn_04801 (linear 0x04801).
 *
 * Demo only. Not linked into the game, and the lifted body in
 * src/recomp/gen/recomp_003.c is unchanged. See docs/examples/fn_04801.md.
 *
 * fn_04801_clean keeps the CPU-level contract of the lifted body: the
 * prologue and epilogue, the stack effect of ret 2, the registers, the
 * flags, and the stack bytes. fn_04801_word is the plain logic it uses.
 */
#include "gen/recomp_all.h"
#include "examples/fn_04801_clean.h"

/* 1 if the word is 0x5C ('\') or 0x2F ('/'), else 0. */
uint16_t fn_04801_word(uint16_t word)
{
    return (word == 0x5C || word == 0x2F) ? 1 : 0;
}

void fn_04801_clean(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04801");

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

    if (fn_04801_word(word)) {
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

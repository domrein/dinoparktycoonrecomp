/*
 * clear_block_header.c - cleaned body of fn_2F48A (linear 0x2F48A).
 *
 * Near (ret), entry 2EE1:077A. No arguments, no stack check. AX and CX
 * are saved and restored.
 *
 * Resource memory manager helper: clears the 16-byte block header at
 * ES:0000 (8 words, rep stosw from DI = 0, honoring DF). The callers
 * (fn_2ED17, fn_2EE1A, fn_2F30B, fn_2F33A, fn_2F6A1) point ES at a new
 * block and then fill in the header's +0 / +2 words (sizes, links).
 *
 * The name clear_block_header is inferred from behavior. fn_2F48A is a
 * one-line shim.
 *
 * src/recomp/fn_2F48A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define BLOCK_HEADER_WORDS 0x8   /* 16-byte block header */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F48A(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F48A");
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->cx);                    /* push cx */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->cx = (uint16_t)(0x8);               /* mov cx, 0x8 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->sp += 2; return;                    /* ret */
// }

void clear_block_header(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F48A");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->cx);                    /* push cx */

    /* Zero ES:0000 .. ES:000F */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(BLOCK_HEADER_WORDS); /* mov cx, 0x8 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    near_return(cpu);                        /* ret */
}

void fn_2F48A(CPU *cpu) { clear_block_header(cpu); }

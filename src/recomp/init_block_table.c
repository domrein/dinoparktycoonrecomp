/*
 * init_block_table.c - cleaned body of fn_2F984 (linear 0x2F984).
 *
 * Near (ret), entry 2EE1:0A73. Register arguments: SI = memory-manager
 * descriptor, AX = segment where the table goes. BX saved.
 *
 * Initialises the block table of a memory manager:
 *   - ds:[si+0xE] = AX (table segment);
 *   - fill ds:[si+0xA] / 2 words at AX:0000 with 0xFFFF (rep stosw);
 *   - returns AX = AX + (ds:[si+0xA] >> 4), the segment after the table.
 * Called by the memory-manager setup routines fn_2ED17 / fn_2EE1A for
 * each manager descriptor in the list ds:0x7442.
 *
 * The name init_block_table is inferred from behavior. fn_2F984 is a
 * one-line shim.
 *
 * src/recomp/fn_2F984_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define MGR_TABLE_SIZE 0xA  /* word: table size in bytes */
#define MGR_TABLE_SEG  0xE  /* word: table segment */


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F984(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F984");
//     push16(cpu, cpu->bx);                    /* push bx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xE), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xE], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA))); /* mov bx, word ds:[si+0xA] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, cl */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xE))); /* mov ax, word ds:[si+0xE] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA))); /* mov cx, word ds:[si+0xA] */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->sp += 2; return;                    /* ret */
// }
static inline void stosw_ffff(CPU *cpu)
{
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
    cpu->di += df(cpu) ? -2 : 2;
}

void init_block_table(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F984");
    push16(cpu, cpu->bx);                    /* push bx */

    /* Remember the table segment; BX = segment after the table */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + MGR_TABLE_SEG), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xE], ax */
    cpu->bx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + MGR_TABLE_SIZE)); /* mov bx, word ds:[si+0xA] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    cpu->bx = shr16(cpu, cpu->bx, cpu->cl);  /* shr bx, cl */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    push16(cpu, cpu->bx);                    /* push bx */

    /* Fill the table with 0xFFFF words */
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + MGR_TABLE_SEG)); /* mov ax, word ds:[si+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + MGR_TABLE_SIZE)); /* mov cx, word ds:[si+0xA] */
    cpu->cx = shr16(cpu, cpu->cx, 0x1);      /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        stosw_ffff(cpu);                     /* stosw */
    }
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    near_return(cpu);                        /* ret */
}

void fn_2F984(CPU *cpu) { init_block_table(cpu); }

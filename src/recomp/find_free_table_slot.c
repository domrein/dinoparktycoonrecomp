/*
 * find_free_table_slot.c - cleaned body of fn_2F9C0 (linear 0x2F9C0).
 *
 * Near (ret), entry 2EE1:0CB0. Argument: BX = a loader / table
 * descriptor in DS. ES and SI are saved. No stack check.
 *
 * Descriptor: +0xA limit (byte offset of the end of the slot table),
 * +0xC free-slot count, +0xE segment of the slot table. The table holds
 * words; a free slot is 0xFFFF.
 *   - scan words from offset 0, stepping by 2, until a word is 0xFFFF
 *     or SI reaches the limit;
 *   - DX = SI (offset of the free slot, or the limit);
 *   - decrement the free-slot count.
 * The callers (fn_2FA5B, fn_2FB9B and neighbours) then store a value in
 * the slot at DX.
 *
 * The name find_free_table_slot is inferred from behavior. fn_2F9C0 is a
 * one-line shim.
 *
 * src/recomp/fn_2F9C0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DESC_LIMIT     0xA   /* descriptor: end offset of the slot table */
#define DESC_FREE      0xC   /* descriptor: free-slot count */
#define DESC_TABLE_SEG 0xE   /* descriptor: segment of the slot table */
#define SLOT_FREE      0xFFFF

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F9C0(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F9C0");
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word ds:[bx+0xA] */
// L_fn_2F9C0_00000F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->si), cpu->cx); /* cmp word es:[si], cx */
//     if (cc_e(cpu)) goto L_fn_2F9C0_00001A;   /* je 0x001A */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     flags_cmp16(cpu, cpu->dx, cpu->si);      /* cmp dx, si */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2F9C0_00000F;  /* jne 0x000F */
// L_fn_2F9C0_00001A:;
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0xC] */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp += 2; return;                    /* ret */
// }

void find_free_table_slot(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F9C0");
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_TABLE_SEG))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    cpu->cx = (uint16_t)(SLOT_FREE);         /* mov cx, 0xFFFF */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_LIMIT))); /* mov dx, word ds:[bx+0xA] */

    /* Walk the slot words until a free one or the end of the table */
    for (;;) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->si), cpu->cx); /* cmp word es:[si], cx */
        if (cc_e(cpu))
            break;
        cpu->si = inc16(cpu, cpu->si); /* inc si */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
        flags_cmp16(cpu, cpu->dx, cpu->si);      /* cmp dx, si */
        RECOMP_TICK(cpu);
        if (cc_e(cpu))
            break;
    }
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_FREE), dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_FREE)))); /* dec word ds:[bx+0xC] */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    near_return(cpu);                        /* ret */
}

void fn_2F9C0(CPU *cpu) { find_free_table_slot(cpu); }

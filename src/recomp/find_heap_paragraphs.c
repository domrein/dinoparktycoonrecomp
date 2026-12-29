/*
 * find_heap_paragraphs.c - cleaned body of fn_2F041 (linear 0x2F041).
 *
 * Near (ret), entry 2EE1:0231. Register argument AX = paragraphs needed.
 * No stack check. Called by alloc_mem (fn_2EFE1), alloc_handle (fn_2EF2B)
 * and lock_handle (fn_2F498).
 *
 * Heap search with retries:
 *   alloc_heap_block(AX); success (ZF clear) -> return;
 *   compact_heap(); alloc_heap_block(AX); success -> return;
 *   discard_purgeable_blocks(); if it discarded any (ZF clear):
 *     alloc_heap_block(AX); success -> return;
 *     compact_heap(); alloc_heap_block(AX); success -> return;
 *   swap_out_heap_blocks(AX); CF set -> pop the saved AX, ds:[0x7430] = 2,
 *     ZF set (cmp al, al), return; else restore AX and repeat from the top.
 * The requested size is saved on the stack around callees that clobber AX.
 * Callers test ZF: set = failed.
 *
 * The loop is an allocation retry, not a timing wait.
 *
 * The name find_heap_paragraphs is inferred from behavior.
 *
 * fn_2F041 is a one-line shim.
 *
 * src/recomp/fn_2F041_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define MM_ERROR 0x7430   /* last memory manager error code */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F041(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F041");
// L_fn_2F041_000000:;
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x02F9 */
//     if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F0CD(cpu);                           /* call 0x008C */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x02F9 */
//     if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F3C6(cpu);                           /* call 0x0385 */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     if (cc_e(cpu)) goto L_fn_2F041_000025;   /* je 0x0025 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x02F9 */
//     if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F0CD(cpu);                           /* call 0x008C */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F33A(cpu);                           /* call 0x02F9 */
//     if (cc_ne(cpu)) goto L_fn_2F041_000037;  /* jne 0x0037 */
// L_fn_2F041_000025:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F87F(cpu);                           /* call 0x083E */
//     if (cc_b(cpu)) goto L_fn_2F041_00002E;   /* jb 0x002E */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F041_000000;                  /* jmp 0x0000 */
// L_fn_2F041_00002E:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x2)); /* mov word ds:[0x7430], 0x2 */
//     flags_cmp8(cpu, cpu->al, cpu->al);       /* cmp al, al */
// L_fn_2F041_000037:;
//     cpu->sp += 2; return;                    /* ret */
// }
void find_heap_paragraphs(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F041");
    for (;;) {
        near_call(cpu, fn_2F33A);            /* call 0x02F9 alloc_heap_block */
        if (cc_ne(cpu))                      /* jne 0x0037 */
            break;
        push16(cpu, cpu->ax);                /* push ax */
        near_call(cpu, fn_2F0CD);            /* call 0x008C compact_heap */
        cpu->ax = pop16(cpu);                /* pop ax */
        near_call(cpu, fn_2F33A);            /* call 0x02F9 alloc_heap_block */
        if (cc_ne(cpu))                      /* jne 0x0037 */
            break;
        push16(cpu, cpu->ax);                /* push ax */
        near_call(cpu, fn_2F3C6);            /* call 0x0385 discard_purgeable_blocks */
        cpu->ax = pop16(cpu);                /* pop ax */
        if (cc_ne(cpu)) {                    /* je 0x0025 */
            near_call(cpu, fn_2F33A);        /* call 0x02F9 alloc_heap_block */
            if (cc_ne(cpu))                  /* jne 0x0037 */
                break;
            push16(cpu, cpu->ax);            /* push ax */
            near_call(cpu, fn_2F0CD);        /* call 0x008C compact_heap */
            cpu->ax = pop16(cpu);            /* pop ax */
            near_call(cpu, fn_2F33A);        /* call 0x02F9 alloc_heap_block */
            if (cc_ne(cpu))                  /* jne 0x0037 */
                break;
        }
        push16(cpu, cpu->ax);                /* push ax */
        near_call(cpu, fn_2F87F);            /* call 0x083E swap_out_heap_blocks */
        if (cc_b(cpu)) {                     /* jb 0x002E */
            cpu->di = pop16(cpu);            /* pop di */
            mem_write16(cpu, cpu->ds, MM_ERROR, 0x2); /* mov word ds:[0x7430], 0x2 */
            flags_cmp8(cpu, cpu->al, cpu->al); /* cmp al, al */
            break;
        }
        cpu->ax = pop16(cpu);                /* pop ax */
        RECOMP_TICK(cpu);
    }                                        /* jmp 0x0000 */
    near_return(cpu);                        /* ret */
}

/* 0x2F041: address shim for existing call sites. */
void fn_2F041(CPU *cpu) { find_heap_paragraphs(cpu); }

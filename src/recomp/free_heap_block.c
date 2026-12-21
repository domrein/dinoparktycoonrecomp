/*
 * free_heap_block.c - cleaned body of fn_2F40B (linear 0x2F40B).
 *
 * Near, entry 2EE1:05FB. Block to free in ES (its header paragraph).
 *
 * The game heap's block free with coalescing. Blocks are chained by
 * segment: next = segment + size (word +2, paragraphs); word +0 is the
 * previous block's segment; byte +8 bit 0x80 = in use. Bounds:
 * ds:[0x742A] first block, ds:[0x742E] end marker, ds:[0x742C] a free
 * block the allocator starts its search from.
 *   - clear byte es:[8] (mark free); ds:[0x742C] = the block;
 *   - if the next block exists (not the end marker) and is free: add its
 *     size to this block, and unless the merged block reaches the end,
 *     set the following block's +0 to this block;
 *   - if this block is not the first and its previous block is free:
 *     ds:[0x742C] = previous; add this block's size to the previous; unless
 *     the next block after this is the end, set its +0 to the previous.
 * ES ends as the block, or the previous block when it was merged.
 *
 * The name free_heap_block is inferred from behavior. fn_2F40B is a
 * one-line shim.
 *
 * src/recomp/fn_2F40B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define HEAP_FIRST  0x742A  /* segment of the first heap block */
#define HEAP_ROVER  0x742C  /* segment where the free search starts */
#define HEAP_END    0x742E  /* end marker segment */
#define BLK_PREV    0x0     /* block header: previous block segment */
#define BLK_SIZE    0x2     /* block header: size in paragraphs */
#define BLK_FLAGS   0x8     /* block header: flags */
#define BLK_IN_USE  0x80


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F40B(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F40B");
//     mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F40B_000043;   /* je 0x0043 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F40B_000043;  /* jne 0x0043 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F40B_000043;   /* je 0x0043 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
// L_fn_2F40B_000043:;
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x742A)); /* cmp bx, word ds:[0x742A] */
//     if (cc_e(cpu)) goto L_fn_2F40B_00007E;   /* je 0x007E */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0)); /* mov dx, word es:[0x0] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     cpu->cx = (uint16_t)(cpu->es);           /* mov cx, es */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F40B_00007E;  /* jne 0x007E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, 0x2), cpu->ax))); /* add word es:[0x2], ax */
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp cx, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F40B_00007E;   /* je 0x007E */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
// L_fn_2F40B_00007E:;
//     cpu->sp += 2; return;                    /* ret */
// }

void free_heap_block(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F40B");

    /* Mark the block free and remember it for the next search */
    mem_write8(cpu, cpu->es, BLK_FLAGS, (uint8_t)(0x0)); /* mov byte es:[0x8], 0x0 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, HEAP_ROVER, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */

    /* Merge with the next block if it is free */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, BLK_SIZE))); /* add dx, word es:[0x2] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp dx, word ds:[0x742E] */
    if (!cc_e(cpu)) {                        /* je 0x0043 */
        cpu->es = (uint16_t)(cpu->dx);       /* mov es, dx */
        flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE); /* test byte es:[0x8], 0x80 */
        if (!cc_ne(cpu)) {                   /* jne 0x0043 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, BLK_SIZE)); /* mov ax, word es:[0x2] */
            cpu->es = (uint16_t)(cpu->bx);   /* mov es, bx */
            mem_write16(cpu, cpu->es, BLK_SIZE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, BLK_SIZE), cpu->ax))); /* add word es:[0x2], ax */
            cpu->ax = (uint16_t)(cpu->bx);   /* mov ax, bx */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE))); /* add ax, word es:[0x2] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp ax, word ds:[0x742E] */
            if (!cc_e(cpu)) {                /* je 0x0043 */
                cpu->es = (uint16_t)(cpu->ax); /* mov es, ax */
                mem_write16(cpu, cpu->es, BLK_PREV, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
            }
        }
    }

    /* Merge with the previous block if it is free */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, HEAP_FIRST)); /* cmp bx, word ds:[0x742A] */
    if (!cc_e(cpu)) {                        /* je 0x007E */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, BLK_PREV)); /* mov dx, word es:[0x0] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, BLK_SIZE)); /* mov ax, word es:[0x2] */
        cpu->cx = (uint16_t)(cpu->es);       /* mov cx, es */
        cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
        cpu->es = (uint16_t)(cpu->dx);       /* mov es, dx */
        flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE); /* test byte es:[0x8], 0x80 */
        if (!cc_ne(cpu)) {                   /* jne 0x007E */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = (uint16_t)(cpu->es);   /* mov ax, es */
            mem_write16(cpu, cpu->ds, HEAP_ROVER, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
            cpu->ax = (uint16_t)(pop16(cpu)); /* pop ax */
            mem_write16(cpu, cpu->es, BLK_SIZE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, BLK_SIZE), cpu->ax))); /* add word es:[0x2], ax */
            flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp cx, word ds:[0x742E] */
            if (!cc_e(cpu)) {                /* je 0x007E */
                cpu->ax = (uint16_t)(cpu->es); /* mov ax, es */
                cpu->es = (uint16_t)(cpu->cx); /* mov es, cx */
                mem_write16(cpu, cpu->es, BLK_PREV, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
                cpu->es = (uint16_t)(cpu->ax); /* mov es, ax */
            }
        }
    }
    near_return(cpu);                        /* ret */
}

void fn_2F40B(CPU *cpu) { free_heap_block(cpu); }

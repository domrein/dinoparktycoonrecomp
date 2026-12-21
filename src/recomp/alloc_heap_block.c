/*
 * alloc_heap_block.c - cleaned body of fn_2F33A (linear 0x2F33A).
 *
 * Near (ret), entry 2EE1:052A. Argument: AX = size in paragraphs. No
 * stack check. Called from fn_2F041 (the heap search behind alloc_mem
 * and alloc_handle) and fn_2F6A1.
 *
 * Finds a free block in the game heap and marks it used. Blocks are
 * chained by segment: next = segment + size (word +2); word +0 previous
 * block; word +4; byte +8 flags (0x80 in use). Bounds ds:[0x742A] first
 * block, ds:[0x742E] end; ds:[0x742C] is the search start.
 *   from DX = ES = ds:[0x742C], walk blocks:
 *     free (bit 0x80 clear) and size >= AX (unsigned): found;
 *     else DX += size; if DX == end, DX = first; if DX == start: fail,
 *       return with the flags of the last compare.
 *   found:
 *     if size != AX and size != AX + 1: split off the remainder:
 *       BX = size - AX; ES = block + AX; clear_block_header fn_2F48A();
 *       remainder size = BX; remainder prev = old block;
 *       if remainder + size != end: the block after it gets prev =
 *         remainder;
 *       old block size = AX;
 *     word +4 = 0; flags byte = 0x80; ds:[0x742C] = block;
 *     AX = block segment; ZF set by "and ax, ax".
 *
 * The name alloc_heap_block is inferred from behavior. fn_2F33A is a
 * one-line shim.
 *
 * src/recomp/fn_2F33A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F33A(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F33A");
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742C)); /* mov dx, word ds:[0x742C] */
//     cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
// L_fn_2F33A_000008:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F33A_000017;  /* jne 0x0017 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
//     if (cc_be(cpu)) goto L_fn_2F33A_00002E;  /* jbe 0x002E */
// L_fn_2F33A_000017:;
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
//     if (cc_ne(cpu)) goto L_fn_2F33A_000026;  /* jne 0x0026 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov dx, word ds:[0x742A] */
// L_fn_2F33A_000026:;
//     flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
//     if (cc_e(cpu)) goto L_fn_2F33A_00008B;   /* je 0x008B */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F33A_000008;                  /* jmp 0x0008 */
// L_fn_2F33A_00002E:;
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
//     if (cc_e(cpu)) goto L_fn_2F33A_000077;   /* je 0x0077 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2)); /* cmp ax, word es:[0x2] */
//     if (cc_e(cpu)) goto L_fn_2F33A_000077;   /* je 0x0077 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov bx, word es:[0x2] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F48A(cpu);                           /* call 0x0150 */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->bx)); /* mov word es:[0x2], bx */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F33A_000070;   /* je 0x0070 */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
// L_fn_2F33A_000070:;
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->cx)); /* mov word es:[0x2], cx */
// L_fn_2F33A_000077:;
//     mem_write16(cpu, cpu->es, 0x4, (uint16_t)(0x0)); /* mov word es:[0x4], 0x0 */
//     mem_write8(cpu, cpu->es, 0x8, (uint8_t)(0x80)); /* mov byte es:[0x8], 0x80 */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     { uint16_t _r = cpu->ax & cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, ax */
// L_fn_2F33A_00008B:;
//     cpu->sp += 2; return;                    /* ret */
// }

#define HEAP_FIRST     0x742A   /* first block segment */
#define HEAP_ROVER     0x742C   /* search start segment */
#define HEAP_END       0x742E   /* end of the heap */
#define BLK_PREV       0x0      /* block header: previous block segment */
#define BLK_SIZE       0x2      /* block header: size in paragraphs */
#define BLK_FIELD_4    0x4
#define BLK_FLAGS      0x8      /* block header: flags byte */
#define BLK_IN_USE     0x80

void alloc_heap_block(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F33A");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, HEAP_ROVER)); /* mov dx, word ds:[0x742C] */
    cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */

    /* Walk the blocks from the rover until a free block large enough is
     * found, or the walk comes back to the start. */
    for (;;) {
        flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE); /* test byte es:[0x8], 0x80 */
        int fits = cc_e(cpu);                /* jne 0x0017 */
        if (fits) {
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* cmp ax, word es:[0x2] */
            fits = cc_be(cpu);               /* jbe 0x002E */
        }
        if (fits)
            break;

        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, BLK_SIZE))); /* add dx, word es:[0x2] */
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp dx, word ds:[0x742E] */
        if (cc_e(cpu))                       /* jne 0x0026 */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, HEAP_FIRST)); /* mov dx, word ds:[0x742A] */
        flags_cmp16(cpu, cpu->dx, cpu->cx);  /* cmp dx, cx */
        if (cc_e(cpu)) {                     /* je 0x008B */
            cpu->sp += 2; return;            /* ret */
        }
        cpu->es = (uint16_t)(cpu->dx);       /* mov es, dx */
        RECOMP_TICK(cpu);
    }

    /* Split the block unless it fits exactly or with one paragraph spare. */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* cmp ax, word es:[0x2] */
    int split = !cc_e(cpu);                  /* je 0x0077 */
    if (split) {
        cpu->ax = inc16(cpu, cpu->ax);       /* inc ax */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE)); /* cmp ax, word es:[0x2] */
        split = !cc_e(cpu);                  /* je 0x0077 */
    }
    if (split) {
        cpu->ax = dec16(cpu, cpu->ax);       /* dec ax */
        push16(cpu, cpu->es);                /* push es */
        cpu->cx = (uint16_t)(cpu->ax);       /* mov cx, ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, BLK_SIZE)); /* mov bx, word es:[0x2] */
        cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
        cpu->ax = (uint16_t)(cpu->es);       /* mov ax, es */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
        cpu->es = (uint16_t)(cpu->ax);       /* mov es, ax */
        near_call(cpu, fn_2F48A);            /* call 0x0150 */
        mem_write16(cpu, cpu->es, BLK_SIZE, (uint16_t)(cpu->bx)); /* mov word es:[0x2], bx */
        cpu->ax = (uint16_t)(cpu->bx);       /* mov ax, bx */
        cpu->bx = (uint16_t)(pop16(cpu));    /* pop bx */
        mem_write16(cpu, cpu->es, BLK_PREV, (uint16_t)(cpu->bx)); /* mov word es:[0x0], bx */
        cpu->dx = (uint16_t)(cpu->es);       /* mov dx, es */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END)); /* cmp ax, word ds:[0x742E] */
        if (!cc_e(cpu)) {                    /* je 0x0070 */
            push16(cpu, cpu->es);            /* push es */
            cpu->es = (uint16_t)(cpu->ax);   /* mov es, ax */
            cpu->ax = (uint16_t)(pop16(cpu)); /* pop ax */
            mem_write16(cpu, cpu->es, BLK_PREV, (uint16_t)(cpu->ax)); /* mov word es:[0x0], ax */
        }
        cpu->es = (uint16_t)(cpu->bx);       /* mov es, bx */
        mem_write16(cpu, cpu->es, BLK_SIZE, (uint16_t)(cpu->cx)); /* mov word es:[0x2], cx */
    }

    /* Mark the block used and return its segment in AX. */
    mem_write16(cpu, cpu->es, BLK_FIELD_4, (uint16_t)(0x0)); /* mov word es:[0x4], 0x0 */
    mem_write8(cpu, cpu->es, BLK_FLAGS, (uint8_t)(BLK_IN_USE)); /* mov byte es:[0x8], 0x80 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, HEAP_ROVER, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->ax = logic16(cpu, cpu->ax & cpu->ax); /* and ax, ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2F33A(CPU *cpu) { alloc_heap_block(cpu); }

/*
 * swap_out_heap_blocks.c - cleaned body of fn_2F87F (linear 0x2F87F).
 *
 * Near (ret), entry 2EE1:0A6F. Register argument AX = paragraphs
 * needed. BP saved (only once a loader exists). Called by the heap
 * search fn_2F041 as a last resort. Returns CF clear on success, CF set
 * on failure.
 *
 *   - no active loader (ds:[0x7442] == 0): fail;
 *   - scan the heap from the rover ds:[0x742C], wrapping at ds:[0x742E]
 *     to ds:[0x742A], until back at the start. Candidates are in use and
 *     not locked (bits 0x80 set, 0x20 clear). BX = size, plus the next
 *     block's size if the next block exists and is free, plus... the
 *     previous block: the code checks prev != 0 and then tests this
 *     block's own flags bit 0x80, which is set for a candidate, so the
 *     previous block is never added (original quirk);
 *     if AX <= BX: choose this block, SI = 0 (done after this one);
 *     else remember the largest BX and its block;
 *   - scan finished: no candidate: fail; else AX -= largest, choose the
 *     largest;
 *   - units = size >> 5 (arithmetic), +1 if size & 0x1F;
 *   - find the first active loader whose capacity (+0xC) >= units
 *     (signed compare); none: fail;
 *   - call the loader's store routine (+2); the block's handle gets
 *     flags |= 8, &= 0xF8, |= loader index, offset = BP, segment = size;
 *     free_heap_block (fn_2F40B) frees the block;
 *   - if SI != 0 repeat with the remaining AX, else succeed.
 *
 * The name swap_out_heap_blocks is inferred from behavior. fn_2F87F is
 * a one-line shim.
 *
 * src/recomp/fn_2F87F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define LOADER_STORE     0x2     /* descriptor: store (swap out) routine */
#define LOADER_CAPACITY  0xC     /* descriptor: capacity */

#define MM_TABLE_SEG     0x7424  /* segment of the handle table; 0 = not set up */
#define MM_TABLE_END     0x7428  /* end offset of the handle table */
#define MM_RESERVE_PARAS 0x7432  /* paragraphs of DOS memory left free */
#define HEAP_FIRST       0x742A  /* segment of the first heap block */
#define HEAP_ROVER       0x742C  /* segment where the free search starts */
#define HEAP_END         0x742E  /* end marker segment */
#define LOADER_LIST      0x7442  /* active loader descriptors, 0-terminated */
#define BLK_PREV         0x0     /* block header: previous block segment */
#define BLK_SIZE         0x2     /* block header: size in paragraphs */
#define BLK_HANDLE       0x4     /* block header: handle entry offset */
#define BLK_FLAGS        0x8     /* block header: flags */
#define BLK_IN_USE       0x80
#define BLK_LOCKED       0x20
#define H_SEGMENT        0x2     /* handle entry: segment */
#define H_FLAGS          0x4     /* handle entry: flags */
#define H_MOVED          0x08

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F87F(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F87F");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7442), 0x0); /* cmp word ds:[0x7442], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2F87F_000009;  /* jne 0x0009 */
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->sp += 2; return;                    /* ret */
// L_fn_2F87F_000009:;
//     push16(cpu, cpu->bp);                    /* push bp */
// L_fn_2F87F_00000A:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742C)); /* mov dx, word ds:[0x742C] */
//     cpu->cx = (uint16_t)(cpu->dx);           /* mov cx, dx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
// L_fn_2F87F_000017:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_e(cpu)) goto L_fn_2F87F_00006C;   /* je 0x006C */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x20); /* test byte es:[0x8], 0x20 */
//     if (cc_ne(cpu)) goto L_fn_2F87F_00006C;  /* jne 0x006C */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov bx, word es:[0x2] */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
//     if (cc_e(cpu)) goto L_fn_2F87F_000046;   /* je 0x0046 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F87F_000046;  /* jne 0x0046 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, 0x2))); /* add bx, word es:[0x2] */
// L_fn_2F87F_000046:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0)); /* mov dx, word es:[0x0] */
//     flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2F87F_00005F;   /* je 0x005F */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x80); /* test byte es:[0x8], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F87F_00005F;  /* jne 0x005F */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, 0x2))); /* add bx, word es:[0x2] */
// L_fn_2F87F_00005F:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
//     if (cc_be(cpu)) goto L_fn_2F87F_000097;  /* jbe 0x0097 */
//     flags_cmp16(cpu, cpu->bx, cpu->si);      /* cmp bx, si */
//     if (cc_be(cpu)) goto L_fn_2F87F_00006C;  /* jbe 0x006C */
//     cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
//     cpu->di = (uint16_t)(cpu->es);           /* mov di, es */
// L_fn_2F87F_00006C:;
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, 0x2))); /* add dx, word es:[0x2] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp dx, word ds:[0x742E] */
//     if (cc_ne(cpu)) goto L_fn_2F87F_00007D;  /* jne 0x007D */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov dx, word ds:[0x742A] */
// L_fn_2F87F_00007D:;
//     flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
//     if (cc_e(cpu)) goto L_fn_2F87F_000085;   /* je 0x0085 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F87F_000017;                  /* jmp 0x0017 */
// L_fn_2F87F_000085:;
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2F87F_00008E;  /* jne 0x008E */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->sp += 2; return;                    /* ret */
// L_fn_2F87F_00008E:;
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->es = (uint16_t)(cpu->di);           /* mov es, di */
//     goto L_fn_2F87F_00009A;                  /* jmp 0x009A */
//     /* nop */                                /* nop */
// L_fn_2F87F_000097:;
//     cpu->si = (uint16_t)(0x0);               /* mov si, 0x0 */
// L_fn_2F87F_00009A:;
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov ax, word es:[0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     { uint8_t _r = cpu->cl & 0x1F; flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* and cl, 0x1F */
//     if (cc_e(cpu)) goto L_fn_2F87F_0000AB;   /* je 0x00AB */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
// L_fn_2F87F_0000AB:;
//     cpu->bx = (uint16_t)(0x7442);            /* mov bx, 0x7442 */
//     cpu->dl = (uint8_t)(0x0);                /* mov dl, 0x0 */
// L_fn_2F87F_0000B0:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov si, word ds:[bx] */
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2F87F_0000FD;   /* je 0x00FD */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC)), cpu->ax); /* cmp word ds:[si+0xC], ax */
//     if (cc_ge(cpu)) goto L_fn_2F87F_0000C3;  /* jge 0x00C3 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
//     { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dl */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F87F_0000B0;                  /* jmp 0x00B0 */
// L_fn_2F87F_0000C3:;
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2))); /* call word ds:[si+0x2] */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov cx, word es:[0x2] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x8; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x8 */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0xF8; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xF8 */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], dl */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->bp)); /* mov word es:[di], bp */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->cx)); /* mov word es:[di+0x2], cx */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F40B(cpu);                           /* call 0xFB8C */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2F87F_000102;   /* je 0x0102 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F87F_00000A;                  /* jmp 0x000A */
// L_fn_2F87F_0000FD:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->sp += 2; return;                    /* ret */
// L_fn_2F87F_000102:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->sp += 2; return;                    /* ret */
// }

void swap_out_heap_blocks(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F87F");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LOADER_LIST), 0x0);
    if (cc_e(cpu)) {
        cpu->flags |= FLAG_CF; /* no loaders: fail */
        near_return(cpu);
        return;
    }
    push16(cpu, cpu->bp);
    for (;;) {
        int chosen = 0;
        push16(cpu, cpu->ax);

        /* Scan the heap from the rover for a swappable block (in use,
         * not locked) whose size plus adjacent free space covers AX. */
        cpu->dx = mem_read16(cpu, cpu->ds, HEAP_ROVER);
        cpu->cx = cpu->dx;
        cpu->es = cpu->dx;
        cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* best size so far */
        cpu->di = logic16(cpu, cpu->di ^ cpu->di); /* best block */
        for (;;) {
            flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE);
            if (!cc_e(cpu)) {
                flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_LOCKED);
                if (cc_e(cpu)) {
                    push16(cpu, cpu->es);
                    cpu->bx = mem_read16(cpu, cpu->es, BLK_SIZE);
                    cpu->dx = cpu->es;
                    cpu->dx = flags_add16(cpu, cpu->dx, cpu->bx);
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, HEAP_END));
                    if (!cc_e(cpu)) {
                        cpu->es = cpu->dx;
                        flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE);
                        if (cc_e(cpu))
                            cpu->bx = flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, BLK_SIZE));
                    }
                    cpu->es = pop16(cpu);
                    push16(cpu, cpu->es);
                    cpu->dx = mem_read16(cpu, cpu->es, BLK_PREV);
                    flags_cmp16(cpu, cpu->dx, 0x0);
                    if (!cc_e(cpu)) {
                        /* Checks this block's flags, which are in use here,
                         * so the previous block is never added (original quirk). */
                        flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_IN_USE);
                        if (cc_e(cpu))
                            cpu->bx = flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->es, BLK_SIZE));
                    }
                    cpu->es = pop16(cpu);
                    flags_cmp16(cpu, cpu->ax, cpu->bx);
                    if (cc_be(cpu)) {
                        chosen = 1;
                        break;
                    }
                    flags_cmp16(cpu, cpu->bx, cpu->si);
                    if (!cc_be(cpu)) {
                        cpu->si = cpu->bx;
                        cpu->di = cpu->es;
                    }
                }
            }
            cpu->dx = cpu->es;
            cpu->dx = flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, BLK_SIZE));
            flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, HEAP_END));
            if (cc_e(cpu))
                cpu->dx = mem_read16(cpu, cpu->ds, HEAP_FIRST);
            flags_cmp16(cpu, cpu->dx, cpu->cx);
            if (cc_e(cpu))
                break;
            cpu->es = cpu->dx;
            RECOMP_TICK(cpu);
        }

        if (!chosen) {
            flags_cmp16(cpu, cpu->si, 0x0);
            if (cc_e(cpu)) {
                cpu->ax = pop16(cpu);
                cpu->bp = pop16(cpu);
                cpu->flags |= FLAG_CF;
                near_return(cpu);
                return;
            }
            /* Nothing big enough: swap out the largest candidate and retry
             * with the rest. */
            cpu->ax = pop16(cpu);
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si);
            push16(cpu, cpu->ax);
            cpu->es = cpu->di;
        } else {
            cpu->si = 0x0;
        }

        /* Paragraphs of the block, rounded up to 32-paragraph units. */
        push16(cpu, cpu->si);
        cpu->ax = mem_read16(cpu, cpu->es, BLK_SIZE);
        push16(cpu, cpu->ax);
        cpu->cl = 0x5;
        cpu->ax = sar16(cpu, cpu->ax, cpu->cl);
        cpu->cx = pop16(cpu);
        cpu->cl = and8(cpu, cpu->cl, 0x1F);
        if (!cc_e(cpu))
            cpu->ax = inc16(cpu, cpu->ax);

        /* Find the first active loader whose capacity fits. */
        cpu->bx = LOADER_LIST;
        cpu->dl = 0x0;
        for (;;) {
            cpu->si = mem_read16(cpu, cpu->ds, cpu->bx);
            flags_cmp16(cpu, cpu->si, 0x0);
            if (cc_e(cpu)) {
                cpu->si = pop16(cpu);
                cpu->ax = pop16(cpu);
                cpu->bp = pop16(cpu);
                cpu->flags |= FLAG_CF;
                near_return(cpu);
                return;
            }
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + LOADER_CAPACITY)), cpu->ax);
            if (cc_ge(cpu))
                break;
            cpu->bx = flags_add16(cpu, cpu->bx, 0x2);
            cpu->dl = inc8(cpu, cpu->dl);
            RECOMP_TICK(cpu);
        }

        /* Ask the loader to store the block, then mark its handle moved. */
        push16(cpu, cpu->es);
        push16(cpu, cpu->dx);
        push16(cpu, 0xFFFF);
        dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + LOADER_STORE)));
        cpu->dx = pop16(cpu);
        cpu->es = pop16(cpu);
        push16(cpu, cpu->es);
        cpu->cx = mem_read16(cpu, cpu->es, BLK_SIZE);
        cpu->di = mem_read16(cpu, cpu->es, BLK_HANDLE);
        cpu->ax = mem_read16(cpu, cpu->ds, MM_TABLE_SEG);
        cpu->es = cpu->ax;
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS),
                   logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) | H_MOVED));
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS),
                   logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & 0xF8));
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS),
                   logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) | cpu->dl));
        mem_write16(cpu, cpu->es, cpu->di, cpu->bp);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), cpu->cx);
        cpu->es = pop16(cpu);
        near_call(cpu, fn_2F40B); /* free_heap_block */
        cpu->si = pop16(cpu);
        cpu->ax = pop16(cpu);
        flags_cmp16(cpu, cpu->si, 0x0);
        if (cc_e(cpu))
            break;
        RECOMP_TICK(cpu);
    }
    cpu->bp = pop16(cpu);
    cpu->flags &= (uint16_t)~FLAG_CF;
    near_return(cpu);
}

/* 0x2F87F: address shim for existing call sites. */
void fn_2F87F(CPU *cpu) { swap_out_heap_blocks(cpu); }

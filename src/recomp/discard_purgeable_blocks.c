/*
 * discard_purgeable_blocks.c - cleaned body of fn_2F3C6 (linear 0x2F3C6).
 *
 * Near (ret), entry 2EE1:05B6. No arguments, no stack check. SI is not
 * saved. Called by the heap search fn_2F041 after compaction fails.
 *
 * Walks the heap from ds:[0x742A] (which also becomes the rover
 * ds:[0x742C]). A block with flags bit 0x40 set and bit 0x20 clear is
 * discarded: SI = 1, its handle (table ds:[0x7424], offset +4 of the
 * block) gets flags bit 0x10, and free_heap_block (fn_2F40B) frees it;
 * the walk then re-examines the same segment. Other blocks advance by
 * their size. Ends at ds:[0x742E]. Returns with ZF set by
 * "cmp si, 0": ZF clear if any block was discarded.
 *
 * The name discard_purgeable_blocks is inferred from behavior.
 * fn_2F3C6 is a one-line shim.
 *
 * src/recomp/fn_2F3C6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define BLK_PURGEABLE    0x40
#define H_DISCARDED      0x10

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
// void fn_2F3C6(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F3C6");
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742A)); /* mov ax, word ds:[0x742A] */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
// L_fn_2F3C6_000008:;
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x40); /* test byte es:[0x8], 0x40 */
//     if (cc_e(cpu)) goto L_fn_2F3C6_000036;   /* je 0x0036 */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, 0x8) & 0x20); /* test byte es:[0x8], 0x20 */
//     if (cc_ne(cpu)) goto L_fn_2F3C6_000036;  /* jne 0x0036 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x4)); /* mov di, word es:[0x4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov dx, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x10; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x10 */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F40B(cpu);                           /* call 0x0045 */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F3C6_000008;                  /* jmp 0x0008 */
// L_fn_2F3C6_000036:;
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, 0x2))); /* add ax, word es:[0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x742E)); /* cmp ax, word ds:[0x742E] */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2F3C6_000008;  /* jne 0x0008 */
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     cpu->sp += 2; return;                    /* ret */
// }

void discard_purgeable_blocks(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F3C6");
    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    cpu->ax = mem_read16(cpu, cpu->ds, HEAP_FIRST);
    mem_write16(cpu, cpu->ds, HEAP_ROVER, cpu->ax);
    for (;;) {
        cpu->es = cpu->ax;
        flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_PURGEABLE);
        if (!cc_e(cpu)) {
            flags_logic8(cpu, mem_read8(cpu, cpu->es, BLK_FLAGS) & BLK_LOCKED);
            if (cc_e(cpu)) {
                /* Purgeable and not locked: mark its handle moved and free it.
                 * The walk restarts at the same segment, which the free may
                 * have merged with a neighbour. */
                cpu->si = 0x1;
                push16(cpu, cpu->es);
                cpu->di = mem_read16(cpu, cpu->es, BLK_HANDLE);
                cpu->dx = mem_read16(cpu, cpu->ds, MM_TABLE_SEG);
                cpu->es = cpu->dx;
                {
                    uint8_t f = logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) | H_DISCARDED);
                    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), f);
                }
                cpu->es = pop16(cpu);
                push16(cpu, cpu->ax);
                near_call(cpu, fn_2F40B); /* free_heap_block */
                cpu->ax = pop16(cpu);
                RECOMP_TICK(cpu);
                continue;
            }
        }
        cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, BLK_SIZE));
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, HEAP_END));
        RECOMP_TICK(cpu);
        if (cc_e(cpu))
            break;
    }
    flags_cmp16(cpu, cpu->si, 0x0); /* ZF clear if any block was discarded */
    near_return(cpu);
}

/* 0x2F3C6: address shim for existing call sites. */
void fn_2F3C6(CPU *cpu) { discard_purgeable_blocks(cpu); }

/*
 * shutdown_memory_manager.c - cleaned body of fn_2EEFF (linear 0x2EEFF).
 *
 * Far (retf), entry 2EE1:00EF. No arguments. BP and ES saved. No stack
 * check. Called by fatal_exit.
 *
 * Shuts the resource memory manager down: INT 21h AH=49h frees the DOS
 * block at ES = ds:[0x7424]; for each active loader in the list
 * ds:0x7442 (0-terminated) its shutdown routine (+6) is called; then
 * ds:[0x7424] = 0.
 *
 * The name shutdown_memory_manager is inferred from behavior. fn_2EEFF
 * is a one-line shim.
 *
 * src/recomp/fn_2EEFF_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "runtime16.h"

#define LOADER_SHUTDOWN  0x6     /* descriptor: shutdown routine */
#define DOS_FREE         0x49    /* INT 21h AH=49h: free memory */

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
// void fn_2EEFF(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2EEFF");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ah = (uint8_t)(0x49);               /* mov ah, 0x49 */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->bx = (uint16_t)(0x7442);            /* mov bx, 0x7442 */
// L_fn_2EEFF_000010:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov si, word ds:[bx] */
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2EEFF_000021;   /* je 0x0021 */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x6))); /* call word ds:[si+0x6] */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2EEFF_000010;                  /* jmp 0x0010 */
// L_fn_2EEFF_000021:;
//     mem_write16(cpu, cpu->ds, 0x7424, (uint16_t)(0x0)); /* mov word ds:[0x7424], 0x0 */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void shutdown_memory_manager(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EEFF");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);

    /* Free the DOS block holding the handle table and heap. */
    cpu->ax = mem_read16(cpu, cpu->ds, MM_TABLE_SEG);
    cpu->es = cpu->ax;
    cpu->ah = DOS_FREE;
    dos_int21(cpu);

    /* Shut down each active loader. */
    cpu->bx = LOADER_LIST;
    for (;;) {
        cpu->si = mem_read16(cpu, cpu->ds, cpu->bx);
        flags_cmp16(cpu, cpu->si, 0x0);
        if (cc_e(cpu))
            break;
        push16(cpu, cpu->bx);
        push16(cpu, 0xFFFF);
        dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + LOADER_SHUTDOWN)));
        cpu->bx = pop16(cpu);
        cpu->bx = flags_add16(cpu, cpu->bx, 0x2);
        RECOMP_TICK(cpu);
    }

    mem_write16(cpu, cpu->ds, MM_TABLE_SEG, 0x0);
    cpu->es = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2EEFF: address shim for existing call sites. */
void fn_2EEFF(CPU *cpu) { shutdown_memory_manager(cpu); }

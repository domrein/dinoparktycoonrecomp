/*
 * realloc_mem.c - cleaned body of fn_2F831 (linear 0x2F831).
 *
 * Far (retf), entry 2EE1:0A21. Arguments: far pointer ss:[bp+6..bp+8],
 * new size in bytes ss:[bp+0xA]. ES and DI saved. No stack check.
 * Called by the C runtime path-normalising routine fn_0481C.
 *
 *   - pointer 0:0: return alloc_mem (fn_2EFE1) of the size;
 *   - otherwise the pointer is written as a temporary handle entry at
 *     the start of the handle table (ds:[0x7424]:0000), and
 *     resize_handle_block (fn_2F6A1) is called with handle
 *     table:0000, the size zero-extended to 32 bits, as a near call;
 *     returns DX:AX = the (possibly moved) pointer from table:0000.
 *
 * The name realloc_mem is inferred from behavior. fn_2F831 is a
 * one-line shim.
 *
 * src/recomp/fn_2F831_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PTR_OFF      0x6
#define ARG_PTR_SEG      0x8
#define ARG_SIZE         0xA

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
// void fn_2F831(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F831");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     { uint16_t _r = cpu->dx | cpu->di; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, di */
//     if (cc_e(cpu)) goto L_fn_2F831_000041;   /* je 0x0041 */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, 0, (uint16_t)(cpu->di)); /* mov word es:[0x0], di */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2EE1);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F6A1(cpu);                           /* call 0xFE70 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, 0)); /* mov ax, word es:[0x0] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
// L_fn_2F831_00003B:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2F831_000041:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2EE1);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EFE1(cpu);                           /* call 0xF7B0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2F831_00003B;                  /* jmp 0x003B */
// }

void realloc_mem(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F831");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->di);

    cpu->ax = mem_read16(cpu, cpu->ds, MM_TABLE_SEG);
    cpu->di = bp16(cpu, ARG_PTR_OFF);
    cpu->es = bp16(cpu, ARG_PTR_SEG);
    cpu->dx = cpu->es;
    cpu->dx = logic16(cpu, cpu->dx | cpu->di);
    if (!cc_e(cpu)) {
        /* Store the pointer as a temporary handle at table_seg:0000 and
         * resize that handle's block. */
        cpu->dx = cpu->es;
        cpu->es = cpu->ax;
        mem_write16(cpu, cpu->es, 0x0, cpu->di);
        mem_write16(cpu, cpu->es, 0x2, cpu->dx);
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, ARG_SIZE));
        push16(cpu, cpu->es);
        push16(cpu, cpu->ax);
        /* nop */
        push16(cpu, SEG_2EE1); /* push cs: near call */
        near_call(cpu, fn_2F6A1); /* resize_handle_block */
        pop_args(cpu, 0x8);
        cpu->ax = mem_read16(cpu, cpu->ds, MM_TABLE_SEG);
        cpu->ax = mem_read16(cpu, cpu->es, 0x0);
        cpu->dx = mem_read16(cpu, cpu->es, 0x2);
    } else {
        /* NULL pointer: plain allocation. */
        push16(cpu, bp16(cpu, ARG_SIZE));
        /* nop */
        push16(cpu, SEG_2EE1); /* push cs: near call */
        near_call(cpu, fn_2EFE1); /* alloc_mem */
        pop_args(cpu, 0x2);
        RECOMP_TICK(cpu);
    }

    cpu->di = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2F831: address shim for existing call sites. */
void fn_2F831(CPU *cpu) { realloc_mem(cpu); }

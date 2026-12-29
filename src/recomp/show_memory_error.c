/*
 * show_memory_error.c - cleaned body of fn_2E5C1 (linear 0x2E5C1).
 *
 * Far (retf), entry 2E5C:0001 (the lift sets cs = SEG_28FF). Frame of 0x70
 * bytes. Stack check. Arguments [bp+6]:[bp+8]. Installed as the memory
 * manager error handler by init_swap_file (fn_2E634): ds:[0x7434] = 1,
 * ds:[0x7436] = 0x2E5C. lock_handle, unlock_handle and others call it
 * through that far pointer with 0:0 or an argument.
 *
 * get_heap_stats(&free, &largest, &locked); sprintf(buffer,
 * "memory err %d at %ld... bytes=%ld maxblk=%ld lokd=%ld\n", ds:[0x7430],
 * arg, free, largest, locked); fatal_exit(buffer); exit(1). fatal_exit
 * exits, so the exit(1) and the epilogue after it are not reached in the
 * game; they are kept.
 *
 * The name show_memory_error is inferred from behavior.
 *
 * fn_2E5C1 is a one-line shim.
 *
 * src/recomp/fn_2E5C1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_AT_OFF     0x6    /* far pointer / long passed by the caller */
#define ARG_AT_SEG     0x8
#define LOCAL_FREE     (-0x4)    /* int32 free bytes */
#define LOCAL_LARGEST  (-0x8)    /* int32 largest free block */
#define LOCAL_LOCKED   (-0xC)    /* int32 locked bytes */
#define LOCAL_BUFFER   (-0x70)   /* message buffer */
#define MM_ERROR       0x7430    /* last memory manager error code */
#define FMT_MEMORY_ERR 0x70A8    /* "memory err %d at %ld... bytes=%ld maxblk=%ld lokd=%ld\n" */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2E5C1(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2E5C1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x70)); /* sub sp, 0x70 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E5C1_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E5C1_000011:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F603(cpu);                           /* call 2EE1:07F3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7430)); /* push word ds:[0x7430] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x70A8);            /* mov ax, 0x70A8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70)); /* lea ax, word ss:[bp+-0x70] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x1A)); /* add sp, 0x1A */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70)); /* lea ax, word ss:[bp+-0x70] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void show_memory_error(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2E5C1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x70); /* sub sp, 0x70 */
    stack_check(cpu, SEG_28FF);

    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_LOCKED); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_LARGEST); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_FREE); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_2F603);        /* call 2EE1:07F3 get_heap_stats */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    push16(cpu, bp16(cpu, LOCAL_LOCKED + 2)); /* push word ss:[bp+-0xA] */
    push16(cpu, bp16(cpu, LOCAL_LOCKED));    /* push word ss:[bp+-0xC] */
    push16(cpu, bp16(cpu, LOCAL_LARGEST + 2)); /* push word ss:[bp+-0x6] */
    push16(cpu, bp16(cpu, LOCAL_LARGEST));   /* push word ss:[bp+-0x8] */
    push16(cpu, bp16(cpu, LOCAL_FREE + 2));  /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FREE));      /* push word ss:[bp+-0x4] */
    push16(cpu, bp16(cpu, ARG_AT_SEG));       /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_AT_OFF));       /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, MM_ERROR)); /* push word ds:[0x7430] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = FMT_MEMORY_ERR;                /* mov ax, 0x70A8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x70] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05BE8);        /* call 0000:5BE8 sprintf */
    pop_args(cpu, 0x1A);                     /* add sp, 0x1A */

    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x70] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_0F4FE);        /* call 0F0B:044E fatal_exit */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    /* Not reached: fatal_exit exits the game. */
    cpu->ax = 0x1;                           /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01604);        /* call 0000:1604 exit */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2E5C1: address shim for existing call sites. */
void fn_2E5C1(CPU *cpu) { show_memory_error(cpu); }

/*
 * copy_bytes_return_zero.c - cleaned body of fn_0EB09 (linear 0x0EB09).
 *
 * Far, entry 0D88:1289. Arguments: far source ss:[bp+6]:[bp+8], far
 * destination ss:[bp+0xA]:[bp+0xC], byte count ss:[bp+0xE]. BP saved.
 * Stack check.
 *
 * init_graphics_driver (fn_0F0C5) stores 0D88:1289 in the driver slot
 * ds:[0xA2BE] for both the Mode X (byte ds:[0x3C4A] == 4) and the linear
 * (byte ds:[0x3C4A] == 3) driver tables. No call, jump or other data
 * pointer to the entry was found in DINOPARK.EXE, and no instruction
 * reads ds:[0xA2BE] (only the two stores at linear 0x0F1A9 and 0x0F34E),
 * so the slot appears to be unused.
 *
 * Copies the byte count from the source to the destination with
 * fn_04FB8(destination, source, count) and returns AX = 0.
 *
 * The name copy_bytes_return_zero is inferred from behavior. fn_0EB09 is
 * a one-line shim.
 *
 * src/recomp/fn_0EB09_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0EB09(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0EB09");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0EB09_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0EB09_00000E:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_SRC_OFF  0x6
#define ARG_SRC_SEG  0x8
#define ARG_DST_OFF  0xA
#define ARG_DST_SEG  0xC
#define ARG_COUNT    0xE

void copy_bytes_return_zero(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0EB09");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0D88);
    push16(cpu, bp16(cpu, ARG_COUNT));       /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_SRC_SEG));     /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_SRC_OFF));     /* push word ss:[bp+0x6] */
    push16(cpu, bp16(cpu, ARG_DST_SEG));     /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_DST_OFF));     /* push word ss:[bp+0xA] */
    far_call(cpu, SEG_0D88, fn_04FB8);        /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0EB09: address shim for existing call sites. */
void fn_0EB09(CPU *cpu) { copy_bytes_return_zero(cpu); }

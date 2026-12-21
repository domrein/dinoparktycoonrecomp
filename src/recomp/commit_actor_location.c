/*
 * commit_actor_location.c - cleaned body of fn_14CAB (linear 0x14CAB).
 *
 * Far, entry 13C5:105B. One far pointer argument ss:[bp+6]:[bp+8], a
 * 0x30-byte actor record (array far ds:[0xA5EE]). No saved registers.
 * Stack check.
 *
 *   +0x1A = (+0x26 == -1) ? 0 : 1
 *   byte ds:0xA498[+4]--      (location the actor leaves)
 *   byte ds:0xA498[+6]++      (location the actor enters)
 *   if +0xC == 2: +0x1C = 0
 * Called from fn_14CFC and fn_15437 (push cs / near calls) after they
 * change the actor's location words.
 *
 * The name commit_actor_location is inferred from behavior. fn_14CAB is
 * a one-line shim.
 *
 * src/recomp/fn_14CAB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_REC_OFF      0x6     /* far pointer to the actor record */
#define REC_LOC_FROM     0x4
#define REC_LOC_TO       0x6
#define REC_STATE        0xC
#define REC_FIELD_1A     0x1A
#define REC_FIELD_1C     0x1C
#define REC_FIELD_26     0x26
#define LOCATION_COUNTS  (-0x5B68) /* byte table ds:0xA498 */


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_14CAB(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_14CAB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_14CAB_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_14CAB_00000E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26)), 0xFFFF); /* cmp word es:[bx+0x26], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_14CAB_000020;  /* jne 0x0020 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x0)); /* mov word es:[bx+0x1A], 0x0 */
//     goto L_fn_14CAB_000029;                  /* jmp 0x0029 */
// L_fn_14CAB_000020:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A), (uint16_t)(0x1)); /* mov word es:[bx+0x1A], 0x1 */
// L_fn_14CAB_000029:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[bx+-0x5B68] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov bx, word es:[bx+0x6] */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[bx+-0x5B68] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_14CAB_00004F;  /* jne 0x004F */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
// L_fn_14CAB_00004F:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void commit_actor_location(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_14CAB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_13C5);

    /* +0x1A = 0 when +0x26 == -1, else 1 */
    { uint16_t _o = bp16(cpu, ARG_REC_OFF); uint16_t _s = bp16(cpu, ARG_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FIELD_26)), 0xFFFF); /* cmp word es:[bx+0x26], 0xFFFF */
    if (cc_e(cpu)) {                         /* jne 0x0020 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FIELD_1A), (uint16_t)(0x0)); /* mov word es:[bx+0x1A], 0x0 */
    } else {
        { uint16_t _o = bp16(cpu, ARG_REC_OFF); uint16_t _s = bp16(cpu, ARG_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FIELD_1A), (uint16_t)(0x1)); /* mov word es:[bx+0x1A], 0x1 */
    }

    /* Leave location +4: decrement its byte in the count table ds:0xA498 */
    { uint16_t _o = bp16(cpu, ARG_REC_OFF); uint16_t _s = bp16(cpu, ARG_REC_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_FROM))); /* mov bx, word es:[bx+0x4] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS), dec8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS)))); /* dec byte ds:[bx+-0x5B68] */

    /* Enter location +6: increment its byte in the same table */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_REC_OFF)); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_LOC_TO))); /* mov bx, word es:[bx+0x6] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS), inc8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + LOCATION_COUNTS)))); /* inc byte ds:[bx+-0x5B68] */

    /* State +0xC == 2: clear the timer/flag +0x1C */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_REC_OFF)); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_STATE)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
    if (cc_e(cpu))                           /* jne 0x004F */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + REC_FIELD_1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */

    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_14CAB(CPU *cpu) { commit_actor_location(cpu); }

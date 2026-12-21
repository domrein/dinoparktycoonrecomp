/*
 * remove_park_actor.c - cleaned body of fn_142D0 (linear 0x142D0).
 *
 * Far, entry 13C5:0680. One word argument: actor index ss:[bp+6]. Two
 * local words hold a far pointer. Stack check.
 *
 *   record = far ds:[0xA5EE] + index * 0x30
 *   record[+0x12] = -1
 *   if record[+0x2E] != -1:
 *       word ds:0xA428[record[+0x2E] * 0xB] = -1   (the linked 11-byte
 *       slot's +6; the 10 slots start at ds:0xA422)
 *   ds:[0x452C]--; ds:[0x452E]--
 * Called from fn_14326 when an 11-byte slot passes x 0x280 (and the slot
 * is freed), and from fn_14CFC.
 *
 * The name remove_park_actor is inferred from behavior. fn_142D0 is a
 * one-line shim.
 *
 * src/recomp/fn_142D0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_INDEX            0x6
#define LOCAL_REC_SEG        (-0x2)
#define LOCAL_REC_OFF        (-0x4)
#define FRAME_LOCALS         0x4
#define ACTOR_RECORDS_OFF    0xA5EE  /* far pointer to the 0x30-byte records */
#define ACTOR_RECORDS_SEG    0xA5F0
#define ACTOR_RECORD_SIZE    0x30
#define ACTOR_FIELD_12       0x12
#define ACTOR_LINK_2E        0x2E
#define SLOT_RECORD_SIZE     0xB
#define SLOT_RECORDS_FIELD6  (-0x5BD8) /* ds:0xA422 + 6 */
#define COUNT_452C           0x452C
#define COUNT_452E           0x452E


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_142D0(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_142D0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_142D0_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_142D0_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov dx, word ds:[0xA5F0] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov bx, word ds:[0xA5EE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x12], 0xFFFF */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E)), 0xFFFF); /* cmp word es:[bx+0x2E], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_142D0_00004A;   /* je 0x004A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word es:[bx+0x2E] */
//     cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5BD8), (uint16_t)(0xFFFF)); /* mov word ds:[bx+-0x5BD8], 0xFFFF */
// L_fn_142D0_00004A:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x452C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x452C] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x452E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x452E] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void remove_park_actor(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_142D0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0x4 */
    stack_check(cpu, SEG_13C5);

    /* Local far pointer [bp-4] = far ds:[0xA5EE] + index * 0x30 */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_INDEX)); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(ACTOR_RECORD_SIZE); /* mov dx, 0x30 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, ACTOR_RECORDS_SEG)); /* mov dx, word ds:[0xA5F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, ACTOR_RECORDS_OFF)); /* mov bx, word ds:[0xA5EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */

    /* Mark the record free: +0x12 = -1 */
    cpu->es = (uint16_t)(bp16(cpu, LOCAL_REC_SEG)); /* mov es, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + ACTOR_FIELD_12), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x12], 0xFFFF */

    /* If linked to an 11-byte slot (+0x2E != -1), free that slot's +6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + ACTOR_LINK_2E)), 0xFFFF); /* cmp word es:[bx+0x2E], 0xFFFF */
    if (!cc_e(cpu)) {                        /* je 0x004A */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + ACTOR_LINK_2E))); /* mov ax, word es:[bx+0x2E] */
        cpu->dx = (uint16_t)(SLOT_RECORD_SIZE); /* mov dx, 0xB */
        imul16(cpu, cpu->dx);                /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);       /* mov bx, ax */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + SLOT_RECORDS_FIELD6), (uint16_t)(0xFFFF)); /* mov word ds:[bx+-0x5BD8], 0xFFFF */
    }

    /* Two population counts go down */
    mem_write16(cpu, cpu->ds, COUNT_452C, dec16(cpu, mem_read16(cpu, cpu->ds, COUNT_452C))); /* dec word ds:[0x452C] */
    mem_write16(cpu, cpu->ds, COUNT_452E, dec16(cpu, mem_read16(cpu, cpu->ds, COUNT_452E))); /* dec word ds:[0x452E] */

    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_142D0(CPU *cpu) { remove_park_actor(cpu); }

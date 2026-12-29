/*
 * reset_all_object_records.c - cleaned body of fn_19840 (linear 0x19840, 1984:0000).
 *
 * Far, no arguments. BP and SI saved; 4 bytes of locals: a far pointer
 * ss:[bp-4] (offset) : ss:[bp-2] (segment) to the current record. Stack check.
 * No direct call to 1984:0000 exists in DINOPARK.EXE (no far call, no near
 * call in the segment, no stored far pointer), so it is reached only
 * through the dispatch table, if at all.
 *
 * For si = 0; si < ds:[0x580C] (signed); si++:
 *   reset_object_record(si)   (near call with CS pushed)
 *   local offset += 0xEA
 * The local far pointer is written but never read; the writes are kept.
 * RECOMP_TICK stays at the loop compare, where the lift has it.
 *
 * The name reset_all_object_records is inferred from behavior. fn_19840 is
 * a one-line shim.
 *
 * src/recomp/fn_19840_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_19840(CPU *cpu)
// {
//     cpu->cs = SEG_1984;
//     RECOMP_ENTER("fn_19840");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19840_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19840_000012:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xA8F8)); /* mov word ss:[bp+-0x4], 0xA8F8 */
//     goto L_fn_19840_00002D;                  /* jmp 0x002D */
// L_fn_19840_00001E:;
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1984);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_19878(cpu);                           /* call 0x0038 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xEA))); /* add word ss:[bp+-0x4], 0xEA */
// L_fn_19840_00002D:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x580C)); /* cmp si, word ds:[0x580C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_19840_00001E;   /* jl 0x001E */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_REC_SEG  (-0x2)
#define LOCAL_REC_OFF  (-0x4)
#define OBJECT_RECORDS 0xA8F8   /* 0xEA-byte object records */
#define OBJECT_COUNT   0x580C

/* Linear 0x19840. */
void reset_all_object_records(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_19840");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_1984);

    cpu->si = logic16(cpu, cpu->si ^ cpu->si);          /* xor si, si */
    set_bp16(cpu, LOCAL_REC_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_REC_OFF, OBJECT_RECORDS);
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, OBJECT_COUNT));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                                 /* jl 0x001E */
            break;
        push16(cpu, cpu->si);
        push16(cpu, SEG_1984);                          /* push cs */
        near_call(cpu, fn_19878);                       /* reset_object_record */
        pop_args(cpu, 0x2);
        cpu->si = inc16(cpu, cpu->si);
        set_bp16(cpu, LOCAL_REC_OFF, flags_add16(cpu, bp16(cpu, LOCAL_REC_OFF), 0xEA));
    }

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x19840: address shim for existing call sites. */
void fn_19840(CPU *cpu) { reset_all_object_records(cpu); }

/*
 * find_park_item_index.c - cleaned body of fn_0BBB0 (linear 0x0BBB0).
 *
 * Far, entry 0B29:0920. Argument: item id ss:[bp+6] (CX). Frame of 4
 * bytes: the local far pointer [bp-4]:[bp-2] to the current record.
 * Stack check. Called from draw_park_item (fn_0BDD6), fn_0BF31 and
 * park_frame (fn_1C2A6).
 *
 * Searches the park item table: ds:[0x3C56] records of 10 bytes at
 * ds:0x9139, whose first word is the item id. Returns the index of the
 * first record with that id, or -1 when none matches. DX counts the
 * records.
 *
 * The name find_park_item_index is inferred from behavior. fn_0BBB0 is a
 * one-line shim.
 *
 * src/recomp/fn_0BBB0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID        0x6
#define REC_SEG       (-0x2)  /* local far pointer to the record: segment */
#define REC_OFF       (-0x4)  /* local far pointer to the record: offset */
#define ITEM_TABLE    0x9139  /* park item records, stride 0xA; +0 = id */
#define ITEM_COUNT    0x3C56  /* word */
#define ITEM_STRIDE   0xA

/* les bx, ss:[bp-4] */
#define LES_REC() do { \
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + REC_OFF)); \
    cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + REC_OFF + 2)); \
} while (0)
// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BBB0(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BBB0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BBB0_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BBB0_000014:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9139)); /* mov word ss:[bp+-0x4], 0x9139 */
//     goto L_fn_0BBB0_000033;                  /* jmp 0x0033 */
// L_fn_0BBB0_000020:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->cx); /* cmp word es:[bx], cx */
//     if (cc_ne(cpu)) goto L_fn_0BBB0_00002E;  /* jne 0x002E */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0BBB0_00002E:;
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
// L_fn_0BBB0_000033:;
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x3C56)); /* cmp dx, word ds:[0x3C56] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0BBB0_000020;   /* jl 0x0020 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void find_park_item_index(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BBB0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    cpu->cx = bp16(cpu, ARG_ID);             /* mov cx, word ss:[bp+0x6] */
    stack_check(cpu, SEG_0B29);

    cpu->dx = logic16(cpu, 0);               /* xor dx, dx */
    set_bp16(cpu, REC_SEG, cpu->ds);         /* mov word ss:[bp+-0x2], ds */
    set_bp16(cpu, REC_OFF, ITEM_TABLE);      /* mov word ss:[bp+-0x4], 0x9139 */
    for (;;) {
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, ITEM_COUNT)); /* cmp dx, word ds:[0x3C56] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        LES_REC();                           /* les bx, word ss:[bp+-0x4] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->cx); /* cmp word es:[bx], cx */
        if (cc_e(cpu)) {
            cpu->ax = cpu->dx;               /* mov ax, dx */
            cpu->sp = cpu->bp;               /* mov sp, bp */
            cpu->bp = pop16(cpu);            /* pop bp */
            far_return(cpu);                 /* retf */
            return;
        }
        cpu->dx = inc16(cpu, cpu->dx);       /* inc dx */
        set_bp16(cpu, REC_OFF, flags_add16(cpu, bp16(cpu, REC_OFF), ITEM_STRIDE)); /* add word ss:[bp+-0x4], 0xA */
    }
    cpu->ax = 0xFFFF;                        /* mov ax, 0xFFFF */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0BBB0(CPU *cpu) { find_park_item_index(cpu); }

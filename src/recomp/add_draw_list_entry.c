/*
 * add_draw_list_entry.c - cleaned body of fn_1426B (linear 0x1426B).
 *
 * Far, entry 13C5:061B; reached by near calls that push CS and 0xFFFF.
 * Five word arguments: ss:[bp+6], ss:[bp+8], row ss:[bp+0xA] (CX),
 * ss:[bp+0xC], ss:[bp+0xE]. A 4-byte frame holds a far pointer. No
 * saved registers. Stack check.
 *
 * Adds an entry to the draw list at far ds:[0xA490] (10-byte entries,
 * cleared to 0xFFFF = free by clear_draw_list, walked by fn_14211):
 *   if row > 0xEF or row < 0 (signed): nothing
 *   p = far ds:[0xA490] + row * 10
 *   while p[+0] != 0xFFFF: p += 10      (no end check, as in the lift)
 *   p[+0] = [bp+6]; p[+2] = [bp+8]; p[+4] = row - [bp+0xC];
 *   p[+8] = [bp+0xE]                    (p[+6] is left as it was)
 * Called from update_pen_dinos (fn_1446A).
 *
 * The name add_draw_list_entry is inferred from behavior. fn_1426B is a
 * one-line shim.
 *
 * src/recomp/fn_1426B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_FIELD_0       0x6
#define ARG_FIELD_2       0x8
#define ARG_ROW           0xA
#define ARG_ROW_BASE      0xC
#define ARG_FIELD_8       0xE
#define LOCAL_ENTRY_SEG   (-0x2)
#define LOCAL_ENTRY_OFF   (-0x4)
#define DG_DRAW_LIST_OFF  0xA490 /* far pointer: draw list */
#define DG_DRAW_LIST_SEG  0xA492


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_1426B(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_1426B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1426B_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1426B_000014:;
//     flags_cmp16(cpu, cpu->cx, 0xEF);         /* cmp cx, 0xEF */
//     if (cc_g(cpu)) goto L_fn_1426B_000061;   /* jg 0x0061 */
//     { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
//     if (cc_l(cpu)) goto L_fn_1426B_000061;   /* jl 0x0061 */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA492)); /* mov dx, word ds:[0xA492] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA490)); /* mov bx, word ds:[0xA490] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     goto L_fn_1426B_00003B;                  /* jmp 0x003B */
// L_fn_1426B_000037:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
// L_fn_1426B_00003B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1426B_000037;  /* jne 0x0037 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* sub ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
// L_fn_1426B_000061:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
// /* remove_park_actor, linear 0x142D0, is cleaned in remove_park_actor.c. */
//
//
void add_draw_list_entry(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_1426B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    cpu->cx = bp16(cpu, ARG_ROW);            /* mov cx, word ss:[bp+0xA] */
    stack_check(cpu, SEG_13C5);

    /* Rows outside 0..0xEF (signed) are ignored */
    flags_cmp16(cpu, cpu->cx, 0xEF);         /* cmp cx, 0xEF */
    if (!cc_g(cpu) && (cpu->cx = logic16(cpu, cpu->cx | cpu->cx), !cc_l(cpu))) { /* jg 0x0061; or cx, cx; jl 0x0061 */
        /* Entry pointer = far ds:[0xA490] + row * 10 */
        cpu->ax = (uint16_t)(cpu->cx);       /* mov ax, cx */
        cpu->dx = (uint16_t)(0xA);           /* mov dx, 0xA */
        imul16(cpu, cpu->dx);                /* imul dx */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_DRAW_LIST_SEG)); /* mov dx, word ds:[0xA492] */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_DRAW_LIST_OFF)); /* mov bx, word ds:[0xA490] */
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
        set_bp16(cpu, LOCAL_ENTRY_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
        set_bp16(cpu, LOCAL_ENTRY_OFF, (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */

        /* Walk forward to the first free entry (word +0 == 0xFFFF) */
        for (;;) {
            { uint16_t _o = bp16(cpu, LOCAL_ENTRY_OFF); uint16_t _s = bp16(cpu, LOCAL_ENTRY_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
            RECOMP_TICK(cpu);
            if (cc_e(cpu)) break;            /* jne 0x0037 */
            set_bp16(cpu, LOCAL_ENTRY_OFF, flags_add16(cpu, bp16(cpu, LOCAL_ENTRY_OFF), 0xA)); /* add word ss:[bp+-0x4], 0xA */
        }

        cpu->ax = bp16(cpu, ARG_FIELD_0);    /* mov ax, word ss:[bp+0x6] */
        mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
        cpu->ax = bp16(cpu, ARG_FIELD_2);    /* mov ax, word ss:[bp+0x8] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
        cpu->ax = (uint16_t)(cpu->cx);       /* mov ax, cx */
        cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, ARG_ROW_BASE)); /* sub ax, word ss:[bp+0xC] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
        cpu->ax = bp16(cpu, ARG_FIELD_8);    /* mov ax, word ss:[bp+0xE] */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    }

    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1426B(CPU *cpu) { add_draw_list_entry(cpu); }

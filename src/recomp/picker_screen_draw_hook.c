/*
 * picker_screen_draw_hook.c - cleaned body of fn_2709F (linear 0x2709F, 2619:0F0F).
 *
 * Far. BP saved, 4 bytes of locals (bp-4..bp-2: far pointer). Stack check.
 * Screen draw hook installed as ds:[0x97E3] = 2619:0F0F by run_picker_screen
 * (fn_271F1). run_view_event_loop calls that slot with one word argument (the
 * page), which this body does not read.
 *
 *   if ds:[0x6A08] (hovered picker hotspot id, set by fn_2710D) != -1:
 *     ptr = find_object_by_id(ds:[0x6A08]) (fn_0BACC, DX:AX)
 *     if ptr != 0:0:
 *       draw_shape_and_mark_dirty(9, 3, word ptr[0], word ptr[2], 0) (fn_0C392)
 *   if ds:[0xBB3E] (picker selection) == 0x13:
 *     rotate_palette_ranges(1, 0xE0, 0xE2, -1) (fn_0EEDB)
 *
 * The name picker_screen_draw_hook is inferred from behavior. fn_2709F is a one-line shim.
 *
 * src/recomp/fn_2709F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2709F(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_2709F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2709F_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2709F_000011:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6A08), 0xFFFF); /* cmp word ds:[0x6A08], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2709F_00004B;   /* je 0x004B */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6A08)); /* push word ds:[0x6A08] */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_2709F_00004B;   /* je 0x004B */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_2709F_00004B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x13); /* cmp word ds:[0xBB3E], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_2709F_00006A;  /* jne 0x006A */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xE2);              /* mov ax, 0xE2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xE0);              /* mov ax, 0xE0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EEDB(cpu);                           /* call 0D88:165B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_2709F_00006A:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define HOVER_ID   0x6A08  /* hovered picker hotspot id, -1 = none (inferred) */
#define SELECTION  0xBB3E  /* picker selection */
#define LOCAL_PTR  -0x4    /* far pointer returned by find_object_by_id */

/* Linear 0x2709F. */
void picker_screen_draw_hook(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2709F");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    stack_check(cpu, SEG_2619);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, HOVER_ID), 0xFFFF);
    if (!cc_e(cpu)) {
        push16(cpu, mem_read16(cpu, cpu->ds, HOVER_ID));
        far_call(cpu, SEG_2619, fn_0BACC);    /* find_object_by_id */
        pop_args(cpu, 0x2);
        set_bp16(cpu, LOCAL_PTR + 2, cpu->dx);
        set_bp16(cpu, LOCAL_PTR, cpu->ax);
        cpu->ax = logic16(cpu, cpu->ax | bp16(cpu, LOCAL_PTR + 2));
        if (!cc_e(cpu)) {
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
            push16(cpu, cpu->ax);
            { uint16_t _o = bp16(cpu, LOCAL_PTR); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + LOCAL_PTR) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, [bp-4] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
            cpu->al = 0x3;                   /* mov al, 0x3 (AH kept) */
            push16(cpu, cpu->ax);
            cpu->ax = 0x9;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_2619, fn_0C392); /* draw_shape_and_mark_dirty */
            pop_args(cpu, 0xA);
        }
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTION), 0x13);
    if (cc_e(cpu)) {
        cpu->ax = 0xFFFF;
        push16(cpu, cpu->ax);
        cpu->ax = 0xE2;
        push16(cpu, cpu->ax);
        cpu->ax = 0xE0;
        push16(cpu, cpu->ax);
        cpu->ax = 0x1;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_2619, fn_0EEDB);    /* rotate_palette_ranges */
        pop_args(cpu, 0x8);
    }
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2709F: address shim for existing call sites. */
void fn_2709F(CPU *cpu) { picker_screen_draw_hook(cpu); }

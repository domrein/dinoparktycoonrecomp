/*
 * redraw_view_page (inferred) - linear 0x0B6CD (0B29:043D).
 *
 * Far call. One word argument ss:[bp+0x6]: the page selector. BP is saved
 * and 2 bytes of locals hold the page passed to the draw hook. Stack check.
 * Called from run_dialog (dialog.c) as fn_0B6CD(3) when a dialog opens and
 * again when it closes.
 *
 *   selector == 0: page = byte ds:[0x4292] (the shown window / dirty-map
 *                  select)
 *   selector == 3: page = (byte ds:[0x4292] == 0)   (neg / sbb / inc)
 *   otherwise:     the local is not written (quirk kept: the hook gets
 *                  whatever the stack held at ss:[bp-0x2])
 *   [ds:0x97E3](page)                 (screen draw hook, low byte of the
 *                                     local; AH as left by the code above)
 *   fn_19D34(selector byte) != 0: fn_1A39A()          (step_act_objects,
 *                                                     step_level_object_scripts)
 *   otherwise:                    fn_19962(selector byte, 1)
 *                                                     (animate_level_actors)
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0B6CD(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B6CD");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B6CD_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B6CD_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0B6CD_00001F;   /* je 0x001F */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_0B6CD_000029;   /* je 0x0029 */
//     goto L_fn_0B6CD_000036;                  /* jmp 0x0036 */
// L_fn_0B6CD_00001F:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     goto L_fn_0B6CD_000036;                  /* jmp 0x0036 */
// L_fn_0B6CD_000029:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_0B6CD_000036:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0x97E3; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19D34(cpu);                           /* call 1984:04F4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0B6CD_00005A;   /* je 0x005A */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A39A(cpu);                           /* call 1984:0B5A */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B6CD_00005A:;
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19962(cpu);                           /* call 1984:0122 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_SELECTOR    0x6
#define LOCAL_PAGE      (-0x2)
#define DG_PAGE_SELECT  0x4292  /* byte: shown window / dirty-map select */
#define DG_DRAW_HOOK    0x97E3  /* far pointer: screen draw hook */

/* Linear 0x0B6CD. */
void redraw_view_page(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B6CD");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2);
    stack_check(cpu, SEG_0B29);

    /* Pick the page for the draw hook. */
    cpu->ax = bp16(cpu, ARG_SELECTOR);
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (cc_e(cpu)) {
        cpu->al = mem_read8(cpu, cpu->ds, DG_PAGE_SELECT);
        cpu->ah = 0x0;
        set_bp16(cpu, LOCAL_PAGE, cpu->ax);
    } else {
        flags_cmp16(cpu, cpu->ax, 0x3);
        if (cc_e(cpu)) {
            cpu->al = mem_read8(cpu, cpu->ds, DG_PAGE_SELECT);
            cpu->ah = 0x0;
            cpu->ax = flags_sub16(cpu, 0, cpu->ax); /* neg ax */
            cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
            cpu->ax = inc16(cpu, cpu->ax);
            set_bp16(cpu, LOCAL_PAGE, cpu->ax);
        }
    }

    /* Screen draw hook with the page (low byte of the local). */
    cpu->al = bp8(cpu, LOCAL_PAGE);
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0B29);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, mem_read16(cpu, cpu->ds, DG_DRAW_HOOK + 2), mem_read16(cpu, cpu->ds, DG_DRAW_HOOK));
    pop_args(cpu, 0x2);

    /* Step the actors. */
    cpu->al = bp8(cpu, ARG_SELECTOR);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0B29, fn_19D34);
    pop_args(cpu, 0x2);
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (!cc_e(cpu)) {
        far_call(cpu, SEG_0B29, fn_1A39A);
    } else {
        cpu->al = 0x1;
        push16(cpu, cpu->ax);
        cpu->al = bp8(cpu, ARG_SELECTOR);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_0B29, fn_19962);
        pop_args(cpu, 0x4);
    }

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0B6CD: address shim for existing call sites. */
void fn_0B6CD(CPU *cpu) { redraw_view_page(cpu); }

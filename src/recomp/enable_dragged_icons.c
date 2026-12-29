/*
 * enable_dragged_icons (inferred) - linear 0x0BEEA (0B29:0C5A).
 *
 * Far call. No arguments. BP and SI are saved; 4 bytes of locals hold a
 * far pointer to the current icon record. Stack check. Called from
 * run_dialog (dialog.c) before a dialog opens.
 *
 * For each of the ds:[0x3C56] icon records (10 bytes at ds:0x9139):
 *   state word (+4) == 2 (dragged, inferred from park_frame setting state
 *   2 while the mouse button is held): set_icon_state fn_0BF31(id, 1)
 *   (near call with CS pushed).
 * The record pointer advances by 10 after each record; the count
 * ds:[0x3C56] is re-read on every iteration, so a callee that changes it
 * changes how long the loop runs.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0BEEA(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BEEA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BEEA_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BEEA_000012:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9139)); /* mov word ss:[bp+-0x4], 0x9139 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0BEEA_00003C;                  /* jmp 0x003C */
// L_fn_0BEEA_00001E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x2); /* cmp word es:[bx+0x4], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0BEEA_000037;  /* jne 0x0037 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BF31(cpu);                           /* call 0x0047 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0BEEA_000037:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
// L_fn_0BEEA_00003C:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3C56)); /* cmp si, word ds:[0x3C56] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0BEEA_00001E;   /* jl 0x001E */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_REC_OFF   (-0x4)
#define ICON_TABLE      0x9139  /* 10-byte icon records */
#define ICON_COUNT      0x3C56
#define ICON_STRIDE     0xA
#define STATE_DRAGGED   0x2

/* Linear 0x0BEEA. */
void enable_dragged_icons(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BEEA");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_0B29);

    set_bp16(cpu, LOCAL_REC_OFF + 2, cpu->ds);
    set_bp16(cpu, LOCAL_REC_OFF, ICON_TABLE);
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, ICON_COUNT));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->bx = bp16(cpu, LOCAL_REC_OFF);  /* les bx, word ss:[bp+-0x4] */
        cpu->es = bp16(cpu, LOCAL_REC_OFF + 2);
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), STATE_DRAGGED);
        if (cc_e(cpu)) {
            cpu->ax = 0x1;
            push16(cpu, cpu->ax);
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
            push16(cpu, SEG_0B29);               /* push cs */
            near_call(cpu, fn_0BF31);
            pop_args(cpu, 0x4);
        }
        cpu->si = inc16(cpu, cpu->si);
        set_bp16(cpu, LOCAL_REC_OFF, flags_add16(cpu, bp16(cpu, LOCAL_REC_OFF), ICON_STRIDE));
    }

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0BEEA: address shim for existing call sites. */
void fn_0BEEA(CPU *cpu) { enable_dragged_icons(cpu); }

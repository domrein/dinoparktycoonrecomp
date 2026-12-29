/*
 * draw_draw_list.c - cleaned body of fn_14211 (linear 0x14211).
 *
 * Near call (push cs), entry 13C5:05C1. No arguments. BP and SI saved; 4 bytes
 * of locals (far pointer). Stack check. Called by update_pen_dinos (fn_1446A).
 *
 * For SI = 0 while SI < 0xDC (signed), over the 0xA-byte entries of the draw
 * list at far ds:[0xA490]: if word +0 != 0xFFFF,
 * draw_shape_and_mark_dirty(word +0, 3, word +2, word +4, word +8). Then
 * clear_draw_list (fn_141ED).
 *
 * The name draw_draw_list is inferred from behavior. fn_14211 is a one-line shim.
 *
 * src/recomp/fn_14211_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_14211(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_14211");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_14211_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_14211_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA492)); /* mov ax, word ds:[0xA492] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA490)); /* mov dx, word ds:[0xA490] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_14211_00004B;                  /* jmp 0x004B */
// L_fn_14211_000023:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_14211_000046;   /* je 0x0046 */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_14211_000046:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
// L_fn_14211_00004B:;
//     flags_cmp16(cpu, cpu->si, 0xDC);         /* cmp si, 0xDC */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_14211_000023;   /* jl 0x0023 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_141ED(cpu);                           /* call 0xFFDC */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void draw_draw_list(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_14211");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_13C5);
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA492)); /* mov ax, word ds:[0xA492] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA490)); /* mov dx, word ds:[0xA490] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
        /* loop test, 0x004B */
        flags_cmp16(cpu, cpu->si, 0xDC);         /* cmp si, 0xDC */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                          /* jl 0x0023 */
            break;
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
        if (!cc_e(cpu)) {                        /* je 0x0046 */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
            far_call(cpu, SEG_13C5, fn_0C392);       /* call 0B29:1102 */
            pop_args(cpu, 0xA);                      /* add sp, 0xA */
        }
        cpu->si = inc16(cpu, cpu->si);           /* inc si */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
    }
    far_call(cpu, SEG_13C5, fn_141ED);        /* push cs / call near 0xFFDC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x14211: address shim for existing call sites. */
void fn_14211(CPU *cpu) { draw_draw_list(cpu); }

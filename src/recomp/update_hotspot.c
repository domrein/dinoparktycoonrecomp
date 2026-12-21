/*
 * update_hotspot.c - cleaned body of fn_0BA53 (linear 0x0BA53).
 *
 * Far, entry 0B29:07C3. Arguments: id [bp+6], x [bp+8] (DI), y [bp+0xA],
 * enabled [bp+0xC]; 0xFFFF means "leave unchanged". One local far pointer
 * at [bp-4]. SI and DI are saved.
 *
 * Finds the hotspot record with the given id (fn_0BACC,
 * find_object_by_id, returns DX:AX or 0:0). If found, the 16-byte record
 * (+0 x1, +2 y1, +4 x2, +6 y2, +0xE enabled) is updated:
 *   - x != 0xFFFF: x2 += x - x1, then x1 = x (the width is kept);
 *   - y != 0xFFFF: y2 += y - y1, then y1 = y (the height is kept);
 *   - enabled != 0xFFFF: +0xE = enabled.
 *
 * The name update_hotspot is inferred from behavior. fn_0BA53 is a
 * one-line shim.
 *
 * src/recomp/fn_0BA53_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID        0x6
#define ARG_X         0x8
#define ARG_Y         0xA
#define ARG_ENABLED   0xC
#define LOCAL_REC_OFF (-0x4)    /* far pointer to the record */
#define LOCAL_REC_SEG (-0x2)
#define KEEP          0xFFFF
#define HS_Y1         0x2
#define HS_X2         0x4
#define HS_Y2         0x6
#define HS_ENABLED    0xE

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BA53(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BA53");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BA53_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BA53_000016:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BACC(cpu);                           /* call 0x0079 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_0BA53_000073;   /* je 0x0073 */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0BA53_000048;   /* je 0x0048 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov si, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->ax))); /* add word es:[bx+0x4], ax */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
// L_fn_0BA53_000048:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0xFFFF); /* cmp word ss:[bp+0xA], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0BA53_000063;   /* je 0x0063 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)))); /* sub ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), cpu->ax))); /* add word es:[bx+0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
// L_fn_0BA53_000063:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0xFFFF); /* cmp word ss:[bp+0xC], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0BA53_000073;   /* je 0x0073 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
// L_fn_0BA53_000073:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void update_hotspot(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BA53");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_X); /* mov di, word ss:[bp+0x8] */
    stack_check(cpu, SEG_0B29);

    /* Find the hotspot record with this id */
    push16(cpu, bp16(cpu, ARG_ID)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_0B29, fn_0BACC);        /* push cs; call 0x0079 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | bp16(cpu, LOCAL_REC_SEG); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_ne(cpu)) {
        /* Move horizontally: x1 = x, x2 keeps its offset from x1 */
        flags_cmp16(cpu, cpu->di, KEEP);       /* cmp di, 0xFFFF */
        if (cc_ne(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            push16(cpu, cpu->es);                    /* push es */
            cpu->si = bp16(cpu, LOCAL_REC_OFF); /* mov si, word ss:[bp+-0x4] */
            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
            cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_X2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_X2)), cpu->ax))); /* add word es:[bx+0x4], ax */
            cpu->es = bp16(cpu, LOCAL_REC_SEG); /* mov es, word ss:[bp+-0x2] */
            mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
        }

        /* Move vertically: y1 = y, y2 keeps its offset from y1 */
        flags_cmp16(cpu, bp16(cpu, ARG_Y), KEEP); /* cmp word ss:[bp+0xA], 0xFFFF */
        if (cc_ne(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->ax = bp16(cpu, ARG_Y); /* mov ax, word ss:[bp+0xA] */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_Y1)))); /* sub ax, word es:[bx+0x2] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_Y2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_Y2)), cpu->ax))); /* add word es:[bx+0x6], ax */
            cpu->ax = bp16(cpu, ARG_Y); /* mov ax, word ss:[bp+0xA] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_Y1), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
        }

        /* Set the enabled flag */
        flags_cmp16(cpu, bp16(cpu, ARG_ENABLED), KEEP); /* cmp word ss:[bp+0xC], 0xFFFF */
        if (cc_ne(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->ax = bp16(cpu, ARG_ENABLED); /* mov ax, word ss:[bp+0xC] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_ENABLED), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0BA53(CPU *cpu) { update_hotspot(cpu); }

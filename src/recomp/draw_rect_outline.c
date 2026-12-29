/*
 * draw_rect_outline.c - cleaned body of fn_0F732 (linear 0x0F732).
 *
 * Far, entry 0F0B:0682. Arguments, as for draw_line (fn_10942): page byte
 * ss:[bp+6], x1 ss:[bp+8], y1 ss:[bp+0xA], x2 ss:[bp+0xC], y2
 * ss:[bp+0xE], colour ss:[bp+0x10]. BP, SI, DI saved. Stack check. SI
 * (x1) and DI (y1) are loaded before the stack check.
 *
 * No direct call, jump or data pointer to this entry was found in
 * DINOPARK.EXE (no near or far call targets 0F0B:0682, and the word
 * 0x0682 does not occur anywhere in the load image), so it appears to be
 * unused code. It is a real function body, not data.
 *
 * Draws the outline of the rectangle from (x1, y1) to (x2, y2) with four
 * calls to draw_line(page, xa, ya, xb, yb, colour):
 *   - top:    (x1, y1) - (x2, y1)
 *   - bottom: (x1, y2) - (x2, y2)
 *   - left:   (x1, y1) - (x1, y2)
 *   - right:  (x2, y1) - (x2, y2)
 * x1 and y1 come from SI and DI, which draw_line may change; the other
 * coordinates are re-read from the argument slots.
 *
 * The name draw_rect_outline is inferred from behavior. fn_0F732 is a
 * one-line shim.
 *
 * src/recomp/fn_0F732_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F732(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F732");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F732_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F732_000016:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10942(cpu);                           /* call 0x1210 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10942(cpu);                           /* call 0x1210 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10942(cpu);                           /* call 0x1210 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10942(cpu);                           /* call 0x1210 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_PAGE    0x6
#define ARG_X2      0xC
#define ARG_Y2      0xE
#define ARG_COLOUR  0x10

void draw_rect_outline(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F732");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = bp16(cpu, 0x8);                /* mov si, word ss:[bp+0x8] */
    cpu->di = bp16(cpu, 0xA);                /* mov di, word ss:[bp+0xA] */
    stack_check(cpu, SEG_0F0B);

    /* Top edge: (x1, y1) - (x2, y1). */
    push16(cpu, bp16(cpu, ARG_COLOUR));      /* push word ss:[bp+0x10] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, bp16(cpu, ARG_X2));          /* push word ss:[bp+0xC] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = bp8(cpu, ARG_PAGE);            /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    near_call(cpu, fn_10942);                /* call 0x1210 */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* Bottom edge: (x1, y2) - (x2, y2). */
    push16(cpu, bp16(cpu, ARG_COLOUR));      /* push word ss:[bp+0x10] */
    push16(cpu, bp16(cpu, ARG_Y2));          /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_X2));          /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_Y2));          /* push word ss:[bp+0xE] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = bp8(cpu, ARG_PAGE);            /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    near_call(cpu, fn_10942);                /* call 0x1210 */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* Left edge: (x1, y1) - (x1, y2). */
    push16(cpu, bp16(cpu, ARG_COLOUR));      /* push word ss:[bp+0x10] */
    push16(cpu, bp16(cpu, ARG_Y2));          /* push word ss:[bp+0xE] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = bp8(cpu, ARG_PAGE);            /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    near_call(cpu, fn_10942);                /* call 0x1210 */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* Right edge: (x2, y1) - (x2, y2). */
    push16(cpu, bp16(cpu, ARG_COLOUR));      /* push word ss:[bp+0x10] */
    push16(cpu, bp16(cpu, ARG_Y2));          /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_X2));          /* push word ss:[bp+0xC] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, bp16(cpu, ARG_X2));          /* push word ss:[bp+0xC] */
    cpu->al = bp8(cpu, ARG_PAGE);            /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0F0B);                   /* push cs */
    near_call(cpu, fn_10942);                /* call 0x1210 */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0F732: address shim for existing call sites. */
void fn_0F732(CPU *cpu) { draw_rect_outline(cpu); }

/*
 * draw_triple_line.c - cleaned body of fn_20E28 (linear 0x20E28, 202C:0B68).
 *
 * Far. Six arguments: color byte ss:[bp+6] (pushed as AX, AH as left),
 * x1 ss:[bp+8], y1 ss:[bp+0xA], x2 ss:[bp+0xC], y2 ss:[bp+0xE],
 * extra ss:[bp+0x10]. BP, SI and DI saved. Stack check.
 * No direct call, relocated far pointer or stored offset 0x0B68 was found
 * in DINOPARK.EXE; it is reached only through the dispatch table.
 *
 * draw_line(color, x1, y1, x2, y2, extra) three times (fn_10942):
 *   at (x1, y1) .. (x2, y2)
 *   at (x1, y1 - 1) .. (x2, y2 - 1)
 *   at (x1, y1 - 2) .. (x2, y2 - 2)
 *
 * The name draw_triple_line is inferred from behavior. fn_20E28 is a one-line shim.
 *
 * src/recomp/fn_20E28_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_20E28(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_20E28");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_20E28_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_20E28_000016:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10942(cpu);                           /* call 0F0B:1892 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10942(cpu);                           /* call 0F0B:1892 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10942(cpu);                           /* call 0F0B:1892 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_COLOR  0x6
#define ARG_X1     0x8
#define ARG_Y1     0xA
#define ARG_X2     0xC
#define ARG_Y2     0xE
#define ARG_EXTRA  0x10

/* Linear 0x20E28. */
void draw_triple_line(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_20E28");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, ARG_X1);
    cpu->di = bp16(cpu, ARG_Y1);
    stack_check(cpu, SEG_202C);

    push16(cpu, bp16(cpu, ARG_EXTRA));
    push16(cpu, bp16(cpu, ARG_Y2));
    push16(cpu, bp16(cpu, ARG_X2));
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    cpu->al = bp8(cpu, ARG_COLOR);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_10942);        /* draw_line */
    pop_args(cpu, 0xC);

    push16(cpu, bp16(cpu, ARG_EXTRA));
    cpu->ax = bp16(cpu, ARG_Y2);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_X2));
    cpu->ax = cpu->di;
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->si);
    cpu->al = bp8(cpu, ARG_COLOR);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_10942);        /* draw_line */
    pop_args(cpu, 0xC);

    push16(cpu, bp16(cpu, ARG_EXTRA));
    cpu->ax = bp16(cpu, ARG_Y2);
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE);
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_X2));
    cpu->ax = cpu->di;
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->si);
    cpu->al = bp8(cpu, ARG_COLOR);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_10942);        /* draw_line */
    pop_args(cpu, 0xC);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x20E28: address shim for existing call sites. */
void fn_20E28(CPU *cpu) { draw_triple_line(cpu); }

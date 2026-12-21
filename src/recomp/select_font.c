/*
 * select_font.c - cleaned body of fn_10F17 (linear 0x10F17).
 *
 * Far, entry 10AE:0437. One word argument: the font number n at [bp+6].
 * One local word [bp-2] (the previous font number).
 *
 * Makes font n the current text font:
 *   - saves word ds:[0x429C] (current font number) in [bp-2];
 *   - ds:[0x429C] = n;
 *   - far ds:[0xA2DA]:[0xA2DC] = ds : (ds:0xA2EE + n * 0x92), the
 *     0x92-byte font record of n (signed imul);
 *   - returns AX = the previous font number.
 *
 * The lifted body runs past its retf into two further routines (a getter
 * of font record field +0x10 and a width routine); they stay only in the
 * commented lifted copy.
 *
 * The name select_font is inferred from behavior. fn_10F17 is a one-line
 * shim.
 *
 * src/recomp/fn_10F17_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_FONT        0x6     /* font number n */
#define LOCAL_OLD_FONT  (-0x2)  /* previous font number */
#define DG_CUR_FONT_NUM 0x429C  /* word: current font number */
#define DG_TEXT_FONT    0xA2DA  /* far pointer: current font record */
#define FONT_RECORDS    0xA2EE  /* ds: start of the 0x92-byte font records */
#define FONT_RECORD_SIZE 0x92


// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10F17(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10F17");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10F17_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10F17_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x429C)); /* mov ax, word ds:[0x429C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0x429C, (uint16_t)(cpu->ax)); /* mov word ds:[0x429C], ax */
//     cpu->dx = (uint16_t)(0x92);              /* mov dx, 0x92 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA2EE)); /* add ax, 0xA2EE */
//     mem_write16(cpu, cpu->ds, 0xA2DC, (uint16_t)(cpu->ds)); /* mov word ds:[0xA2DC], ds */
//     mem_write16(cpu, cpu->ds, 0xA2DA, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2DA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10F17_00003E;   /* ja 0x003E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10F17_00003E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2DA); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2DA + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2DA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10F17_000052;   /* ja 0x0052 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10F17_000052:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x42D3);            /* mov ax, 0x42D3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FD9(cpu);                           /* call 0x00C2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void select_font(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10F17");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    stack_check(cpu, SEG_10AE);

    /* Save the old font number and store the new one */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_CUR_FONT_NUM)); /* mov ax, word ds:[0x429C] */
    set_bp16(cpu, LOCAL_OLD_FONT, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_FONT)); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, DG_CUR_FONT_NUM, (uint16_t)(cpu->ax)); /* mov word ds:[0x429C], ax */

    /* Current font record = ds:0xA2EE + n * 0x92 */
    cpu->dx = (uint16_t)(FONT_RECORD_SIZE);  /* mov dx, 0x92 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, FONT_RECORDS)); /* add ax, 0xA2EE */
    mem_write16(cpu, cpu->ds, DG_TEXT_FONT + 2, (uint16_t)(cpu->ds)); /* mov word ds:[0xA2DC], ds */
    mem_write16(cpu, cpu->ds, DG_TEXT_FONT, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2DA], ax */

    /* Return the previous font number */
    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_OLD_FONT)); /* mov ax, word ss:[bp+-0x2] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_10F17(CPU *cpu) { select_font(cpu); }

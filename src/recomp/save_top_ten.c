/*
 * save_top_ten.c - cleaned body of fn_181AB (linear 0x181AB).
 *
 * Far, entry 13C5:455B (called near from top_ten_insert). Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  const void far *table (250-byte top-ten table)
 *
 * Switches to the save path via check_save_path(2) (fn_0CCD7), opens
 * "topten.dat" (ds:0x56C4) with mode ds:0x56CF ("wb") via open_file
 * (fn_196CF), calls fatal_exit (fn_0F4FE) with ds:0x56D3 if the returned
 * FILE* is NULL, writes 0xFA (250) bytes via write_file (fn_197AD),
 * closes the file via close_file (fn_1972E), and restores the path via
 * check_save_path(1).
 *
 * Name save_top_ten is inferred from behavior and caller top_ten_insert.
 */
#include "clean_ops.h"

#define ARG_TABLE_OFF       0x6
#define ARG_TABLE_SEG       0x8

#define LOCAL_FP_OFF        (-0x4)
#define LOCAL_FP_SEG        (-0x2)

#define DG_TOPTEN_NAME      0x56C4
#define DG_MODE_WB          0x56CF
#define DG_ERR_WRITE_SCORES 0x56D3
#define TOPTEN_BYTE_SIZE    0xFA

// Original lifted body (src/recomp/gen/recomp_009.c):
// void fn_181AB(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_181AB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_181AB_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_181AB_000011:;
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56CF);            /* mov ax, 0x56CF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56C4);            /* mov ax, 0x56C4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_ne(cpu)) goto L_fn_181AB_000047;  /* jne 0x0047 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56D3);            /* mov ax, 0x56D3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_181AB_000047:;
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CCD7(cpu);                           /* call 0C6A:0637 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void save_top_ten(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_181AB");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    stack_check(cpu, SEG_13C5);

    /* Switch to save path and open topten.dat for binary write. */
    cpu->ax = 2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_13C5, fn_0CCD7);
    pop_args(cpu, 2);

    push16(cpu, cpu->ds);
    cpu->ax = DG_MODE_WB;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DG_TOPTEN_NAME;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_13C5, fn_196CF);
    pop_args(cpu, 8);

    set_bp16(cpu, LOCAL_FP_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_FP_OFF, cpu->ax);

    cpu->ax = logic16(cpu, cpu->ax | bp16(cpu, LOCAL_FP_SEG));
    if (cc_e(cpu)) {
        push16(cpu, cpu->ds);
        cpu->ax = DG_ERR_WRITE_SCORES;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_13C5, fn_0F4FE);
        pop_args(cpu, 4);
    }

    /* Write the 250-byte table, close the file, and restore path. */
    cpu->ax = TOPTEN_BYTE_SIZE;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_TABLE_SEG));
    push16(cpu, bp16(cpu, ARG_TABLE_OFF));
    push16(cpu, bp16(cpu, LOCAL_FP_SEG));
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));
    far_call(cpu, SEG_13C5, fn_197AD);
    pop_args(cpu, 0xA);

    push16(cpu, bp16(cpu, LOCAL_FP_SEG));
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));
    far_call(cpu, SEG_13C5, fn_1972E);
    pop_args(cpu, 4);

    cpu->ax = 1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_13C5, fn_0CCD7);
    pop_args(cpu, 2);

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_181AB(CPU *cpu) { save_top_ten(cpu); }

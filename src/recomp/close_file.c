/*
 * close_file.c - cleaned body of fn_1972E (linear 0x1972E).
 *
 * Far, entry 195E:014E. Argument: a file handle (far pointer to a FILE)
 * at ss:[bp+6]:[bp+8]. One local word.
 *
 * Calls the C library fclose fn_03F37(handle). If it returns nonzero,
 * reports the error "Error closing file" (ds:0x57EC) with fn_0F4FE.
 * Used after reading strings.dat, pictures and vars.dat.
 *
 * The name close_file is inferred from behavior. fn_1972E is a one-line
 * shim.
 *
 * src/recomp/fn_1972E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_FILE_OFF  0x6   /* far pointer to the FILE */
#define ARG_FILE_SEG  0x8
#define LOCAL_RESULT  (-0x2) /* fclose result */
#define STR_ERR_CLOSE 0x57EC /* "Error closing file" */

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_1972E(CPU *cpu)
// {
//     cpu->cs = SEG_195E;
//     RECOMP_ENTER("fn_1972E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1972E_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1972E_000011:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_03F37(cpu);                           /* call 0000:3F37 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1972E_000035;   /* je 0x0035 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57EC);            /* mov ax, 0x57EC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1972E_000035:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void close_file(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_1972E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    stack_check(cpu, SEG_195E);

    /* result = fclose(file) */
    push16(cpu, bp16(cpu, ARG_FILE_SEG)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_FILE_OFF)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_195E, fn_03F37); /* call 0000:3F37 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    set_bp16(cpu, LOCAL_RESULT, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */

    /* On failure report "Error closing file" */
    flags_cmp16(cpu, bp16(cpu, LOCAL_RESULT), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_ne(cpu)) {
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(STR_ERR_CLOSE);     /* mov ax, 0x57EC */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_195E, fn_0F4FE); /* call 0F0B:044E */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
    }
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1972E(CPU *cpu) { close_file(cpu); }

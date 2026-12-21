/*
 * open_file.c - cleaned body of fn_196CF (linear 0x196CF).
 *
 * Far, entry 195E:00EF. Arguments: [bp+6]:[bp+8] far file name,
 * [bp+0xA]:[bp+0xC] far mode string. Locals: [bp-4]:[bp-2] the FILE far
 * pointer, [bp-0x54] an 0x50-byte message buffer.
 *
 * fopen(name, mode) through fn_04468. If the result DX:AX is 0:0, formats
 * "%s: file not Found" (ds:0x57D9) with the file name into the local
 * buffer (fn_05BE8, sprintf) and reports it with fatal_exit (fn_0F4FE),
 * which does not return. Returns DX:AX = the FILE pointer.
 * Used by get_string, close_file's callers, pictures and save games.
 *
 * The name open_file is inferred from behavior. fn_196CF is a one-line
 * shim.
 *
 * src/recomp/fn_196CF_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_NAME_OFF  0x6    /* far pointer to the file name */
#define ARG_NAME_SEG  0x8
#define ARG_MODE_OFF  0xA    /* far pointer to the mode string */
#define ARG_MODE_SEG  0xC
#define LOCAL_FILE_OFF (-0x4) /* FILE far pointer */
#define LOCAL_FILE_SEG (-0x2)
#define LOCAL_MSG     (-0x54) /* message buffer */
#define STR_NOT_FOUND 0x57D9  /* "%s: file not Found" */


// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_196CF(CPU *cpu)
// {
//     cpu->cs = SEG_195E;
//     RECOMP_ENTER("fn_196CF");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x54)); /* sub sp, 0x54 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_196CF_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_196CF_000011:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04468(cpu);                           /* call 0000:4468 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_ne(cpu)) goto L_fn_196CF_000055;  /* jne 0x0055 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57D9);            /* mov ax, 0x57D9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x54)); /* lea ax, word ss:[bp+-0x54] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x54)); /* lea ax, word ss:[bp+-0x54] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_196CF_000055:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void open_file(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_196CF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x54)); /* sub sp, 0x54 */
    stack_check(cpu, SEG_195E);

    /* file = fn_04468(name, mode) */
    push16(cpu, bp16(cpu, ARG_MODE_SEG)); /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_MODE_OFF)); /* push word ss:[bp+0xA] */
    push16(cpu, bp16(cpu, ARG_NAME_SEG)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_195E, fn_04468); /* call 0000:4468 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    set_bp16(cpu, LOCAL_FILE_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_FILE_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */

    /* Open failed (0:0): report "%s: file not Found" and exit */
    cpu->ax = or16(cpu, cpu->ax, bp16(cpu, LOCAL_FILE_SEG)); /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) {
        push16(cpu, bp16(cpu, ARG_NAME_SEG)); /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_NAME_OFF)); /* push word ss:[bp+0x6] */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(STR_NOT_FOUND);     /* mov ax, 0x57D9 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_MSG)); /* lea ax, word ss:[bp+-0x54] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_195E, fn_05BE8); /* call 0000:5BE8 */
        pop_args(cpu, 0xC); /* add sp, 0xC */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_MSG)); /* lea ax, word ss:[bp+-0x54] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_195E, fn_0F4FE); /* call 0F0B:044E */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
    }

    /* Return the FILE pointer */
    cpu->dx = (uint16_t)(bp16(cpu, LOCAL_FILE_SEG)); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_FILE_OFF)); /* mov ax, word ss:[bp+-0x4] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_196CF(CPU *cpu) { open_file(cpu); }

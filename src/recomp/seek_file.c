/*
 * seek_file.c - cleaned body of fn_19801 (linear 0x19801).
 *
 * Far, entry 195E:0221. Five word arguments: ss:[bp+6]:[bp+8] FILE far
 * pointer, ss:[bp+0xA]:[bp+0xC] offset (long), ss:[bp+0xE] whence.
 * SI saved.
 *
 * SI = fseek(file, offset, whence) (fn_046A1). If SI != 0 the seek
 * failed and fatal_exit("Invalid Seek" ds:0x57FF) is called. Returns
 * DX:AX = sign-extended SI. Used by get_string and the picture loaders.
 *
 * The name seek_file is inferred from behavior. fn_19801 is a one-line
 * shim.
 *
 * src/recomp/fn_19801_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_FILE_OFF         0x6  /* FILE far pointer */
#define ARG_FILE_SEG         0x8
#define ARG_OFFSET_LO        0xA  /* long offset */
#define ARG_OFFSET_HI        0xC
#define ARG_WHENCE           0xE
#define DG_STR_INVALID_SEEK  0x57FF /* "Invalid Seek" */


// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_19801(CPU *cpu)
// {
//     cpu->cs = SEG_195E;
//     RECOMP_ENTER("fn_19801");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19801_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19801_00000F:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_046A1(cpu);                           /* call 0000:46A1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_19801_000039;   /* je 0x0039 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x57FF);            /* mov ax, 0x57FF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_195E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_19801_000039:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void seek_file(CPU *cpu)
{
    cpu->cs = SEG_195E;
    RECOMP_ENTER("fn_19801");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_195E);

    /* SI = fseek(file, offset, whence) */
    push16(cpu, bp16(cpu, ARG_WHENCE));      /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_OFFSET_HI));   /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_OFFSET_LO));   /* push word ss:[bp+0xA] */
    push16(cpu, bp16(cpu, ARG_FILE_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_FILE_OFF));    /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_195E, fn_046A1);        /* call 0000:46A1 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) {                        /* je 0x0039 */
        /* Seek failed: fatal_exit("Invalid Seek") */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = (uint16_t)(DG_STR_INVALID_SEEK); /* mov ax, 0x57FF */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_195E, fn_0F4FE);    /* call 0F0B:044E */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
    }

    /* Return DX:AX = sign-extended result */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_19801(CPU *cpu) { seek_file(cpu); }

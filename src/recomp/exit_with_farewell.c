/*
 * exit_with_farewell.c - cleaned body of fn_0CC2C (linear 0x0CC2C).
 *
 * Far (retf), entry 0C6A:058C; also reached by near calls that push CS
 * and 0xFFFF. No arguments. 0x96 bytes of locals: a string buffer at
 * ss:[bp-0x96]. Stack check. Called at the end of the credits slide
 * (step_credits_slide) and from the startup code.
 *
 *   - id = 0xE1 + rand() % 4 (signed remainder), one of the farewell
 *     strings "Hasta la dino, baby...", "Just dino it.",
 *     "Thanks for playing DinoPark Tycoon!", "Come back soon to ...";
 *   - strcpy the string from get_string(id) into the local buffer;
 *   - check_save_path(0) (near call that pushes CS and 0xFFFF);
 *   - fatal_exit(buffer): shut down and print the farewell.
 *
 * The name exit_with_farewell is inferred from behavior. fn_0CC2C is a
 * one-line shim.
 *
 * src/recomp/fn_0CC2C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define LOCAL_TEXT      -0x96  /* char buffer ss:[bp-0x96] */
#define FRAME_LOCALS    0x96
#define FAREWELL_FIRST  0xE1   /* first farewell string id */
#define FAREWELL_COUNT  0x4

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0CC2C(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0CC2C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x96)); /* sub sp, 0x96 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0CC2C_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0CC2C_000012:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0C6A; cpu->ip = 0x001B; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xE1)); /* add dx, 0xE1 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0C6A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0CCD7(cpu);                           /* call 0x00AB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void exit_with_farewell(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0CC2C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0x96 */
    stack_check(cpu, SEG_0C6A);

    /* Pick a farewell string id: 0xE1 + rand() % 4 */
    far_call(cpu, SEG_0C6A, fn_01B4D); /* call 0000:1B4D */
    cpu->bx = (uint16_t)(FAREWELL_COUNT);    /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0C6A; cpu->ip = 0x001B; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, FAREWELL_FIRST)); /* add dx, 0xE1 */

    /* Copy the string into the local buffer */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_0C6A, fn_195ED); /* call 195E:000D */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_TEXT)); /* lea ax, word ss:[bp+-0x96] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0C6A, fn_05E79); /* call 0000:5E79 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */

    /* check_save_path(0) */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0CCD7(cpu);                           /* call 0x00AB */
    pop_args(cpu, 0x2); /* add sp, 0x2 */

    /* Shut down, printing the farewell */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_TEXT)); /* lea ax, word ss:[bp+-0x96] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0C6A, fn_0F4FE); /* call 0F0B:044E */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0CC2C(CPU *cpu) { exit_with_farewell(cpu); }

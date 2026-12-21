/*
 * press_any_key_and_exit.c - cleaned body of fn_2EDA3 (linear 0x2EDA3).
 *
 * Far (retf), entry 2E79:0123; also reached by near calls that push CS
 * and 0xFFFF. No arguments. Stack check.
 *
 * Exit path used by the startup / error messages in fn_2EBB5 and its
 * neighbours:
 *   - fn_0527D (printf-like) prints "-- Press any key --" (ds:0x740A);
 *   - fn_027A6 reads a key; if it returns 0 it is called once more;
 *   - fatal_exit (fn_0F4FE) shuts the game down with the message
 *     "Aloha" (ds:0x741E).
 *
 * The lifted body continues past its retf into the next routine
 * (0x2EDD8: open ds:0xCD10, close it, return 1 or 0), which nothing in
 * this body reaches. That code is kept only in the commented lifted
 * copy.
 *
 * The name press_any_key_and_exit is inferred from behavior. fn_2EDA3 is
 * a one-line shim.
 *
 * src/recomp/fn_2EDA3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define STR_PRESS_ANY_KEY 0x740A  /* "-- Press any key --" */
#define STR_ALOHA         0x741E  /* "Aloha" */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EDA3(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2EDA3");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EDA3_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EDA3_00000B:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x740A);            /* mov ax, 0x740A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_027A6(cpu);                           /* call 0000:27A6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2EDA3_000026;  /* jne 0x0026 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_027A6(cpu);                           /* call 0000:27A6 */
// L_fn_2EDA3_000026:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x741E);            /* mov ax, 0x741E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EDA3_000040;   /* ja 0x0040 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EDA3_000040:;
//     cpu->ax = (uint16_t)(0x180);             /* mov ax, 0x180 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8104);            /* mov ax, 0x8104 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ge(cpu)) goto L_fn_2EDA3_000068;  /* jge 0x0068 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EDA3_000068:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void press_any_key_and_exit(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EDA3");
    stack_check(cpu, SEG_2E79);

    /* Print "-- Press any key --" */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_PRESS_ANY_KEY); /* mov ax, 0x740A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2E79, fn_0527D); /* call 0000:527D */
    pop_args(cpu, 0x4); /* add sp, 0x4 */

    /* Wait for a key (a 0 result is retried once) */
    far_call(cpu, SEG_2E79, fn_027A6); /* call 0000:27A6 */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (cc_e(cpu))
        far_call(cpu, SEG_2E79, fn_027A6); /* call 0000:27A6 */

    /* Shut down with "Aloha" */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_ALOHA);         /* mov ax, 0x741E */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2E79, fn_0F4FE); /* call 0F0B:044E */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    far_return(cpu);                         /* retf */
}

void fn_2EDA3(CPU *cpu) { press_any_key_and_exit(cpu); }

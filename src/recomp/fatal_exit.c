/*
 * fatal_exit.c - cleaned body of fn_0F4FE (linear 0x0F4FE).
 *
 * Far, entry 0F0B:044E. Argument: [bp+6]:[bp+8] far message string (may
 * be 0:0). No locals.
 *
 * Shuts the game down and exits:
 *   - if word ds:[0x96] != 0: fn_0772B();
 *   - if byte ds:[0x429B] != 0 (graphics driver initialised):
 *     fn_13E1C(); fn_07B7F();
 *   - fn_08FF0();
 *   - if byte ds:[0x429B] != 0: fn_07CDA();
 *   - fn_2EEFF();
 *   - INT 33h AX=0 (reset mouse driver); INT 10h AX=3 (text mode);
 *   - if the message is not 0:0: fn_05660(message);
 *   - while fn_02B85() != 0: fn_027A6() (drain pending keys);
 *   - fn_01604(0) (exit).
 * Used by close_file, open_file and show_fatal_error to report errors.
 *
 * The second `jmp` after the message print is unreachable (the first
 * jump always goes to the key loop) and is kept only in the commented
 * lifted copy.
 *
 * The name fatal_exit is inferred from behavior. fn_0F4FE is a one-line
 * shim.
 *
 * src/recomp/fn_0F4FE_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "runtime16.h"

#define ARG_MSG_OFF   0x6    /* far pointer to the message */
#define ARG_MSG_SEG   0x8
#define DG_FLAG_96    0x96   /* word: if nonzero, fn_0772B is called first */
#define DG_GFX_INIT   0x429B /* byte: graphics driver initialised */


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F4FE(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0F4FE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F4FE_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F4FE_00000E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0F4FE_00001A;   /* je 0x001A */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0772B(cpu);                           /* call 0693:0DFB */
// L_fn_0F4FE_00001A:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x429B), 0x0); /* cmp byte ds:[0x429B], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0F4FE_00002B;   /* je 0x002B */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13E1C(cpu);                           /* call 13C5:01CC */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07B7F(cpu);                           /* call 07AC:00BF */
// L_fn_0F4FE_00002B:;
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08FF0(cpu);                           /* call 0862:09D0 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x429B), 0x0); /* cmp byte ds:[0x429B], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0F4FE_00003C;   /* je 0x003C */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07CDA(cpu);                           /* call 07CA:003A */
// L_fn_0F4FE_00003C:;
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EEFF(cpu);                           /* call 2EE1:00EF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mouse_int33(cpu);                        /* int 0x33 */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     bios_int10(cpu);                         /* int 0x10 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
//     if (cc_e(cpu)) goto L_fn_0F4FE_000069;   /* je 0x0069 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05660(cpu);                           /* call 0000:5660 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_0F4FE_000069;                  /* jmp 0x0069 */
//     goto L_fn_0F4FE_000069;                  /* jmp 0x0069 */
// L_fn_0F4FE_000064:;
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_027A6(cpu);                           /* call 0000:27A6 */
// L_fn_0F4FE_000069:;
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02B85(cpu);                           /* call 0000:2B85 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0F4FE_000064;  /* jne 0x0064 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01604(cpu);                           /* call 0000:1604 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void fatal_exit(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F4FE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_0F0B);

    /* Shut down sound and the graphics driver */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FLAG_96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (!cc_e(cpu)) {
        far_call(cpu, SEG_0F0B, fn_0772B); /* call 0693:0DFB */
    }
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_GFX_INIT), 0x0); /* cmp byte ds:[0x429B], 0x0 */
    if (!cc_e(cpu)) {
        far_call(cpu, SEG_0F0B, fn_13E1C); /* call 13C5:01CC */
        far_call(cpu, SEG_0F0B, fn_07B7F); /* call 07AC:00BF */
    }
    far_call(cpu, SEG_0F0B, fn_08FF0); /* call 0862:09D0 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_GFX_INIT), 0x0); /* cmp byte ds:[0x429B], 0x0 */
    if (!cc_e(cpu)) {
        far_call(cpu, SEG_0F0B, fn_07CDA); /* call 07CA:003A */
    }
    far_call(cpu, SEG_0F0B, fn_2EEFF); /* call 2EE1:00EF */

    /* Reset the mouse and return to text mode */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mouse_int33(cpu);                        /* int 0x33 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    bios_int10(cpu);                         /* int 0x10 */

    /* Print the message unless it is 0:0 */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_MSG_OFF)); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = or16(cpu, cpu->ax, bp16(cpu, ARG_MSG_SEG)); /* or ax, word ss:[bp+0x8] */
    if (!cc_e(cpu)) {
        push16(cpu, bp16(cpu, ARG_MSG_SEG)); /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_MSG_OFF)); /* push word ss:[bp+0x6] */
        far_call(cpu, SEG_0F0B, fn_05660); /* call 0000:5660 */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
    }

    /* Drain pending keys, then exit(0) */
    for (;;) {
        far_call(cpu, SEG_0F0B, fn_02B85); /* call 0000:2B85 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        RECOMP_TICK(cpu);
        if (!cc_ne(cpu))                     /* jne 0x0064 */
            break;
        far_call(cpu, SEG_0F0B, fn_027A6); /* call 0000:27A6 */
    }
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0F0B, fn_01604); /* call 0000:1604 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0F4FE(CPU *cpu) { fatal_exit(cpu); }

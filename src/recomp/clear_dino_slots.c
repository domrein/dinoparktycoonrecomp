/*
 * clear_dino_slots.c - cleaned body of fn_13F21 (linear 0x13F21).
 *
 * Far, entry 13C5:02D1. No arguments, no frame (no push bp). Stack check.
 * Called from setup_park_screen (fn_17777) and animate_land_screen (fn_1DBE5).
 *
 * Clears the dinosaur count word ds:[0x4526] to 0 and zeroes the 0x28-byte
 * (10 far-pointer) pen-slot dinosaur table ds:0xA87A via memset (fn_05000).
 *
 * The name clear_dino_slots is inferred from behavior. fn_13F21 is a
 * one-line shim.
 *
 * src/recomp/fn_13F21_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DINO_COUNT      0x4526  /* active dinosaur count */
#define SLOT_DINO_TABLE 0xA87A  /* 10 far pointers (0x28 bytes) */
#define SLOT_TABLE_SIZE 0x28


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_13F21(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_13F21");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13F21_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13F21_00000B:;
//     mem_write16(cpu, cpu->ds, 0x4526, (uint16_t)(0x0)); /* mov word ds:[0x4526], 0x0 */
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA87A);            /* mov ax, 0xA87A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void clear_dino_slots(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_13F21");
    stack_check(cpu, SEG_13C5);

    mem_write16(cpu, cpu->ds, DINO_COUNT, 0x0); /* mov word ds:[0x4526], 0x0 */

    cpu->ax = SLOT_TABLE_SIZE;               /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SLOT_DINO_TABLE;               /* mov ax, 0xA87A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_05000);       /* call 0000:5000 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */

    far_return(cpu);                         /* retf */
}

void fn_13F21(CPU *cpu) { clear_dino_slots(cpu); }

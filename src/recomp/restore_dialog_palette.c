/*
 * restore_dialog_palette.c - cleaned body of fn_13898 (linear 0x13898).
 *
 * Copies the saved palette back from the locked pointer ds:[0xA2CA] to ds:0x9ABF (0x300 bytes), uploads entries 0x26..0xFF through ds:[0xA2AA], then unlocks (fn_2F5A7) and frees (fn_2F28C) the handle ds:[0xA2CE]. Called by run_dialog after the park loop.
 * *
 * The name restore_dialog_palette is inferred from behavior. fn_13898 is a
 * one-line shim.
 *
 * src/recomp/fn_13898_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_13898(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_13898");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13898_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13898_00000B:;
//     cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CC)); /* push word ds:[0xA2CC] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CA)); /* push word ds:[0xA2CA] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D0)); /* push word ds:[0xA2D0] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CE)); /* push word ds:[0xA2CE] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D0)); /* push word ds:[0xA2D0] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CE)); /* push word ds:[0xA2CE] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
#define PALETTE          0x9ABF   /* ds:0x9ABF, 256 RGB triples */
#define PALETTE_BYTES    0x300
#define SAVED_HANDLE_OFF 0xA2CE
#define SAVED_HANDLE_SEG 0xA2D0
#define SAVED_PTR_OFF    0xA2CA
#define SAVED_PTR_SEG    0xA2CC
#define SLOT_SET_PALETTE 0xA2AA   /* far pointer: set palette range */

void restore_dialog_palette(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_13898");
    stack_check(cpu, SEG_10AE);

    /* memcpy(ds:0x9ABF, saved pointer, 0x300) */
    cpu->ax = PALETTE_BYTES;                 /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SAVED_PTR_SEG)); /* push word ds:[0xA2CC] */
    push16(cpu, mem_read16(cpu, cpu->ds, SAVED_PTR_OFF)); /* push word ds:[0xA2CA] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = PALETTE;                       /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    /* set palette range ds:0x9ABF, 0x26..0xFF */
    cpu->ax = 0xFF;                          /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x26;                          /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = PALETTE;                       /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    {
        uint16_t off = mem_read16(cpu, cpu->ds, SLOT_SET_PALETTE);
        uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(SLOT_SET_PALETTE + 2));
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        dispatch_far(cpu, seg, off);         /* call far word ds:[0xA2AA] */
    }
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */

    push16(cpu, mem_read16(cpu, cpu->ds, SAVED_HANDLE_SEG)); /* push word ds:[0xA2D0] */
    push16(cpu, mem_read16(cpu, cpu->ds, SAVED_HANDLE_OFF)); /* push word ds:[0xA2CE] */
    far_call(cpu, SEG_10AE, fn_2F5A7);       /* call 2EE1:0797 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ds, SAVED_HANDLE_SEG)); /* push word ds:[0xA2D0] */
    push16(cpu, mem_read16(cpu, cpu->ds, SAVED_HANDLE_OFF)); /* push word ds:[0xA2CE] */
    far_call(cpu, SEG_10AE, fn_2F28C);       /* call 2EE1:047C */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    far_return(cpu);                         /* retf */
}

/* 0x13898: address shim for existing call sites. */
void fn_13898(CPU *cpu) { restore_dialog_palette(cpu); }

/*
 * set_act_target_x.c - cleaned body of fn_1AE37 (linear 0x1AE37).
 *
 * Far (SEG_1A4E:0957), ACT script command handler called from fn_1A649
 * (command 0x43). Argument: int16_t target_x at ss:[bp+6].
 * Writes target_x (adjusted by wide_wings_act_target_x for the object's
 * pending condition byte +0x94 under DINO_DYNAMIC_VGA) into the current
 * object record ds:0xA8F8[ds:0x580E] at +0x95 (ds:[bx - 0x5673]), the
 * target X that step_act_objects compares the position against.
 * Returns AX = 1.
 *
 * Name inferred from behavior. fn_1AE37 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AE37(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AE37");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AE37_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AE37_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
// #ifdef DINO_DYNAMIC_VGA
//     cpu->dx = (uint16_t)wide_wings_act_target_x(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5674)), (int16_t)cpu->dx);
// #endif
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5673), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5673], dx */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_TARGET_X       0x6       /* int16_t target X coordinate */
#define CUR_OBJECT         0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE 0xEA
#define OBJ_COND           (-0x5674) /* ds:0xA8F8 + 0x94: pending condition / wait op */
#define OBJ_TARGET_X       (-0x5673) /* ds:0xA8F8 + 0x95: target X */

/* Linear 0x1AE37. */
void set_act_target_x(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AE37");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_1A4E);

    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->dx = bp16(cpu, ARG_TARGET_X);
    cpu->bx = cpu->ax;
#ifdef DINO_DYNAMIC_VGA
    cpu->dx = (uint16_t)wide_wings_act_target_x(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_COND)), (int16_t)cpu->dx);
#endif
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_TARGET_X), cpu->dx);

    cpu->ax = 1;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AE37: address shim for existing call sites. */
void fn_1AE37(CPU *cpu) { set_act_target_x(cpu); }

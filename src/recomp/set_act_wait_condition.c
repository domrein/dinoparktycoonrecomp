/*
 * set_act_wait_condition.c - cleaned body of fn_1AE7F (linear 0x1AE7F).
 *
 * Far (SEG_1A4E:099F), ACT script command handler called from fn_1A649
 * for the blocking/action opcodes accepted by is_script_action_cmd.
 * Arguments: uint8_t cond at ss:[bp+6], int16_t target_x at ss:[bp+8],
 * int16_t target_y at ss:[bp+0xA].
 * Stores cond in the current object record ds:0xA8F8[ds:0x580E] at +0x94
 * (ds:[bx - 0x5674]), target_x at +0x95 (ds:[bx - 0x5673], adjusted by
 * wide_wings_act_target_x for the stored cond under DINO_DYNAMIC_VGA) and
 * target_y at +0x97 (ds:[bx - 0x5671]). The object index is recomputed
 * before each store, as in the original. step_act_objects then waits
 * until the object's position meets the condition. Returns AX = 1.
 *
 * Name inferred from behavior. fn_1AE7F is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AE7F(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AE7F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AE7F_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AE7F_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5674), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x5674], dl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
// #ifdef DINO_DYNAMIC_VGA
//     cpu->dx = (uint16_t)wide_wings_act_target_x(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5674)), (int16_t)cpu->dx);
// #endif
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5673), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5673], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5671), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5671], dx */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_COND           0x6       /* uint8_t action / wait condition opcode */
#define ARG_TARGET_X       0x8       /* int16_t target X coordinate */
#define ARG_TARGET_Y       0xA       /* int16_t target Y coordinate */
#define CUR_OBJECT         0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE 0xEA
#define OBJ_COND           (-0x5674) /* ds:0xA8F8 + 0x94: pending condition */
#define OBJ_TARGET_X       (-0x5673) /* ds:0xA8F8 + 0x95: target X */
#define OBJ_TARGET_Y       (-0x5671) /* ds:0xA8F8 + 0x97: target Y */

/* Linear 0x1AE7F. */
void set_act_wait_condition(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AE7F");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_1A4E);

    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->dl = bp8(cpu, ARG_COND);
    cpu->bx = cpu->ax;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_COND), cpu->dl);

    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->dx = bp16(cpu, ARG_TARGET_X);
    cpu->bx = cpu->ax;
#ifdef DINO_DYNAMIC_VGA
    cpu->dx = (uint16_t)wide_wings_act_target_x(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_COND)), (int16_t)cpu->dx);
#endif
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_TARGET_X), cpu->dx);

    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->dx = bp16(cpu, ARG_TARGET_Y);
    cpu->bx = cpu->ax;
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_TARGET_Y), cpu->dx);

    cpu->ax = 1;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AE7F: address shim for existing call sites. */
void fn_1AE7F(CPU *cpu) { set_act_wait_condition(cpu); }

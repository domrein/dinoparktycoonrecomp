/*
 * set_act_velocity_x.c - cleaned body of fn_1ADEF (linear 0x1ADEF).
 *
 * Far (SEG_1A4E:090F), ACT script command 0x11 handler called from fn_1A649.
 * Argument: int8_t vx at ss:[bp+6].
 * Writes vx into the current object record ds:0xA8F8[ds:0x580E] at +0x91
 * (ds:[bx - 0x5677]); step_act_objects adds signed byte +0x91 to x +0x89.
 * Under DINO_DYNAMIC_VGA, wide_wings_act_on_set_vx may first adjust x +0x89
 * from the old vx, new vx and current x. Returns AX = 1.
 *
 * Name inferred from behavior. fn_1ADEF is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1ADEF(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1ADEF");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1ADEF_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1ADEF_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
// #ifdef DINO_DYNAMIC_VGA
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x567F), (uint16_t)wide_wings_act_on_set_vx((int8_t)mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5677)), (int8_t)cpu->dl, (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x567F))));
// #endif
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5677), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x5677], dl */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define CUR_OBJECT          0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE  0xEA      /* 0xEA-byte object records at ds:0xA8F8 */
#define ARG_VX              0x6       /* int8_t x velocity */
#define OBJ_VX              (-0x5677) /* ds:0xA8F8 + 0x91: byte */
#define OBJ_X               (-0x567F) /* ds:0xA8F8 + 0x89: word x (DINO_DYNAMIC_VGA hook) */

/* Linear 0x1ADEF. */
void set_act_velocity_x(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1ADEF");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_1A4E);

    /* bx = current object index * 0xEA (record offset from ds:0xA8F8). */
    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->dl = bp8(cpu, ARG_VX);
    cpu->bx = cpu->ax;
#ifdef DINO_DYNAMIC_VGA
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_X), (uint16_t)wide_wings_act_on_set_vx((int8_t)mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_VX)), (int8_t)cpu->dl, (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_X))));
#endif
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_VX), cpu->dl);

    cpu->ax = 1;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1ADEF: address shim for existing call sites. */
void fn_1ADEF(CPU *cpu) { set_act_velocity_x(cpu); }

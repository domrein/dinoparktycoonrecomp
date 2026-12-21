/*
 * set_act_visible.c - cleaned body of fn_1AD70 (linear 0x1AD70).
 *
 * Far (SEG_1A4E:0890), ACT script command 0x0F handler called from fn_1A649.
 * Argument: int16_t visible at ss:[bp+6], kept in CX.
 * Writes CL into the current object record ds:0xA8F8[ds:0x580E] at +0xCF
 * (ds:[bx - 0x5639]); animate_level_actors skips objects with byte +0xCF == 0.
 * If the argument word is 0, recomputes the record offset and sets byte +0xD0
 * (ds:[bx - 0x5638]) to 1. Returns AX = 1.
 *
 * Name inferred from behavior. fn_1AD70 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AD70(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AD70");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AD70_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AD70_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5639), (uint8_t)(cpu->cl)); /* mov byte ds:[bx+-0x5639], cl */
//     { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
//     if (cc_ne(cpu)) goto L_fn_1AD70_000032;  /* jne 0x0032 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5638), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x5638], 0x1 */
// L_fn_1AD70_000032:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define CUR_OBJECT          0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE  0xEA      /* 0xEA-byte object records at ds:0xA8F8 */
#define ARG_VISIBLE         0x6       /* int16_t: 0 hides the object */
#define OBJ_VISIBLE         (-0x5639) /* ds:0xA8F8 + 0xCF: byte */
#define OBJ_HIDDEN_FLAG     (-0x5638) /* ds:0xA8F8 + 0xD0: byte set to 1 when hidden */

/* Linear 0x1AD70. */
void set_act_visible(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AD70");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->cx = bp16(cpu, ARG_VISIBLE);
    stack_check(cpu, SEG_1A4E);

    /* bx = current object index * 0xEA (record offset from ds:0xA8F8). */
    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_VISIBLE), cpu->cl);

    /* Hidden (0): also set byte +0xD0. */
    cpu->cx = logic16(cpu, cpu->cx | cpu->cx);
    if (cc_e(cpu)) {
        /* bx = current object index * 0xEA (record offset from ds:0xA8F8). */
        cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
        cpu->dx = OBJECT_RECORD_SIZE;
        imul16(cpu, cpu->dx);
        cpu->bx = cpu->ax;
        mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_HIDDEN_FLAG), 1);
    }

    cpu->ax = 1;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AD70: address shim for existing call sites. */
void fn_1AD70(CPU *cpu) { set_act_visible(cpu); }

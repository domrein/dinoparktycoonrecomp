/*
 * set_act_frame.c - cleaned body of fn_1AC18 (linear 0x1AC18).
 *
 * Far (SEG_1A4E:0738), ACT script command 0x0E handler called from fn_1A649.
 * Argument: uint8_t frame at ss:[bp+6]. 4 bytes of locals: far pointer to the
 * current object at [bp-4].
 * Through that pointer (ds:0xA8F8 + ds:[0x580E] * 0xEA): byte +0xAB (animation
 * mode) = 0, byte +0xAC (sequence position) = 0, byte +0x9A (current frame) =
 * frame. Returns AX = 1.
 *
 * Name inferred from behavior. fn_1AC18 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AC18(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AC18");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AC18_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AC18_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), (uint8_t)(0x0)); /* mov byte es:[bx+0xAB], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x9A], al */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define CUR_OBJECT          0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE  0xEA      /* 0xEA-byte object records at ds:0xA8F8 */
#define LOCAL_OBJ_SEG       -0x2      /* far pointer to the current object: segment */
#define LOCAL_OBJ_OFF       -0x4      /* far pointer to the current object: offset */
#define FRAME_LOCALS        0x4
#define OBJECTS_BASE        0xA8F8
#define ARG_FRAME           0x6       /* uint8_t frame */
#define OBJ_ANIM_MODE       0xAB      /* byte */
#define OBJ_ANIM_POS        0xAC      /* byte sequence position */
#define OBJ_CUR_FRAME       0x9A      /* byte current frame */
#define LES_OBJ(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_OBJ_OFF); (cpu)->es = bp16((cpu), LOCAL_OBJ_SEG); } while (0)

/* Linear 0x1AC18. */
void set_act_frame(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AC18");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_1A4E);

    /* Far pointer [bp-4] = ds:0xA8F8 + current object index * 0xEA. */
    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, OBJECTS_BASE);
    set_bp16(cpu, LOCAL_OBJ_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_OBJ_OFF, cpu->ax);
    LES_OBJ(cpu);

    /* Stop animation and show the requested frame. */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_MODE), 0);
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_POS), 0);
    cpu->al = bp8(cpu, ARG_FRAME);
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_CUR_FRAME), cpu->al);

    cpu->ax = 1;
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AC18: address shim for existing call sites. */
void fn_1AC18(CPU *cpu) { set_act_frame(cpu); }

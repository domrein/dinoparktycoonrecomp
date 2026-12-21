/*
 * set_act_shape.c - cleaned body of fn_1AC58 (linear 0x1AC58).
 *
 * Far (SEG_1A4E:0778), ACT script command 0x18 handler called from fn_1A649.
 * Argument: uint8_t shape base at ss:[bp+6]. 4 bytes of locals: far pointer to
 * the current object at [bp-4] (ds:0xA8F8 + ds:[0x580E] * 0xEA).
 *   obj+0x88 = shape base
 *   index = obj+0x88 + ds:0xA204[obj+0x9D] (level's first shape entry)
 *   obj+0x9F = word ds:0x57C[index * 0x19]      (shape width)
 *   obj+0xA1 = byte ds:0x57E[index * 0x19]      (shape height)
 *   if ds:[0x3C4A] == 4: obj+0x9F += 3
 *   if ds:[0x3C4A] == 1: obj+0x9F += 7
 *   if ds:[0x3C4A] == 2: obj+0x9F += 1
 * Returns AX = 1.
 *
 * Name inferred from behavior. fn_1AC58 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AC58(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AC58");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AC58_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AC58_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x88], al */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88))); /* mov al, byte es:[bx+0x88] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9D))); /* mov bx, word es:[bx+0x9D] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC)))); /* add ax, word ds:[bx+-0x5DFC] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57C))); /* mov ax, word ds:[bx+0x57C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9F], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88))); /* mov al, byte es:[bx+0x88] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9D))); /* mov bx, word es:[bx+0x9D] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC)))); /* add ax, word ds:[bx+-0x5DFC] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57E))); /* mov al, byte ds:[bx+0x57E] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA1), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA1], ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_1AC58_00008D;  /* jne 0x008D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F))); /* mov ax, word es:[bx+0x9F] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9F], ax */
// L_fn_1AC58_00008D:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1AC58_0000A4;  /* jne 0x00A4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F))); /* mov ax, word es:[bx+0x9F] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7)); /* add ax, 0x7 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9F], ax */
// L_fn_1AC58_0000A4:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1AC58_0000B9;  /* jne 0x00B9 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F))); /* mov ax, word es:[bx+0x9F] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9F], ax */
// L_fn_1AC58_0000B9:;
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
#define ARG_SHAPE           0x6       /* uint8_t shape base */
#define OBJ_SHAPE_BASE      0x88      /* byte */
#define OBJ_LEVEL           0x9D      /* word: level index */
#define OBJ_WIDTH           0x9F      /* word: shape width */
#define OBJ_HEIGHT          0xA1      /* word: shape height */
#define LEVEL_FIRST_ENTRY   (-0x5DFC) /* ds:0xA204[level]: first shape entry */
#define SHAPES              0x57C     /* 0x19-byte shape records: width +0, height +2 */
#define SHAPE_RECORD_SIZE   0x19
#define DG_VIDEO_DRIVER     0x3C4A    /* byte: video driver id */
#define LES_OBJ(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_OBJ_OFF); (cpu)->es = bp16((cpu), LOCAL_OBJ_SEG); } while (0)

/* Linear 0x1AC58. */
void set_act_shape(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AC58");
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

    /* obj+0x88 = shape base argument. */
    cpu->al = bp8(cpu, ARG_SHAPE);
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_SHAPE_BASE), cpu->al);

    /* Shape index = obj+0x88 + level table ds:0xA204[obj+0x9D];
     * obj+0x9F = width word of the 0x19-byte shape record ds:0x57C[index]. */
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_SHAPE_BASE));
    cpu->ah = 0;
    cpu->bx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_LEVEL));
    cpu->bx = shl16(cpu, cpu->bx, 1);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ENTRY)));
    cpu->dx = SHAPE_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SHAPES));
    cpu->bx = bp16(cpu, LOCAL_OBJ_OFF);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH), cpu->ax);

    /* Same index again; obj+0xA1 = height byte of the shape record. */
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_SHAPE_BASE));
    cpu->ah = 0;
    cpu->bx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_LEVEL));
    cpu->bx = shl16(cpu, cpu->bx, 1);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ENTRY)));
    cpu->dx = SHAPE_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + SHAPES + 2));
    cpu->ah = 0;
    cpu->bx = bp16(cpu, LOCAL_OBJ_OFF);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_HEIGHT), cpu->ax);

    /* Video-driver dependent width adjustment. */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_VIDEO_DRIVER), 0x4);
    if (cc_e(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH));
        cpu->ax = flags_add16(cpu, cpu->ax, 0x3);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH), cpu->ax);
    }
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_VIDEO_DRIVER), 0x1);
    if (cc_e(cpu)) {
        LES_OBJ(cpu);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH));
        cpu->ax = flags_add16(cpu, cpu->ax, 0x7);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH), cpu->ax);
    }
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_VIDEO_DRIVER), 0x2);
    if (cc_e(cpu)) {
        LES_OBJ(cpu);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH));
        cpu->ax = inc16(cpu, cpu->ax);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH), cpu->ax);
    }

    cpu->ax = 1;
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AC58: address shim for existing call sites. */
void fn_1AC58(CPU *cpu) { set_act_shape(cpu); }

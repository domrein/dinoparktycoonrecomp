/*
 * set_dino_pen_field8.c - cleaned body of fn_170D0 (linear 0x170D0).
 *
 * Far, entry 13C5:1C6F. One argument: ss:[bp+6]:[bp+8] far pointer to a
 * dinosaur actor (0x40-byte records at ds:0xA5FA). The callers pass the
 * actor far pointer followed by another word, so the second argument is
 * not read here.
 *
 * Sets actor +0x8 from the actor's pen (actor +0x2C, the pen index that
 * create_dino_instance stores):
 *   - pen 5: actor +0x8 = word ds:[0x42E2 + 5 * 0x10], the first word of
 *     the 0x10-byte pen record ds:0x42E2[5];
 *   - any other pen p: actor +0x8 = word ds:[0x438A + p * 0x14], word +6
 *     of the 0x14-byte pen table entry ds:0x4384[p] (signed imul).
 *
 * The name set_dino_pen_field8 is inferred from behavior. fn_170D0 is a
 * one-line shim.
 *
 * src/recomp/fn_170D0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_DINO_OFF   0x6    /* far pointer to the dino actor */
#define DINO_FIELD8    0x8    /* actor +0x8: written here */
#define DINO_PEN       0x2C   /* actor +0x2C: pen index */
#define PEN5           0x5
#define DG_PEN_RECORDS 0x42E2 /* 0x10-byte pen records */
#define DG_PEN_TABLE_6 0x438A /* pen table ds:0x4384, word +6 */
#define PEN_TABLE_SIZE 0x14


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_170D0(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_170D0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_170D0_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_170D0_00000E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
//     if (cc_ne(cpu)) goto L_fn_170D0_00002D;  /* jne 0x002D */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x42E2))); /* mov ax, word ds:[bx+0x42E2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_170D0_00002D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438A))); /* mov ax, word ds:[bx+0x438A] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void set_dino_pen_field8(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_170D0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_13C5);

    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_DINO_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + ARG_DINO_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_PEN)), PEN5); /* cmp word es:[bx+0x2C], 0x5 */
    if (cc_e(cpu)) {
        /* Pen 5: first word of pen record ds:0x42E2[5] */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_PEN))); /* mov bx, word es:[bx+0x2C] */
        cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl);  /* shl bx, cl */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_RECORDS))); /* mov ax, word ds:[bx+0x42E2] */
    } else {
        /* Other pens: word +6 of pen table entry ds:0x4384[pen] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_PEN))); /* mov ax, word es:[bx+0x2C] */
        cpu->dx = (uint16_t)(PEN_TABLE_SIZE);    /* mov dx, 0x14 */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_PEN_TABLE_6))); /* mov ax, word ds:[bx+0x438A] */
    }

    /* Store into actor +0x8 (ES:BX = actor again) */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_DINO_OFF)); /* mov bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + DINO_FIELD8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_170D0(CPU *cpu) { set_dino_pen_field8(cpu); }

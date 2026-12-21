/*
 * reset_object_record.c - cleaned body of fn_19878 (linear 0x19878).
 *
 * Far, entry 1984:0038; also reached by a near call from fn_19840. One
 * word argument: ss:[bp+6] record index. 4 bytes of locals: the far
 * pointer to the record at [bp-4]. Stack check.
 *
 * Resets the 0xEA-byte object record ds:0xA8F8[index]:
 *   - words +0x89, +0x8B, +0x8D, +0x8F, +0x95, +0x97, +0xA5 and bytes
 *     +0x91..+0x94, +0x9A, +0xAB, +0xAC = 0;
 *   - fn_05000 (memset) of 0x20 bytes at +0xAD with 0;
 *   - bytes +0xCD..+0xD0, +0xD5, +0xD6 and words +0xA3, +0xD1, +0xD3 = 0;
 *   - dword +0xA7 = the BIOS timer tick ds:[0x258]:[0x25A].
 * fn_19840 calls it for every record 0 .. ds:[0x580C] - 1.
 *
 * The name reset_object_record is inferred from behavior. fn_19878 is a one-line
 * shim.
 *
 * src/recomp/fn_19878_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_INDEX          0x6     /* record index */
#define LOCAL_REC_SEG      -0x2    /* far pointer to the record: segment */
#define LOCAL_REC_OFF      -0x4    /* far pointer to the record: offset */
#define FRAME_LOCALS       0x4
#define OBJECT_RECORDS     0xA8F8  /* 0xEA-byte object records */
#define OBJECT_RECORD_SIZE 0xEA
#define FIELD_AD           0xAD    /* 0x20-byte field cleared with memset */
#define FIELD_AD_SIZE      0x20
#define TIMER_LO           0x258   /* BIOS timer tick dword */
#define TIMER_HI           0x25A


// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_19878(CPU *cpu)
// {
//     cpu->cs = SEG_1984;
//     RECOMP_ENTER("fn_19878");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19878_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19878_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(0x0)); /* mov word es:[bx+0x89], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(0x0)); /* mov word es:[bx+0x8B], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8D), (uint16_t)(0x0)); /* mov word es:[bx+0x8D], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8F), (uint16_t)(0x0)); /* mov word es:[bx+0x8F], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(0x0)); /* mov byte es:[bx+0x91], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x92), (uint8_t)(0x0)); /* mov byte es:[bx+0x92], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x0)); /* mov byte es:[bx+0x93], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94), (uint8_t)(0x0)); /* mov byte es:[bx+0x94], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95), (uint16_t)(0x0)); /* mov word es:[bx+0x95], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97), (uint16_t)(0x0)); /* mov word es:[bx+0x97], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(0x0)); /* mov byte es:[bx+0x9A], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA5), (uint16_t)(0x0)); /* mov word es:[bx+0xA5], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), (uint8_t)(0x0)); /* mov byte es:[bx+0xAB], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xAD)); /* add ax, 0xAD */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(0x0)); /* mov byte es:[bx+0xCD], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCE), (uint8_t)(0x0)); /* mov byte es:[bx+0xCE], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x0)); /* mov byte es:[bx+0xCF], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3), (uint16_t)(0x0)); /* mov word es:[bx+0xA3], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD0), (uint8_t)(0x0)); /* mov byte es:[bx+0xD0], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3), (uint16_t)(0x0)); /* mov word es:[bx+0xD3], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1), (uint16_t)(0x0)); /* mov word es:[bx+0xD1], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD5), (uint8_t)(0x0)); /* mov byte es:[bx+0xD5], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD6), (uint8_t)(0x0)); /* mov byte es:[bx+0xD6], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA9], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA7], dx */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void reset_object_record(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_19878");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0x4 */
    stack_check(cpu, SEG_1984);

    /* Local far pointer [bp-4] = ds : 0xA8F8 + index * 0xEA */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_INDEX)); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(OBJECT_RECORD_SIZE); /* mov dx, 0xEA */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, OBJECT_RECORDS)); /* add ax, 0xA8F8 */
    set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */

    /* Clear the record's state fields +0x89 .. +0xAC */
    { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(0x0)); /* mov word es:[bx+0x89], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(0x0)); /* mov word es:[bx+0x8B], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8D), (uint16_t)(0x0)); /* mov word es:[bx+0x8D], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8F), (uint16_t)(0x0)); /* mov word es:[bx+0x8F], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(0x0)); /* mov byte es:[bx+0x91], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x92), (uint8_t)(0x0)); /* mov byte es:[bx+0x92], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x0)); /* mov byte es:[bx+0x93], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94), (uint8_t)(0x0)); /* mov byte es:[bx+0x94], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x95), (uint16_t)(0x0)); /* mov word es:[bx+0x95], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x97), (uint16_t)(0x0)); /* mov word es:[bx+0x97], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(0x0)); /* mov byte es:[bx+0x9A], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA5), (uint16_t)(0x0)); /* mov word es:[bx+0xA5], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), (uint8_t)(0x0)); /* mov byte es:[bx+0xAB], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */

    /* memset(record + 0xAD, 0, 0x20) */
    cpu->ax = (uint16_t)(FIELD_AD_SIZE);     /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_REC_OFF)); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, FIELD_AD)); /* add ax, 0xAD */
    push16(cpu, bp16(cpu, LOCAL_REC_SEG));    /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1984, fn_05000);        /* call 0000:5000 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */

    /* Clear +0xCD .. +0xD6 and stamp +0xA7/+0xA9 with the timer tick */
    { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = bp16(cpu, LOCAL_REC_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(0x0)); /* mov byte es:[bx+0xCD], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCE), (uint8_t)(0x0)); /* mov byte es:[bx+0xCE], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x0)); /* mov byte es:[bx+0xCF], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3), (uint16_t)(0x0)); /* mov word es:[bx+0xA3], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD0), (uint8_t)(0x0)); /* mov byte es:[bx+0xD0], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3), (uint16_t)(0x0)); /* mov word es:[bx+0xD3], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1), (uint16_t)(0x0)); /* mov word es:[bx+0xD1], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD5), (uint8_t)(0x0)); /* mov byte es:[bx+0xD5], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD6), (uint8_t)(0x0)); /* mov byte es:[bx+0xD6], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_HI)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_LO)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA9], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA7], dx */

    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_19878(CPU *cpu) { reset_object_record(cpu); }

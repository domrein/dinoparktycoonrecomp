/*
 * create_object_from_entry.c - cleaned body of fn_0E1D5 (linear 0x0E1D5).
 *
 * Far, entry 0D88:0955. Argument: entry index [bp+6]. BP and SI saved;
 * 8 bytes of locals: far pointer to the new object record [bp-4], far
 * pointer to the 0x19-byte entry [bp-8]. Stack check. Called by
 * run_mall_scene (fn_0E1D5(1)).
 *
 * Appends an object record for an entry of the current font / shape
 * table DG_FONT (ds:[0x97FB]:ds:[0x97F9]):
 *   - record = ds:0xA8F8 + ds:[0x580C] * 0xEA (next free record);
 *   - entry = DG_FONT + index * 0x19;
 *   - record far pointer +0 = ds:0x3F6A;
 *   - record word +0x9F = entry word +0 (width), +0xA1 = entry byte +2
 *     (height);
 *   - record byte +0x88 = index, +0x9A = 0, +0x93 = 1, +0x94 = 1;
 *   - reset_object_record (fn_19878)(ds:[0x580C]);
 *   - ds:0xA18C[current level ds:[0x3F62]]++ and
 *     ds:0xA16E[current level]++ (the level's object counts);
 *   - ds:[0x580C]++;
 *   - returns AX = the new record's index (the old count).
 *
 * The name create_object_from_entry is inferred from behavior. fn_0E1D5
 * is a one-line shim.
 *
 * src/recomp/fn_0E1D5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0E1D5(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0E1D5");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0E1D5_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0E1D5_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov dx, word ds:[0x97FB] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x2], ds */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x3F6A)); /* mov word es:[bx], 0x3F6A */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9F], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA1), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA1], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x88], al */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(0x0)); /* mov byte es:[bx+0x9A], 0x0 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(0x1)); /* mov byte es:[bx+0x93], 0x1 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94), (uint8_t)(0x1)); /* mov byte es:[bx+0x94], 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x580C)); /* push word ds:[0x580C] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19878(cpu);                           /* call 1984:0038 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x5E74] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x5E92] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x580C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x580C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x580C] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_INDEX        0x6
#define LOCAL_REC_SEG    (-0x2)
#define LOCAL_REC_OFF    (-0x4)
#define LOCAL_ENT_SEG    (-0x6)
#define LOCAL_ENT_OFF    (-0x8)
#define FRAME_LOCALS     0x8
#define OBJECT_COUNT     0x580C
#define OBJECT_RECORDS   0xA8F8
#define OBJECT_SIZE      0xEA
#define DG_FONT_OFF      0x97F9
#define DG_FONT_SEG      0x97FB
#define ENTRY_SIZE       0x19
#define CUR_LEVEL        0x3F62
#define LEVEL_OBJ_END    0xA18C  /* word per level */
#define LEVEL_OBJ_COUNT  0xA16E  /* word per level */

/* les bx, ss:[bp+off] */
#define LES_BX_LOCAL(off) do { \
    cpu->bx = bp16(cpu, (off)); \
    cpu->es = bp16(cpu, (off) + 2); \
} while (0)

void create_object_from_entry(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E1D5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_0D88);

    cpu->ax = mem_read16(cpu, cpu->ds, OBJECT_COUNT); /* mov ax, word ds:[0x580C] */
    cpu->dx = OBJECT_SIZE;                   /* mov dx, 0xEA */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = flags_add16(cpu, cpu->ax, OBJECT_RECORDS); /* add ax, 0xA8F8 */
    set_bp16(cpu, LOCAL_REC_SEG, cpu->ds);   /* mov word ss:[bp+-0x2], ds */
    set_bp16(cpu, LOCAL_REC_OFF, cpu->ax);   /* mov word ss:[bp+-0x4], ax */
    cpu->ax = bp16(cpu, ARG_INDEX);          /* mov ax, word ss:[bp+0x6] */
    cpu->dx = ENTRY_SIZE;                    /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->dx = mem_read16(cpu, cpu->ds, DG_FONT_SEG); /* mov dx, word ds:[0x97FB] */
    cpu->bx = mem_read16(cpu, cpu->ds, DG_FONT_OFF); /* mov bx, word ds:[0x97F9] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    set_bp16(cpu, LOCAL_ENT_SEG, cpu->dx);   /* mov word ss:[bp+-0x6], dx */
    set_bp16(cpu, LOCAL_ENT_OFF, cpu->bx);   /* mov word ss:[bp+-0x8], bx */

    LES_BX_LOCAL(LOCAL_REC_OFF);             /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->ds); /* mov word es:[bx+0x2], ds */
    mem_write16(cpu, cpu->es, cpu->bx, 0x3F6A); /* mov word es:[bx], 0x3F6A */
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = bp16(cpu, LOCAL_ENT_OFF);      /* les si, word ss:[bp+-0x8] */
    cpu->es = bp16(cpu, LOCAL_ENT_SEG);
    cpu->ax = mem_read16(cpu, cpu->es, cpu->si); /* mov ax, word es:[si] */
    cpu->es = pop16(cpu);                    /* pop es */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F), cpu->ax); /* mov word es:[bx+0x9F], ax */
    LES_BX_LOCAL(LOCAL_ENT_OFF);             /* les bx, word ss:[bp+-0x8] */
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* mov al, byte es:[bx+0x2] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    LES_BX_LOCAL(LOCAL_REC_OFF);             /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA1), cpu->ax); /* mov word es:[bx+0xA1], ax */
    cpu->al = bp8(cpu, ARG_INDEX);           /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88), cpu->al); /* mov byte es:[bx+0x88], al */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), 0x0); /* mov byte es:[bx+0x9A], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), 0x1); /* mov byte es:[bx+0x93], 0x1 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94), 0x1); /* mov byte es:[bx+0x94], 0x1 */

    push16(cpu, mem_read16(cpu, cpu->ds, OBJECT_COUNT)); /* push word ds:[0x580C] */
    far_call(cpu, SEG_0D88, fn_19878);        /* call 1984:0038 reset_object_record */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    cpu->bx = mem_read16(cpu, cpu->ds, CUR_LEVEL); /* mov bx, word ds:[0x3F62] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_OBJ_END),
                inc16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_OBJ_END)))); /* inc word ds:[bx+-0x5E74] */
    cpu->bx = mem_read16(cpu, cpu->ds, CUR_LEVEL); /* mov bx, word ds:[0x3F62] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_OBJ_COUNT),
                inc16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_OBJ_COUNT)))); /* inc word ds:[bx+-0x5E92] */
    mem_write16(cpu, cpu->ds, OBJECT_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, OBJECT_COUNT))); /* inc word ds:[0x580C] */
    cpu->ax = mem_read16(cpu, cpu->ds, OBJECT_COUNT); /* mov ax, word ds:[0x580C] */
    cpu->ax = dec16(cpu, cpu->ax);           /* dec ax */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0E1D5: address shim for existing call sites. */
void fn_0E1D5(CPU *cpu) { create_object_from_entry(cpu); }

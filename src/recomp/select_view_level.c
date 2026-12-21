/*
 * select_view_level.c - cleaned body of fn_0DBF1 (linear 0x0DBF1).
 *
 * Far (retf), entry 0D88:0371; also reached by near calls that push CS
 * and 0xFFFF. Argument: ss:[bp+0x6] view level. Stack check.
 *
 * Makes a view level current. ds:[0x3F62] is the current level
 * (release_view_levels). If the argument is already current, nothing
 * changes. Otherwise:
 *   - ds:[0x3F62] = level;
 *   - DG_FONT (far ds:[0x97F9]) = ds : 0x057C + ds:0xA204[level] * 0x19
 *     (the level's 0x19-byte font / shape entry);
 *   - far ds:[0x91D1] = ds : 0xA8F8 + ds:0xA1AA[level] * 0xEA
 *     (the level's object table).
 *
 * The name select_view_level is inferred from behavior. fn_0DBF1 is a
 * one-line shim.
 *
 * src/recomp/fn_0DBF1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "dgroup.h"

#define ARG_LEVEL        0x6
#define CUR_LEVEL        0x3F62   /* current view level */
#define LEVEL_FONT_IDX   0xA204   /* word per level: font entry index */
#define LEVEL_OBJ_IDX    0xA1AA   /* word per level: object table index */
#define FONT_ENTRIES     0x057C   /* 0x19-byte font entries */
#define FONT_ENTRY_SIZE  0x19
#define OBJECT_TABLES    0xA8F8   /* 0xEA-byte object tables */
#define OBJECT_TABLE_SZ  0xEA
#define OBJECT_TABLE_PTR 0x91D1   /* far pointer to the current object table */

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0DBF1(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0DBF1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0DBF1_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0DBF1_000011:;
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x3F62)); /* cmp cx, word ds:[0x3F62] */
//     if (cc_e(cpu)) goto L_fn_0DBF1_00004C;   /* je 0x004C */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     mem_write16(cpu, cpu->ds, 0x3F62, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F62], ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC))); /* mov ax, word ds:[bx+-0x5DFC] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x57C)); /* add ax, 0x57C */
//     mem_write16(cpu, cpu->ds, 0x97FB, (uint16_t)(cpu->ds)); /* mov word ds:[0x97FB], ds */
//     mem_write16(cpu, cpu->ds, 0x97F9, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F9], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ds, 0x91D3, (uint16_t)(cpu->ds)); /* mov word ds:[0x91D3], ds */
//     mem_write16(cpu, cpu->ds, 0x91D1, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D1], ax */
// L_fn_0DBF1_00004C:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void select_view_level(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DBF1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->cx = bp16(cpu, ARG_LEVEL); /* mov cx, word ss:[bp+0x6] */
    stack_check(cpu, SEG_0D88);

    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, CUR_LEVEL)); /* cmp cx, word ds:[0x3F62] */
    if (cc_ne(cpu)) {
        /* New current level */
        cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
        mem_write16(cpu, cpu->ds, CUR_LEVEL, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F62], ax */

        /* DG_FONT = ds:FONT_ENTRIES + font index * 0x19 */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FONT_IDX))); /* mov ax, word ds:[bx+-0x5DFC] */
        cpu->dx = (uint16_t)(FONT_ENTRY_SIZE);   /* mov dx, 0x19 */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, FONT_ENTRIES)); /* add ax, 0x57C */
        mem_write16(cpu, cpu->ds, DG_FONT + 2, (uint16_t)(cpu->ds)); /* mov word ds:[0x97FB], ds */
        mem_write16(cpu, cpu->ds, DG_FONT, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F9], ax */

        /* Object table pointer = ds:OBJECT_TABLES + object index * 0xEA */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, CUR_LEVEL)); /* mov bx, word ds:[0x3F62] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_OBJ_IDX))); /* mov ax, word ds:[bx+-0x5E56] */
        cpu->dx = (uint16_t)(OBJECT_TABLE_SZ);   /* mov dx, 0xEA */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, OBJECT_TABLES)); /* add ax, 0xA8F8 */
        mem_write16(cpu, cpu->ds, OBJECT_TABLE_PTR + 2, (uint16_t)(cpu->ds)); /* mov word ds:[0x91D3], ds */
        mem_write16(cpu, cpu->ds, OBJECT_TABLE_PTR, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D1], ax */
    }
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0DBF1(CPU *cpu) { select_view_level(cpu); }

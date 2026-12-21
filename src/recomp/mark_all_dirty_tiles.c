/*
 * mark_all_dirty_tiles.c - cleaned body of fn_0C2EF (linear 0x0C2EF).
 *
 * Far, entry 0B29:105F. No arguments, no frame (no push bp).
 *
 * Marks every tile dirty in both 40-by-13 dirty-tile maps (0x208 bytes
 * each) at ds:0x91DB and ds:0x93E3:
 *   - fn_05000(ds:0x91DB + sel * 0x208, 1, 0x208), sel = byte ds:[0x4292];
 *   - fn_05000(ds:0x91DB + other * 0x208, 1, 0x208), other = 1 when sel
 *     is 0, else 0 (neg / sbb ax, ax / inc ax).
 * fn_05000 is memset(far pointer, value, length). Used when a screen is
 * entered or fully redrawn (enter_picture_view, enter_screen_mode_2).
 *
 * The name mark_all_dirty_tiles is inferred from behavior. fn_0C2EF is a
 * one-line shim.
 *
 * src/recomp/fn_0C2EF_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_DIRTY_SEL   0x4292 /* byte: selects the current dirty-tile map */
#define DIRTY_MAPS     0x91DB /* two 40-by-13 maps */
#define DIRTY_MAP_SIZE 0x208  /* 40 * 13 */


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C2EF(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C2EF");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C2EF_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C2EF_00000B:;
//     cpu->ax = (uint16_t)(0x208);             /* mov ax, 0x208 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x208);             /* mov dx, 0x208 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x91DB)); /* add ax, 0x91DB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x208);             /* mov ax, 0x208 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->dx = (uint16_t)(0x208);             /* mov dx, 0x208 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x91DB)); /* add ax, 0x91DB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void mark_all_dirty_tiles(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C2EF");
    stack_check(cpu, SEG_0B29);

    /* memset(current map, 1, 0x208) */
    cpu->ax = (uint16_t)(DIRTY_MAP_SIZE);     /* mov ax, 0x208 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DG_DIRTY_SEL)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(DIRTY_MAP_SIZE);    /* mov dx, 0x208 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, DIRTY_MAPS)); /* add ax, 0x91DB */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_05000); /* call 0000:5000 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */

    /* memset(other map, 1, 0x208) */
    cpu->ax = (uint16_t)(DIRTY_MAP_SIZE);     /* mov ax, 0x208 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DG_DIRTY_SEL)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    cpu->dx = (uint16_t)(DIRTY_MAP_SIZE);    /* mov dx, 0x208 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, DIRTY_MAPS)); /* add ax, 0x91DB */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_05000); /* call 0000:5000 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    far_return(cpu);                         /* retf */
}

void fn_0C2EF(CPU *cpu) { mark_all_dirty_tiles(cpu); }

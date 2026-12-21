/*
 * clear_dirty_map.c - cleaned body of fn_0C2C3 (linear 0x0C2C3).
 *
 * Far, entry 0B29:1033. Argument: map number [bp+6]. No locals, no saved
 * registers.
 *
 * Clears one 40-by-13 dirty-tile map (0x208 bytes) to 0:
 *   fn_05000(ds:0x91DB + map * 0x208, 0, 0x208).
 * fn_05000 is memset(far pointer, value, length). Callers clear both maps
 * with fn_0C2C3(sel) and fn_0C2C3(!sel) when a view is entered.
 *
 * The lifted body runs past its retf into mark_all_dirty_tiles
 * (fn_0C2EF), a separate dispatch entry; that unreachable copy stays only
 * in the commented lifted copy.
 *
 * The name clear_dirty_map is inferred from behavior. fn_0C2C3 is a
 * one-line shim.
 *
 * src/recomp/fn_0C2C3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_MAP        0x6
#define DIRTY_MAPS     0x91DB   /* two 40-by-13 maps */
#define DIRTY_MAP_SIZE 0x208    /* 40 * 13 */

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C2C3(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C2C3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C2C3_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C2C3_00000E:;
//     cpu->ax = (uint16_t)(0x208);             /* mov ax, 0x208 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x208);             /* mov dx, 0x208 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x91DB)); /* add ax, 0x91DB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C2C3_000037;   /* ja 0x0037 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C2C3_000037:;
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

void clear_dirty_map(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C2C3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_0B29);

    /* memset(ds:0x91DB + map * 0x208, 0, 0x208) */
    cpu->ax = (uint16_t)(DIRTY_MAP_SIZE);    /* mov ax, 0x208 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = bp16(cpu, ARG_MAP); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(DIRTY_MAP_SIZE);    /* mov dx, 0x208 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, DIRTY_MAPS)); /* add ax, 0x91DB */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_05000);        /* call 0000:5000 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    /* The lifted code continued past the retf into fn_0C2EF
     * (clear both dirty maps); that unreachable copy is not repeated. */
}

void fn_0C2C3(CPU *cpu) { clear_dirty_map(cpu); }

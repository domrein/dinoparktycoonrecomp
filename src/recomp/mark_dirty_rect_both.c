/*
 * mark_dirty_rect_both.c - cleaned body of fn_0C33E (linear 0x0C33E).
 *
 * Far, entry 0B29:10AE. Arguments: x1 [bp+6] (SI), y1 [bp+8] (DI),
 * x2 [bp+0xA], y2 [bp+0xC]. SI and DI are saved.
 *
 * Marks a rectangle dirty in both 40-by-13 dirty-tile maps:
 *   - fn_0C434(x1, y1, x2, y2) marks it in the map selected by byte
 *     ds:[0x4292];
 *   - the select byte is flipped (neg / sbb ax, ax / inc ax: 1 when 0,
 *     else 0);
 *   - fn_0C434 again marks the same rectangle in the other map;
 *   - the select byte is flipped back.
 *
 * The name mark_dirty_rect_both is inferred from behavior. fn_0C33E is a
 * one-line shim.
 *
 * src/recomp/fn_0C33E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_X1       0x6
#define ARG_Y1       0x8
#define ARG_X2       0xA
#define ARG_Y2       0xC
#define PAGE_SELECT  0x4292   /* byte: selects the current dirty-tile map */

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C33E(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C33E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C33E_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C33E_000016:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C434(cpu);                           /* call 0x00F6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C434(cpu);                           /* call 0x00F6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void mark_dirty_rect_both(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C33E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = bp16(cpu, ARG_X1); /* mov si, word ss:[bp+0x6] */
    cpu->di = bp16(cpu, ARG_Y1); /* mov di, word ss:[bp+0x8] */
    stack_check(cpu, SEG_0B29);

    /* Mark the rectangle in the current dirty map ... */
    push16(cpu, bp16(cpu, ARG_Y2)); /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_X2)); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_0B29, fn_0C434);        /* push cs; call 0x00F6 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */

    /* ... flip the map select byte ... */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, PAGE_SELECT)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    mem_write8(cpu, cpu->ds, PAGE_SELECT, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */

    /* ... mark it in the other map ... */
    push16(cpu, bp16(cpu, ARG_Y2)); /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_X2)); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_0B29, fn_0C434);        /* push cs; call 0x00F6 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */

    /* ... and flip the select byte back */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, PAGE_SELECT)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    mem_write8(cpu, cpu->ds, PAGE_SELECT, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0C33E(CPU *cpu) { mark_dirty_rect_both(cpu); }

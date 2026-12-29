/*
 * mark_dirty_rect_other_map.c - cleaned body of fn_0C3F6 (linear 0x0C3F6).
 *
 * Far, entry 0B29:1166; also reached by near calls that push CS and
 * 0xFFFF (set_icon_state). Arguments: x [bp+6], y [bp+8], width [bp+0xA],
 * height [bp+0xC], passed on unchanged. BP saved. Stack check.
 *
 * Marks a rectangle dirty in the dirty-tile map that is NOT the current
 * one:
 *   - the map select byte ds:[0x4292] is flipped (neg / sbb ax, ax /
 *     inc ax: 1 when 0, else 0);
 *   - mark_dirty_tiles (fn_0C434)(x, y, width, height) marks the
 *     rectangle in the map now selected, i.e. the other map;
 *   - the select byte is flipped back.
 * Unlike mark_dirty_rect_both (fn_0C33E), which marks both maps, this
 * marks only the other one. Callers: blit_buffer_clamped_to_screen (when
 * its mode word is 0) and set_icon_state (park view).
 *
 * The name mark_dirty_rect_other_map is inferred from behavior. fn_0C3F6
 * is a one-line shim.
 *
 * src/recomp/fn_0C3F6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C3F6(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C3F6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C3F6_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C3F6_00000E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C434(cpu);                           /* call 0x003E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_X        0x6
#define ARG_Y        0x8
#define ARG_W        0xA
#define ARG_H        0xC
#define PAGE_SELECT  0x4292   /* byte: selects the current dirty-tile map */

/* ds:[0x4292] = 1 when it is 0, else 0. */
static void flip_page_select(CPU *cpu)
{
    cpu->al = mem_read8(cpu, cpu->ds, PAGE_SELECT); /* mov al, byte ds:[0x4292] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);  /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax);           /* inc ax */
    mem_write8(cpu, cpu->ds, PAGE_SELECT, cpu->al); /* mov byte ds:[0x4292], al */
}

void mark_dirty_rect_other_map(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C3F6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0B29);

    flip_page_select(cpu);                   /* select the other map */
    push16(cpu, bp16(cpu, ARG_H));           /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_W));           /* push word ss:[bp+0xA] */
    push16(cpu, bp16(cpu, ARG_Y));           /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_X));           /* push word ss:[bp+0x6] */
    /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    near_call(cpu, fn_0C434);                /* call 0x003E mark_dirty_tiles */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    flip_page_select(cpu);                   /* restore the current map */

    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0C3F6: address shim for existing call sites. */
void fn_0C3F6(CPU *cpu) { mark_dirty_rect_other_map(cpu); }

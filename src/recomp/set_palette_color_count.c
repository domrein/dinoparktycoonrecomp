/*
 * set_palette_color_count.c - cleaned body of fn_0F4E8 (linear 0x0F4E8).
 *
 * Far, entry 0F0B:0438; reached by near calls that push CS and 0xFFFF
 * from init_graphics_driver (fn_0F0C5, twice) and load_picture_slot
 * (fn_0F033, twice). Argument: word ss:[bp+6]. BP saved. Stack check.
 *
 * Stores the argument word in ds:[0xA280], the palette colour count.
 * init_graphics_driver passes 0x100. fade_out_palette, fade_in_palette
 * and restore_saved_palette upload the palette only when ds:[0xA280] is
 * 0x100.
 *
 * The lifted body sets cpu->cs to SEG_0D88 although the entry is in
 * segment 0F0B; kept as lifted.
 *
 * The name set_palette_color_count is inferred from behavior. fn_0F4E8 is
 * a one-line shim.
 *
 * src/recomp/fn_0F4E8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F4E8(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0F4E8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F4E8_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F4E8_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0xA280, (uint16_t)(cpu->ax)); /* mov word ds:[0xA280], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_COUNT       0x6
#define PALETTE_COLORS  0xA280   /* word: palette colour count, 0x100 = 256 */

void set_palette_color_count(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0F4E8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0D88);
    cpu->ax = bp16(cpu, ARG_COUNT);          /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, PALETTE_COLORS, cpu->ax); /* mov word ds:[0xA280], ax */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0F4E8: address shim for existing call sites. */
void fn_0F4E8(CPU *cpu) { set_palette_color_count(cpu); }

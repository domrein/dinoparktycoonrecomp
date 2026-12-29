/*
 * set_palette_slot.c - cleaned body of fn_0F01D (linear 0x0F01D).
 *
 * Far, entry 0D88:179D. Argument: slot byte ss:[bp+6]. BP saved. Stack
 * check. Called by far calls from run_picker_screen, draw_text_lines_panel,
 * enter_theories_screen and others, with 0, 1 or 2.
 *
 * Stores the argument byte in ds:[0x3FAF], the picture slot whose picture
 * supplies the palette: load_picture_slot (fn_0F033) loads the palette
 * only when byte ds:[0x3FAF] equals its slot argument.
 *
 * The name set_palette_slot is inferred from behavior. fn_0F01D is a
 * one-line shim.
 *
 * src/recomp/fn_0F01D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0F01D(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0F01D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0F01D_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0F01D_00000E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->ds, 0x3FAF, (uint8_t)(cpu->al)); /* mov byte ds:[0x3FAF], al */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_SLOT       0x6
#define PALETTE_SLOT   0x3FAF   /* byte: slot whose picture supplies the palette */

void set_palette_slot(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0F01D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0D88);
    cpu->al = bp8(cpu, ARG_SLOT);            /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->ds, PALETTE_SLOT, cpu->al); /* mov byte ds:[0x3FAF], al */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0F01D: address shim for existing call sites. */
void fn_0F01D(CPU *cpu) { set_palette_slot(cpu); }

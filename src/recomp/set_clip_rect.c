/*
 * set_clip_rect (inferred) - linear 0x10032 (0F0B:0F82).
 *
 * Far call. Four word arguments, BP saved, no locals. Stack check.
 * Stores the clip rectangle used by the clipped sprite and shape draws:
 *   ds:[0xA282] = ss:[bp+0x6]  top
 *   ds:[0xA284] = ss:[bp+0x8]  left
 *   ds:[0xA286] = ss:[bp+0xA]  bottom
 *   ds:[0xA288] = ss:[bp+0xC]  right
 * run_game_state_machine calls it as fn_10032(0, 0, SCREEN_BOTTOM,
 * SCREEN_RIGHT), the full-screen rectangle (widescreen hook in the caller).
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_10032(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_10032");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10032_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10032_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0xA282, (uint16_t)(cpu->ax)); /* mov word ds:[0xA282], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ds, 0xA284, (uint16_t)(cpu->ax)); /* mov word ds:[0xA284], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ds, 0xA286, (uint16_t)(cpu->ax)); /* mov word ds:[0xA286], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ds, 0xA288, (uint16_t)(cpu->ax)); /* mov word ds:[0xA288], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define CLIP_TOP     0xA282
#define CLIP_LEFT    0xA284
#define CLIP_BOTTOM  0xA286
#define CLIP_RIGHT   0xA288

/* Linear 0x10032. */
void set_clip_rect(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_10032");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_0F0B);

    cpu->ax = bp16(cpu, 0x6);
    mem_write16(cpu, cpu->ds, CLIP_TOP, cpu->ax);
    cpu->ax = bp16(cpu, 0x8);
    mem_write16(cpu, cpu->ds, CLIP_LEFT, cpu->ax);
    cpu->ax = bp16(cpu, 0xA);
    mem_write16(cpu, cpu->ds, CLIP_BOTTOM, cpu->ax);
    cpu->ax = bp16(cpu, 0xC);
    mem_write16(cpu, cpu->ds, CLIP_RIGHT, cpu->ax);

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x10032: address shim for existing call sites. */
void fn_10032(CPU *cpu) { set_clip_rect(cpu); }

/*
 * render_text_buffer (inferred) - linear 0x10DBC (10AE:02DC).
 *
 * Far call. Argument: far string ss:[bp+0x6]:[bp+0x8]. BP saved; locals
 * [bp-0x2] x (2) and [bp-0x4] y. Stack check. blit_buffer_clamped_to_screen
 * (fn_10E25) calls it (near call with CS pushed) with ds:[0x91D5..0x91D7]
 * when the cached caption string changes.
 *
 *   fill_bitmap_rect fn_0F7A8(ds:[0xA2E8]:[0xA2EA], 0, 0, ds:[0xA2DE],
 *                            ds:[0xA2E2], 0xF5)
 *   [bp-0x2] = 2
 *   [bp-0x4] = word ds:[0xA2FA + ds:[0xA2EC] * 0x92]  (signed imul; font
 *             record ds:[0xA2EC] field +0xC, records start at ds:0xA2EE)
 *   AX = draw_string fn_1101A(string, 2, y, 0xFFFF, 0xF9)  (near call with
 *        CS pushed; the style byte is pushed with `mov al`, AH kept)
 *   ds:[0xA2E0] = AX   (buffer width read by fn_10E25)
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_10DBC(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10DBC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10DBC_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10DBC_000011:;
//     cpu->ax = (uint16_t)(0xF5);              /* mov ax, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2DE)); /* push word ds:[0xA2DE] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EA)); /* push word ds:[0xA2EA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E8)); /* push word ds:[0xA2E8] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7A8(cpu);                           /* call 0F0B:06F8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x2)); /* mov word ss:[bp+-0x2], 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2EC)); /* mov ax, word ds:[0xA2EC] */
//     cpu->dx = (uint16_t)(0x92);              /* mov dx, 0x92 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5D06))); /* mov ax, word ds:[bx+-0x5D06] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0x025E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ds, 0xA2E0, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2E0], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_STR_OFF   0x6
#define ARG_STR_SEG   0x8
#define LOC_X         (-0x2)
#define LOC_Y         (-0x4)
#define BUF_WIDTH     0xA2E0
#define BUF_W         0xA2DE
#define BUF_H         0xA2E2
#define BUF_PTR       0xA2E8
#define FONT_INDEX    0xA2EC
#define FONT_FIELD_C  0xA2FA  /* ds:0xA2EE + 0xC; the lift encodes it as -0x5D06 */
#define FONT_STRIDE   0x92

/* Linear 0x10DBC. */
void render_text_buffer(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10DBC");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    stack_check(cpu, SEG_10AE);

    cpu->ax = 0xF5;
    push16(cpu, cpu->ax);
    push16(cpu, mem_read16(cpu, cpu->ds, BUF_H));
    push16(cpu, mem_read16(cpu, cpu->ds, BUF_W));
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, mem_read16(cpu, cpu->ds, BUF_PTR + 2));
    push16(cpu, mem_read16(cpu, cpu->ds, BUF_PTR));
    far_call(cpu, SEG_10AE, fn_0F7A8);
    pop_args(cpu, 0xE);

    set_bp16(cpu, LOC_X, 0x2);
    cpu->ax = mem_read16(cpu, cpu->ds, FONT_INDEX);
    cpu->dx = FONT_STRIDE;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FONT_FIELD_C));
    set_bp16(cpu, LOC_Y, cpu->ax);

    cpu->al = 0xF9;
    push16(cpu, cpu->ax);
    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, LOC_Y));
    push16(cpu, bp16(cpu, LOC_X));
    push16(cpu, bp16(cpu, ARG_STR_SEG));
    push16(cpu, bp16(cpu, ARG_STR_OFF));
    push16(cpu, SEG_10AE);                   /* push cs */
    near_call(cpu, fn_1101A);
    pop_args(cpu, 0xC);
    mem_write16(cpu, cpu->ds, BUF_WIDTH, cpu->ax);

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x10DBC: address shim for existing call sites. */
void fn_10DBC(CPU *cpu) { render_text_buffer(cpu); }

/*
 * push_font.c - cleaned body of fn_0DC3F (linear 0x0DC3F).
 *
 * Far, entry 0D88:03BF. One word argument: ss:[bp+6] font id. SI is saved.
 *
 * Saves the current font id and selects a new one:
 *   - SI = word ds:[0x3F62] (current font id);
 *   - if the stack depth word ds:[0x3F68] < 10 (signed), push SI onto the
 *     word stack at ds:0xA0CC[depth] and increment the depth;
 *   - fn_0DBF1(font id) selects the new font;
 *   - AX = SI, the previous font id.
 * Paired with pop_font (fn_0DC76). dgroup.h notes ds:[0x9AAB] as the font
 * id checkbox passes to fn_0DC3F.
 *
 * The lifted body runs past its retf into pop_font (fn_0DC76); that stays
 * only in the commented lifted copy.
 *
 * The name push_font is inferred from behavior. fn_0DC3F is a one-line
 * shim.
 *
 * src/recomp/fn_0DC3F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_FONT_ID    0x6    /* font id to select */
#define DG_CUR_FONT_ID 0x3F62 /* word: current font id (fn_0DBF1) */
#define DG_FONT_DEPTH  0x3F68 /* word: saved font stack depth */
#define DG_FONT_STACK  0xA0CC /* word[10]: saved font ids */
#define FONT_STACK_MAX 0xA


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0DC3F(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0DC3F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0DC3F_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0DC3F_00000F:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov si, word ds:[0x3F62] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 0xA); /* cmp word ds:[0x3F68], 0xA */
//     if (cc_ge(cpu)) goto L_fn_0DC3F_000028;  /* jge 0x0028 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F68)); /* mov bx, word ds:[0x3F68] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F34), (uint16_t)(cpu->si)); /* mov word ds:[bx+-0x5F34], si */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F68, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3F68] */
// L_fn_0DC3F_000028:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0DBF1(cpu);                           /* call 0xFFB2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0DC3F_000042;   /* ja 0x0042 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0DC3F_000042:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 0x0); /* cmp word ds:[0x3F68], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0DC3F_00005E;   /* je 0x005E */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F68, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3F68] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F68)); /* mov bx, word ds:[0x3F68] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F34))); /* push word ds:[bx+-0x5F34] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0DBF1(cpu);                           /* call 0xFFB2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0DC3F_00005E:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void push_font(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DC3F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_0D88);

    /* Save the current font id on the stack unless it is full */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, DG_CUR_FONT_ID)); /* mov si, word ds:[0x3F62] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_DEPTH), FONT_STACK_MAX); /* cmp word ds:[0x3F68], 0xA */
    if (!cc_ge(cpu)) {                       /* jge 0x0028 */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_FONT_DEPTH)); /* mov bx, word ds:[0x3F68] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1);  /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_FONT_STACK), (uint16_t)(cpu->si)); /* mov word ds:[bx+-0x5F34], si */
        mem_write16(cpu, cpu->ds, DG_FONT_DEPTH, inc16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_DEPTH))); /* inc word ds:[0x3F68] */
    }

    /* Select the new font and return the previous id */
    push16(cpu, bp16(cpu, ARG_FONT_ID)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_0D88, fn_0DBF1); /* push cs / call near 0xFFB2 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0DC3F(CPU *cpu) { push_font(cpu); }

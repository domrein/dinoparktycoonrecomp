/*
 * pop_font.c - cleaned body of fn_0DC76 (linear 0x0DC76).
 *
 * Far, entry 0D88:03F6. No arguments, no frame (no push bp).
 *
 * Restores the font saved by push_font (fn_0DC3F): if the stack depth
 * word ds:[0x3F68] != 0, decrement it and call fn_0DBF1 with the word
 * popped from the stack at ds:0xA0CC[depth]. An empty stack does nothing.
 *
 * The name pop_font is inferred from behavior. fn_0DC76 is a one-line
 * shim.
 *
 * src/recomp/fn_0DC76_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_FONT_DEPTH  0x3F68 /* word: saved font stack depth */
#define DG_FONT_STACK  0xA0CC /* word[10]: saved font ids */


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0DC76(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0DC76");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0DC76_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0DC76_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 0x0); /* cmp word ds:[0x3F68], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0DC76_000027;   /* je 0x0027 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F68, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3F68), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3F68] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F68)); /* mov bx, word ds:[0x3F68] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F34))); /* push word ds:[bx+-0x5F34] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0DBF1(cpu);                           /* call 0xFF7B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0DC76_000027:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void pop_font(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DC76");
    stack_check(cpu, SEG_0D88);

    /* Pop the saved font id, if any, and select it again */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_DEPTH), 0x0); /* cmp word ds:[0x3F68], 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x0027 */
        mem_write16(cpu, cpu->ds, DG_FONT_DEPTH, dec16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_DEPTH))); /* dec word ds:[0x3F68] */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_FONT_DEPTH)); /* mov bx, word ds:[0x3F68] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1);  /* shl bx, 0x1 */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_FONT_STACK))); /* push word ds:[bx+-0x5F34] */
        far_call(cpu, SEG_0D88, fn_0DBF1); /* push cs / call near 0xFF7B */
        pop_args(cpu, 0x2); /* add sp, 0x2 */
    }
    far_return(cpu);                         /* retf */
}

void fn_0DC76(CPU *cpu) { pop_font(cpu); }

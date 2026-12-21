/*
 * draw_text_control.c - cleaned body of fn_123D6 (linear 0x123D6).
 *
 * Far, entry 10AE:18F6. 9 word arguments at ss:[bp+0x6..0x16]:
 * (x, y, w, unused, text_off, text_seg, scroll_off, scroll_seg, cursor).
 * ss:[bp+0xC] is never read. The scroll far pointer addresses a word
 * holding the first visible character index; it is written (incremented)
 * by the first loop. DI = x. Locals: [bp-0x2] a pixel width, [bp-0x4]
 * fn_10F4A() (line size), [bp-0x6] fn_10F5E(), [bp-0x8] the result,
 * [bp-0xC..-0xA] far pointer to text + *scroll, [bp-0xE] flag.
 *
 * - [bp-0xE] = 0; if cursor == 0xFFFF: [bp-0xE] = 1 and cursor = 0.
 * - [bp-0x2] = fn_10F77(text + *scroll, cursor - *scroll); if
 *   far_strlen_or_zero(text) == cursor, [bp-0x2] += [bp-0x6].
 * - while [bp-0x2] >= w (signed): (*scroll)++, advance the text pointer,
 *   [bp-0x2] = fn_10F77(ptr, cursor - *scroll) + [bp-0x6].
 * - SI = cursor - *scroll; while [bp-0x2] < w (signed): if the byte at
 *   text[*scroll + SI] is 0 stop; SI++; [bp-0x2] = fn_10F77(ptr, SI) +
 *   [bp-0x6].
 * - four fn_10942 calls draw the border lines in colour 0xF9 around
 *   (x, y, w) and the line size; fill_rect_on_page(0, x, y, w,
 *   line size + 2, colour) with colour 0xF9 when [bp-0xE] else 0xF5.
 * - draw_text(ptr_off, ptr_seg, x + 1, y + 1, 0, colour, SI) (fn_11049)
 *   with colour 0xF5 when [bp-0xE] else 0xF9.
 * - [bp-0x8] = x + fn_10F77(ptr, cursor - *scroll) + 1.
 * Returns AX = [bp-0x8].
 *
 * Callers: text_control_handler (0x125DA, messages 0x32 and 0x3C, cursor
 * 0xFFFF and scroll = a zero local), text_edit (0x139AC, twice, scroll =
 * [bp-0xC] and cursor = SI), and the dispatch entry 0x123D6.
 *
 * The name draw_text_control is inferred from behavior (no symbols or
 * debug info). fn_123D6 is a one-line shim.
 *
 * src/recomp/fn_123D6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_123D6(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_123D6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_123D6_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_123D6_000016:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)), 0xFFFF); /* cmp word ss:[bp+0x16], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_123D6_00002B;  /* jne 0x002B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x1)); /* mov word ss:[bp+-0xE], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16), (uint16_t)(0x0)); /* mov word ss:[bp+0x16], 0x0 */
// L_fn_123D6_00002B:;
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xEB74 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F5E(cpu);                           /* call 0xEB88 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xEBA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* cmp ax, word ss:[bp+0x16] */
//     if (cc_ne(cpu)) goto L_fn_123D6_000070;  /* jne 0x0070 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax))); /* add word ss:[bp+-0x2], ax */
// L_fn_123D6_000070:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov dx, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx))); /* add dx, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
//     goto L_fn_123D6_0000A7;                  /* jmp 0x00A7 */
// L_fn_123D6_000084:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xEBA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_123D6_0000A7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
//     RECOMP_TICK(cpu);
//     if (cc_ge(cpu)) goto L_fn_123D6_000084;  /* jge 0x0084 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_123D6_0000E7;                  /* jmp 0x00E7 */
// L_fn_123D6_0000BC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov es, word ss:[bp+0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add bx, word ss:[bp+0xE] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_123D6_0000EF;   /* je 0x00EF */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xEBA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_123D6_0000E7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_123D6_0000BC;   /* jl 0x00BC */
// L_fn_123D6_0000EF:;
//     cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10942(cpu);                           /* call 0F0B:1892 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10942(cpu);                           /* call 0F0B:1892 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10942(cpu);                           /* call 0F0B:1892 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10942(cpu);                           /* call 0F0B:1892 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_123D6_000199;   /* je 0x0199 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     goto L_fn_123D6_00019B;                  /* jmp 0x019B */
// L_fn_123D6_000199:;
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
// L_fn_123D6_00019B:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_123D6_0001C0;   /* je 0x01C0 */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     goto L_fn_123D6_0001C2;                  /* jmp 0x01C2 */
// L_fn_123D6_0001C0:;
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
// L_fn_123D6_0001C2:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_11049(cpu);                           /* call 0xEC73 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xEBA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x123D6. */
void draw_text_control(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("draw_text_control");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xE); /* sub sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (bp16(cpu, 0x6)); /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_10AE);
    set_bp16(cpu, -0xE, 0x0); /* mov word ss:[bp+-0xE], 0x0 */
    flags_cmp16(cpu, bp16(cpu, 0x16), 0xFFFF); /* cmp word ss:[bp+0x16], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_123D6_00002B;  /* jne 0x002B */
    set_bp16(cpu, -0xE, 0x1); /* mov word ss:[bp+-0xE], 0x1 */
    set_bp16(cpu, 0x16, 0x0); /* mov word ss:[bp+0x16], 0x0 */
L_fn_123D6_00002B:;
    far_call(cpu, SEG_10AE, fn_10F4A);
    set_bp16(cpu, -0x4, cpu->ax); /* mov word ss:[bp+-0x4], ax */
    far_call(cpu, SEG_10AE, fn_10F5E);
    set_bp16(cpu, -0x6, cpu->ax); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _o = bp16(cpu, 0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    cpu->ax = (bp16(cpu, 0x16)); /* mov ax, word ss:[bp+0x16] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0xE)); /* mov ax, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
    push16(cpu, bp16(cpu, 0x10)); /* push word ss:[bp+0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_10F77);
    pop_args(cpu, 0x6);
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, bp16(cpu, 0x10)); /* push word ss:[bp+0x10] */
    push16(cpu, bp16(cpu, 0xE)); /* push word ss:[bp+0xE] */
    far_call(cpu, SEG_10AE, fn_05EE3);
    pop_args(cpu, 0x4);
    flags_cmp16(cpu, cpu->ax, bp16(cpu, 0x16)); /* cmp ax, word ss:[bp+0x16] */
    if (cc_ne(cpu)) goto L_fn_123D6_000070;  /* jne 0x0070 */
    cpu->ax = (uint16_t)(bp16(cpu, -0x6)); /* mov ax, word ss:[bp+-0x6] */
    set_bp16(cpu, -0x2, flags_add16(cpu, bp16(cpu, -0x2), cpu->ax)); /* add word ss:[bp+-0x2], ax */
L_fn_123D6_000070:;
    { uint16_t _o = bp16(cpu, 0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    cpu->ax = (bp16(cpu, 0x10)); /* mov ax, word ss:[bp+0x10] */
    cpu->dx = (bp16(cpu, 0xE)); /* mov dx, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx))); /* add dx, word es:[bx] */
    set_bp16(cpu, -0xA, cpu->ax); /* mov word ss:[bp+-0xA], ax */
    set_bp16(cpu, -0xC, cpu->dx); /* mov word ss:[bp+-0xC], dx */
    goto L_fn_123D6_0000A7;                  /* jmp 0x00A7 */
L_fn_123D6_000084:;
    { int _cf = cf(cpu); set_bp16(cpu, -0xC, flags_add16(cpu, bp16(cpu, -0xC), 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
    { uint16_t _o = bp16(cpu, 0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx] */
    cpu->ax = (bp16(cpu, 0x16)); /* mov ax, word ss:[bp+0x16] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, -0xA)); /* push word ss:[bp+-0xA] */
    push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
    far_call(cpu, SEG_10AE, fn_10F77);
    pop_args(cpu, 0x6);
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x6))); /* add ax, word ss:[bp+-0x6] */
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
L_fn_123D6_0000A7:;
    cpu->ax = (uint16_t)(bp16(cpu, -0x2)); /* mov ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, 0xA)); /* cmp ax, word ss:[bp+0xA] */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_123D6_000084;  /* jge 0x0084 */
    { uint16_t _o = bp16(cpu, 0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    cpu->ax = (bp16(cpu, 0x16)); /* mov ax, word ss:[bp+0x16] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
    cpu->si = cpu->ax;           /* mov si, ax */
    goto L_fn_123D6_0000E7;                  /* jmp 0x00E7 */
L_fn_123D6_0000BC:;
    { uint16_t _o = bp16(cpu, 0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->es = (bp16(cpu, 0x10)); /* mov es, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, bp16(cpu, 0xE))); /* add bx, word ss:[bp+0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_123D6_0000EF;   /* je 0x00EF */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, bp16(cpu, -0xA)); /* push word ss:[bp+-0xA] */
    push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
    far_call(cpu, SEG_10AE, fn_10F77);
    pop_args(cpu, 0x6);
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x6))); /* add ax, word ss:[bp+-0x6] */
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
L_fn_123D6_0000E7:;
    cpu->ax = (uint16_t)(bp16(cpu, -0x2)); /* mov ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, 0xA)); /* cmp ax, word ss:[bp+0xA] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_123D6_0000BC;   /* jl 0x00BC */
L_fn_123D6_0000EF:;
    cpu->ax = 0xF9;              /* mov ax, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, 0xA))); /* add ax, word ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_10942);
    pop_args(cpu, 0xC);
    cpu->ax = 0xF9;              /* mov ax, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x4))); /* add ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, 0xA))); /* add ax, word ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x4))); /* add ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_10942);
    pop_args(cpu, 0xC);
    cpu->ax = 0xF9;              /* mov ax, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x4))); /* add ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_10942);
    pop_args(cpu, 0xC);
    cpu->ax = 0xF9;              /* mov ax, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, -0x4))); /* add ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, 0xA))); /* add ax, word ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, 0xA))); /* add ax, word ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_10942);
    pop_args(cpu, 0xC);
    flags_cmp16(cpu, bp16(cpu, -0xE), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_e(cpu)) goto L_fn_123D6_000199;   /* je 0x0199 */
    cpu->al = 0xF9;               /* mov al, 0xF9 */
    goto L_fn_123D6_00019B;                  /* jmp 0x019B */
L_fn_123D6_000199:;
    cpu->al = 0xF5;               /* mov al, 0xF5 */
L_fn_123D6_00019B:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0xA)); /* push word ss:[bp+0xA] */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = 0x0;                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_0FA1E);
    pop_args(cpu, 0xC);
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, bp16(cpu, -0xE), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_e(cpu)) goto L_fn_123D6_0001C0;   /* je 0x01C0 */
    cpu->al = 0xF5;               /* mov al, 0xF5 */
    goto L_fn_123D6_0001C2;                  /* jmp 0x01C2 */
L_fn_123D6_0001C0:;
    cpu->al = 0xF9;               /* mov al, 0xF9 */
L_fn_123D6_0001C2:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (bp16(cpu, 0x8)); /* mov ax, word ss:[bp+0x8] */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, -0xA)); /* push word ss:[bp+-0xA] */
    push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
    far_call(cpu, SEG_10AE, fn_11049);
    pop_args(cpu, 0xE);
    { uint16_t _o = bp16(cpu, 0x12); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    cpu->ax = (bp16(cpu, 0x16)); /* mov ax, word ss:[bp+0x16] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, -0xA)); /* push word ss:[bp+-0xA] */
    push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
    far_call(cpu, SEG_10AE, fn_10F77);
    pop_args(cpu, 0x6);
    cpu->dx = cpu->di;           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    set_bp16(cpu, -0x8, cpu->dx); /* mov word ss:[bp+-0x8], dx */
    cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = pop16(cpu);        /* pop si */
    cpu->sp = cpu->bp;           /* mov sp, bp */
    cpu->bp = pop16(cpu);        /* pop bp */
    far_return(cpu);
}

/* 0x123D6: address shim for existing call sites. */
void fn_123D6(CPU *cpu) { draw_text_control(cpu); }

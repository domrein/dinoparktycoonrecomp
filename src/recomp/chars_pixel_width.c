/*
 * chars_pixel_width.c - cleaned body of fn_10F77 (linear 0x10F77).
 *
 * Far, entry 10AE:0497. Arguments: far pointer to a string at
 * ss:[bp+6]:[bp+8], count ss:[bp+0xA] (DI). SI and DI are saved.
 * Stack check.
 *
 * Returns in AX the pixel width of the first count characters:
 *   len = far_strlen(string)                   (fn_05EE3)
 *   if len < count (unsigned) or count == 0xFFFF: count = len
 *   SI = 0; repeat count times: SI += char_pixel_width(*p++) + 1
 *     (fn_10FFA, near); the string offset argument ss:[bp+6] is
 *     advanced in place.
 * string_pixel_width (fn_10FD9) calls it with 0xFFFF; wrap_text_lines
 * uses it to measure candidate line lengths.
 *
 * The name chars_pixel_width is inferred from behavior. fn_10F77 is a
 * one-line shim.
 *
 * src/recomp/fn_10F77_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_STR_OFF  0x6    /* far pointer to the string */
#define ARG_COUNT    0xA    /* character count, 0xFFFF = whole string */


// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10F77(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10F77");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10F77_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10F77_000013:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_b(cpu)) goto L_fn_10F77_00002C;   /* jb 0x002C */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_10F77_000055;  /* jne 0x0055 */
// L_fn_10F77_00002C:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_10F77_000055;                  /* jmp 0x0055 */
//     goto L_fn_10F77_000055;                  /* jmp 0x0055 */
// L_fn_10F77_000040:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FFA(cpu);                           /* call 0x0083 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
// L_fn_10F77_000055:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_10F77_000040;  /* jne 0x0040 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
void chars_pixel_width(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10F77");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_COUNT);          /* mov di, word ss:[bp+0xA] */
    stack_check(cpu, SEG_10AE);

    cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */

    /* If the count is past the end of the string, or 0xFFFF, use the length */
    push16(cpu, bp16(cpu, ARG_STR_OFF + 2)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_STR_OFF));     /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_10AE, fn_05EE3);       /* call 0000:5EE3 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_b(cpu) || (flags_cmp16(cpu, cpu->di, 0xFFFF), cc_e(cpu))) { /* jb 0x002C; cmp di, 0xFFFF; jne 0x0055 */
        push16(cpu, bp16(cpu, ARG_STR_OFF + 2)); /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_STR_OFF)); /* push word ss:[bp+0x6] */
        far_call(cpu, SEG_10AE, fn_05EE3);   /* call 0000:5EE3 */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
        cpu->di = (uint16_t)(cpu->ax);       /* mov di, ax */
    }

    /* Sum char_pixel_width(c) + 1 for each of the DI characters; the
     * string offset argument is advanced in place */
    for (;;) {
        cpu->ax = (uint16_t)(cpu->di);       /* mov ax, di */
        cpu->di = dec16(cpu, cpu->di);       /* dec di */
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
        RECOMP_TICK(cpu);
        if (cc_e(cpu)) break;                /* jne 0x0040 */
        { uint16_t _o = bp16(cpu, ARG_STR_OFF); uint16_t _s = bp16(cpu, ARG_STR_OFF + 2); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        set_bp16(cpu, ARG_STR_OFF, inc16(cpu, bp16(cpu, ARG_STR_OFF))); /* inc word ss:[bp+0x6] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
        push16(cpu, cpu->ax);                /* push ax */
        /* nop */                            /* nop */
        push16(cpu, SEG_10AE);               /* push cs */
        near_call(cpu, fn_10FFA);            /* call 0x0083 */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        cpu->ax = inc16(cpu, cpu->ax);       /* inc ax */
        cpu->si = flags_add16(cpu, cpu->si, cpu->ax); /* add si, ax */
    }

    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_10F77(CPU *cpu) { chars_pixel_width(cpu); }

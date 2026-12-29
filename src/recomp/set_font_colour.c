/*
 * set_font_colour (inferred) - linear 0x10D19 (10AE:0239).
 *
 * Far call. One word argument ss:[bp+0x6]: the colour. BP, SI, DI saved;
 * locals: [bp-0x2] previous colour, [bp-0x6]:[bp-0x4] font record pointer,
 * [bp-0xA]:[bp-0x8] glyph sheet cursor. Stack check. run_dialog calls it
 * as fn_10D19(0xF9) before drawing the dialog.
 *
 * Font record = far ds:[0xA2DA]:[0xA2DC] (current text font):
 *   +0x0/+0x2 handle, +0xA glyph sheet size (width * height),
 *   +0xE current colour word.
 *   if word +0xE == colour: return 0
 *   lock_handle fn_2F498(handle); cursor = DX:AX + 4 (past the sheet's
 *     width/height words)
 *   if colour == 0: colour = 1 (the argument word itself is incremented)
 *   [bp-0x2] = word +0xE; DI = word +0xA
 *   for SI = 0; SI < DI (unsigned); SI++, cursor offset++:
 *     if byte [cursor] != 0: byte [cursor] = colour (low byte)
 *   word +0xE = colour
 *   unlock_handle fn_2F5A7(handle)
 *   return [bp-0x2]
 *
 * The lift's early return and normal return each have their own epilogue;
 * here each path still runs exactly one.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_10D19(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10D19");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10D19_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10D19_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2DC)); /* mov ax, word ds:[0xA2DC] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2DA)); /* mov dx, word ds:[0xA2DA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
//     if (cc_ne(cpu)) goto L_fn_10D19_000034;  /* jne 0x0034 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_10D19_000034:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10D19_000058;  /* jne 0x0058 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
// L_fn_10D19_000058:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov di, word es:[bx+0xA] */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_10D19_00007D;                  /* jmp 0x007D */
// L_fn_10D19_00006A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_10D19_000079;   /* je 0x0079 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
// L_fn_10D19_000079:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
// L_fn_10D19_00007D:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_b(cpu)) goto L_fn_10D19_00006A;   /* jb 0x006A */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_COLOUR   0x6
#define LOC_OLD      (-0x2)
#define LOC_FONT     (-0x6)   /* far pointer to the font record */
#define LOC_CURSOR   (-0xA)   /* far pointer into the glyph sheet */
#define DG_TEXT_FONT 0xA2DA   /* far pointer: current font record */
#define FONT_HANDLE  0x0
#define FONT_SIZE    0xA
#define FONT_COLOUR  0xE

/* les bx, word ss:[bp+off] */
static void les_bp(CPU *cpu, int off)
{
    cpu->bx = bp16(cpu, off);
    cpu->es = bp16(cpu, off + 2);
}

static void epilogue(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* Linear 0x10D19. */
void set_font_colour(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10D19");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xA);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_10AE);

    cpu->ax = mem_read16(cpu, cpu->ds, DG_TEXT_FONT + 2);
    cpu->dx = mem_read16(cpu, cpu->ds, DG_TEXT_FONT);
    set_bp16(cpu, LOC_FONT + 2, cpu->ax);
    set_bp16(cpu, LOC_FONT, cpu->dx);
    les_bp(cpu, LOC_FONT);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_COLOUR));
    flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_COLOUR));
    if (cc_e(cpu)) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        epilogue(cpu);
        return;
    }

    les_bp(cpu, LOC_FONT);
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_HANDLE + 2)));
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_HANDLE)));
    far_call(cpu, SEG_10AE, fn_2F498);
    pop_args(cpu, 0x4);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x4);
    set_bp16(cpu, LOC_CURSOR + 2, cpu->dx);
    set_bp16(cpu, LOC_CURSOR, cpu->ax);
    flags_cmp16(cpu, bp16(cpu, ARG_COLOUR), 0x0);
    if (cc_e(cpu))
        set_bp16(cpu, ARG_COLOUR, inc16(cpu, bp16(cpu, ARG_COLOUR)));

    les_bp(cpu, LOC_FONT);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_COLOUR));
    set_bp16(cpu, LOC_OLD, cpu->ax);
    cpu->di = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_SIZE));
    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    for (;;) {
        flags_cmp16(cpu, cpu->si, cpu->di);
        RECOMP_TICK(cpu);
        if (!cc_b(cpu))
            break;
        les_bp(cpu, LOC_CURSOR);
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0);
        if (!cc_e(cpu)) {
            cpu->al = bp8(cpu, ARG_COLOUR);
            mem_write8(cpu, cpu->es, cpu->bx, cpu->al);
        }
        cpu->si = inc16(cpu, cpu->si);
        set_bp16(cpu, LOC_CURSOR, inc16(cpu, bp16(cpu, LOC_CURSOR)));
    }

    les_bp(cpu, LOC_FONT);
    cpu->ax = bp16(cpu, ARG_COLOUR);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_COLOUR), cpu->ax);
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_HANDLE + 2)));
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_HANDLE)));
    far_call(cpu, SEG_10AE, fn_2F5A7);
    pop_args(cpu, 0x4);
    cpu->ax = bp16(cpu, LOC_OLD);
    epilogue(cpu);
}

/* 0x10D19: address shim for existing call sites. */
void fn_10D19(CPU *cpu) { set_font_colour(cpu); }

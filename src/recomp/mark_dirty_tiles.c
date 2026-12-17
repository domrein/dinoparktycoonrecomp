/*
 * mark_dirty_tiles.c - cleaned body of fn_0C434 (linear 0x0C434).
 *
 * Far. Four words, last push is bp+6: x, y, width, height. Callers drop
 * them with add sp, 8. The rectangle is turned into a 16-pixel tile span
 * and each covered cell of a 40-by-13 map is set to 1.
 *
 * The end column is sar 4 of (x + width + 15), and the end row is sar 4
 * of (y + height + 15). Both are computed before the matching edge is
 * clamped. A signed edge <= 0 is written back as 0. The span is then
 * rejected, with nothing stored, when the clamped x is signed >= 0x280
 * or the clamped y is signed >= 0xC8. Those bounds, the 40-column cap,
 * and the 13-row cap are the image's. They are not widened.
 *
 * ds:[0x4292] selects the map. The byte is turned into a word the same
 * way the callers flip it: 1 when the byte is 0, otherwise 0. The word
 * times 0x208 (40 * 13) is added to the cell index. The store is the
 * image's `mov byte [bx+0x91DB], 1`, so the two maps sit at ds:0x91DB
 * and ds:0x93E3.
 *
 * The prologue compares ds:[DG_STACK_LIM] with SP and, when SP is not
 * above that word, calls fn_031FF. Callers hit the skip. On the taken
 * path the sentinel stays until `mov sp, bp`, and the pops read it.
 *
 * CS stays SEG_0B29. retf does not write cpu->cs. CL is 4 on every
 * return; CH is left alone.
 *
 * src/recomp/fn_0C434_test.c runs a verbatim lifted copy beside this body.
 *
 * The name mark_dirty_tiles is inferred from the stores of 1 into the
 * 40-by-13 maps and from the callers that pass a rectangle.
 * fn_0C434 stays as a one-line shim; the dispatch entry for 0x0C434 points
 * at mark_dirty_tiles.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C434(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C434");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C434_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C434_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF)); /* add ax, 0xF */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_le(cpu)) goto L_fn_0C434_00002E;  /* jle 0x002E */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     goto L_fn_0C434_000030;                  /* jmp 0x0030 */
// L_fn_0C434_00002E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_0C434_000030:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF)); /* add ax, 0xF */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_le(cpu)) goto L_fn_0C434_00004E;  /* jle 0x004E */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     goto L_fn_0C434_000050;                  /* jmp 0x0050 */
// L_fn_0C434_00004E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_0C434_000050:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x8], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x280); /* cmp word ss:[bp+0x6], 0x280 */
//     if (cc_ge(cpu)) goto L_fn_0C434_0000B4;  /* jge 0x00B4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0xC8); /* cmp word ss:[bp+0x8], 0xC8 */
//     if (cc_ge(cpu)) goto L_fn_0C434_0000B4;  /* jge 0x00B4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_0C434_0000AA;                  /* jmp 0x00AA */
// L_fn_0C434_000079:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_0C434_00009F;                  /* jmp 0x009F */
// L_fn_0C434_000084:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(0x208);             /* mov dx, 0x208 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x28);              /* mov dx, 0x28 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6E25), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x6E25], 0x1 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0C434_00009F:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp si, word ss:[bp+-0x2] */
//     if (cc_ge(cpu)) goto L_fn_0C434_0000A9;  /* jge 0x00A9 */
//     flags_cmp16(cpu, cpu->si, 0x28);         /* cmp si, 0x28 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0C434_000084;   /* jl 0x0084 */
// L_fn_0C434_0000A9:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0C434_0000AA:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp di, word ss:[bp+-0x4] */
//     if (cc_ge(cpu)) goto L_fn_0C434_0000B4;  /* jge 0x00B4 */
//     flags_cmp16(cpu, cpu->di, 0xD);          /* cmp di, 0xD */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0C434_000079;   /* jl 0x0079 */
// L_fn_0C434_0000B4:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* sar ax, cl. CL is 4 at every call site here. OF is cleared; CF is the
 * last bit shifted out; SZP come from the result. */
static void sar_ax_cl(CPU *cpu)
{
    int16_t v = (int16_t)cpu->ax;
    uint8_t c = (uint8_t)(cpu->cl & 0x1F);
    uint8_t s;
    int16_t r;
    int cfbit;

    if (c == 0)
        return;
    s = (c >= 16) ? 15 : c;
    r = (int16_t)(v >> s);
    cfbit = (c >= 16) ? (v < 0) : ((v >> (s - 1)) & 1);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (cfbit ? FLAG_CF : 0));
    flags_shift16(cpu, (uint16_t)r);
    cpu->ax = (uint16_t)r;
}

/* inc, then put the previous CF back. The following cmp replaces flags
 * on every path that returns, and the image still restores CF. */
static uint16_t inc16(CPU *cpu, uint16_t value)
{
    int carry = cf(cpu);
    value = flags_add16(cpu, value, 1);
    if (carry)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
    return value;
}

/* imul dx. CF|OF set when the product does not fit in int16. The products
 * in this function (0 or 1 times 0x208, and a row below 13 times 40) fit,
 * so DX comes back 0 and CF|OF are cleared. */
static void imul_dx(CPU *cpu)
{
    int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? (FLAG_CF | FLAG_OF) : 0));
}

/* 1 when ds:[0x4292] is 0, else 0. neg / sbb ax,ax / inc. */
static uint16_t map_word(CPU *cpu)
{
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);
    cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
    return inc16(cpu, cpu->ax);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* Signed <= 0 becomes 0, via xor ax, ax. A positive edge is reloaded.
 * The writeback is what a full memory compare sees in the argument slot. */
static void clamp_edge(CPU *cpu, uint16_t slot)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, slot), 0);
    if (cc_le(cpu)) {
        flags_logic16(cpu, 0);
        cpu->ax = 0;
    } else {
        cpu->ax = mem_read16(cpu, cpu->ss, slot);
    }
    mem_write16(cpu, cpu->ss, slot, cpu->ax);
}

void mark_dirty_tiles(CPU *cpu)
{
    uint16_t x_slot, y_slot;

    cpu->cs = SEG_0B29;
    RECOMP_ENTER("mark_dirty_tiles");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 6);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0B29);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    x_slot = (uint16_t)(cpu->bp + 6);
    y_slot = (uint16_t)(cpu->bp + 8);

    /* End column from the unclamped x. 0xF is one tile, minus the one
     * the shift drops. */
    cpu->ax = mem_read16(cpu, cpu->ss, x_slot);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
    cpu->ax = flags_add16(cpu, cpu->ax, 0xF);
    cpu->cl = 4;
    sar_ax_cl(cpu);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), cpu->ax);
    clamp_edge(cpu, x_slot);

    cpu->ax = mem_read16(cpu, cpu->ss, y_slot);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)));
    cpu->ax = flags_add16(cpu, cpu->ax, 0xF);
    cpu->cl = 4;
    sar_ax_cl(cpu);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), cpu->ax);
    clamp_edge(cpu, y_slot);

    /* Reject the whole rectangle. The y compare is skipped when x fails,
     * so the exit flags on that path are the x compare. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, x_slot), WORLD_W);
    if (!cc_ge(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ss, y_slot), SCREEN_H);
        if (!cc_ge(cpu)) {
            cpu->ax = map_word(cpu);
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 6), cpu->ax);

            cpu->ax = mem_read16(cpu, cpu->ss, y_slot);
            cpu->cl = 4;
            sar_ax_cl(cpu);
            cpu->di = cpu->ax;

            for (;;) {
                flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4)));
                if (cc_ge(cpu))
                    break;
                flags_cmp16(cpu, cpu->di, 0xD);
                RECOMP_TICK(cpu);
                if (!cc_l(cpu))
                    break;

                cpu->ax = mem_read16(cpu, cpu->ss, x_slot);
                cpu->cl = 4;
                sar_ax_cl(cpu);
                cpu->si = cpu->ax;

                for (;;) {
                    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2)));
                    if (cc_ge(cpu))
                        break;
                    flags_cmp16(cpu, cpu->si, 0x28);
                    RECOMP_TICK(cpu);
                    if (!cc_l(cpu))
                        break;

                    /* Map offset stays in the stack slot across the row imul.
                     * pop bx brings it back; the slot keeps the word. */
                    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 6));
                    cpu->dx = 0x208;
                    imul_dx(cpu);
                    push16(cpu, cpu->ax);
                    cpu->ax = cpu->di;
                    cpu->dx = 0x28;
                    imul_dx(cpu);
                    cpu->bx = pop16(cpu);
                    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
                    cpu->bx = flags_add16(cpu, cpu->bx, cpu->si);
                    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x91DB), 1);
                    cpu->si = inc16(cpu, cpu->si);
                }
                cpu->di = inc16(cpu, cpu->di);
            }
        }
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

/* 0x0C434: the address symbol, a one-line shim for the existing call sites. */
void fn_0C434(CPU *cpu) { mark_dirty_tiles(cpu); }

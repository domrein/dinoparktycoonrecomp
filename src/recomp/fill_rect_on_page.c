/*
 * fill_rect_on_page.c - cleaned body of fn_0FA1E (linear 0x0FA1E).
 *
 * Far, entry 0F0B:096E. 38 far call sites in 32 callers (recomp_008.c to
 * recomp_012.c); also a dispatch table entry, so the test compares
 * everything.
 *
 * Arguments ([bp+6] onward): page (byte), x, y, width, height, colour
 * (byte). Fills the rectangle on one of the game's drawing pages.
 *
 * Mode X path (ds:[0xA27E] != 0): the page byte picks a window number for
 * the hline driver:
 *   0 -> the current window byte ds:[0x4292]
 *   3 -> the other window: 1 if ds:[0x4292] == 0, else 0 (neg/sbb/inc)
 *   1 -> 1
 *   2 -> 2, with the plane stride switched to 0x280 (640) first through
 *        fn_0B099 (set_plane_stride) and back to 0x140 (320) afterwards
 *   other -> 2, stride untouched
 * then one far call through the driver slot ds:[0xA258] per row, for
 * rows y .. y + height - 1 (signed compare), with (window, x,
 * x + width - 1, row, colour). The caller drops 10 bytes each time.
 *
 * Linear path (ds:[0xA27E] == 0): the page byte picks a bitmap far
 * pointer: 0 -> 0:0 (the screen), 2 -> ds:[0xA0BF], other ->
 * ds:[0xA0C3]; then fn_0F7A8(pointer, x, y, width, height, colour) through
 * push cs / near call.
 *
 * A second copy of the epilogue after the first retf is unreachable (no
 * jump targets it) and is not repeated.
 *
 * Widescreen: page 2 is drawn with the stride set to 0x280 (the 640-wide
 * park buffer) and the stride is then forced back to 0x140 (320), not to
 * whatever it was before. Both constants are left unchanged; a wider
 * screen needs the restore value to follow the screen width.
 *
 * src/recomp/fn_0FA1E_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_0B099, fn_0F7A8 and the far slot stubbed and recorded.
 *
 * The name fill_rect_on_page is inferred from behavior. fn_0FA1E is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_0FA1E(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0FA1E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FA1E_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FA1E_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FA1E_000020;  /* jne 0x0020 */
//     goto L_fn_0FA1E_0000B7;                  /* jmp 0x00B7 */
// L_fn_0FA1E_000020:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FA1E_000030;  /* jne 0x0030 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     goto L_fn_0FA1E_000070;                  /* jmp 0x0070 */
// L_fn_0FA1E_000030:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp byte ss:[bp+0x6], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0FA1E_000045;  /* jne 0x0045 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     goto L_fn_0FA1E_000070;                  /* jmp 0x0070 */
// L_fn_0FA1E_000045:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp byte ss:[bp+0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0FA1E_000052;  /* jne 0x0052 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
//     goto L_fn_0FA1E_000070;                  /* jmp 0x0070 */
// L_fn_0FA1E_000052:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0FA1E_00006B;  /* jne 0x006B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x2)); /* mov word ss:[bp+-0x6], 0x2 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_0FA1E_000070;                  /* jmp 0x0070 */
// L_fn_0FA1E_00006B:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x2)); /* mov word ss:[bp+-0x6], 0x2 */
// L_fn_0FA1E_000070:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     goto L_fn_0FA1E_00008F;                  /* jmp 0x008F */
// L_fn_0FA1E_000075:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     { uint16_t _o=0xA258; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA258] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0FA1E_00008F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_0FA1E_000075;   /* jg 0x0075 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2); /* cmp byte ss:[bp+0x6], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0FA1E_00010C;  /* jne 0x010C */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FA1E_0000B7:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0FA1E_0000C7;   /* je 0x00C7 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_0FA1E_0000D3;   /* je 0x00D3 */
//     goto L_fn_0FA1E_0000E2;                  /* jmp 0x00E2 */
// L_fn_0FA1E_0000C7:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_0FA1E_0000EF;                  /* jmp 0x00EF */
// L_fn_0FA1E_0000D3:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C1)); /* mov ax, word ds:[0xA0C1] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov dx, word ds:[0xA0BF] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_0FA1E_0000EF;                  /* jmp 0x00EF */
// L_fn_0FA1E_0000E2:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C5)); /* mov ax, word ds:[0xA0C5] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C3)); /* mov dx, word ds:[0xA0C3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_0FA1E_0000EF:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0F7A8(cpu);                           /* call 0xFD8A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
// L_fn_0FA1E_00010C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static uint16_t arg(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static uint8_t arg8(CPU *cpu, int off) { return mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

static int page_is(CPU *cpu, uint8_t v)
{
    flags_cmp8(cpu, arg8(cpu, 6), v);
    return zf(cpu);
}

/* INC/DEC: ADD/SUB 1 with CF kept. */
static uint16_t step16(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void set_stride(CPU *cpu, uint16_t width)
{
    cpu->ax = width;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_0B099(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

enum { WINDOW = -0x6, PTR_SEG = -0x2, PTR_OFF = -0x4 };

void fill_rect_on_page(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fill_rect_on_page");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 6);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = arg(cpu, 8);                         /* x */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0F0B);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0);
    if (!zf(cpu)) {
        /* Mode X: pick the window, then one driver hline per row. */
        if (page_is(cpu, 0)) {
            cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
            cpu->ah = 0;
            set_local(cpu, WINDOW, cpu->ax);
        } else if (page_is(cpu, 3)) {
            cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
            cpu->ah = 0;
            cpu->ax = flags_sub16(cpu, 0, cpu->ax);              /* neg: CF = (ax != 0) */
            cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
            cpu->ax = step16(cpu, cpu->ax, 1);                  /* 1 if the byte was 0, else 0 */
            set_local(cpu, WINDOW, cpu->ax);
        } else if (page_is(cpu, 1)) {
            set_local(cpu, WINDOW, 1);
        } else if (page_is(cpu, 2)) {
            set_local(cpu, WINDOW, 2);
            set_stride(cpu, WORLD_STRIDE);                             /* 640-wide page */
        } else {
            set_local(cpu, WINDOW, 2);
        }

        for (cpu->si = arg(cpu, 0xA); ; cpu->si = step16(cpu, cpu->si, 1)) {
            cpu->ax = flags_add16(cpu, arg(cpu, 0xA), arg(cpu, 0xE));   /* y + height */
            flags_cmp16(cpu, cpu->ax, cpu->si);
            if (!cc_g(cpu))
                break;
            cpu->al = arg8(cpu, 0x10);                          /* colour */
            cpu->ah = 0;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->si);                               /* row */
            cpu->ax = flags_add16(cpu, cpu->di, arg(cpu, 0xC));
            cpu->ax = step16(cpu, cpu->ax, 0);                  /* x + width - 1 */
            push16(cpu, cpu->ax);
            push16(cpu, cpu->di);                               /* x */
            push16(cpu, arg(cpu, WINDOW));
            push16(cpu, SEG_0F0B);
            push16(cpu, 0xFFFF);
            dispatch_far(cpu, mem_read16(cpu, cpu->ds, 0xA25A), mem_read16(cpu, cpu->ds, 0xA258));
            cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
        }

        if (page_is(cpu, 2))
            set_stride(cpu, SCREEN_STRIDE);                             /* back to 320, not the old value */
    } else {
        /* Linear: pick the bitmap, then fn_0F7A8. */
        cpu->al = arg8(cpu, 6);
        cpu->ah = 0;
        flags_logic16(cpu, cpu->ax);
        if (cpu->ax == 0) {
            set_local(cpu, PTR_SEG, 0);                         /* 0:0 = the screen */
            set_local(cpu, PTR_OFF, 0);
        } else {
            flags_cmp16(cpu, cpu->ax, 2);
            if (zf(cpu)) {
                cpu->ax = mem_read16(cpu, cpu->ds, 0xA0C1);
                cpu->dx = mem_read16(cpu, cpu->ds, 0xA0BF);
            } else {
                cpu->ax = mem_read16(cpu, cpu->ds, 0xA0C5);
                cpu->dx = mem_read16(cpu, cpu->ds, 0xA0C3);
            }
            set_local(cpu, PTR_SEG, cpu->ax);
            set_local(cpu, PTR_OFF, cpu->dx);
        }
        cpu->al = arg8(cpu, 0x10);
        cpu->ah = 0;
        push16(cpu, cpu->ax);                                   /* colour */
        push16(cpu, arg(cpu, 0xE));                             /* height */
        push16(cpu, arg(cpu, 0xC));                             /* width */
        push16(cpu, arg(cpu, 0xA));                             /* y */
        push16(cpu, cpu->di);                                   /* x */
        push16(cpu, arg(cpu, PTR_SEG));
        push16(cpu, arg(cpu, PTR_OFF));
        push16(cpu, SEG_0F0B);                                  /* push cs */
        push16(cpu, 0xFFFF);
        fn_0F7A8(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 0xE);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0FA1E(CPU *cpu) { fill_rect_on_page(cpu); }

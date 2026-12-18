/*
 * open_item_screen.c - cleaned body of fn_24646 (linear 0x24646).
 *
 * Far. Entry 234B:1116 (linear 0x24646). Argument [bp+6] (DI): non-zero
 * skips the item panel (inferred). Names are inferred.
 *
 * 1. ds:[0x6870] = DG_SCROLL; DG_SCROLL = ds:[0x3C58] = 0x140 (the
 *    right-hand half of the 640-wide world). fn_0C1E1(); fn_24626() (push
 *    cs, near call); ds:[0x685E] = 1; fn_0BB0B().
 * 2. For i = 0..9 (16-byte rows at ds:0x5B04): fn_0B977(row +0, +2, +4,
 *    +6, 0x1388 + i, far row +0xA); then when ds:[0x438E + i * 0x14] is
 *    0xFFFE or the argument is non-zero, fn_0BA53(0x1388 + i, 0xFFFF,
 *    0xFFFF, 0).
 * 3. fn_1D591(). Argument 0: layout_bottom_icon_bar (fn_0BCB4)(4, 2,
 *    0xFFFF), fn_0BF31(2, 0), then fn_05BE8 (sprintf) formats fn_195ED(0xDF)
 *    with the far name ds:[ds:[0x68A5] * 0x1A + 0x453A] into [bp-0x32] and
 *    draw_page2_message_panel (fn_24DF9)(5, buffer) (push cs, near call).
 *    Argument non-zero: fn_0BCB4(2, 0xFFFF) (two words).
 * 4. fn_1A4A6(0xFFFF, 1).
 *
 * Exit: flags from add sp, 4 after fn_1A4A6; DI, SI, BP popped.
 *
 * Widescreen: 0x140 is the scroll position 320 (world 640 - screen 320),
 * named SCROLL_MAX_320.
 *
 * The name open_item_screen is inferred from behavior (no symbols or debug info).
 * fn_24646 is a one-line shim.
 *
 * src/recomp/fn_24646_test.c runs a verbatim lifted copy beside this body.
 */
#include "screen.h"
#include "gen/recomp_all.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
#endif

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_24646(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24646");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x32)); /* sub sp, 0x32 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24646_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24646_000016:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24626(cpu);                           /* call 0xFFE0 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_24646_0000A4;                  /* jmp 0x00A4 */
// L_fn_24646_00003D:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B10))); /* push word ds:[bx+0x5B10] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0E))); /* push word ds:[bx+0x5B0E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0A))); /* push word ds:[bx+0x5B0A] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B08))); /* push word ds:[bx+0x5B08] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B06))); /* push word ds:[bx+0x5B06] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B04))); /* push word ds:[bx+0x5B04] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_e(cpu)) goto L_fn_24646_00008D;   /* je 0x008D */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_e(cpu)) goto L_fn_24646_0000A3;   /* je 0x00A3 */
// L_fn_24646_00008D:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_24646_0000A3:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_24646_0000A4:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_24646_00003D;   /* jl 0x003D */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D591(cpu);                           /* call 1D0A:04F1 */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_24646_000115;  /* jne 0x0115 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
//     cpu->ax = (uint16_t)(0xDF);              /* mov ax, 0xDF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32)); /* lea ax, word ss:[bp+-0x32] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24DF9(cpu);                           /* call 0x07B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     goto L_fn_24646_000125;                  /* jmp 0x0125 */
// L_fn_24646_000115:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_24646_000125:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4A6(cpu);                           /* call 1984:0C66 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

/* Screen constant (step 3 routes it through screen.h). */
#define SCROLL_MAX_320 SCROLL_MAX   /* scroll 320 = world 640 - screen 320 (right half) */

#define BUTTON_ROWS 0x5B04     /* 16-byte button rows (inferred) */
#define BUTTON_ID0  0x1388     /* first button id (5000) */
#define MSG_ITEM_FMT 0xDF      /* format string for the panel text */
#define L_BUF 0x32             /* [bp-0x32] text buffer */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_234B);
    push16(cpu, 0xFFFF);
    fn(cpu);
}
static void drop(CPU *cpu, uint16_t n) { cpu->sp = flags_add16(cpu, cpu->sp, n); }

/* mov bx, si; shl bx, cl (cl = 4): button row offset */
static void row(CPU *cpu)
{
    cpu->bx = (uint16_t)(cpu->si << 4);
}

/* mov ax, imm; push ax */
static void push_ax(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

void open_item_screen(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("open_item_screen");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x32);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    stack_check(cpu, SEG_234B);

    cpu->ax = dsw(cpu, DG_SCROLL);
    mem_write16(cpu, cpu->ds, 0x6870, cpu->ax);          /* saved scroll */
#ifdef DINO_DYNAMIC_VGA
    vga_set_wide_screen(cpu, 0);
#endif
    cpu->ax = SCROLL_MAX_320;
    mem_write16(cpu, cpu->ds, DG_SCROLL, cpu->ax);
    mem_write16(cpu, cpu->ds, 0x3C58, cpu->ax);
    far_call(cpu, fn_0C1E1);
    far_call(cpu, fn_24626);                             /* push cs; near call */
    mem_write16(cpu, cpu->ds, 0x685E, 1);
    far_call(cpu, fn_0BB0B);

    for (cpu->si = 0; (int16_t)cpu->si < 10; cpu->si++) {
        RECOMP_TICK(cpu);
        cpu->cl = 4;
        row(cpu);
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + BUTTON_ROWS + 0xC)));
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + BUTTON_ROWS + 0xA)));
        cpu->ax = (uint16_t)(cpu->si + BUTTON_ID0);
        push16(cpu, cpu->ax);
        row(cpu);
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + BUTTON_ROWS + 0x6)));
        row(cpu);
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + BUTTON_ROWS + 0x4)));
        row(cpu);
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + BUTTON_ROWS + 0x2)));
        row(cpu);
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + BUTTON_ROWS)));
        far_call(cpu, fn_0B977);
        drop(cpu, 0xE);

        {
            int32_t p = (int32_t)(int16_t)cpu->si * 0x14;   /* imul: DX = high word */
            cpu->ax = (uint16_t)p;
            cpu->dx = (uint16_t)((uint32_t)p >> 16);
        }
        cpu->bx = cpu->ax;
        if (dsw(cpu, (uint16_t)(cpu->bx + 0x438E)) == 0xFFFE || cpu->di != 0) {
            push_ax(cpu, 0);
            push_ax(cpu, 0xFFFF);
            push16(cpu, cpu->ax);
            cpu->ax = (uint16_t)(cpu->si + BUTTON_ID0);
            push16(cpu, cpu->ax);
            far_call(cpu, fn_0BA53);
            drop(cpu, 8);
        }
    }

    far_call(cpu, fn_1D591);
    if (cpu->di == 0) {
        push_ax(cpu, 0xFFFF);
        push_ax(cpu, 2);
        push_ax(cpu, 4);
        far_call(cpu, fn_0BCB4);
        drop(cpu, 6);
        push_ax(cpu, 0);
        push_ax(cpu, 2);
        far_call(cpu, fn_0BF31);
        drop(cpu, 4);
        {
            int32_t p = (int32_t)(int16_t)dsw(cpu, 0x68A5) * 0x1A;
            cpu->ax = (uint16_t)p;
            cpu->dx = (uint16_t)((uint32_t)p >> 16);
        }
        cpu->bx = cpu->ax;
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + 0x453C)));
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + 0x453A)));
        push_ax(cpu, MSG_ITEM_FMT);
        far_call(cpu, fn_195ED);
        drop(cpu, 2);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - L_BUF);
        push16(cpu, cpu->ax);
        far_call(cpu, fn_05BE8);                         /* sprintf(buffer, fmt, name) */
        drop(cpu, 0xC);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - L_BUF);
        push16(cpu, cpu->ax);
        push_ax(cpu, 5);
        far_call(cpu, fn_24DF9);                         /* push cs; near call */
        drop(cpu, 6);
    } else {
        push_ax(cpu, 0xFFFF);
        push_ax(cpu, 2);
        far_call(cpu, fn_0BCB4);
        drop(cpu, 4);
    }

    push_ax(cpu, 1);
    push_ax(cpu, 0xFFFF);
    far_call(cpu, fn_1A4A6);
    drop(cpu, 4);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_24646(CPU *cpu) { open_item_screen(cpu); }

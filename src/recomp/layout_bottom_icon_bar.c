/*
 * layout_bottom_icon_bar.c - cleaned body of fn_0BCB4 (linear 0x0BCB4).
 *
 * Far. Entry 0B29:0A24 (linear 0x0BCB4). Variable arguments: a list of
 * words from [bp+6] ending with 0xFFFF.
 *
 * - [bp-6] = slot width = ds:[0x95F7] + 1.
 * - ds:[0x95F9] = bar y = 0xC8 - ds:[0x95F5] - 1 (200 minus the bar
 *   height minus one: the bar sits on the bottom screen row).
 * - [bp-8] = icon y: the bar y when ds:[0x95F3] is 0xFFFF, else the word
 *   at +2 of object record ds:[0x95F3] (records are 16 bytes at ds:0x95FD).
 * - ds:[0x95EB] = bar y - 3; fn_0B977(0, ds:[0x95EB], ds:[0x95F7],
 *   ds:[0x95EB] + ds:[0x95F5], 0xF, far ds:0x3DD7) (a panel; near call
 *   with cs pushed, 7 words popped by the caller).
 * - Each listed word w: fn_0BBF0(0, 0, w); the list is walked through
 *   the far pointer at [bp-4]/[bp-2] (ss:bp+8 onward), and the last word
 *   read (0xFFFF) is left in [bp+6].
 * - n = ds:[0x3C56] (+1 when byte ds:[0x3C68] != 0); x = 0xA0 -
 *   (n * slot) / 2 (IMUL, CWD, SUB, SAR: halves toward zero).
 * - byte ds:[0x3C68] != 0: ds:[0x95ED] = x - 1; fn_0BA53(0xF,
 *   DG_SCROLL + ds:[0x95ED], 0xFFFF, 0xFFFF); x += slot.
 * - For i = 0 .. ds:[0x3C56]-1 (signed): fn_0BA53(id at +8 of record
 *   ds:[0x95F3] + i, x + DG_SCROLL, icon y, 1); x += slot.
 * - ds:[0x3D11] = DG_SCROLL.
 *
 * Exit: AX = DG_SCROLL; flags from the last cmp di, ds:[0x3C56]; other
 * registers as the last callee or step left them.
 *
 * Widescreen: 0xC8 (screen height, SCREEN_H) puts the bar on the bottom
 * row; 0xA0 (screen center x, SCREEN_CENTER_X) centers it; DG_SCROLL
 * moves it into the scrolled 640-wide space. Unchanged.
 *
 * The name layout_bottom_icon_bar is inferred from behavior (no symbols or debug info).
 * fn_0BCB4 is a one-line shim.
 *
 * src/recomp/fn_0BCB4_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BCB4(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BCB4");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BCB4_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BCB4_000013:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95F5))); /* sub ax, word ds:[0x95F5] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0x95F9, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F9], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x95F3), 0xFFFF); /* cmp word ds:[0x95F3], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_0BCB4_000033;  /* jne 0x0033 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_0BCB4_000042;                  /* jmp 0x0042 */
// L_fn_0BCB4_000033:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov bx, word ds:[0x95F3] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6A01))); /* mov ax, word ds:[bx+-0x6A01] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
// L_fn_0BCB4_000042:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F9)); /* mov ax, word ds:[0x95F9] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
//     mem_write16(cpu, cpu->ds, 0x95EB, (uint16_t)(cpu->ax)); /* mov word ds:[0x95EB], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3DD7);            /* mov ax, 0x3DD7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95EB)); /* mov ax, word ds:[0x95EB] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95F5))); /* add ax, word ds:[0x95F5] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95F7)); /* push word ds:[0x95F7] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95EB)); /* push word ds:[0x95EB] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B977(cpu);                           /* call 0xFCC3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0x8)); /* lea ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_0BCB4_000095;                  /* jmp 0x0095 */
// L_fn_0BCB4_000079:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BBF0(cpu);                           /* call 0xFF3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2))); /* add word ss:[bp+-0x4], 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2))); /* mov ax, word es:[bx+-0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
// L_fn_0BCB4_000095:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0xFFFF); /* cmp word ss:[bp+0x6], 0xFFFF */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0BCB4_000079;  /* jne 0x0079 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C56)); /* mov ax, word ds:[0x3C56] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C68), 0x0); /* cmp byte ds:[0x3C68], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0BCB4_0000AB;   /* je 0x00AB */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
// L_fn_0BCB4_0000AB:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C68), 0x0); /* cmp byte ds:[0x3C68], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0BCB4_0000E5;   /* je 0x00E5 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0x95ED, (uint16_t)(cpu->ax)); /* mov word ds:[0x95ED], ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95ED))); /* add ax, word ds:[0x95ED] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BA53(cpu);                           /* call 0xFD9F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add si, word ss:[bp+-0x6] */
// L_fn_0BCB4_0000E5:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_0BCB4_000110;                  /* jmp 0x0110 */
// L_fn_0BCB4_0000E9:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov bx, word ds:[0x95F3] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* push word ds:[bx+-0x69FB] */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BA53(cpu);                           /* call 0xFD9F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add si, word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0BCB4_000110:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x3C56)); /* cmp di, word ds:[0x3C56] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0BCB4_0000E9;   /* jl 0x00E9 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D11], ax */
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

/* Screen height and horizontal center. Widescreen: unchanged. */
#define SCREEN_H        0xC8
#define SCREEN_CENTER_X 0xA0

static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }
static uint16_t dg(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void set_dg(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

/* Near call into this segment with cs pushed (the callee returns far). */
static void call_local(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_0B29);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

void layout_bottom_icon_bar(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("layout_bottom_icon_bar");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xA);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_0B29);

    cpu->si = 0;
    set_local(cpu, -6, (uint16_t)(dg(cpu, 0x95F7) + 1));        /* slot width */
    cpu->ax = (uint16_t)(SCREEN_H - dg(cpu, 0x95F5) - 1);        /* bar y */
    set_dg(cpu, 0x95F9, cpu->ax);
    if (dg(cpu, 0x95F3) == 0xFFFF) {
        set_local(cpu, -8, cpu->ax);
    } else {
        cpu->cl = 4;
        cpu->bx = (uint16_t)(dg(cpu, 0x95F3) << 4);
        cpu->ax = dg(cpu, (uint16_t)(cpu->bx + 0x95FF));          /* record +2 */
        set_local(cpu, -8, cpu->ax);
    }

    /* The panel behind the bar. */
    cpu->ax = (uint16_t)(dg(cpu, 0x95F9) - 3);
    set_dg(cpu, 0x95EB, cpu->ax);
    push16(cpu, cpu->ds);
    push16(cpu, 0x3DD7);
    push16(cpu, 0xF);
    cpu->ax = (uint16_t)(dg(cpu, 0x95EB) + dg(cpu, 0x95F5));
    push16(cpu, cpu->ax);
    push16(cpu, dg(cpu, 0x95F7));
    push16(cpu, dg(cpu, 0x95EB));
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    call_local(cpu, fn_0B977);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xE);

    /* Walk the 0xFFFF-terminated argument list. */
    cpu->ax = (uint16_t)(cpu->bp + 8);
    set_local(cpu, -2, cpu->ss);
    set_local(cpu, -4, cpu->ax);
    while (local(cpu, 6) != 0xFFFF) {
        push16(cpu, local(cpu, 6));
        cpu->ax = 0;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        call_local(cpu, fn_0BBF0);
        cpu->sp = flags_add16(cpu, cpu->sp, 6);
        set_local(cpu, -4, (uint16_t)(local(cpu, -4) + 2));
        cpu->bx = local(cpu, -4);
        cpu->es = local(cpu, -2);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx - 2));
        set_local(cpu, 6, cpu->ax);
        RECOMP_TICK(cpu);
    }

    /* Center n slots on x 160. */
    cpu->ax = dg(cpu, 0x3C56);
    set_local(cpu, -0xA, cpu->ax);
    if (mem_read8(cpu, cpu->ds, 0x3C68) != 0)
        set_local(cpu, -0xA, (uint16_t)(local(cpu, -0xA) + 1));
    {
        int32_t total = (int32_t)(int16_t)local(cpu, -0xA) * (int16_t)local(cpu, -6);
        int16_t low = (int16_t)total;
        cpu->ax = (uint16_t)(int16_t)((low - (low < 0 ? -1 : 0)) >> 1);   /* cwd; sub; sar */
        cpu->dx = (uint16_t)(SCREEN_CENTER_X - cpu->ax);
        cpu->si = cpu->dx;
    }
    if (mem_read8(cpu, cpu->ds, 0x3C68) != 0) {
        cpu->ax = (uint16_t)(cpu->si - 1);
        set_dg(cpu, 0x95ED, cpu->ax);
        cpu->ax = 0xFFFF;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SCROLL) + dg(cpu, 0x95ED));
        push16(cpu, cpu->ax);
        cpu->ax = 0xF;
        push16(cpu, cpu->ax);
        call_local(cpu, fn_0BA53);
        cpu->sp = flags_add16(cpu, cpu->sp, 8);
        cpu->si = (uint16_t)(cpu->si + local(cpu, -6));
    }

    /* One icon per slot. */
    cpu->di = 0;
    for (;;) {
        flags_cmp16(cpu, cpu->di, dg(cpu, 0x3C56));
        if (!cc_l(cpu))
            break;
        cpu->ax = 1;
        push16(cpu, cpu->ax);
        push16(cpu, local(cpu, -8));
        cpu->ax = (uint16_t)(cpu->si + mem_read16(cpu, cpu->ds, DG_SCROLL));
        push16(cpu, cpu->ax);
        cpu->bx = (uint16_t)(dg(cpu, 0x95F3) + cpu->di);
        cpu->cl = 4;
        cpu->bx = (uint16_t)(cpu->bx << 4);
        push16(cpu, dg(cpu, (uint16_t)(cpu->bx + 0x9605)));        /* record +8: id */
        call_local(cpu, fn_0BA53);
        cpu->sp = flags_add16(cpu, cpu->sp, 8);
        cpu->si = (uint16_t)(cpu->si + local(cpu, -6));
        cpu->di++;
        RECOMP_TICK(cpu);
    }

    cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL);
    set_dg(cpu, 0x3D11, cpu->ax);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0BCB4(CPU *cpu) { layout_bottom_icon_bar(cpu); }

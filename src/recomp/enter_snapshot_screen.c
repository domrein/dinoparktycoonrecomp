/*
 * enter_snapshot_screen.c - cleaned body of fn_23373 (linear 0x23373).
 *
 * Far, entry 202C:30B3, no frame, no arguments (SI saved). Callers: the
 * screen switches fn_0CCD7 and fn_0CDDB (case targets).
 *
 *   fn_1D0A0() (save_period_snapshot)
 *   preamble: fn_071EF(1, 0); fn_0C2C3(sel); fn_0C2C3(!sel); fn_0BB0B()
 *   handler far pointers at ds:0x97DF, 0x97E3, 0x97E7, 0x97EB, 0x97EF,
 *             0x97F3 = 13C5:4112, 202C:2728, 1B5D:0CD6, 202C:27AD, 202C:263B, 202C:26A4
 *   fn_0E7F5(ds:0x6561, 0L, 0, 1, 0)
 *   set_plane_stride(0x280)
 *   blit_rect_to_window(far ds:[0xA240], 0, 0, 0, 0, 0x140, 0xC8, 2)
 *   set_plane_stride(0x140); fn_0C2EF()
 *   ds:[0x633A] = 0; fn_04FB8(ds:0xB91C, ds:0x4384, 0xC8)
 *   ds:[0xBAF2 + i * 2] = (byte ds:[0xBFBA] != 0) for i = 0..7
 *   fn_0C596(); fn_0B73A(6, ds:[0x3F60] - 1); fn_08F75(); fn_0C5AC()
 *
 * The name enter_snapshot_screen is inferred from behavior (no symbols or debug info).
 * fn_23373 is a one-line shim.
 *
 * src/recomp/fn_23373_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_23373(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_23373");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23373_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23373_00000C:;
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x202C)); /* mov word ds:[0x97E5], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2728)); /* mov word ds:[0x97E3], 0x2728 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x202C)); /* mov word ds:[0x97ED], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x27AD)); /* mov word ds:[0x97EB], 0x27AD */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x202C)); /* mov word ds:[0x97F1], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x263B)); /* mov word ds:[0x97EF], 0x263B */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x202C)); /* mov word ds:[0x97F5], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x26A4)); /* mov word ds:[0x97F3], 0x26A4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6561);            /* mov ax, 0x6561 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E7F5(cpu);                           /* call 0D88:0F75 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FB30(cpu);                           /* call 0F0B:0A80 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     mem_write16(cpu, cpu->ds, 0x633A, (uint16_t)(0x0)); /* mov word ds:[0x633A], 0x0 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_23373_00011E;                  /* jmp 0x011E */
// L_fn_23373_000107:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23373_000113;   /* je 0x0113 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_23373_000115;                  /* jmp 0x0115 */
// L_fn_23373_000113:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_23373_000115:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x450E), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x450E], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_23373_00011E:;
//     flags_cmp16(cpu, cpu->si, 0x8);          /* cmp si, 0x8 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_23373_000107;   /* jl 0x0107 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* The screen-enter preamble shared with the other screen setups:
 * fn_071EF(1, 0), fn_0C2C3(byte ds:[0x4292]), fn_0C2C3(!byte ds:[0x4292]),
 * fn_0BB0B(). The ! is the lift's neg / sbb / inc (AH 0 first). */
static void enter_preamble(CPU *cpu)
{
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_071EF);
    pop_args(cpu, 0x4);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0C2C3);
    pop_args(cpu, 0x2);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);        /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax);                 /* 1 if the byte was 0, else 0 */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0C2C3);
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_202C, fn_0BB0B);
}

/* ds:0x97DF..0x97F6: five far pointers (offset, segment) of screen handlers. */
static void set_handlers(CPU *cpu, const uint16_t w[12])
{
    static const uint16_t at[12] = { 0x97E5, 0x97E3, 0x97E1, 0x97DF, 0x97E9, 0x97E7,
                                     0x97ED, 0x97EB, 0x97F1, 0x97EF, 0x97F5, 0x97F3 };
    for (int k = 0; k < 12; k++)
        mem_write16(cpu, cpu->ds, at[k], w[k]);
}

void enter_snapshot_screen(CPU *cpu)
{
    static const uint16_t handlers[12] = { 0x202C, 0x2728, 0x13C5, 0x4112, 0x1B5D, 0xCD6,
                                           0x202C, 0x27AD, 0x202C, 0x263B, 0x202C, 0x26A4 };
    cpu->cs = SEG_202C;
    RECOMP_ENTER("enter_snapshot_screen");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_202C);
    far_call(cpu, SEG_202C, fn_1D0A0);              /* save_period_snapshot */
    enter_preamble(cpu);
    set_handlers(cpu, handlers);

    cpu->ax = logic16(cpu, 0);                      /* fn_0E7F5(ds:0x6561, 0L, 0, 1, 0) */
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, 0);
    cpu->dx = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ds);
    cpu->ax = 0x6561;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0E7F5);
    pop_args(cpu, 0xE);

    cpu->ax = WORLD_W;                                 /* screen: WORLD_W 640 stride */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0B099);              /* set_plane_stride(640) */
    pop_args(cpu, 0x2);
    cpu->al = 0x2;                                  /* blit 320 x 200 from the offscreen buffer */
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_H;                                  /* screen: SCREEN_H 200, blit height */
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_W;                                 /* screen: SCREEN_W 320 (blit width / stride reset) */
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242));
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240));
    far_call(cpu, SEG_202C, fn_0FB30);              /* blit_rect_to_window */
    pop_args(cpu, 0x12);
    cpu->ax = SCREEN_W;                                 /* screen: SCREEN_W 320 (blit width / stride reset) */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0B099);              /* set_plane_stride(320) */
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_202C, fn_0C2EF);

    mem_write16(cpu, cpu->ds, 0x633A, 0x0);
    cpu->ax = 0xC8;                                  /* screen: byte count for fn_04FB8 (see fn_1DD42), not SCREEN_H */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x4384;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0xB91C;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_04FB8);
    pop_args(cpu, 0xA);

    cpu->si = logic16(cpu, 0);                      /* 8 flags at ds:0xBAF2 */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x8);
        if (!cc_l(cpu))
            break;
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0);
        if (!cc_e(cpu))
            cpu->ax = 0x1;
        else
            cpu->ax = logic16(cpu, 0);
        cpu->bx = cpu->si;
        cpu->bx = shl16(cpu, cpu->bx, 0x1);
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBAF2), cpu->ax);
        cpu->si = inc16(cpu, cpu->si);
    }

    far_call(cpu, SEG_202C, fn_0C596);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x6;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0B73A);
    pop_args(cpu, 0x4);
    far_call(cpu, SEG_202C, fn_08F75);
    far_call(cpu, SEG_202C, fn_0C5AC);
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_23373(CPU *cpu) { enter_snapshot_screen(cpu); }

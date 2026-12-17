/*
 * enter_text_screen.c - cleaned body of fn_26544 (linear 0x26544).
 *
 * Far, entry 2619:03B4, no arguments. One caller: recomp_012.c:4997
 * (call 2619:03B4). Local [bp-2] keeps ds:[0x3C5E], stored to ds:[0x3C5C]
 * at the end.
 *
 *   window record ds:0xBE46: +0 far ds:0x6AB3, +6 1, +8 0x78, +0xA 0xA5,
 *     +0xC 0, +0xE 0x9B, +0x10 9, +0x12 0 (written in the lift's order);
 *     +4 = 0x27 after fn_0E7F5
 *   fn_0BB0B(); fn_0E7F5(ds:0x6AB3, 0L, 0, 1, 0)
 *   blit_rect_to_window(far ds:[0xA240], 0, 0, 0, 0, 0x140, 0xC8, 2)
 *   fn_0D885(ds:0x6ABE); fn_0F5C8(); fn_071EF(1, 0);
 *   fn_0C2C3(sel); fn_0C2C3(sel == 0)    (sel = byte ds:[0x4292])
 *   fn_10224(9, 2, 0xA, 8, 0)
 *   y = 8 + byte[far ds:[0x97F9] + 0xE3] + 0xA; fn_26C68(5, y, ds:0x69A6)
 *   fn_262B0(); layout_bottom_icon_bar(6, 2, 7, -1)
 *   handlers at ds:0x97DF: 1B5D:0C0C, 2619:0100, 1B5D:0CD6, 2619:0030,
 *     2619:0007, 2619:0189
 *   fn_0C2EF(); DG_SCROLL = 0; fn_0B73A(0xB, ds:[0x3F60] - 1); fn_08F75();
 *   fn_0E659(ds:[0x3F60] - 1)
 *
 * The lifted function also holds a small routine after its retf (sets
 * ds:[0xA8B8] = 1, returns 0); it cannot run from this entry, so the cleaned
 * body ends at the retf.
 *
 * The name enter_text_screen is inferred from behavior (no symbols or debug info).
 * fn_26544 is a one-line shim.
 *
 * src/recomp/fn_26544_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_26544(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_26544");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26544_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26544_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(0x9B)); /* mov word ds:[0xBE54], 0x9B */
//     mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x0)); /* mov word ds:[0xBE52], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBE50, (uint16_t)(0xA5)); /* mov word ds:[0xBE50], 0xA5 */
//     mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(0x78)); /* mov word ds:[0xBE4E], 0x78 */
//     mem_write16(cpu, cpu->ds, 0xBE4C, (uint16_t)(0x1)); /* mov word ds:[0xBE4C], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x9)); /* mov word ds:[0xBE56], 0x9 */
//     mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
//     mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6AB3)); /* mov word ds:[0xBE46], 0x6AB3 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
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
//     cpu->ax = (uint16_t)(0x6AB3);            /* mov ax, 0x6AB3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E7F5(cpu);                           /* call 0D88:0F75 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ds, 0xBE4A, (uint16_t)(0x27)); /* mov word ds:[0xBE4A], 0x27 */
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
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FB30(cpu);                           /* call 0F0B:0A80 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6ABE);            /* mov ax, 0x6ABE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->si = (uint16_t)(0x8);               /* mov si, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE3))); /* mov al, byte es:[bx+0xE3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x69A6);            /* mov ax, 0x69A6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_26C68(cpu);                           /* call 0x0724 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_262B0(cpu);                           /* call 0xFD6C */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2619)); /* mov word ds:[0x97E5], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x100)); /* mov word ds:[0x97E3], 0x100 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2619)); /* mov word ds:[0x97ED], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x30)); /* mov word ds:[0x97EB], 0x30 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2619)); /* mov word ds:[0x97F1], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x7)); /* mov word ds:[0x97EF], 0x7 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26544_0001BA;   /* ja 0x01BA */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26544_0001BA:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* ds:0x97DF..0x97F6: five far pointers (offset, segment) of screen handlers. */
static void set_handlers(CPU *cpu, const uint16_t w[12])
{
    static const uint16_t at[12] = { 0x97E5, 0x97E3, 0x97E1, 0x97DF, 0x97E9, 0x97E7,
                                     0x97ED, 0x97EB, 0x97F1, 0x97EF, 0x97F5, 0x97F3 };
    for (int k = 0; k < 12; k++)
        mem_write16(cpu, cpu->ds, at[k], w[k]);
}

void enter_text_screen(CPU *cpu)
{
    static const uint16_t handlers[12] = { 0x2619, 0x100, 0x1B5D, 0xC0C, 0x1B5D, 0xCD6,
                                           0x2619, 0x30, 0x2619, 0x7, 0x2619, 0x189 };
    cpu->cs = SEG_2619;
    RECOMP_ENTER("enter_text_screen");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_2619);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3C5E);
    set_bp16(cpu, -0x2, cpu->ax);

    mem_write16(cpu, cpu->ds, 0xBE58, 0x0);         /* text window record */
    mem_write16(cpu, cpu->ds, 0xBE54, 0x9B);
    mem_write16(cpu, cpu->ds, 0xBE52, 0x0);
    mem_write16(cpu, cpu->ds, 0xBE50, 0xA5);
    mem_write16(cpu, cpu->ds, 0xBE4E, 0x78);
    mem_write16(cpu, cpu->ds, 0xBE4C, 0x1);
    mem_write16(cpu, cpu->ds, 0xBE56, 0x9);
    mem_write16(cpu, cpu->ds, 0xBE48, cpu->ds);
    mem_write16(cpu, cpu->ds, 0xBE46, 0x6AB3);
    far_call(cpu, SEG_2619, fn_0BB0B);

    cpu->ax = logic16(cpu, 0);                      /* fn_0E7F5(ds:0x6AB3, 0L, 0, 1, 0) */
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
    cpu->ax = 0x6AB3;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0E7F5);
    pop_args(cpu, 0xE);
    mem_write16(cpu, cpu->ds, 0xBE4A, 0x27);

    cpu->al = 0x2;                                  /* blit the offscreen picture */
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_H;                                 /* screen: SCREEN_H 200, blit height */
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_W;                                /* screen: SCREEN_W 320, blit width */
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242));
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240));
    far_call(cpu, SEG_2619, fn_0FB30);              /* blit_rect_to_window */
    pop_args(cpu, 0x12);
    push16(cpu, cpu->ds);
    cpu->ax = 0x6ABE;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0D885);
    pop_args(cpu, 0x4);
    far_call(cpu, SEG_2619, fn_0F5C8);

    cpu->al = 0x0;                                  /* fn_071EF(1, 0) */
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_071EF);
    pop_args(cpu, 0x4);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0C2C3);
    pop_args(cpu, 0x2);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0x0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);         /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax);                  /* 1 if the byte was 0, else 0 */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0C2C3);
    pop_args(cpu, 0x2);

    cpu->si = 0x8;                                  /* picture 9 at (0xA, 8) */
    cpu->ax = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->si);
    cpu->ax = 0xA;
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    cpu->ax = 0x9;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_10224);
    pop_args(cpu, 0xA);
    cpu->bx = mem_read16(cpu, cpu->ds, 0x97F9);     /* y += picture height + 10 */
    cpu->es = mem_read16(cpu, cpu->ds, 0x97FB);
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE3));
    cpu->ah = 0x0;
    cpu->ax = flags_add16(cpu, cpu->ax, 0xA);
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
    push16(cpu, cpu->ds);                           /* fn_26C68(5, y, ds:0x69A6) */
    cpu->ax = 0x69A6;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->si);
    cpu->ax = 0x5;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_26C68);              /* push cs / call near */
    pop_args(cpu, 0x8);
    far_call(cpu, SEG_2619, fn_262B0);              /* push cs / call near */

    cpu->ax = 0xFFFF;                               /* layout_bottom_icon_bar(6, 2, 7, -1) */
    push16(cpu, cpu->ax);
    cpu->ax = 0x7;
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    cpu->ax = 0x6;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0BCB4);
    pop_args(cpu, 0x8);
    set_handlers(cpu, handlers);
    far_call(cpu, SEG_2619, fn_0C2EF);
    mem_write16(cpu, cpu->ds, 0x3DEE, 0x0);         /* screen: DG_SCROLL = 0, left edge of the scroll range (max 0x140) */
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0xB;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0B73A);
    pop_args(cpu, 0x4);
    far_call(cpu, SEG_2619, fn_08F75);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x3F60);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0E659);
    pop_args(cpu, 0x2);
    cpu->ax = bp16(cpu, -0x2);
    mem_write16(cpu, cpu->ds, 0x3C5C, cpu->ax);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_26544(CPU *cpu) { enter_text_screen(cpu); }

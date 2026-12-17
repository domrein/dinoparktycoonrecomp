/*
 * start_picture_screen.c - cleaned body of fn_26398 (linear 0x26398).
 *
 * Far, no arguments. SI saved, one frame word (ss:[bp-2]) keeps ds:[0x3C5E],
 * which is copied to ds:[0x3C5C] on exit. Returns AX = 0.
 *
 * Picture request block (written in image order): ds:[0xBE58] = 0,
 * [0xBE54] = 0x96, [0xBE52] = 0, [0xBE50] = 0xA0, [0xBE4E] = 0xAF,
 * [0xBE4C] = 1, [0xBE56] = 3, [0xBE46] = ds:0x6A3F (far).
 * fn_0BB0B; fn_0E7F5(ds:0x6A3F, 0:0, 0, 1, 0) (load_picture);
 * ds:[0xBE4A] = 0x27;
 * fn_0FB30(ds:[0xA240] far, 0, 0, 0, 0, 0x140, 0xC8, 2) - full 320 x 200
 * copy into window 2 (blit_rect_to_window); fn_0D885(ds:0x6A49);
 * fn_0F5C8; fn_071EF(1, 0); fn_0C2C3(ds:[0x4292]); fn_0C2C3(!ds:[0x4292]);
 * fn_10224(9, 2, 0xA, 8, 0); si = 8 + font[0xE3] + 0x1E;
 * fn_26C68(0xA, si, ds:0x6996) (push cs / near); fn_262B0 (push cs / near);
 * fn_0BCB4(6, 2, 7, -1); draw slots ds:[0x97DF..0x97F5]; fn_0C2EF;
 * DG_SCROLL = 0; fn_0B73A(0xB, ds:[0x3F60] - 1); fn_0E659(ds:[0x3F60] - 1).
 *
 * The name start_picture_screen is inferred from behavior (no symbols or debug info).
 * fn_26398 is a one-line shim.
 *
 * src/recomp/fn_26398_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_26398(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_26398");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26398_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26398_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(0x96)); /* mov word ds:[0xBE54], 0x96 */
//     mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x0)); /* mov word ds:[0xBE52], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBE50, (uint16_t)(0xA0)); /* mov word ds:[0xBE50], 0xA0 */
//     mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(0xAF)); /* mov word ds:[0xBE4E], 0xAF */
//     mem_write16(cpu, cpu->ds, 0xBE4C, (uint16_t)(0x1)); /* mov word ds:[0xBE4C], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x3)); /* mov word ds:[0xBE56], 0x3 */
//     mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
//     mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6A3F)); /* mov word ds:[0xBE46], 0x6A3F */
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
//     cpu->ax = (uint16_t)(0x6A3F);            /* mov ax, 0x6A3F */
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
//     cpu->ax = (uint16_t)(0x6A49);            /* mov ax, 0x6A49 */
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
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1E)); /* add ax, 0x1E */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6996);            /* mov ax, 0x6996 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_26C68(cpu);                           /* call 0x08D0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_262B0(cpu);                           /* call 0xFF18 */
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
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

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

#define SCREEN_W_320   SCREEN_W /* 320: screen width (full-screen blit width) */
#define SCREEN_H_200   SCREEN_H /* 200: screen height (full-screen blit height) */
#define REQ_X_A0       0xA0    /* 160: request-block word ds:[0xBE50]; equals the
                                  centering x (320 / 2) but its use is not traced */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void dsput(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_2619);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void xor_ax(CPU *cpu) { cpu->ax = 0; flags_logic16(cpu, 0); }
static void push_imm(CPU *cpu, uint16_t v) { cpu->ax = v; push16(cpu, cpu->ax); }

static void set_slot(CPU *cpu, uint16_t slot, uint16_t seg, uint16_t off)
{
    dsput(cpu, (uint16_t)(slot + 2), seg);
    dsput(cpu, slot, off);
}

void start_picture_screen(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("start_picture_screen");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2);    /* saved_3C5E */
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_2619);

    cpu->ax = dsw(cpu, 0x3C5E);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), cpu->ax);

    /* Picture request block. */
    dsput(cpu, 0xBE58, 0);
    dsput(cpu, 0xBE54, 0x96);
    dsput(cpu, 0xBE52, 0);
    dsput(cpu, 0xBE50, REQ_X_A0);
    dsput(cpu, 0xBE4E, 0xAF);
    dsput(cpu, 0xBE4C, 1);
    dsput(cpu, 0xBE56, 3);
    dsput(cpu, 0xBE48, cpu->ds);
    dsput(cpu, 0xBE46, 0x6A3F);
    far_call(cpu, fn_0BB0B, 0);

    /* load_picture(ds:0x6A3F, 0:0, 0, 1, 0) */
    xor_ax(cpu);
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    xor_ax(cpu);
    cpu->dx = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ds);
    push_imm(cpu, 0x6A3F);
    far_call(cpu, fn_0E7F5, 0xE);
    dsput(cpu, 0xBE4A, 0x27);

    /* blit_rect_to_window(ds:[0xA240], 0, 0, 0, 0, 320, 200, 2) */
    cpu->al = 0x2;
    push16(cpu, cpu->ax);
    push_imm(cpu, SCREEN_H_200);
    push_imm(cpu, SCREEN_W_320);
    xor_ax(cpu);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, dsw(cpu, 0xA242));
    push16(cpu, dsw(cpu, 0xA240));
    far_call(cpu, fn_0FB30, 0x12);

    push16(cpu, cpu->ds);
    push_imm(cpu, 0x6A49);
    far_call(cpu, fn_0D885, 4);
    far_call(cpu, fn_0F5C8, 0);

    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_071EF, 4);

    cpu->ax = mem_read8(cpu, cpu->ds, 0x4292);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C2C3, 2);
    /* !ds:[0x4292] via neg / sbb / inc, flags as the image */
    cpu->ax = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);
    cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
    cpu->ax = inc16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C2C3, 2);

    /* fn_10224(9, 2, 0xA, 8, 0) */
    cpu->si = 0x8;
    xor_ax(cpu);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->si);
    push_imm(cpu, 0xA);
    push_imm(cpu, 0x2);
    push_imm(cpu, 0x9);
    far_call(cpu, fn_10224, 0xA);

    /* si = 8 + font byte 0xE3 + 0x1E */
    cpu->bx = dsw(cpu, DG_FONT);
    cpu->es = dsw(cpu, (uint16_t)(DG_FONT + 2));
    cpu->ax = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE3));
    cpu->ax = flags_add16(cpu, cpu->ax, 0x1E);
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);

    push16(cpu, cpu->ds);
    push_imm(cpu, 0x6996);
    push16(cpu, cpu->si);
    push_imm(cpu, 0xA);
    push16(cpu, SEG_2619);                       /* push cs / call near */
    push16(cpu, 0xFFFF);
    fn_26C68(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x8);
    push16(cpu, SEG_2619);                       /* push cs / call near */
    push16(cpu, 0xFFFF);
    fn_262B0(cpu);

    push_imm(cpu, 0xFFFF);
    push_imm(cpu, 0x7);
    push_imm(cpu, 0x2);
    push_imm(cpu, 0x6);
    far_call(cpu, fn_0BCB4, 0x8);

    /* Draw slots (image write order: segment word, then offset word). */
    set_slot(cpu, 0x97E3, 0x2619, 0x0100);
    set_slot(cpu, 0x97DF, 0x1B5D, 0x0C0C);
    set_slot(cpu, 0x97E7, 0x1B5D, 0x0CD6);
    set_slot(cpu, 0x97EB, 0x2619, 0x0030);
    set_slot(cpu, 0x97EF, 0x2619, 0x0007);
    set_slot(cpu, 0x97F3, 0x2619, 0x0189);
    far_call(cpu, fn_0C2EF, 0);

    dsput(cpu, DG_SCROLL, 0);                    /* scroll x = 0 */
    cpu->ax = dec16(cpu, dsw(cpu, 0x3F60));
    push16(cpu, cpu->ax);
    push_imm(cpu, 0xB);
    far_call(cpu, fn_0B73A, 4);
    cpu->ax = dec16(cpu, dsw(cpu, 0x3F60));
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0E659, 2);

    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2));
    dsput(cpu, 0x3C5C, cpu->ax);
    xor_ax(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_26398(CPU *cpu) { start_picture_screen(cpu); }

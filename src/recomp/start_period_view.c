/*
 * start_period_view.c - cleaned body of fn_1E2C1 (linear 0x1E2C1).
 *
 * Far, entry 1D0A:1221, no arguments, no frame. Far calls from
 * recomp_007.c:1524 and :1747 (fn_0CCD7, fn_0CDDB, the same two callers
 * as start_park_view) and the dispatch table; the test compares
 * everything.
 *
 * The sibling of start_park_view for view 2 with ds:[0x3C62] = 1:
 *   ds:[0x3C69] = 2, ds:[0x3C62] = 1, ds:[0x685E] = 0
 *   save_period_snapshot (fn_1D0A0); ds:[0xBA8A] = fn_0D885(ds:0x5FFD)
 *   fn_071EF(AL=1, AL=0); fn_0C2C3(map); fn_0C2C3(!map)
 *   set_plane_stride(WORLD_W)            (640-wide pages)
 *   fn_0F033(ds:0x6009, 0, 1); fn_0F033(ds:0x6016, 0, 0)
 *   fn_1D11F(); fn_0C2EF(); fn_0BB0B()
 *   set_plane_stride(SCREEN_W)
 *   six far callbacks at ds:0x97DF..0x97F5
 *   fn_08F75()
 *   if ds:[0xBA96] == -1: DG_SCROLL = 0; fn_1D746();
 *        ds:[0xBA98] = fn_08DB7(ds:0x6022); ds:[0xBA9C] = fn_08DB7(ds:0x602B)
 *   else: DG_SCROLL = ds:[0x3C58] = SCROLL_MAX; ds:[0x685E] = 1; fn_0C1E1()
 *   ds:[0xBAA0] = fn_08DB7(ds:0x6038)
 *   fn_0B73A(2, ds:[0x3F60] - 1); fn_08F75(); fn_0E659(ds:[0x3F60] - 1)
 *
 * Widescreen: the 640 stride (WORLD_W), the 320 stride (SCREEN_W) and the
 * scroll set to 0x140 (SCROLL_MAX = 640 - 320, the right end) are named
 * below, values unchanged.
 *
 * src/recomp/fn_1E2C1_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed.
 *
 * The name start_period_view is inferred from behavior (it starts with
 * save_period_snapshot; what the view shows is not known). fn_1E2C1 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1E2C1(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E2C1");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E2C1_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E2C1_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D0A0(cpu);                           /* call 0xEDDF */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5FFD);            /* mov ax, 0x5FFD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA8A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA8A], ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6009);            /* mov ax, 0x6009 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6016);            /* mov ax, 0x6016 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D11F(cpu);                           /* call 0xEE5E */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97E5], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xB45)); /* mov word ds:[0x97E3], 0xB45 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x1D0A)); /* mov word ds:[0x97ED], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xF53)); /* mov word ds:[0x97EB], 0xF53 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F1], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xD85)); /* mov word ds:[0x97EF], 0xD85 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F5], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x5B6)); /* mov word ds:[0x97F3], 0x5B6 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1E2C1_000133;  /* jne 0x0133 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D746(cpu);                           /* call 0xF485 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6022);            /* mov ax, 0x6022 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x602B);            /* mov ax, 0x602B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     goto L_fn_1E2C1_000147;                  /* jmp 0x0147 */
// L_fn_1E2C1_000133:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
// L_fn_1E2C1_000147:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6038);            /* mov ax, 0x6038 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
//     mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    WORLD_W    = 0x280, /* world width 640: double-width stride (step 3: screen.h) */
    SCREEN_W   = 0x140, /* screen width 320: stride (step 3: screen.h) */
    SCROLL_MAX = 0x140, /* 320 = WORLD_W - SCREEN_W: scroll right end (step 3: screen.h) */

    VIEW_MODE = 0x3C69, FLAG_3C62 = 0x3C62, FLAG_685E = 0x685E,
    SCROLL_MIRROR = 0x3C58, DIRTY_MAP = 0x4292, LEVEL = 0x3F60,
    RES_5FFD = 0x5FFD, SCREEN_A = 0x6009, SCREEN_B = 0x6016,
    RES_6022 = 0x6022, RES_602B = 0x602B, RES_6038 = 0x6038,
    VAL_BA8A = 0xBA8A, SNAP_BA96 = 0xBA96,
    H_BA98 = 0xBA98, H_BA9C = 0xBA9C, H_BAA0 = 0xBAA0,
    CB0 = 0x97DF, CB1 = 0x97E3, CB2 = 0x97E7, CB3 = 0x97EB, CB4 = 0x97EF, CB5 = 0x97F3,
    STACK_LIMIT = 0x3DE4
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_1D0A);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void push_imm(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

static void zero_ax(CPU *cpu)
{
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
}

static void set_cb(CPU *cpu, uint16_t slot, uint16_t seg, uint16_t off)
{
    s(cpu, (uint16_t)(slot + 2), seg);
    s(cpu, slot, off);
}

static void set_stride(CPU *cpu, uint16_t width)
{
    push_imm(cpu, width);
    call(cpu, fn_0B099, 0x2);               /* set_plane_stride */
}

/* push ds / push name; fn_08DB7; DX:AX -> [dst + 2]:[dst] */
static void load_handle(CPU *cpu, uint16_t name, uint16_t dst)
{
    push16(cpu, cpu->ds);
    push_imm(cpu, name);
    call(cpu, fn_08DB7, 0x4);
    s(cpu, (uint16_t)(dst + 2), cpu->dx);
    s(cpu, dst, cpu->ax);
}

static void push_level_minus_1(CPU *cpu)
{
    int carry;
    cpu->ax = g(cpu, LEVEL);
    carry = cf(cpu);
    cpu->ax = flags_sub16(cpu, cpu->ax, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    push16(cpu, cpu->ax);
}

static void push_map(CPU *cpu, int flipped)
{
    cpu->al = mem_read8(cpu, cpu->ds, DIRTY_MAP);
    cpu->ah = 0;
    if (flipped) {
        int carry;
        cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg ax */
        cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16);     /* sbb ax, ax */
        carry = cf(cpu);
        cpu->ax = flags_add16(cpu, cpu->ax, 1);             /* inc ax */
        cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    }
    push16(cpu, cpu->ax);
}

/* fn_0F033(ds:name, 0, last) */
static void setup_screen(CPU *cpu, uint16_t name, int last_one)
{
    if (last_one) {
        push_imm(cpu, 0x1);
        zero_ax(cpu);
        push16(cpu, cpu->ax);
    } else {
        zero_ax(cpu);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
    }
    push16(cpu, cpu->ds);
    push_imm(cpu, name);
    call(cpu, fn_0F033, 0x8);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void start_period_view(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("start_period_view");

    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    s(cpu, VIEW_MODE, 0x2);
    s(cpu, FLAG_3C62, 0x1);
    s(cpu, FLAG_685E, 0x0);
    call(cpu, fn_1D0A0, 0);                 /* save_period_snapshot; push cs + near call */
    push16(cpu, cpu->ds);
    push_imm(cpu, RES_5FFD);
    call(cpu, fn_0D885, 0x4);
    s(cpu, VAL_BA8A, cpu->ax);
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    call(cpu, fn_071EF, 0x4);
    push_map(cpu, 0);
    call(cpu, fn_0C2C3, 0x2);
    push_map(cpu, 1);
    call(cpu, fn_0C2C3, 0x2);

    set_stride(cpu, WORLD_W);               /* stride: world width 640 */
    setup_screen(cpu, SCREEN_A, 1);
    setup_screen(cpu, SCREEN_B, 0);
    call(cpu, fn_1D11F, 0);                 /* push cs + near call */
    call(cpu, fn_0C2EF, 0);
    call(cpu, fn_0BB0B, 0);
    set_stride(cpu, SCREEN_W);              /* stride: screen width 320 */

    set_cb(cpu, CB1, 0x1D0A, 0x0B45);
    set_cb(cpu, CB0, 0x13C5, 0x4112);
    set_cb(cpu, CB2, 0x1B5D, 0x0CD6);
    set_cb(cpu, CB3, 0x1D0A, 0x0F53);
    set_cb(cpu, CB4, 0x1D0A, 0x0D85);
    set_cb(cpu, CB5, 0x1D0A, 0x05B6);
    call(cpu, fn_08F75, 0);

    flags_cmp16(cpu, g(cpu, SNAP_BA96), 0xFFFF);
    if (zf(cpu)) {
        s(cpu, DG_SCROLL, 0);               /* scroll: left end */
        call(cpu, fn_1D746, 0);             /* push cs + near call */
        load_handle(cpu, RES_6022, H_BA98);
        load_handle(cpu, RES_602B, H_BA9C);
    } else {
        cpu->ax = SCROLL_MAX;               /* scroll: right end (640 - 320) */
        s(cpu, DG_SCROLL, cpu->ax);
        s(cpu, SCROLL_MIRROR, cpu->ax);
        s(cpu, FLAG_685E, 0x1);
        call(cpu, fn_0C1E1, 0);
    }
    load_handle(cpu, RES_6038, H_BAA0);

    push_level_minus_1(cpu);
    push_imm(cpu, 0x2);
    call(cpu, fn_0B73A, 0x4);
    call(cpu, fn_08F75, 0);
    push_level_minus_1(cpu);
    call(cpu, fn_0E659, 0x2);
    retf_no_cs(cpu);
}

void fn_1E2C1(CPU *cpu) { start_period_view(cpu); }

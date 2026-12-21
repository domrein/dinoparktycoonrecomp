/*
 * setup_bank_screen.c - cleaned body of fn_25B79 (linear 0x25B79).
 *
 * Far, entry 234B:26C9. No arguments, no frame. No direct caller; reached
 * through dispatch entry 0x25B79. Returns 0 in AX.
 *
 *   byte ds:0xBFBA         game-mode flags (bit meaning not traced here)
 *   ds:0xBFBB / ds:0xBFBD  int32 loan balance
 *   ds:0x5C3A / ds:0x5C3C  int32 committed cash
 *   ds:0x6958              "Borrow money from bank"
 *   ds:0x696F              "Pay money to bank"
 *   ds:0xBA92 / ds:0xBA90  walker countdown / banner (see tick_walkers)
 *
 *   draw_bank_figures(); fn_0BB0B();
 *   layout_bottom_icon_bar: (2, -1) if byte ds:0xBFBA != 0, else (-1)
 *   if byte ds:0xBFBA != 0:
 *       fn_0B977(0x19, 0xB4, 0x50, 0xC3, 0x64, ds:0x6958, ds)
 *       if loan != 0 and committed cash != 0:
 *           fn_0B977(0xC2, 0xB4, 0xF2, 0xC3, 0x65, ds:0x696F, ds)
 *   ds:0xBA92 = fn_01B4D() % 20 (signed); ds:0xBA90 = 0
 *
 * The name setup_bank_screen is inferred from behavior. fn_25B79 is a
 * one-line shim.
 *
 * src/recomp/fn_25B79_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define MODE_FLAGS      0xBFBA
#define LOAN_LO         0xBFBB
#define LOAN_HI         0xBFBD
#define CASH_LO         0x5C3A
#define CASH_HI         0x5C3C
#define STR_BORROW      0x6958
#define STR_PAY         0x696F
#define WALKER_COUNT    0xBA92
#define WALKER_BANNER   0xBA90

// Old lifted code, kept for review:
//
// void fn_25B79(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_25B79");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25AAD_0000D7;   /* ja 0x00D7 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25AAD_0000D7:;
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2597F(cpu);                           /* call 0xFED2 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25AAD_0000F9;   /* je 0x00F9 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_25AAD_000105;                  /* jmp 0x0105 */
// L_fn_25AAD_0000F9:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_25AAD_000105:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6958);            /* mov ax, 0x6958 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC3);              /* mov ax, 0xC3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFBD); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFBD] */
//     if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5C3C); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5C3C] */
//     if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x696F);            /* mov ax, 0x696F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC3);              /* mov ax, 0xC3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF2);              /* mov ax, 0xF2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC2);              /* mov ax, 0xC2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
// L_fn_25AAD_000160:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0169; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA92], dx */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* fn_0B977(x1, y1, x2, y2, id, str_off, str_seg): add a hotspot. */
static void add_bank_hotspot(CPU *cpu, uint16_t x1, uint16_t y1, uint16_t x2,
                             uint16_t y2, uint16_t id, uint16_t str)
{
    push16(cpu, cpu->ds);                        /* push ds */
    cpu->ax = str;                               /* mov ax, str */
    push16(cpu, cpu->ax);                        /* push ax */
    cpu->ax = id;                                /* mov ax, id */
    push16(cpu, cpu->ax);                        /* push ax */
    cpu->ax = y2;                                /* mov ax, y2 */
    push16(cpu, cpu->ax);                        /* push ax */
    cpu->ax = x2;                                /* mov ax, x2 */
    push16(cpu, cpu->ax);                        /* push ax */
    cpu->ax = y1;                                /* mov ax, y1 */
    push16(cpu, cpu->ax);                        /* push ax */
    cpu->ax = x1;                                /* mov ax, x1 */
    push16(cpu, cpu->ax);                        /* push ax */
    far_call(cpu, SEG_234B, fn_0B977);
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
}

/* Linear 0x25B79. */
void setup_bank_screen(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25B79");
    stack_check(cpu, SEG_234B);

    push16(cpu, SEG_234B);                       /* push cs */
    near_call(cpu, fn_2597F);
    far_call(cpu, SEG_234B, fn_0BB0B);

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, MODE_FLAGS), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
    if (cc_ne(cpu)) {
        cpu->ax = 0xFFFF;                        /* mov ax, 0xFFFF */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = 0x2;                           /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_234B, fn_0BCB4);
        pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    } else {
        cpu->ax = 0xFFFF;                        /* mov ax, 0xFFFF */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_234B, fn_0BCB4);
        pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    }

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, MODE_FLAGS), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
    if (cc_ne(cpu)) {
        add_bank_hotspot(cpu, 0x19, 0xB4, 0x50, 0xC3, 0x64, STR_BORROW);

        cpu->ax = mem_read16(cpu, cpu->ds, LOAN_LO); /* mov ax, word ds:[0xBFBB] */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | mem_read16(cpu, cpu->ds, LOAN_HI))); /* or ax, word ds:[0xBFBD] */
        if (cc_ne(cpu)) {
            cpu->ax = mem_read16(cpu, cpu->ds, CASH_LO); /* mov ax, word ds:[0x5C3A] */
            cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | mem_read16(cpu, cpu->ds, CASH_HI))); /* or ax, word ds:[0x5C3C] */
            if (cc_ne(cpu))
                add_bank_hotspot(cpu, 0xC2, 0xB4, 0xF2, 0xC3, 0x65, STR_PAY);
        }
    }

    far_call(cpu, SEG_234B, fn_01B4D);
    cpu->bx = 0x14;                              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0169; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, WALKER_COUNT, cpu->dx); /* mov word ds:[0xBA92], dx */
    mem_write16(cpu, cpu->ds, WALKER_BANNER, 0x0); /* mov word ds:[0xBA90], 0x0 */
    cpu->ax = logic16(cpu, 0);                   /* xor ax, ax */
    far_return(cpu);
}

/* 0x25B79: address shim for existing call sites. */
void fn_25B79(CPU *cpu) { setup_bank_screen(cpu); }

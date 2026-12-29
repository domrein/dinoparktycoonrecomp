/*
 * picture_view_click_handler.c - cleaned body of fn_2078E (linear 0x2078E, 202C:04CE).
 *
 * Far. Two word arguments from the click callback slot ds:[0x97EB]:
 * hotspot id ss:[bp+6] and event ss:[bp+8] (1 pointer over, 2 pointer left,
 * 3 click). BP and SI saved, no locals. Stack check.
 * Installed as ds:[0x97EB] = 202C:04CE by enter_picture_view (fn_208E6,
 * the window shopping picture, winshop.pic). The lifter left it after the
 * retf of update_coin_counter, so its labels carry the name fn_205B0.
 *
 * Event 3 (click):
 *   id 2: next screen ds:[0x3C5C] = 1
 *   id 0x64, and coin counter ds:[0xBB02] != 0:
 *     ds:[0xBB02]--, ds:[0x6230]--; update_hotspot(0x64, -1, -1, 0);
 *     coin state ds:[0x622E] = 4; ds:[0xBB06] = mouse x ds:[0x7BBA];
 *     ds:[0xBB04] = mouse y ds:[0x7BBC]; restore_cursor()
 * Other events and ids do nothing.
 * Then, if ds:[0xBB02] != 0: fn_071EF(9, AX) with AL = 0 and AH as left
 * by the code above, and SI = 1.
 * Returns SI: 1 when ds:[0xBB02] != 0, else 0. park_frame calls fn_071EF
 * itself when the callback returns 0.
 *
 * The unreachable duplicate "jmp" after the restore_cursor call is kept in
 * the commented lifted copy only.
 *
 * The name picture_view_click_handler is inferred from behavior. fn_2078E is a one-line shim.
 *
 * src/recomp/fn_2078E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_2078E(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_2078E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_205B0_0001ED;   /* ja 0x01ED */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_205B0_0001ED:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_205B0_00024A;  /* jne 0x024A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_205B0_000204;   /* je 0x0204 */
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_205B0_00020C;   /* je 0x020C */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
// L_fn_205B0_000204:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
// L_fn_205B0_00020C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
//     if (cc_e(cpu)) goto L_fn_205B0_00024A;   /* je 0x024A */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB02] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6230, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6230), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6230] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x4)); /* mov word ds:[0x622E], 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     mem_write16(cpu, cpu->ds, 0xBB06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB06], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
//     mem_write16(cpu, cpu->ds, 0xBB04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB04], ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
//     goto L_fn_205B0_00024A;                  /* jmp 0x024A */
// L_fn_205B0_00024A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB02), 0x0); /* cmp word ds:[0xBB02], 0x0 */
//     if (cc_e(cpu)) goto L_fn_205B0_000262;   /* je 0x0262 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
// L_fn_205B0_000262:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID      0x6
#define ARG_EVENT   0x8
#define NEXT_SCREEN 0x3C5C
#define COIN_LEFT   0xBB02   /* coin counter, decremented per collected coin (inferred) */
#define COIN_TOTAL  0x6230   /* decremented together with COIN_LEFT (inferred) */
#define COIN_STATE  0x622E
#define COIN_X      0xBB06
#define COIN_Y      0xBB04
#define MOUSE_X     0x7BBA
#define MOUSE_Y     0x7BBC

/* Linear 0x2078E. */
void picture_view_click_handler(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_2078E");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_1D0A);

    cpu->si = logic16(cpu, cpu->si ^ cpu->si);          /* xor si, si */
    flags_cmp16(cpu, bp16(cpu, ARG_EVENT), 0x3);
    if (cc_e(cpu)) {
        cpu->ax = bp16(cpu, ARG_ID);
        flags_cmp16(cpu, cpu->ax, 0x2);
        if (cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, NEXT_SCREEN, 0x1);
        } else {
            flags_cmp16(cpu, cpu->ax, 0x64);
            if (cc_e(cpu)) {
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COIN_LEFT), 0x0);
                if (!cc_e(cpu)) {
                    mem_write16(cpu, cpu->ds, COIN_LEFT, dec16(cpu, mem_read16(cpu, cpu->ds, COIN_LEFT)));
                    mem_write16(cpu, cpu->ds, COIN_TOTAL, dec16(cpu, mem_read16(cpu, cpu->ds, COIN_TOTAL)));
                    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
                    push16(cpu, cpu->ax);
                    cpu->ax = 0xFFFF;
                    push16(cpu, cpu->ax);
                    push16(cpu, cpu->ax);
                    cpu->ax = 0x64;
                    push16(cpu, cpu->ax);
                    far_call(cpu, SEG_1D0A, fn_0BA53);    /* update_hotspot */
                    pop_args(cpu, 0x8);
                    mem_write16(cpu, cpu->ds, COIN_STATE, 0x4);
                    cpu->ax = mem_read16(cpu, cpu->ds, MOUSE_X);
                    mem_write16(cpu, cpu->ds, COIN_X, cpu->ax);
                    cpu->ax = mem_read16(cpu, cpu->ds, MOUSE_Y);
                    mem_write16(cpu, cpu->ds, COIN_Y, cpu->ax);
                    far_call(cpu, SEG_1D0A, fn_06A12);    /* restore_cursor */
                }
            }
        }
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COIN_LEFT), 0x0);
    if (!cc_e(cpu)) {
        cpu->al = 0x0;
        push16(cpu, cpu->ax);
        cpu->al = 0x9;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1D0A, fn_071EF);
        pop_args(cpu, 0x4);
        cpu->si = 0x1;
    }
    cpu->ax = cpu->si;
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2078E: address shim for existing call sites. */
void fn_2078E(CPU *cpu) { picture_view_click_handler(cpu); }

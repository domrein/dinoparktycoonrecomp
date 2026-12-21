/*
 * bank_loan_buttons.c - cleaned body of fn_25E11 (linear 0x25E11).
 *
 * Far, entry 234B:2951. Two word arguments:
 *   ss:[bp+0x6]  id     (kept in SI): 2 = leave, 0x64 = borrow, 0x65 = repay
 *   ss:[bp+0x8]  event  (kept in DI): 1, 2 or 3
 * Frame of 0xD0 bytes:
 *   ss:[bp-0x4]   int32 offer  = bank_credit_offer() (borrow)
 *   ss:[bp-0x8]   int32 amount = repayment (repay)
 *   ss:[bp-0xD0]  message buffer for sprintf
 * SI and DI are saved. Returns 0 in AX.
 *
 *   event 3 (activate):
 *     ds:0xBA90 = 0
 *     id 2:    ds:0x3C5C = 1 (leave the bank)
 *     id 0x64: offer = bank_credit_offer()
 *              offer == 0: message string 0x84 "Sorry, your credit limit
 *                          has been reached."
 *              else: loan ds:0xBFBB += offer; message string 0x83 "The bank
 *                    is pleased to extend additional credit of %s ...";
 *                    committed cash ds:0x5C3A += offer
 *              draw_bank_figures()
 *     id 0x65: amount = min(vars[0], committed cash) (signed 32-bit)
 *              if loan <= amount: message string 0x86 "Your loan is now
 *                    paid in full!"; amount = loan
 *              else: message string 0x85 "Your loan has been decreased by
 *                    %s.";
 *              loan -= amount; committed cash -= amount;
 *              draw_bank_figures()
 *   event 1 (hover/press): if id is 0x64 or 0x65, ds:0xBA90 = id
 *   event 2 (release):     ds:0xBA90 = 0
 *
 * ds:0xBFC7 is the far pointer to VARS.DAT; var 0 is the loan unit (5000).
 * ds:0xBA90 is the banner id shown by tick_walkers (0x64 / 0x65 select
 * its picture). No direct caller in the lifted code; reached through
 * dispatch entry 0x25E11 (the bank's hotspot handler, inferred).
 *
 * The name bank_loan_buttons is inferred from behavior. fn_25E11 is a
 * one-line shim.
 *
 * src/recomp/fn_25E11_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define BANNER_ID       0xBA90   /* banner / walker banner id */
#define GAME_STATE      0x3C5C   /* scene state word */
#define CASH_LO         0x5C3A   /* int32 committed cash */
#define CASH_HI         0x5C3C
#define LOAN_LO         0xBFBB   /* int32 loan balance */
#define LOAN_HI         0xBFBD
#define VARS_PTR        0xBFC7   /* far pointer to VARS.DAT; var 0 at +0 */
#define ID_LEAVE        0x2
#define ID_BORROW       0x64
#define ID_REPAY        0x65
#define STR_CREDIT      0x83
#define STR_LIMIT       0x84
#define STR_DECREASED   0x85
#define STR_PAID_OFF    0x86
#define LOCAL_OFFER_LO  (-0x4)
#define LOCAL_OFFER_HI  (-0x2)
#define LOCAL_AMOUNT_LO (-0x8)
#define LOCAL_AMOUNT_HI (-0x6)
#define LOCAL_BUFFER    (-0xD0)

/* les bx, dword ds:[0xBFC7]: ES:BX = VARS.DAT table. */
static void load_vars_ptr(CPU *cpu)
{
    cpu->bx = mem_read16(cpu, cpu->ds, VARS_PTR);
    cpu->es = mem_read16(cpu, cpu->ds, VARS_PTR + 2);
}

// Old lifted code, kept for review:
//
// void fn_25E11(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_25E11");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xD0)); /* sub sp, 0xD0 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25E11_00001A;   /* ja 0x001A */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25E11_00001A:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     if (cc_e(cpu)) goto L_fn_25E11_000022;   /* je 0x0022 */
//     goto L_fn_25E11_0001A7;                  /* jmp 0x01A7 */
// L_fn_25E11_000022:;
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_25E11_00003F;   /* je 0x003F */
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_25E11_000048;   /* je 0x0048 */
//     flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
//     if (cc_ne(cpu)) goto L_fn_25E11_00003C;  /* jne 0x003C */
//     goto L_fn_25E11_0000D6;                  /* jmp 0x00D6 */
// L_fn_25E11_00003C:;
//     goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
// L_fn_25E11_00003F:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
// L_fn_25E11_000048:;
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_25852(cpu);                           /* call 0xFA41 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_25E11_0000B2;   /* je 0x00B2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), cpu->dx))); /* add word ds:[0xBFBB], dx */
//     mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), cpu->ax, 16))); /* adc word ds:[0xBFBD], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x83);              /* mov ax, 0x83 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* add word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* adc word ds:[0x5C3C], ax */
//     goto L_fn_25E11_0000CF;                  /* jmp 0x00CF */
// L_fn_25E11_0000B2:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x84);              /* mov ax, 0x84 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_25E11_0000CF:;
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2597F(cpu);                           /* call 0xFB6E */
//     goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
// L_fn_25E11_0000D6:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
//     if (cc_g(cpu)) goto L_fn_25E11_0000FC;   /* jg 0x00FC */
//     if (cc_l(cpu)) goto L_fn_25E11_0000EF;   /* jl 0x00EF */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
//     if (cc_ae(cpu)) goto L_fn_25E11_0000FC;  /* jae 0x00FC */
// L_fn_25E11_0000EF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     goto L_fn_25E11_000103;                  /* jmp 0x0103 */
// L_fn_25E11_0000FC:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov dx, word ds:[0x5C3C] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
// L_fn_25E11_000103:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_g(cpu)) goto L_fn_25E11_000148;   /* jg 0x0148 */
//     if (cc_ne(cpu)) goto L_fn_25E11_00011C;  /* jne 0x011C */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp dx, word ss:[bp+-0x8] */
//     if (cc_a(cpu)) goto L_fn_25E11_000148;   /* ja 0x0148 */
// L_fn_25E11_00011C:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x86);              /* mov ax, 0x86 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     goto L_fn_25E11_000189;                  /* jmp 0x0189 */
// L_fn_25E11_000148:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x85);              /* mov ax, 0x85 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0)); /* lea ax, word ss:[bp+-0xD0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_25E11_000189:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), cpu->dx))); /* sub word ds:[0xBFBB], dx */
//     mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), cpu->ax, 16))); /* sbb word ds:[0xBFBD], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2597F(cpu);                           /* call 0xFB6E */
//     goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
//     goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
// L_fn_25E11_0001A7:;
//     flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_25E11_0001BE;  /* jne 0x01BE */
//     flags_cmp16(cpu, cpu->si, 0x64);         /* cmp si, 0x64 */
//     if (cc_e(cpu)) goto L_fn_25E11_0001B6;   /* je 0x01B6 */
//     flags_cmp16(cpu, cpu->si, 0x65);         /* cmp si, 0x65 */
//     if (cc_ne(cpu)) goto L_fn_25E11_0001C9;  /* jne 0x01C9 */
// L_fn_25E11_0001B6:;
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->si)); /* mov word ds:[0xBA90], si */
//     goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
//     goto L_fn_25E11_0001C9;                  /* jmp 0x01C9 */
// L_fn_25E11_0001BE:;
//     flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_25E11_0001C9;  /* jne 0x01C9 */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
// L_fn_25E11_0001C9:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Push the two zero words (0L) that the message box calls take after the
 * string pointer: xor ax, ax; push ax; xor dx, dx; push ax; push dx. */
static void push_two_zero_dwords_tail(CPU *cpu)
{
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
}

/* Linear 0x25E11. */
void bank_loan_buttons(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25E11");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xD0); /* sub sp, 0xD0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = bp16(cpu, 0x6);                /* mov si, word ss:[bp+0x6] */
    cpu->di = bp16(cpu, 0x8);                /* mov di, word ss:[bp+0x8] */
    stack_check(cpu, SEG_234B);

    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    if (cc_e(cpu)) {                         /* event 3: activate */
        mem_write16(cpu, cpu->ds, BANNER_ID, 0x0); /* mov word ds:[0xBA90], 0x0 */
        cpu->ax = cpu->si;                   /* mov ax, si */
        flags_cmp16(cpu, cpu->ax, ID_LEAVE); /* cmp ax, 0x2 */
        if (cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, GAME_STATE, 0x1); /* mov word ds:[0x3C5C], 0x1 */
        } else {
            flags_cmp16(cpu, cpu->ax, ID_BORROW); /* cmp ax, 0x64 */
            if (cc_e(cpu)) {
                /* offer = bank_credit_offer() */
                push16(cpu, SEG_234B);                   /* push cs */
                near_call(cpu, fn_25852);    /* call 0xFA41 */
                set_bp16(cpu, LOCAL_OFFER_HI, cpu->dx); /* mov word ss:[bp+-0x2], dx */
                set_bp16(cpu, LOCAL_OFFER_LO, cpu->ax); /* mov word ss:[bp+-0x4], ax */
                cpu->ax = or16(cpu, cpu->ax, bp16(cpu, LOCAL_OFFER_HI)); /* or ax, word ss:[bp+-0x2] */
                if (!cc_e(cpu)) {
                    /* loan += offer */
                    cpu->ax = bp16(cpu, LOCAL_OFFER_HI); /* mov ax, word ss:[bp+-0x2] */
                    cpu->dx = bp16(cpu, LOCAL_OFFER_LO); /* mov dx, word ss:[bp+-0x4] */
                    mem_write16(cpu, cpu->ds, LOAN_LO, flags_add16(cpu, mem_read16(cpu, cpu->ds, LOAN_LO), cpu->dx)); /* add word ds:[0xBFBB], dx */
                    mem_write16(cpu, cpu->ds, LOAN_HI, flags_adc(cpu, mem_read16(cpu, cpu->ds, LOAN_HI), cpu->ax, 16)); /* adc word ds:[0xBFBD], ax */
                    /* sprintf(buffer, get_string(0x83), format_money(offer)) */
                    push16(cpu, cpu->ax);    /* push ax */
                    push16(cpu, cpu->dx);    /* push dx */
                    far_call(cpu, SEG_234B, fn_21D62); /* call 202C:1AA2 */
                    pop_args(cpu, 0x4);      /* add sp, 0x4 */
                    push16(cpu, cpu->dx);    /* push dx */
                    push16(cpu, cpu->ax);    /* push ax */
                    cpu->ax = STR_CREDIT;    /* mov ax, 0x83 */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_234B, fn_195ED); /* call 195E:000D */
                    pop_args(cpu, 0x2);      /* add sp, 0x2 */
                    push16(cpu, cpu->dx);    /* push dx */
                    push16(cpu, cpu->ax);    /* push ax */
                    push16(cpu, cpu->ss);    /* push ss */
                    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0xD0] */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_234B, fn_05BE8); /* call 0000:5BE8 */
                    pop_args(cpu, 0xC);      /* add sp, 0xC */
                    push_two_zero_dwords_tail(cpu);
                    push16(cpu, cpu->ss);    /* push ss */
                    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0xD0] */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_234B, fn_13336); /* call 10AE:2856 */
                    pop_args(cpu, 0xA);      /* add sp, 0xA */
                    /* committed cash += offer */
                    cpu->ax = bp16(cpu, LOCAL_OFFER_HI); /* mov ax, word ss:[bp+-0x2] */
                    cpu->dx = bp16(cpu, LOCAL_OFFER_LO); /* mov dx, word ss:[bp+-0x4] */
                    mem_write16(cpu, cpu->ds, CASH_LO, flags_add16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx)); /* add word ds:[0x5C3A], dx */
                    mem_write16(cpu, cpu->ds, CASH_HI, flags_adc(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16)); /* adc word ds:[0x5C3C], ax */
                } else {
                    /* offer == 0: credit limit reached */
                    push_two_zero_dwords_tail(cpu);
                    cpu->ax = STR_LIMIT;     /* mov ax, 0x84 */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_234B, fn_195ED); /* call 195E:000D */
                    pop_args(cpu, 0x2);      /* add sp, 0x2 */
                    push16(cpu, cpu->dx);    /* push dx */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_234B, fn_13336); /* call 10AE:2856 */
                    pop_args(cpu, 0xA);      /* add sp, 0xA */
                }
                push16(cpu, SEG_234B);    /* push cs */
                near_call(cpu, fn_2597F);    /* call 0xFB6E (draw_bank_figures) */
            } else {
                flags_cmp16(cpu, cpu->ax, ID_REPAY); /* cmp ax, 0x65 */
                if (cc_e(cpu)) {
                    /* DX:AX = vars[0] (loan unit); compare with committed cash */
                    load_vars_ptr(cpu);      /* les bx, word ds:[0xBFC7] */
                    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* mov ax, word es:[bx+0x2] */
                    cpu->dx = mem_read16(cpu, cpu->es, cpu->bx); /* mov dx, word es:[bx] */
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CASH_HI)); /* cmp ax, word ds:[0x5C3C] */
                    int unit_not_below_cash;
                    if (cc_g(cpu)) {
                        unit_not_below_cash = 1;
                    } else if (cc_l(cpu)) {
                        unit_not_below_cash = 0;
                    } else {
                        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CASH_LO)); /* cmp dx, word ds:[0x5C3A] */
                        unit_not_below_cash = cc_ae(cpu);
                    }
                    if (!unit_not_below_cash) {
                        /* amount = vars[0] */
                        load_vars_ptr(cpu);  /* les bx, word ds:[0xBFC7] */
                        cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* mov dx, word es:[bx+0x2] */
                        cpu->ax = mem_read16(cpu, cpu->es, cpu->bx); /* mov ax, word es:[bx] */
                    } else {
                        /* amount = committed cash */
                        cpu->dx = mem_read16(cpu, cpu->ds, CASH_HI); /* mov dx, word ds:[0x5C3C] */
                        cpu->ax = mem_read16(cpu, cpu->ds, CASH_LO); /* mov ax, word ds:[0x5C3A] */
                    }
                    set_bp16(cpu, LOCAL_AMOUNT_HI, cpu->dx); /* mov word ss:[bp+-0x6], dx */
                    set_bp16(cpu, LOCAL_AMOUNT_LO, cpu->ax); /* mov word ss:[bp+-0x8], ax */

                    /* signed 32-bit compare: loan > amount ? */
                    cpu->ax = mem_read16(cpu, cpu->ds, LOAN_HI); /* mov ax, word ds:[0xBFBD] */
                    cpu->dx = mem_read16(cpu, cpu->ds, LOAN_LO); /* mov dx, word ds:[0xBFBB] */
                    flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_AMOUNT_HI)); /* cmp ax, word ss:[bp+-0x6] */
                    int loan_above_amount;
                    if (cc_g(cpu)) {
                        loan_above_amount = 1;
                    } else if (cc_ne(cpu)) {
                        loan_above_amount = 0;
                    } else {
                        flags_cmp16(cpu, cpu->dx, bp16(cpu, LOCAL_AMOUNT_LO)); /* cmp dx, word ss:[bp+-0x8] */
                        loan_above_amount = cc_a(cpu);
                    }
                    if (!loan_above_amount) {
                        /* loan <= amount: paid in full; amount = loan */
                        push_two_zero_dwords_tail(cpu);
                        cpu->ax = STR_PAID_OFF; /* mov ax, 0x86 */
                        push16(cpu, cpu->ax); /* push ax */
                        far_call(cpu, SEG_234B, fn_195ED); /* call 195E:000D */
                        pop_args(cpu, 0x2);  /* add sp, 0x2 */
                        push16(cpu, cpu->dx); /* push dx */
                        push16(cpu, cpu->ax); /* push ax */
                        far_call(cpu, SEG_234B, fn_13336); /* call 10AE:2856 */
                        pop_args(cpu, 0xA);  /* add sp, 0xA */
                        cpu->ax = mem_read16(cpu, cpu->ds, LOAN_HI); /* mov ax, word ds:[0xBFBD] */
                        cpu->dx = mem_read16(cpu, cpu->ds, LOAN_LO); /* mov dx, word ds:[0xBFBB] */
                        set_bp16(cpu, LOCAL_AMOUNT_HI, cpu->ax); /* mov word ss:[bp+-0x6], ax */
                        set_bp16(cpu, LOCAL_AMOUNT_LO, cpu->dx); /* mov word ss:[bp+-0x8], dx */
                    } else {
                        /* partial repayment: message "decreased by %s" */
                        push16(cpu, bp16(cpu, LOCAL_AMOUNT_HI)); /* push word ss:[bp+-0x6] */
                        push16(cpu, bp16(cpu, LOCAL_AMOUNT_LO)); /* push word ss:[bp+-0x8] */
                        far_call(cpu, SEG_234B, fn_21D62); /* call 202C:1AA2 */
                        pop_args(cpu, 0x4);  /* add sp, 0x4 */
                        push16(cpu, cpu->dx); /* push dx */
                        push16(cpu, cpu->ax); /* push ax */
                        cpu->ax = STR_DECREASED; /* mov ax, 0x85 */
                        push16(cpu, cpu->ax); /* push ax */
                        far_call(cpu, SEG_234B, fn_195ED); /* call 195E:000D */
                        pop_args(cpu, 0x2);  /* add sp, 0x2 */
                        push16(cpu, cpu->dx); /* push dx */
                        push16(cpu, cpu->ax); /* push ax */
                        push16(cpu, cpu->ss); /* push ss */
                        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0xD0] */
                        push16(cpu, cpu->ax); /* push ax */
                        far_call(cpu, SEG_234B, fn_05BE8); /* call 0000:5BE8 */
                        pop_args(cpu, 0xC);  /* add sp, 0xC */
                        push_two_zero_dwords_tail(cpu);
                        push16(cpu, cpu->ss); /* push ss */
                        cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0xD0] */
                        push16(cpu, cpu->ax); /* push ax */
                        far_call(cpu, SEG_234B, fn_13336); /* call 10AE:2856 */
                        pop_args(cpu, 0xA);  /* add sp, 0xA */
                    }
                    /* loan -= amount; committed cash -= amount */
                    cpu->ax = bp16(cpu, LOCAL_AMOUNT_HI); /* mov ax, word ss:[bp+-0x6] */
                    cpu->dx = bp16(cpu, LOCAL_AMOUNT_LO); /* mov dx, word ss:[bp+-0x8] */
                    mem_write16(cpu, cpu->ds, LOAN_LO, flags_sub16(cpu, mem_read16(cpu, cpu->ds, LOAN_LO), cpu->dx)); /* sub word ds:[0xBFBB], dx */
                    mem_write16(cpu, cpu->ds, LOAN_HI, flags_sbb(cpu, mem_read16(cpu, cpu->ds, LOAN_HI), cpu->ax, 16)); /* sbb word ds:[0xBFBD], ax */
                    mem_write16(cpu, cpu->ds, CASH_LO, flags_sub16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx)); /* sub word ds:[0x5C3A], dx */
                    mem_write16(cpu, cpu->ds, CASH_HI, flags_sbb(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16)); /* sbb word ds:[0x5C3C], ax */
                    push16(cpu, SEG_234B);    /* push cs */
                    near_call(cpu, fn_2597F); /* call 0xFB6E (draw_bank_figures) */
                }
            }
        }
    } else {
        flags_cmp16(cpu, cpu->di, 0x1);      /* cmp di, 0x1 */
        if (cc_e(cpu)) {
            flags_cmp16(cpu, cpu->si, ID_BORROW); /* cmp si, 0x64 */
            int show_banner = cc_e(cpu);
            if (!show_banner) {
                flags_cmp16(cpu, cpu->si, ID_REPAY); /* cmp si, 0x65 */
                show_banner = cc_e(cpu);
            }
            if (show_banner)
                mem_write16(cpu, cpu->ds, BANNER_ID, cpu->si); /* mov word ds:[0xBA90], si */
        } else {
            flags_cmp16(cpu, cpu->di, 0x2);  /* cmp di, 0x2 */
            if (cc_e(cpu))
                mem_write16(cpu, cpu->ds, BANNER_ID, 0x0); /* mov word ds:[0xBA90], 0x0 */
        }
    }

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x25E11: address shim for existing call sites. */
void fn_25E11(CPU *cpu) { bank_loan_buttons(cpu); }

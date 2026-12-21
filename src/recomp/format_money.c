/*
 * format_money.c - cleaned body of fn_21D62 (linear 0x21D62).
 *
 * Far, entry 202C:1AA2. One dword argument: ss:[bp+6] low, ss:[bp+8] high
 * (signed 32-bit amount). 0x1A bytes of locals; SI saved.
 *
 * Formats an amount as money into the static buffer ds:0xBADC and returns
 * DX:AX = ds:0xBADC:
 *   - negative (high word < 0 signed): strcpy(buf, "-$" ds:0x6558) and
 *     negate the argument in place; otherwise strcpy(buf, "$" ds:0x6559);
 *   - sprintf(local digits [bp-0x1A], "%ld" ds:0x655B, value);
 *   - first group = length % 3 digits (3 if 0), then groups of 3, each
 *     appended with fn_05F02(buf, ptr, n) and a "," (ds:0x655F) between
 *     groups while more digits follow.
 * Used by the office, payroll, auction and tax screens.
 *
 * The name format_money is inferred from behavior. fn_21D62 is a one-line
 * shim.
 *
 * src/recomp/fn_21D62_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_VALUE_LO        0x6    /* dword amount, low word */
#define ARG_VALUE_HI        0x8    /* dword amount, high word */
#define LOCAL_DIGITS        (-0x1A) /* char[]: sprintf output */
#define LOCAL_PTR_OFF       (-0x6)  /* far pointer into the digits */
#define LOCAL_PTR_SEG       (-0x4)
#define LOCAL_LEN           (-0x2)  /* word: length of the digits */
#define DG_MONEY_BUF        0xBADC /* static result buffer */
#define DG_STR_MINUS_DOLLAR 0x6558 /* "-$" */
#define DG_STR_DOLLAR       0x6559 /* "$" */
#define DG_FMT_LD           0x655B /* "%ld" */
#define DG_STR_COMMA        0x655F /* "," */


// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_21D62(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_21D62");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1A)); /* sub sp, 0x1A */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_21D62_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_21D62_000012:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_g(cpu)) goto L_fn_21D62_000047;   /* jg 0x0047 */
//     if (cc_l(cpu)) goto L_fn_21D62_000020;   /* jl 0x0020 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_ae(cpu)) goto L_fn_21D62_000047;  /* jae 0x0047 */
// L_fn_21D62_000020:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6558);            /* mov ax, 0x6558 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBADC);            /* mov ax, 0xBADC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, 0, cpu->dx)); /* neg dx */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, 0x0, 16)); /* sbb ax, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x6], dx */
//     goto L_fn_21D62_000059;                  /* jmp 0x0059 */
// L_fn_21D62_000047:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6559);            /* mov ax, 0x6559 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBADC);            /* mov ax, 0xBADC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_21D62_000059:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x655B);            /* mov ax, 0x655B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_202C; cpu->ip = 0x0085; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_21D62_000090;  /* jne 0x0090 */
//     cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
// L_fn_21D62_000090:;
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x4], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     goto L_fn_21D62_0000D0;                  /* jmp 0x00D0 */
// L_fn_21D62_00009B:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBADC);            /* mov ax, 0xBADC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05F02(cpu);                           /* call 0000:5F02 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->si))); /* add word ss:[bp+-0x6], si */
//     cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_21D62_0000D0;   /* je 0x00D0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x655F);            /* mov ax, 0x655F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBADC);            /* mov ax, 0xBADC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_21D62_0000D0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_21D62_00009B;  /* jne 0x009B */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0xBADC);            /* mov ax, 0xBADC */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void format_money(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_21D62");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x1A); /* sub sp, 0x1A */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_202C);

    /* Sign: 32-bit signed value < 0 ? "-$" and negate : "$" */
    flags_cmp16(cpu, bp16(cpu, ARG_VALUE_HI), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    int negative = cc_l(cpu);                /* jl 0x0020 */
    if (!cc_g(cpu) && !cc_l(cpu)) {          /* jg 0x0047 */
        flags_cmp16(cpu, bp16(cpu, ARG_VALUE_LO), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
        negative = !cc_ae(cpu);              /* jae 0x0047 */
    }
    if (negative) {
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = (uint16_t)(DG_STR_MINUS_DOLLAR); /* mov ax, 0x6558 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = (uint16_t)(DG_MONEY_BUF);  /* mov ax, 0xBADC */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_202C, fn_05E79);    /* call 0000:5E79 */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
        /* Negate the value in place: neg high; neg low; sbb high, 0 */
        cpu->ax = bp16(cpu, ARG_VALUE_HI);   /* mov ax, word ss:[bp+0x8] */
        cpu->dx = bp16(cpu, ARG_VALUE_LO);   /* mov dx, word ss:[bp+0x6] */
        cpu->ax = flags_sub16(cpu, 0, cpu->ax); /* neg ax */
        cpu->dx = flags_sub16(cpu, 0, cpu->dx); /* neg dx */
        cpu->ax = flags_sbb(cpu, cpu->ax, 0x0, 16); /* sbb ax, 0x0 */
        set_bp16(cpu, ARG_VALUE_HI, cpu->ax); /* mov word ss:[bp+0x8], ax */
        set_bp16(cpu, ARG_VALUE_LO, cpu->dx); /* mov word ss:[bp+0x6], dx */
    } else {
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = (uint16_t)(DG_STR_DOLLAR); /* mov ax, 0x6559 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = (uint16_t)(DG_MONEY_BUF);  /* mov ax, 0xBADC */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_202C, fn_05E79);    /* call 0000:5E79 */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
    }

    /* Digits: sprintf(local digits, "%ld", value); length in [bp-2] */
    push16(cpu, bp16(cpu, ARG_VALUE_HI));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_VALUE_LO));    /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(DG_FMT_LD);         /* mov ax, 0x655B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_DIGITS); /* lea ax, word ss:[bp+-0x1A] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05BE8);        /* call 0000:5BE8 */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_DIGITS); /* lea ax, word ss:[bp+-0x1A] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_202C, fn_05EE3);        /* call 0000:5EE3 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    set_bp16(cpu, LOCAL_LEN, cpu->ax);       /* mov word ss:[bp+-0x2], ax */

    /* First group length = length % 3 (0 means a full group of 3) */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_202C; cpu->ip = 0x0085; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu))                           /* jne 0x0090 */
        cpu->si = (uint16_t)(0x3);           /* mov si, 0x3 */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_DIGITS); /* lea ax, word ss:[bp+-0x1A] */
    set_bp16(cpu, LOCAL_PTR_SEG, cpu->ss);   /* mov word ss:[bp+-0x4], ss */
    set_bp16(cpu, LOCAL_PTR_OFF, cpu->ax);   /* mov word ss:[bp+-0x6], ax */

    /* Append groups of digits, with a comma between groups */
    for (;;) {
        uint16_t off, seg;
        off = bp16(cpu, LOCAL_PTR_OFF);      /* les bx, word ss:[bp+-0x6] */
        seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_PTR_OFF + 2));
        cpu->bx = off; cpu->es = seg;
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
        RECOMP_TICK(cpu);
        if (cc_e(cpu)) break;                /* jne 0x009B */

        push16(cpu, cpu->si);                /* push si */
        push16(cpu, bp16(cpu, LOCAL_PTR_SEG)); /* push word ss:[bp+-0x4] */
        push16(cpu, bp16(cpu, LOCAL_PTR_OFF)); /* push word ss:[bp+-0x6] */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = (uint16_t)(DG_MONEY_BUF);  /* mov ax, 0xBADC */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_202C, fn_05F02);    /* call 0000:5F02 */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        set_bp16(cpu, LOCAL_PTR_OFF, flags_add16(cpu, bp16(cpu, LOCAL_PTR_OFF), cpu->si)); /* add word ss:[bp+-0x6], si */
        cpu->si = (uint16_t)(0x3);           /* mov si, 0x3 */
        off = bp16(cpu, LOCAL_PTR_OFF);      /* les bx, word ss:[bp+-0x6] */
        seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_PTR_OFF + 2));
        cpu->bx = off; cpu->es = seg;
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
        if (cc_ne(cpu)) {                    /* je 0x00D0 */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = (uint16_t)(DG_STR_COMMA); /* mov ax, 0x655F */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = (uint16_t)(DG_MONEY_BUF); /* mov ax, 0xBADC */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_202C, fn_05DCD); /* call 0000:5DCD */
            pop_args(cpu, 0x8);              /* add sp, 0x8 */
        }
    }

    /* Return DX:AX = far pointer to ds:0xBADC */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(DG_MONEY_BUF);      /* mov ax, 0xBADC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_21D62(CPU *cpu) { format_money(cpu); }

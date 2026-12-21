/*
 * auction_removed_proceeds.c - cleaned body of fn_27B6F (linear 0x27B6F).
 *
 * Far, entry 27B0:006F. No arguments. Frame of 0x68 bytes:
 *   ss:[bp-0x4]  int32 total
 *   ss:[bp-0x68] char text[0x64] (message buffer)
 * SI (species index) is saved.
 * Called from fn_2DC93 (simulation step, recomp_014.c) and fn_28DF1
 * (auction scene, recomp_013.c).
 *
 *   ds:0xBF10        byte[species] "removed" flags (fn_27B4F clears them)
 *   ds:0x4742        species count
 *   ds:0x4550        species price int32, stride 0x1A
 *   ds:0xCCFE        month; ds:0xC4EB int32[month] ledger (inferred)
 *   ds:0xBAD4        int32 working cash; ds:0x5C3A int32 committed cash
 *
 * total = 0
 * for i = 0 .. ds:0x4742 - 1 (signed):
 *     if byte ds:0xBF10[i] != 0:
 *         total += species_price[i] * (rand % 50 + 50) / 100
 * fn_27B4F()                       (clears the removed flags)
 * total -= total / 10              (10 % fee)
 * if total != 0:
 *     sprintf(text, fn_195ED(0xA3), fn_21D62(total))
 *     show_message_box(text, 0, 0, 0)
 * ledger[month] += total; working cash += total; committed cash += total
 *
 * The name auction_removed_proceeds is inferred from behavior (balance
 * survey: "Auction proceeds for removed dinos: species price +0x16
 * (string 163)"). fn_27B6F is a one-line shim.
 *
 * src/recomp/fn_27B6F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define REMOVED_FLAGS   0xBF10
#define SPECIES_COUNT   0x4742
#define SPECIES_PRICE_LO 0x4550
#define SPECIES_PRICE_HI 0x4552
#define MONTH           0xCCFE
#define LEDGER          0xC4EB
#define WORK_LO         0xBAD4
#define WORK_HI         0xBAD6
#define CASH_LO         0x5C3A
#define CASH_HI         0x5C3C
#define LOCAL_TOTAL_LO  (-0x4)
#define LOCAL_TOTAL_HI  (-0x2)
#define LOCAL_TEXT      (-0x68)

// Old lifted code, kept for review:
//
// void fn_27B6F(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27B6F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x68)); /* sub sp, 0x68 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27B6F_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27B6F_000012:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_27B6F_000067;                  /* jmp 0x0067 */
// L_fn_27B6F_000020:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x40F0)), 0x0); /* cmp byte ds:[si+-0x40F0], 0x0 */
//     if (cc_e(cpu)) goto L_fn_27B6F_000066;   /* je 0x0066 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0037; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x1A);              /* mov bx, 0x1A */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov dx, word ds:[bx+0x4552] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov ax, word ds:[bx+0x4550] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
// L_fn_27B6F_000066:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_27B6F_000067:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp si, word ds:[0x4742] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_27B6F_000020;   /* jl 0x0020 */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27B4F(cpu);                           /* call 0xFFE0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* sub word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* sbb word ss:[bp+-0x2], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_27B6F_0000D0;   /* je 0x00D0 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA3);              /* mov ax, 0xA3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68)); /* lea ax, word ss:[bp+-0x68] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68)); /* lea ax, word ss:[bp+-0x68] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_27B6F_0000D0:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15)), cpu->dx))); /* add word ds:[bx+-0x3B15], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13)), cpu->ax, 16))); /* adc word ds:[bx+-0x3B13], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* add word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* adc word ds:[0x5C3C], ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x27B6F. */
void auction_removed_proceeds(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B6F");
    push16(cpu, cpu->bp);                        /* push bp */
    cpu->bp = cpu->sp;                           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x68);   /* sub sp, 0x68 */
    push16(cpu, cpu->si);                        /* push si */
    stack_check(cpu, SEG_27B0);

    set_bp16(cpu, LOCAL_TOTAL_HI, 0x0);          /* mov word ss:[bp+-0x2], 0x0 */
    set_bp16(cpu, LOCAL_TOTAL_LO, 0x0);          /* mov word ss:[bp+-0x4], 0x0 */
    cpu->si = logic16(cpu, 0);                   /* xor si, si */
    while (1) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* cmp si, word ds:[0x4742] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;

        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + REMOVED_FLAGS)), 0x0); /* cmp byte ds:[si+-0x40F0], 0x0 */
        if (cc_ne(cpu)) {
            /* value = price[i] * (rand % 50 + 50) / 100 */
            cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
            cpu->dx = 0x64;                      /* mov dx, 0x64 */
            push16(cpu, cpu->ax);                /* push ax */
            push16(cpu, cpu->dx);                /* push dx */
            far_call(cpu, SEG_27B0, fn_01B4D);
            cpu->bx = 0x32;                      /* mov bx, 0x32 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0037; recomp_div0("idiv16"); } } /* idiv bx */
            cpu->dx = flags_add16(cpu, cpu->dx, 0x32); /* add dx, 0x32 */
            cpu->ax = cpu->dx;                   /* mov ax, dx */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = cpu->si;                   /* mov ax, si */
            cpu->bx = 0x1A;                      /* mov bx, 0x1A */
            push16(cpu, cpu->dx);                /* push dx */
            imul16(cpu, cpu->bx);                /* imul bx */
            cpu->bx = cpu->ax;                   /* mov bx, ax */
            cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI)); /* mov dx, word ds:[bx+0x4552] */
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO)); /* mov ax, word ds:[bx+0x4550] */
            cpu->cx = pop16(cpu);                /* pop cx */
            cpu->bx = pop16(cpu);                /* pop bx */
            far_call(cpu, SEG_27B0, fn_0163F);
            push16(cpu, cpu->dx);                /* push dx */
            push16(cpu, cpu->ax);                /* push ax */
            far_call(cpu, SEG_27B0, fn_0172F);
            set_bp16(cpu, LOCAL_TOTAL_LO, flags_add16(cpu, bp16(cpu, LOCAL_TOTAL_LO), cpu->ax)); /* add word ss:[bp+-0x4], ax */
            set_bp16(cpu, LOCAL_TOTAL_HI, flags_adc(cpu, bp16(cpu, LOCAL_TOTAL_HI), cpu->dx, 16)); /* adc word ss:[bp+-0x2], dx */
        }

        cpu->si = inc16(cpu, cpu->si);           /* inc si */
    }

    push16(cpu, SEG_27B0);                       /* push cs */
    near_call(cpu, fn_27B4F);

    /* total -= total / 10 */
    cpu->ax = logic16(cpu, 0);                   /* xor ax, ax */
    cpu->dx = 0xA;                               /* mov dx, 0xA */
    push16(cpu, cpu->ax);                        /* push ax */
    push16(cpu, cpu->dx);                        /* push dx */
    push16(cpu, bp16(cpu, LOCAL_TOTAL_HI));      /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_TOTAL_LO));      /* push word ss:[bp+-0x4] */
    far_call(cpu, SEG_27B0, fn_0172F);
    set_bp16(cpu, LOCAL_TOTAL_LO, flags_sub16(cpu, bp16(cpu, LOCAL_TOTAL_LO), cpu->ax)); /* sub word ss:[bp+-0x4], ax */
    set_bp16(cpu, LOCAL_TOTAL_HI, flags_sbb(cpu, bp16(cpu, LOCAL_TOTAL_HI), cpu->dx, 16)); /* sbb word ss:[bp+-0x2], dx */

    cpu->ax = bp16(cpu, LOCAL_TOTAL_LO);         /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | bp16(cpu, LOCAL_TOTAL_HI))); /* or ax, word ss:[bp+-0x2] */
    if (cc_ne(cpu)) {
        push16(cpu, bp16(cpu, LOCAL_TOTAL_HI));  /* push word ss:[bp+-0x2] */
        push16(cpu, bp16(cpu, LOCAL_TOTAL_LO));  /* push word ss:[bp+-0x4] */
        far_call(cpu, SEG_27B0, fn_21D62);
        pop_args(cpu, 0x4);                      /* add sp, 0x4 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = 0xA3;                          /* mov ax, 0xA3 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_27B0, fn_195ED);
        pop_args(cpu, 0x2);                      /* add sp, 0x2 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_TEXT); /* lea ax, word ss:[bp+-0x68] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_27B0, fn_05BE8);
        pop_args(cpu, 0xC);                      /* add sp, 0xC */
        cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->dx = logic16(cpu, 0);               /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)(cpu->bp + LOCAL_TEXT); /* lea ax, word ss:[bp+-0x68] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_27B0, fn_13336);
        pop_args(cpu, 0xA);                      /* add sp, 0xA */
    }

    /* ledger[month] += total */
    cpu->bx = mem_read16(cpu, cpu->ds, MONTH);   /* mov bx, word ds:[0xCCFE] */
    cpu->cl = 0x2;                               /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = bp16(cpu, LOCAL_TOTAL_HI);         /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = bp16(cpu, LOCAL_TOTAL_LO);         /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER), flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER)), cpu->dx)); /* add word ds:[bx+-0x3B15], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER + 2), flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER + 2)), cpu->ax, 16)); /* adc word ds:[bx+-0x3B13], ax */
    mem_write16(cpu, cpu->ds, WORK_LO, flags_add16(cpu, mem_read16(cpu, cpu->ds, WORK_LO), cpu->dx)); /* add word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, WORK_HI, flags_adc(cpu, mem_read16(cpu, cpu->ds, WORK_HI), cpu->ax, 16)); /* adc word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, CASH_LO, flags_add16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx)); /* add word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, CASH_HI, flags_adc(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16)); /* adc word ds:[0x5C3C], ax */

    cpu->si = pop16(cpu);                        /* pop si */
    cpu->sp = cpu->bp;                           /* mov sp, bp */
    cpu->bp = pop16(cpu);                        /* pop bp */
    far_return(cpu);
}

/* 0x27B6F: address shim for existing call sites. */
void fn_27B6F(CPU *cpu) { auction_removed_proceeds(cpu); }

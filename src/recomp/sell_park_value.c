/*
 * sell_park_value.c - cleaned body of fn_2E46F (linear 0x2E46F).
 *
 * Far, entry 28FF:547F. No arguments, no frame. SI is saved.
 * Called from fn_22A6D (office status report, recomp_012.c).
 *
 *   pen records: 10 records of 0x14 bytes at ds:0x4384
 *     +0x0A (ds:0x438E) pen field, signed <= -2 (-2 = 0xFFFE) skips the land value
 *     +0x0E (ds:0x4392) species, 0xFFFF = no dinos
 *     +0x10 (ds:0x4394) dino count
 *   species records: 0x1A bytes, price int32 at ds:0x4550 (+0x16)
 *   ds:0x6FAE         land type; ds:0x5A3E int16[3] pen price per land
 *   ds:0xCCFC         year
 *   ds:0x6FA6         int16[4] building counts
 *   ds:0x6875         int16[4] building prices
 *   ds:0xBFBB         int32 loan
 *   ds:0x5C3A         int32 committed cash; ds:0xBAD4 int32 working cash
 *
 * committed cash := committed cash
 *   + for each pen with field > -2 (signed): pen_price[land] * (year + 10) / 10
 *   + for each pen with a species: species_price * count * (rand % 50 + 50) / 100
 *   - loan
 *   + for each building type i = 0..3: count[i] * price[i] * (year + 5) / 10
 * working cash := committed cash
 *
 * The name sell_park_value is inferred from behavior (balance survey:
 * "Sell park: adds land, building and dino values to committed cash").
 * fn_2E46F is a one-line shim.
 *
 * src/recomp/fn_2E46F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define PEN_FIELD       0x438E
#define PEN_SPECIES     0x4392
#define PEN_COUNT       0x4394
#define PEN_STRIDE      0x14
#define SPECIES_PRICE_LO 0x4550
#define SPECIES_PRICE_HI 0x4552
#define LAND_TYPE       0x6FAE
#define PEN_PRICE       0x5A3E
#define YEAR            0xCCFC
#define BUILD_COUNT     0x6FA6
#define BUILD_PRICE     0x6875
#define LOAN_LO         0xBFBB
#define LOAN_HI         0xBFBD
#define CASH_LO         0x5C3A
#define CASH_HI         0x5C3C
#define WORK_LO         0xBAD4
#define WORK_HI         0xBAD6

// Old lifted code, kept for review:
//
// void fn_2E46F(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2E46F");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E46F_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E46F_00000C:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2E46F_0000B7;                  /* jmp 0x00B7 */
// L_fn_2E46F_000011:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_le(cpu)) goto L_fn_2E46F_000043;  /* jle 0x0043 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov bx, word ds:[0x6FAE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov dx, word ds:[0xCCFC] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0038; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
// L_fn_2E46F_000043:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2E46F_0000B6;   /* je 0x00B6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov dx, word ds:[bx+0x4552] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov ax, word ds:[bx+0x4550] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0098; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
// L_fn_2E46F_0000B6:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2E46F_0000B7:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ge(cpu)) goto L_fn_2E46F_0000BF;  /* jge 0x00BF */
//     RECOMP_TICK(cpu);
//     goto L_fn_2E46F_000011;                  /* jmp 0x0011 */
// L_fn_2E46F_0000BF:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2E46F_000114;                  /* jmp 0x0114 */
// L_fn_2E46F_0000D2:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2E46F_000114:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2E46F_0000D2;   /* jl 0x00D2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* BX = SI * 0x14: byte offset of pen SI. */
static void pen_offset(CPU *cpu)
{
    cpu->ax = cpu->si;                           /* mov ax, si */
    cpu->dx = PEN_STRIDE;                        /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                        /* imul dx */
    cpu->bx = cpu->ax;                           /* mov bx, ax */
}

/* committed cash += DX:AX */
static void add_cash(CPU *cpu)
{
    mem_write16(cpu, cpu->ds, CASH_LO, flags_add16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->ax)); /* add word ds:[0x5C3A], ax */
    mem_write16(cpu, cpu->ds, CASH_HI, flags_adc(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->dx, 16)); /* adc word ds:[0x5C3C], dx */
}

/* Linear 0x2E46F. */
void sell_park_value(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2E46F");
    push16(cpu, cpu->si);                        /* push si */
    stack_check(cpu, SEG_28FF);

    cpu->si = logic16(cpu, 0);                   /* xor si, si */
    while (1) {
        flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);

        /* land value of a pen that exists */
        pen_offset(cpu);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_FIELD)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
        if (cc_g(cpu)) {
            cpu->bx = mem_read16(cpu, cpu->ds, LAND_TYPE); /* mov bx, word ds:[0x6FAE] */
            { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_PRICE)); /* mov ax, word ds:[bx+0x5A3E] */
            cpu->dx = mem_read16(cpu, cpu->ds, YEAR); /* mov dx, word ds:[0xCCFC] */
            cpu->dx = flags_add16(cpu, cpu->dx, 0xA); /* add dx, 0xA */
            imul16(cpu, cpu->dx);                /* imul dx */
            cpu->bx = 0xA;                       /* mov bx, 0xA */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0038; recomp_div0("idiv16"); } } /* idiv bx */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            add_cash(cpu);
        }

        /* dino value of a pen with a species */
        pen_offset(cpu);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
        if (cc_ne(cpu)) {
            cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
            cpu->dx = 0x64;                      /* mov dx, 0x64 */
            push16(cpu, cpu->ax);                /* push ax */
            push16(cpu, cpu->dx);                /* push dx */
            pen_offset(cpu);
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_COUNT)); /* mov ax, word ds:[bx+0x4394] */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = cpu->si;                   /* mov ax, si */
            cpu->bx = PEN_STRIDE;                /* mov bx, 0x14 */
            push16(cpu, cpu->dx);                /* push dx */
            imul16(cpu, cpu->bx);                /* imul bx */
            cpu->bx = cpu->ax;                   /* mov bx, ax */
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)); /* mov ax, word ds:[bx+0x4392] */
            cpu->dx = 0x1A;                      /* mov dx, 0x1A */
            imul16(cpu, cpu->dx);                /* imul dx */
            cpu->bx = cpu->ax;                   /* mov bx, ax */
            cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI)); /* mov dx, word ds:[bx+0x4552] */
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO)); /* mov ax, word ds:[bx+0x4550] */
            cpu->cx = pop16(cpu);                /* pop cx */
            cpu->bx = pop16(cpu);                /* pop bx */
            far_call(cpu, SEG_28FF, fn_0163F);   /* price * count */
            push16(cpu, cpu->ax);                /* push ax */
            push16(cpu, cpu->dx);                /* push dx */
            far_call(cpu, SEG_28FF, fn_01B4D);
            cpu->bx = 0x32;                      /* mov bx, 0x32 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0098; recomp_div0("idiv16"); } } /* idiv bx */
            cpu->dx = flags_add16(cpu, cpu->dx, 0x32); /* add dx, 0x32 */
            cpu->ax = cpu->dx;                   /* mov ax, dx */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            cpu->cx = pop16(cpu);                /* pop cx */
            cpu->bx = pop16(cpu);                /* pop bx */
            far_call(cpu, SEG_28FF, fn_0163F);   /* * (rand % 50 + 50) */
            push16(cpu, cpu->dx);                /* push dx */
            push16(cpu, cpu->ax);                /* push ax */
            far_call(cpu, SEG_28FF, fn_0172F);   /* / 100 */
            add_cash(cpu);
        }

        cpu->si = inc16(cpu, cpu->si);           /* inc si */
    }

    /* committed cash -= loan */
    cpu->ax = mem_read16(cpu, cpu->ds, LOAN_HI); /* mov ax, word ds:[0xBFBD] */
    cpu->dx = mem_read16(cpu, cpu->ds, LOAN_LO); /* mov dx, word ds:[0xBFBB] */
    mem_write16(cpu, cpu->ds, CASH_LO, flags_sub16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx)); /* sub word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, CASH_HI, flags_sbb(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16)); /* sbb word ds:[0x5C3C], ax */

    /* building values */
    cpu->si = logic16(cpu, 0);                   /* xor si, si */
    while (1) {
        flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;

        cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
        cpu->dx = 0xA;                           /* mov dx, 0xA */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->bx = cpu->si;                       /* mov bx, si */
        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILD_COUNT)); /* mov ax, word ds:[bx+0x6FA6] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->bx = cpu->si;                       /* mov bx, si */
        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILD_PRICE)); /* mov ax, word ds:[bx+0x6875] */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->cx = pop16(cpu);                    /* pop cx */
        cpu->bx = pop16(cpu);                    /* pop bx */
        far_call(cpu, SEG_28FF, fn_0163F);       /* price * count */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = mem_read16(cpu, cpu->ds, YEAR); /* mov ax, word ds:[0xCCFC] */
        cpu->ax = flags_add16(cpu, cpu->ax, 0x5); /* add ax, 0x5 */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->cx = pop16(cpu);                    /* pop cx */
        cpu->bx = pop16(cpu);                    /* pop bx */
        far_call(cpu, SEG_28FF, fn_0163F);       /* * (year + 5) */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_0172F);       /* / 10 */
        add_cash(cpu);

        cpu->si = inc16(cpu, cpu->si);           /* inc si */
    }

    /* working cash = committed cash */
    cpu->ax = mem_read16(cpu, cpu->ds, CASH_HI); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = mem_read16(cpu, cpu->ds, CASH_LO); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, WORK_HI, cpu->ax); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, WORK_LO, cpu->dx); /* mov word ds:[0xBAD4], dx */
    cpu->si = pop16(cpu);                        /* pop si */
    far_return(cpu);
}

/* 0x2E46F: address shim for existing call sites. */
void fn_2E46F(CPU *cpu) { sell_park_value(cpu); }

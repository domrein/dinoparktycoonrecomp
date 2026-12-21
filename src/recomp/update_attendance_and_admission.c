/*
 * update_attendance_and_admission.c - cleaned body of fn_2B10F (linear 0x2B10F).
 *
 * Far, entry 28FF:211F. No arguments. Frame of 0x14 bytes. SI and DI saved.
 *
 * Daily attendance and admission revenue (balance survey rank 1):
 *   day factor bp-0x12 = vars+8 + rand % (2 * vars+0xC + 1) - vars+0xC
 *   admission ds:ADMISSION = quarter table ds:0xBFCB[ds:QUARTER]
 *   count dinosaurs per species (ds:SPECIES_DINOS) over the 10 pens
 *   visitors ds:VISITORS = vars+0x20
 *     + for each species present: visitors * vars+0x24 / 100
 *     + for each species with > 1 dinosaur: visitors * vars+0x28 / 100
 *     + for each occupied pen: visitors * species rating / 100
 *   visitors == 100 -> 0
 *   capacity ds:CAPACITY = parking lots ? vars+0x98 * lots : vars+0x94
 *   visitors = min(visitors, capacity * day factor)
 *   visitors = visitors * (10000 + sum of active ad slots) / 10000
 *   visitors = visitors * average pen rating / 100
 *   visitors = visitors * admission price bracket factor / 100
 *   land type set: weather factor (first year and <= 80: +10);
 *     visitors = visitors * weather / 100; else visitors = 0
 *   visitors /= 100
 *   security: visitors > guards * vars+0x9C: factor -= 10
 *   no tour guides: factor -= vars+0x150; else factor +=
 *     min(guides - 1, pens rated) * vars+0x154
 *   visitors = visitors * factor / 100
 *   hunger: visitors = visitors * (100 - vars+0xA4 * min(hunger / 7, 5)) / 100
 *   no staff at all, or event timer set with event flag clear: visitors = 0
 *   first year: visitors = visitors * vars+0x168 / 100
 *   ds:ATTEND_BFBF = visitors / max(vars+8, 1), capped at 0x20
 *   visitors total ds:VISITORS_TOTAL += visitors
 *   admission revenue = admission * visitors / 100 added to working cash
 *     and committed cash
 *
 * The name update_attendance_and_admission is inferred from behavior.
 * fn_2B10F is a one-line shim.
 *
 * src/recomp/fn_2B10F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define SPECIES_DINOS          0xBFE3   /* int16[] dinosaurs per species */
#define VARS_PTR                   0xBFC7
#define VARS_SEG                   0xBFC9
#define QUARTER                    0xCCFA
#define YEAR                       0xCCFC
#define SPECIES_COUNT              0x4742
#define PEN_SPECIES                0x4392
#define PEN_DINOS                  0x4394
#define PEN_STATE                  0x438E
#define SPECIES_RATING             0x454E
#define VISITORS_LO                0xBFDF
#define VISITORS_HI                0xBFE1
#define ADMISSION_LO               0xBF56
#define ADMISSION_HI               0xBF58
#define ADS_ACTIVE                 0xBF4E
#define PARKING_LOTS               0x6FAC
#define LAND_TYPE                  0x6FAE
#define GUARDS                     0x6F8C
#define TOUR_GUIDES                0x6F8E
#define HUNGER_LO                  0x6FC0
#define HUNGER_HI                  0x6FC2
#define STAFF_COUNT                0x6F88
#define STAFF_TYPES                0x5E63
#define EVENT_FLAG                 0xBF9B
#define EVENT_TIMER                0xBF9D
#define ATTEND_BFBF                0xBFBF
#define VISITORS_TOTAL_LO          0x6FB2
#define VISITORS_TOTAL_HI          0x6FB4
#define WORKING_CASH_LO            0xBAD4
#define WORKING_CASH_HI            0xBAD6
#define COMMITTED_CASH_LO          0x5C3A
#define COMMITTED_CASH_HI          0x5C3C
#define SPECIES_DINOS_NEG          0x401D
#define QUARTER_ADMISSION_LO_NEG   0x4035
#define QUARTER_ADMISSION_HI_NEG   0x4033
#define ADS_ACTIVE_NEG             0x40B2
#define FACTOR_HI                  (-0x2)
#define FACTOR_LO                  (-0x4)
#define BRACKET_HI                 (-0x6)
#define BRACKET_LO                 (-0x8)
#define WEATHER_HI                 (-0xA)
#define WEATHER_LO                 (-0xC)
#define RATING_SUM                 (-0xE)
#define RATING_COUNT               (-0x10)
#define DAY_FACTOR                 (-0x12)
#define STAFF_SUM                  (-0x14)
#define CAPACITY                   0xCCF8
// Old lifted code, kept for review:
//
// void fn_2B10F(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2B10F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x14)); /* sub sp, 0x14 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2B10F_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2B10F_000013:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov dx, word es:[bx+0xC] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0026; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC7)); /* mov bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)))); /* sub ax, word es:[bx+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033))); /* mov ax, word ds:[bx+-0x4033] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035))); /* mov dx, word ds:[bx+-0x4035] */
//     mem_write16(cpu, cpu->ds, 0xBF58, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF58], ax */
//     mem_write16(cpu, cpu->ds, 0xBF56, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF56], dx */
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2B10F_00009B;                  /* jmp 0x009B */
// L_fn_2B10F_000068:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2B10F_00009A;   /* je 0x009A */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov bx, word ds:[bx+0x4392] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D)), cpu->ax))); /* add word ds:[bx+-0x401D], ax */
// L_fn_2B10F_00009A:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2B10F_00009B:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2B10F_000068;   /* jl 0x0068 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov ax, word es:[bx+0x22] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20))); /* mov dx, word es:[bx+0x20] */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFE1], ax */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFDF], dx */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2B10F_0000FF;                  /* jmp 0x00FF */
// L_fn_2B10F_0000B9:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D)), 0x0); /* cmp word ds:[bx+-0x401D], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B10F_0000F2;   /* je 0x00F2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov cx, word es:[bx+0x26] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* mov bx, word es:[bx+0x24] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), cpu->ax))); /* add word ds:[0xBFDF], ax */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), cpu->dx, 16))); /* adc word ds:[0xBFE1], dx */
// L_fn_2B10F_0000F2:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D)), 0x1); /* cmp word ds:[bx+-0x401D], 0x1 */
//     if (cc_le(cpu)) goto L_fn_2B10F_0000FE;  /* jle 0x00FE */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2B10F_0000FE:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2B10F_0000FF:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp si, word ds:[0x4742] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2B10F_0000B9;   /* jl 0x00B9 */
//     goto L_fn_2B10F_000136;                  /* jmp 0x0136 */
// L_fn_2B10F_000107:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A))); /* mov cx, word es:[bx+0x2A] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28))); /* mov bx, word es:[bx+0x28] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), cpu->ax))); /* add word ds:[0xBFDF], ax */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), cpu->dx, 16))); /* adc word ds:[0xBFE1], dx */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
// L_fn_2B10F_000136:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2B10F_000107;  /* jne 0x0107 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2B10F_000192;                  /* jmp 0x0192 */
// L_fn_2B10F_00013E:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2B10F_000191;   /* je 0x0191 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454E))); /* mov bx, word ds:[bx+0x454E] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov cx, word es:[bx+0x2E] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), cpu->ax))); /* add word ds:[0xBFDF], ax */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), cpu->dx, 16))); /* adc word ds:[0xBFE1], dx */
// L_fn_2B10F_000191:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2B10F_000192:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2B10F_00013E;   /* jl 0x013E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), 0x0); /* cmp word ds:[0xBFE1], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_0001B1;  /* jne 0x01B1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), 0x64); /* cmp word ds:[0xBFDF], 0x64 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_0001B1;  /* jne 0x01B1 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
// L_fn_2B10F_0001B1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAC), 0x0); /* cmp word ds:[0x6FAC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_0001C6;  /* jne 0x01C6 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94))); /* mov ax, word es:[bx+0x94] */
//     mem_write16(cpu, cpu->ds, 0xCCF8, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCF8], ax */
//     goto L_fn_2B10F_0001D6;                  /* jmp 0x01D6 */
// L_fn_2B10F_0001C6:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98))); /* mov ax, word es:[bx+0x98] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, 0x6FAC); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[0x6FAC] */
//     mem_write16(cpu, cpu->ds, 0xCCF8, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCF8], ax */
// L_fn_2B10F_0001D6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCF8)); /* mov ax, word ds:[0xCCF8] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x12] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
//     if (cc_a(cpu)) goto L_fn_2B10F_0001F9;   /* ja 0x01F9 */
//     if (cc_b(cpu)) goto L_fn_2B10F_0001EB;   /* jb 0x01EB */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
//     if (cc_ae(cpu)) goto L_fn_2B10F_0001F9;  /* jae 0x01F9 */
// L_fn_2B10F_0001EB:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCF8)); /* mov ax, word ds:[0xCCF8] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x12] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
// L_fn_2B10F_0001F9:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x2710)); /* mov word ss:[bp+-0x4], 0x2710 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2B10F_00022F;                  /* jmp 0x022F */
// L_fn_2B10F_000207:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40B2)), 0x0); /* cmp word ds:[bx+-0x40B2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B10F_00022E;   /* je 0x022E */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov dx, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* add word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax, 16))); /* adc word ss:[bp+-0x2], ax */
// L_fn_2B10F_00022E:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2B10F_00022F:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2B10F_000207;   /* jl 0x0207 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov cx, word ss:[bp+-0x2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x2710);            /* mov dx, 0x2710 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2B10F_0002AA;                  /* jmp 0x02AA */
// L_fn_2B10F_000276:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_e(cpu)) goto L_fn_2B10F_0002A9;   /* je 0x02A9 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)), 0x0); /* cmp word ds:[bx+0x4394], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B10F_0002A9;   /* je 0x02A9 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), cpu->ax))); /* add word ss:[bp+-0xE], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
// L_fn_2B10F_0002A9:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2B10F_0002AA:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2B10F_000276;   /* jl 0x0276 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_2B10F_0002BC;  /* jge 0x02BC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     goto L_fn_2B10F_0002E5;                  /* jmp 0x02E5 */
// L_fn_2B10F_0002BC:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x0); /* cmp word ss:[bp+-0x10], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B10F_0002E0;   /* je 0x02E0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02C6; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x10] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add ax, word ds:[0xBFC7] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38))); /* mov ax, word es:[bx+0x38] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     goto L_fn_2B10F_0002E5;                  /* jmp 0x02E5 */
// L_fn_2B10F_0002E0:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
// L_fn_2B10F_0002E5:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x46))); /* mov ax, word es:[bx+0x46] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x44))); /* mov dx, word es:[bx+0x44] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
//     if (cc_b(cpu)) goto L_fn_2B10F_00034A;   /* jb 0x034A */
//     if (cc_ne(cpu)) goto L_fn_2B10F_000335;  /* jne 0x0335 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
//     if (cc_b(cpu)) goto L_fn_2B10F_00034A;   /* jb 0x034A */
// L_fn_2B10F_000335:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4A))); /* mov ax, word es:[bx+0x4A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x48))); /* mov dx, word es:[bx+0x48] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     goto L_fn_2B10F_0003D2;                  /* jmp 0x03D2 */
// L_fn_2B10F_00034A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4E))); /* mov ax, word es:[bx+0x4E] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4C))); /* mov dx, word es:[bx+0x4C] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
//     if (cc_b(cpu)) goto L_fn_2B10F_000378;   /* jb 0x0378 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_000364;  /* jne 0x0364 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
//     if (cc_b(cpu)) goto L_fn_2B10F_000378;   /* jb 0x0378 */
// L_fn_2B10F_000364:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x52))); /* mov ax, word es:[bx+0x52] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x50))); /* mov dx, word es:[bx+0x50] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     goto L_fn_2B10F_0003D2;                  /* jmp 0x03D2 */
// L_fn_2B10F_000378:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x56))); /* mov ax, word es:[bx+0x56] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x54))); /* mov dx, word es:[bx+0x54] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
//     if (cc_b(cpu)) goto L_fn_2B10F_0003A6;   /* jb 0x03A6 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_000392;  /* jne 0x0392 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
//     if (cc_b(cpu)) goto L_fn_2B10F_0003A6;   /* jb 0x03A6 */
// L_fn_2B10F_000392:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5A))); /* mov ax, word es:[bx+0x5A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x58))); /* mov dx, word es:[bx+0x58] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     goto L_fn_2B10F_0003D2;                  /* jmp 0x03D2 */
// L_fn_2B10F_0003A6:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5E))); /* mov ax, word es:[bx+0x5E] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5C))); /* mov dx, word es:[bx+0x5C] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
//     if (cc_b(cpu)) goto L_fn_2B10F_0003D2;   /* jb 0x03D2 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_0003C0;  /* jne 0x03C0 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
//     if (cc_b(cpu)) goto L_fn_2B10F_0003D2;   /* jb 0x03D2 */
// L_fn_2B10F_0003C0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x62))); /* mov ax, word es:[bx+0x62] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x60))); /* mov dx, word es:[bx+0x60] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
// L_fn_2B10F_0003D2:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov cx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
//     if (cc_le(cpu)) goto L_fn_2B10F_00046D;  /* jle 0x046D */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xCCFA))); /* add bx, word ds:[0xCCFA] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x66))); /* mov ax, word es:[bx+0x66] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x64))); /* mov dx, word es:[bx+0x64] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x0); /* cmp word ds:[0xCCFC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_000452;  /* jne 0x0452 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
//     if (cc_a(cpu)) goto L_fn_2B10F_000452;   /* ja 0x0452 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_00044A;  /* jne 0x044A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x50); /* cmp word ss:[bp+-0xC], 0x50 */
//     if (cc_a(cpu)) goto L_fn_2B10F_000452;   /* ja 0x0452 */
// L_fn_2B10F_00044A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x14))); /* add word ss:[bp+-0xC], 0x14 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0, 16))); /* adc word ss:[bp+-0xA], 0x0 */
// L_fn_2B10F_000452:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov bx, word ss:[bp+-0xC] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     goto L_fn_2B10F_000479;                  /* jmp 0x0479 */
// L_fn_2B10F_00046D:;
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
// L_fn_2B10F_000479:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x64)); /* mov word ss:[bp+-0x4], 0x64 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8C)); /* mov ax, word ds:[0x6F8C] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9E))); /* mov dx, word es:[bx+0x9E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9C))); /* mov ax, word es:[bx+0x9C] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
//     if (cc_a(cpu)) goto L_fn_2B10F_0004CF;   /* ja 0x04CF */
//     if (cc_b(cpu)) goto L_fn_2B10F_0004C7;   /* jb 0x04C7 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
//     if (cc_ae(cpu)) goto L_fn_2B10F_0004CF;  /* jae 0x04CF */
// L_fn_2B10F_0004C7:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* sub word ss:[bp+-0x4], 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0, 16))); /* sbb word ss:[bp+-0x2], 0x0 */
// L_fn_2B10F_0004CF:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8E), 0x0); /* cmp word ds:[0x6F8E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_0004EC;  /* jne 0x04EC */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x152))); /* mov ax, word es:[bx+0x152] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x150))); /* mov dx, word es:[bx+0x150] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* sub word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax, 16))); /* sbb word ss:[bp+-0x2], ax */
//     goto L_fn_2B10F_00051C;                  /* jmp 0x051C */
// L_fn_2B10F_0004EC:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8E)); /* mov ax, word ds:[0x6F8E] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
//     if (cc_le(cpu)) goto L_fn_2B10F_0004FA;  /* jle 0x04FA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     goto L_fn_2B10F_0004FE;                  /* jmp 0x04FE */
// L_fn_2B10F_0004FA:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8E)); /* mov ax, word ds:[0x6F8E] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
// L_fn_2B10F_0004FE:;
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x156))); /* mov dx, word es:[bx+0x156] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x154))); /* mov ax, word es:[bx+0x154] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
// L_fn_2B10F_00051C:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov cx, word ss:[bp+-0x2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2)); /* push word ds:[0x6FC2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0)); /* push word ds:[0x6FC0] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_b(cpu)) goto L_fn_2B10F_00057B;   /* jb 0x057B */
//     if (cc_a(cpu)) goto L_fn_2B10F_000574;   /* ja 0x0574 */
//     flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
//     if (cc_be(cpu)) goto L_fn_2B10F_00057B;  /* jbe 0x057B */
// L_fn_2B10F_000574:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     goto L_fn_2B10F_00058F;                  /* jmp 0x058F */
// L_fn_2B10F_00057B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2)); /* push word ds:[0x6FC2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0)); /* push word ds:[0x6FC0] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
// L_fn_2B10F_00058F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA6))); /* mov dx, word es:[bx+0xA6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA4))); /* mov ax, word es:[bx+0xA4] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
//     cpu->cx = (uint16_t)(0x64);              /* mov cx, 0x64 */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, cpu->dx, 16)); /* sbb bx, dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2B10F_0005E0;                  /* jmp 0x05E0 */
// L_fn_2B10F_0005D4:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), cpu->ax))); /* add word ss:[bp+-0x14], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2B10F_0005E0:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2B10F_0005D4;   /* jl 0x05D4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x0); /* cmp word ss:[bp+-0x14], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_0005F8;  /* jne 0x05F8 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
// L_fn_2B10F_0005F8:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B10F_000612;   /* je 0x0612 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9B), 0x0); /* cmp word ds:[0xBF9B], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_000612;  /* jne 0x0612 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
// L_fn_2B10F_000612:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x0); /* cmp word ds:[0xCCFC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B10F_000655;  /* jne 0x0655 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16A))); /* mov cx, word es:[bx+0x16A] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x168))); /* mov bx, word es:[bx+0x168] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
//     mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
// L_fn_2B10F_000655:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_l(cpu)) goto L_fn_2B10F_000677;   /* jl 0x0677 */
//     if (cc_g(cpu)) goto L_fn_2B10F_000669;   /* jg 0x0669 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
//     if (cc_be(cpu)) goto L_fn_2B10F_000677;  /* jbe 0x0677 */
// L_fn_2B10F_000669:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     goto L_fn_2B10F_00067C;                  /* jmp 0x067C */
// L_fn_2B10F_000677:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_2B10F_00067C:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_a(cpu)) goto L_fn_2B10F_0006CE;   /* ja 0x06CE */
//     if (cc_b(cpu)) goto L_fn_2B10F_000696;   /* jb 0x0696 */
//     flags_cmp16(cpu, cpu->ax, 0x20);         /* cmp ax, 0x20 */
//     if (cc_ae(cpu)) goto L_fn_2B10F_0006CE;  /* jae 0x06CE */
// L_fn_2B10F_000696:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_l(cpu)) goto L_fn_2B10F_0006B8;   /* jl 0x06B8 */
//     if (cc_g(cpu)) goto L_fn_2B10F_0006AA;   /* jg 0x06AA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
//     if (cc_be(cpu)) goto L_fn_2B10F_0006B8;  /* jbe 0x06B8 */
// L_fn_2B10F_0006AA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     goto L_fn_2B10F_0006BD;                  /* jmp 0x06BD */
// L_fn_2B10F_0006B8:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_2B10F_0006BD:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     goto L_fn_2B10F_0006D1;                  /* jmp 0x06D1 */
// L_fn_2B10F_0006CE:;
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
// L_fn_2B10F_0006D1:;
//     mem_write16(cpu, cpu->ds, 0xBFBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBF], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov ax, word ds:[0xBFE1] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov dx, word ds:[0xBFDF] */
//     mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FB2), cpu->dx))); /* add word ds:[0x6FB2], dx */
//     mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x6FB4), cpu->ax, 16))); /* adc word ds:[0x6FB4], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov cx, word ds:[0xBFE1] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov bx, word ds:[0xBFDF] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF58)); /* mov dx, word ds:[0xBF58] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF56)); /* mov ax, word ds:[0xBF56] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov bx, word ds:[0xBAD6] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov cx, word ds:[0xBAD4] */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->bx)); /* mov word ds:[0xBAD6], bx */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->cx)); /* mov word ds:[0xBAD4], cx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov cx, word ds:[0xBFE1] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov bx, word ds:[0xBFDF] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF58)); /* mov dx, word ds:[0xBF58] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF56)); /* mov ax, word ds:[0xBF56] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov bx, word ds:[0x5C3C] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov cx, word ds:[0x5C3A] */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->bx)); /* mov word ds:[0x5C3C], bx */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->cx)); /* mov word ds:[0x5C3A], cx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void update_attendance_and_admission(CPU *cpu)
{
    /* Prologue: frame of 0x14 bytes, SI and DI saved, stack check. */
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2B10F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x14)); /* sub sp, 0x14 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    /* Random weather/day factor: vars+8 + rand % (2 * vars+0xC + 1) - vars+0xC. */
    far_call(cpu, SEG_28FF, fn_01B4D);       /* call 0000:1B4D */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov dx, word es:[bx+0xC] */
    cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
    cpu->dx = inc16(cpu, cpu->dx); /* inc dx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0026; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, VARS_PTR)); /* mov bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)))); /* sub ax, word es:[bx+0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + DAY_FACTOR), (uint16_t)(cpu->ax)); /* mov word ss:[bp+DAY_FACTOR], ax */
    /* Ticket price for the month ds:MONTH_INDEX (int32 table). */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, QUARTER)); /* mov bx, word ds:[QUARTER] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - QUARTER_ADMISSION_HI_NEG))); /* mov ax, word ds:[bx+-QUARTER_ADMISSION_HI_NEG] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - QUARTER_ADMISSION_LO_NEG))); /* mov dx, word ds:[bx+-QUARTER_ADMISSION_LO_NEG] */
    mem_write16(cpu, cpu->ds, ADMISSION_HI, (uint16_t)(cpu->ax)); /* mov word ds:[ADMISSION_HI], ax */
    mem_write16(cpu, cpu->ds, ADMISSION_LO, (uint16_t)(cpu->dx)); /* mov word ds:[ADMISSION_LO], dx */
    /* Clear the per-species dinosaur counts ds:SPECIES_DINOS[20]. */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SPECIES_DINOS);            /* mov ax, 0xBFE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05000);       /* call 0000:5000 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Count dinosaurs per species over the 10 pens. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+PEN_SPECIES], 0xFFFF */
        if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_DINOS))); /* mov ax, word ds:[bx+PEN_DINOS] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES))); /* mov bx, word ds:[bx+PEN_SPECIES] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - SPECIES_DINOS_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SPECIES_DINOS_NEG)), cpu->ax))); /* add word ds:[bx+-SPECIES_DINOS_NEG], ax */
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* Attendance base: vars+0x20 (int32). */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov ax, word es:[bx+0x22] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20))); /* mov dx, word es:[bx+0x20] */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_HI], ax */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_LO], dx */
    cpu->di = logic16(cpu, 0); /* xor di, di */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Each species present adds vars+0x24 * base / 100; count species with > 1. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, SPECIES_COUNT)); /* cmp si, word ds:[SPECIES_COUNT] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SPECIES_DINOS_NEG)), 0x0); /* cmp word ds:[bx+-SPECIES_DINOS_NEG], 0x0 */
        if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov cx, word es:[bx+0x26] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* mov bx, word es:[bx+0x24] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO), cpu->ax))); /* add word ds:[VISITORS_LO], ax */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI), cpu->dx, 16))); /* adc word ds:[VISITORS_HI], dx */
        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SPECIES_DINOS_NEG)), 0x1); /* cmp word ds:[bx+-SPECIES_DINOS_NEG], 0x1 */
        if (!cc_le(cpu)) {
    cpu->di = inc16(cpu, cpu->di); /* inc di */
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* Each species with more than one dinosaur adds vars+0x28 * base / 100. */
    for (;;) {
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
        RECOMP_TICK(cpu);
        if (!cc_ne(cpu)) {
            break;
        }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A))); /* mov cx, word es:[bx+0x2A] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28))); /* mov bx, word es:[bx+0x28] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO), cpu->ax))); /* add word ds:[VISITORS_LO], ax */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI), cpu->dx, 16))); /* adc word ds:[VISITORS_HI], dx */
    cpu->di = dec16(cpu, cpu->di); /* dec di */
    }
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Each occupied pen adds base * species rating / 100. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+PEN_SPECIES], 0xFFFF */
        if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_RATING))); /* mov bx, word ds:[bx+SPECIES_RATING] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, VARS_SEG)); /* mov es, word ds:[VARS_SEG] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, VARS_PTR))); /* add bx, word ds:[VARS_PTR] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov cx, word es:[bx+0x2E] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO), cpu->ax))); /* add word ds:[VISITORS_LO], ax */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI), cpu->dx, 16))); /* adc word ds:[VISITORS_HI], dx */
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* Attendance of exactly 100 becomes 0. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI), 0x0); /* cmp word ds:[VISITORS_HI], 0x0 */
    if (cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO), 0x64); /* cmp word ds:[VISITORS_LO], 0x64 */
        if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(0x0)); /* mov word ds:[VISITORS_HI], 0x0 */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(0x0)); /* mov word ds:[VISITORS_LO], 0x0 */
        }
    }
    /* Capacity: vars+0x94, or vars+0x98 * ds:PARK_LEVEL. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PARKING_LOTS), 0x0); /* cmp word ds:[PARKING_LOTS], 0x0 */
    if (cc_e(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94))); /* mov ax, word es:[bx+0x94] */
    mem_write16(cpu, cpu->ds, CAPACITY, (uint16_t)(cpu->ax)); /* mov word ds:[CAPACITY], ax */
    } else {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98))); /* mov ax, word es:[bx+0x98] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, PARKING_LOTS); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[PARKING_LOTS] */
    mem_write16(cpu, cpu->ds, CAPACITY, (uint16_t)(cpu->ax)); /* mov word ds:[CAPACITY], ax */
    }
    /* Cap attendance at capacity * day factor. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CAPACITY)); /* mov ax, word ds:[CAPACITY] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DAY_FACTOR)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+DAY_FACTOR] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* cmp dx, word ds:[VISITORS_HI] */
    if (!cc_a(cpu)) {
        if (cc_b(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CAPACITY)); /* mov ax, word ds:[CAPACITY] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DAY_FACTOR)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+DAY_FACTOR] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
        } else {
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* cmp ax, word ds:[VISITORS_LO] */
            if (!cc_ae(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CAPACITY)); /* mov ax, word ds:[CAPACITY] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + DAY_FACTOR)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+DAY_FACTOR] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
            }
        }
    }
    /* Local int32 = 10000 + sum of vars+0x10 for each active ds:ADS_ACTIVE[4]. */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI), (uint16_t)(0x0)); /* mov word ss:[bp+FACTOR_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO), (uint16_t)(0x2710)); /* mov word ss:[bp+FACTOR_LO], 0x2710 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - ADS_ACTIVE_NEG)), 0x0); /* cmp word ds:[bx+-ADS_ACTIVE_NEG], 0x0 */
        if (!cc_e(cpu)) {
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, VARS_SEG)); /* mov es, word ds:[VARS_SEG] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, VARS_PTR))); /* add bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov dx, word es:[bx+0x10] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO)), cpu->dx))); /* add word ss:[bp+FACTOR_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI)), cpu->ax, 16))); /* adc word ss:[bp+FACTOR_HI], ax */
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* attendance = attendance * local / 10000. */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI))); /* mov cx, word ss:[bp+FACTOR_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO))); /* mov bx, word ss:[bp+FACTOR_LO] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x2710);            /* mov dx, 0x2710 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    /* Average pen rating over built, non-empty pens. */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_COUNT), (uint16_t)(0x0)); /* mov word ss:[bp+RATING_COUNT], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM), (uint16_t)(0x0)); /* mov word ss:[bp+RATING_SUM], 0x0 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE)), 0xFFFE); /* cmp word ds:[bx+PEN_STATE], 0xFFFE */
        if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_DINOS)), 0x0); /* cmp word ds:[bx+PEN_DINOS], 0x0 */
            if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_STATE))); /* mov ax, word ds:[bx+PEN_STATE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM)), cpu->ax))); /* add word ss:[bp+RATING_SUM], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_COUNT), inc16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_COUNT)))); /* inc word ss:[bp+RATING_COUNT] */
            }
        }
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM)), 0x0); /* cmp word ss:[bp+RATING_SUM], 0x0 */
    if (!cc_ge(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM), (uint16_t)(0x0)); /* mov word ss:[bp+RATING_SUM], 0x0 */
    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_COUNT)), 0x0); /* cmp word ss:[bp+RATING_COUNT], 0x0 */
        if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM))); /* mov ax, word ss:[bp+RATING_SUM] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_COUNT)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02C6; recomp_div0("idiv16"); } } /* idiv word ss:[bp+RATING_COUNT] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, VARS_SEG)); /* mov es, word ds:[VARS_SEG] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, VARS_PTR))); /* add ax, word ds:[VARS_PTR] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38))); /* mov ax, word es:[bx+0x38] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM), (uint16_t)(cpu->ax)); /* mov word ss:[bp+RATING_SUM], ax */
        } else {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM), (uint16_t)(0x0)); /* mov word ss:[bp+RATING_SUM], 0x0 */
        }
    }
    /* attendance = attendance * average rating / 100. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_SUM))); /* mov ax, word ss:[bp+RATING_SUM] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    /* Admission price bracket from the month's ticket price: first threshold
     * (vars+0x44/0x4C/0x54/0x5C) the price is >= selects the factor. */
    int bracket1;
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x46))); /* mov ax, word es:[bx+0x46] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x44))); /* mov dx, word es:[bx+0x44] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ADMISSION_HI)); /* cmp ax, word ds:[ADMISSION_HI] */
    if (cc_b(cpu)) {
        bracket1 = 0;
    } else if (cc_ne(cpu)) {
        bracket1 = 1;
    } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, ADMISSION_LO)); /* cmp dx, word ds:[ADMISSION_LO] */
        bracket1 = !cc_b(cpu);
    }
    if (bracket1) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4A))); /* mov ax, word es:[bx+0x4A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x48))); /* mov dx, word es:[bx+0x48] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+BRACKET_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+BRACKET_LO], dx */
    } else {
        int bracket2;
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4E))); /* mov ax, word es:[bx+0x4E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4C))); /* mov dx, word es:[bx+0x4C] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ADMISSION_HI)); /* cmp ax, word ds:[ADMISSION_HI] */
        if (cc_b(cpu)) {
            bracket2 = 0;
        } else if (cc_ne(cpu)) {
            bracket2 = 1;
        } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, ADMISSION_LO)); /* cmp dx, word ds:[ADMISSION_LO] */
            bracket2 = !cc_b(cpu);
        }
        if (bracket2) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x52))); /* mov ax, word es:[bx+0x52] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x50))); /* mov dx, word es:[bx+0x50] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+BRACKET_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+BRACKET_LO], dx */
        } else {
            int bracket3;
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x56))); /* mov ax, word es:[bx+0x56] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x54))); /* mov dx, word es:[bx+0x54] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ADMISSION_HI)); /* cmp ax, word ds:[ADMISSION_HI] */
            if (cc_b(cpu)) {
                bracket3 = 0;
            } else if (cc_ne(cpu)) {
                bracket3 = 1;
            } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, ADMISSION_LO)); /* cmp dx, word ds:[ADMISSION_LO] */
                bracket3 = !cc_b(cpu);
            }
            if (bracket3) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5A))); /* mov ax, word es:[bx+0x5A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x58))); /* mov dx, word es:[bx+0x58] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+BRACKET_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+BRACKET_LO], dx */
            } else {
                int bracket4;
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5E))); /* mov ax, word es:[bx+0x5E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5C))); /* mov dx, word es:[bx+0x5C] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ADMISSION_HI)); /* cmp ax, word ds:[ADMISSION_HI] */
                if (cc_b(cpu)) {
                    bracket4 = 0;
                } else if (cc_ne(cpu)) {
                    bracket4 = 1;
                } else {
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, ADMISSION_LO)); /* cmp dx, word ds:[ADMISSION_LO] */
                    bracket4 = !cc_b(cpu);
                }
                if (bracket4) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x62))); /* mov ax, word es:[bx+0x62] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x60))); /* mov dx, word es:[bx+0x60] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+BRACKET_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+BRACKET_LO], dx */
                }
            }
        }
    }
    /* attendance = attendance * bracket factor / 100. */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_HI))); /* mov cx, word ss:[bp+BRACKET_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + BRACKET_LO))); /* mov bx, word ss:[bp+BRACKET_LO] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    /* Weather ds:WEATHER. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LAND_TYPE), 0xFFFF); /* cmp word ds:[LAND_TYPE], 0xFFFF */
    if (!cc_le(cpu)) {
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, QUARTER)); /* mov bx, word ds:[QUARTER] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, QUARTER))); /* add bx, word ds:[QUARTER] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, LAND_TYPE))); /* add bx, word ds:[LAND_TYPE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, VARS_SEG)); /* mov es, word ds:[VARS_SEG] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, VARS_PTR))); /* add bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x66))); /* mov ax, word es:[bx+0x66] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x64))); /* mov dx, word es:[bx+0x64] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_HI), (uint16_t)(cpu->ax)); /* mov word ss:[bp+WEATHER_HI], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_LO), (uint16_t)(cpu->dx)); /* mov word ss:[bp+WEATHER_LO], dx */
        /* First month: weather factor <= 80 gets +10. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, YEAR), 0x0); /* cmp word ds:[YEAR], 0x0 */
        if (cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_HI)), 0x0); /* cmp word ss:[bp+WEATHER_HI], 0x0 */
            if (!cc_a(cpu)) {
                if (cc_ne(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_LO)), 0x14))); /* add word ss:[bp+WEATHER_LO], 0x14 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_HI)), 0x0, 16))); /* adc word ss:[bp+WEATHER_HI], 0x0 */
                } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_LO)), 0x50); /* cmp word ss:[bp+WEATHER_LO], 0x50 */
                    if (!cc_a(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_LO)), 0x14))); /* add word ss:[bp+WEATHER_LO], 0x14 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_HI)), 0x0, 16))); /* adc word ss:[bp+WEATHER_HI], 0x0 */
                    }
                }
            }
        }
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_HI))); /* mov cx, word ss:[bp+WEATHER_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + WEATHER_LO))); /* mov bx, word ss:[bp+WEATHER_LO] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    } else {
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(0x0)); /* mov word ds:[VISITORS_HI], 0x0 */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(0x0)); /* mov word ds:[VISITORS_LO], 0x0 */
    }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI), (uint16_t)(0x0)); /* mov word ss:[bp+FACTOR_HI], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO), (uint16_t)(0x64)); /* mov word ss:[bp+FACTOR_LO], 0x64 */
    /* Food / concession factor. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, GUARDS)); /* mov ax, word ds:[GUARDS] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9E))); /* mov dx, word es:[bx+0x9E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9C))); /* mov ax, word es:[bx+0x9C] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* cmp dx, word ds:[VISITORS_HI] */
    if (!cc_a(cpu)) {
        if (cc_b(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO)), 0xA))); /* sub word ss:[bp+FACTOR_LO], 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI)), 0x0, 16))); /* sbb word ss:[bp+FACTOR_HI], 0x0 */
        } else {
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* cmp ax, word ds:[VISITORS_LO] */
            if (!cc_ae(cpu)) {
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO)), 0xA))); /* sub word ss:[bp+FACTOR_LO], 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI)), 0x0, 16))); /* sbb word ss:[bp+FACTOR_HI], 0x0 */
            }
        }
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, TOUR_GUIDES), 0x0); /* cmp word ds:[TOUR_GUIDES], 0x0 */
    if (cc_e(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x152))); /* mov ax, word es:[bx+0x152] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x150))); /* mov dx, word es:[bx+0x150] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO)), cpu->dx))); /* sub word ss:[bp+FACTOR_LO], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI)), cpu->ax, 16))); /* sbb word ss:[bp+FACTOR_HI], ax */
    } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, TOUR_GUIDES)); /* mov ax, word ds:[TOUR_GUIDES] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_COUNT))); /* cmp ax, word ss:[bp+RATING_COUNT] */
        if (!cc_le(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + RATING_COUNT))); /* mov ax, word ss:[bp+RATING_COUNT] */
        } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, TOUR_GUIDES)); /* mov ax, word ds:[TOUR_GUIDES] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        }
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x156))); /* mov dx, word es:[bx+0x156] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x154))); /* mov ax, word es:[bx+0x154] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO)), cpu->ax))); /* add word ss:[bp+FACTOR_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI)), cpu->dx, 16))); /* adc word ss:[bp+FACTOR_HI], dx */
    }
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_HI))); /* mov cx, word ss:[bp+FACTOR_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + FACTOR_LO))); /* mov bx, word ss:[bp+FACTOR_LO] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, HUNGER_HI)); /* push word ds:[HUNGER_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, HUNGER_LO)); /* push word ds:[HUNGER_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    /* Day-of-week factor: days % 7, at most 5. */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_b(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, HUNGER_HI)); /* push word ds:[HUNGER_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, HUNGER_LO)); /* push word ds:[HUNGER_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    } else {
        if (cc_a(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
        } else {
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
            if (!cc_be(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
            } else {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, HUNGER_HI)); /* push word ds:[HUNGER_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, HUNGER_LO)); /* push word ds:[HUNGER_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
            }
        }
    }
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA6))); /* mov dx, word es:[bx+0xA6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA4))); /* mov ax, word es:[bx+0xA4] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    cpu->bx = logic16(cpu, 0); /* xor bx, bx */
    cpu->cx = (uint16_t)(0x64);              /* mov cx, 0x64 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, cpu->dx, 16)); /* sbb bx, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SUM), (uint16_t)(0x0)); /* mov word ss:[bp+STAFF_SUM], 0x0 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Sum of ds:STAFF_COUNT over ds:STAFF_TYPES entries; zero sum -> attendance 0. */
    for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp si, word ds:[STAFF_TYPES] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))); /* mov ax, word ds:[bx+STAFF_COUNT] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SUM), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SUM)), cpu->ax))); /* add word ss:[bp+STAFF_SUM], ax */
    cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + STAFF_SUM)), 0x0); /* cmp word ss:[bp+STAFF_SUM], 0x0 */
    if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(0x0)); /* mov word ds:[VISITORS_HI], 0x0 */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(0x0)); /* mov word ds:[VISITORS_LO], 0x0 */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, EVENT_TIMER), 0x0); /* cmp word ds:[EVENT_TIMER], 0x0 */
    if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, EVENT_FLAG), 0x0); /* cmp word ds:[EVENT_FLAG], 0x0 */
        if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(0x0)); /* mov word ds:[VISITORS_HI], 0x0 */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(0x0)); /* mov word ds:[VISITORS_LO], 0x0 */
        }
    }
    /* First month multiplier. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, YEAR), 0x0); /* cmp word ds:[YEAR], 0x0 */
    if (cc_e(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16A))); /* mov cx, word es:[bx+0x16A] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x168))); /* mov bx, word es:[bx+0x168] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov dx, word ds:[VISITORS_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, VISITORS_HI, (uint16_t)(cpu->dx)); /* mov word ds:[VISITORS_HI], dx */
    mem_write16(cpu, cpu->ds, VISITORS_LO, (uint16_t)(cpu->ax)); /* mov word ds:[VISITORS_LO], ax */
    }
    /* Divisor: vars+8 (int32), at least 1. */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
    if (cc_l(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    } else {
        if (cc_g(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
        } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
            if (cc_be(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
            } else {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
            }
        }
    }
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (!cc_a(cpu)) {
        if (cc_b(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
            if (cc_l(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
            } else {
                if (cc_g(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
                    if (cc_be(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                    } else {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                    }
                }
            }
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
        } else {
    flags_cmp16(cpu, cpu->ax, 0x20);         /* cmp ax, 0x20 */
            if (!cc_ae(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
                if (cc_l(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                } else {
                    if (cc_g(cpu)) {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
                        if (cc_be(cpu)) {
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                        } else {
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[VARS_PTR] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                        }
                    }
                }
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* push word ds:[VISITORS_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* push word ds:[VISITORS_LO] */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
            } else {
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
            }
        }
    } else {
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    }
    mem_write16(cpu, cpu->ds, ATTEND_BFBF, (uint16_t)(cpu->ax)); /* mov word ds:[ATTEND_BFBF], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov ax, word ds:[VISITORS_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov dx, word ds:[VISITORS_LO] */
    mem_write16(cpu, cpu->ds, VISITORS_TOTAL_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, VISITORS_TOTAL_LO), cpu->dx))); /* add word ds:[VISITORS_TOTAL_LO], dx */
    mem_write16(cpu, cpu->ds, VISITORS_TOTAL_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, VISITORS_TOTAL_HI), cpu->ax, 16))); /* adc word ds:[VISITORS_TOTAL_HI], ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov cx, word ds:[VISITORS_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov bx, word ds:[VISITORS_LO] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, ADMISSION_HI)); /* mov dx, word ds:[ADMISSION_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ADMISSION_LO)); /* mov ax, word ds:[ADMISSION_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_HI)); /* mov bx, word ds:[WORKING_CASH_HI] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, WORKING_CASH_LO)); /* mov cx, word ds:[WORKING_CASH_LO] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(cpu->bx)); /* mov word ds:[WORKING_CASH_HI], bx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(cpu->cx)); /* mov word ds:[WORKING_CASH_LO], cx */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_HI)); /* mov cx, word ds:[VISITORS_HI] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov bx, word ds:[VISITORS_LO] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, ADMISSION_HI)); /* mov dx, word ds:[ADMISSION_HI] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ADMISSION_LO)); /* mov ax, word ds:[ADMISSION_LO] */
    far_call(cpu, SEG_28FF, fn_0163F);       /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_01736);       /* call 0000:1736 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov bx, word ds:[COMMITTED_CASH_HI] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov cx, word ds:[COMMITTED_CASH_LO] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_HI, (uint16_t)(cpu->bx)); /* mov word ds:[COMMITTED_CASH_HI], bx */
    mem_write16(cpu, cpu->ds, COMMITTED_CASH_LO, (uint16_t)(cpu->cx)); /* mov word ds:[COMMITTED_CASH_LO], cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}




void fn_2B10F(CPU *cpu) { update_attendance_and_admission(cpu); }

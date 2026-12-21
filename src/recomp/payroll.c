/*
 * payroll.c - cleaned body of fn_2B864 (linear 0x2B864).
 *
 * Far, entry 28FF:2874. No arguments. Frame of 0x78 bytes:
 *   ss:[bp-0x4]   int32 cash_before = working cash ds:0xBAD4
 *   ss:[bp-0x8]   int32 pay        = wage / 4 (one employee's pay)
 *   ss:[bp-0x6C]  message buffer for sprintf
 *   ss:[bp-0x78]  int16 unpaid[6], a copy of the staff counts ds:0x6F88
 * SI and DI are saved. DI counts the employees paid in the current pass.
 *
 *   if ds:0xBF97 != 0 (a staff member is being hired, inferred):
 *       staff ds:0x6F88[ds:0xBF99]++ and saved copy ds:0xB9F6[ds:0xBF99]++
 *   unpaid[0..5] = copy of ds:0x6F88 (12 bytes, fn_04FB8)
 *   repeat passes over staff types si = 0 .. ds:0x5E63 - 1:
 *     pay = (int32)wage ds:0x5D49[si] / 4          (fn_0172F)
 *     if unpaid[si] == 0: next type
 *     if committed cash ds:0x5C3A > pay (signed 32-bit):
 *         committed cash -= pay; working cash -= pay; unpaid[si]--; paid++
 *     else:
 *         message string 0x1B "Due to lack of payment, %d %s%s quit."
 *           with unpaid[si], the staff name ds:0x5D4B[si], and " have"
 *           (ds:0x7085) if unpaid[si] > 1, else " has" (ds:0x708C)
 *         staff ds:0x6F88[si] -= unpaid[si]; ds:0xB9F6[si] -= unpaid[si];
 *         unpaid[si] = 0
 *   while a pass paid at least one employee
 *   ledger ds:0xC3FB[month ds:0xCCFE] += cash_before - working cash
 *   if ds:0xBF97 != 0:
 *       if staff ds:0x6F88[ds:0xBF99] == 0: ds:0xBF97 = 0
 *       else: staff ds:0x6F88[ds:0xBF99]--;
 *             if saved ds:0xB9F6[ds:0xBF99] != 0: ds:0xB9F6[ds:0xBF99]--
 *
 * ds:0x5D49 is the staff table (stride 0x36: +0 wage, +2 far ptr name).
 * ds:0xC3FB is 0x10000 - 0x3C05. Caller: the simulation step fn_2DC93
 * (recomp_014.c).
 *
 * The name payroll is inferred from behavior. fn_2B864 is a one-line shim.
 *
 * src/recomp/fn_2B864_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define STAFF_COUNT     0x6F88   /* int16[6] staff counts */
#define SAVED_STAFF     0xB9F6   /* int16[6] saved staff counts (0x10000 - 0x460A) */
#define STAFF_TYPES     0x5E63   /* number of staff types */
#define STAFF_TABLE     0x5D49   /* staff records, stride 0x36 */
#define STAFF_NAME      0x5D4B   /* far pointer to the staff name, +2 */
#define CASH_LO         0x5C3A   /* int32 committed cash */
#define CASH_HI         0x5C3C
#define WORK_LO         0xBAD4   /* int32 working cash */
#define WORK_HI         0xBAD6
#define HIRE_PENDING    0xBF97   /* nonzero while a staff member is hired (inferred) */
#define HIRE_TYPE       0xBF99   /* staff type being hired (inferred) */
#define MONTH           0xCCFE
#define LEDGER_LO       0xC3FB   /* int32[12] monthly ledger (0x10000 - 0x3C05) */
#define STR_HAVE        0x7085   /* " have" */
#define STR_HAS         0x708C   /* " has" */
#define STR_QUIT        0x1B
#define LOCAL_BEFORE_LO (-0x4)
#define LOCAL_BEFORE_HI (-0x2)
#define LOCAL_PAY_LO    (-0x8)
#define LOCAL_PAY_HI    (-0x6)
#define LOCAL_BUFFER    (-0x6C)
#define LOCAL_UNPAID    (-0x78)

// Old lifted code, kept for review:
//
// void fn_2B864(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2B864");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x78)); /* sub sp, 0x78 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2B864_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2B864_000013:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B864_00003E;   /* je 0x003E */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0x6F88] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x460A] */
// L_fn_2B864_00003E:;
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_2B864_000174;                  /* jmp 0x0174 */
// L_fn_2B864_000057:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2B864_00016B;                  /* jmp 0x016B */
// L_fn_2B864_00005E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2B864_000092;  /* jne 0x0092 */
//     goto L_fn_2B864_00016A;                  /* jmp 0x016A */
// L_fn_2B864_000092:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_l(cpu)) goto L_fn_2B864_0000CB;   /* jl 0x00CB */
//     if (cc_g(cpu)) goto L_fn_2B864_0000A5;   /* jg 0x00A5 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp dx, word ss:[bp+-0x8] */
//     if (cc_be(cpu)) goto L_fn_2B864_0000CB;  /* jbe 0x00CB */
// L_fn_2B864_0000A5:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bx] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     goto L_fn_2B864_00016A;                  /* jmp 0x016A */
// L_fn_2B864_0000CB:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x1); /* cmp word ss:[bx], 0x1 */
//     if (cc_le(cpu)) goto L_fn_2B864_0000E1;  /* jle 0x00E1 */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x7085);            /* mov ax, 0x7085 */
//     goto L_fn_2B864_0000E6;                  /* jmp 0x00E6 */
// L_fn_2B864_0000E1:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x708C);            /* mov ax, 0x708C */
// L_fn_2B864_0000E6:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4D))); /* push word ds:[bx+0x5D4D] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4B))); /* push word ds:[bx+0x5D4B] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
//     cpu->ax = (uint16_t)(0x1B);              /* mov ax, 0x1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), cpu->ax))); /* sub word ds:[bx+0x6F88], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), cpu->ax))); /* sub word ds:[bx+-0x460A], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
// L_fn_2B864_00016A:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2B864_00016B:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     if (cc_ge(cpu)) goto L_fn_2B864_000174;  /* jge 0x0174 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2B864_00005E;                  /* jmp 0x005E */
// L_fn_2B864_000174:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_e(cpu)) goto L_fn_2B864_00017B;   /* je 0x017B */
//     RECOMP_TICK(cpu);
//     goto L_fn_2B864_000057;                  /* jmp 0x0057 */
// L_fn_2B864_00017B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4))); /* sub dx, word ds:[0xBAD4] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6), 16)); /* sbb ax, word ds:[0xBAD6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C05), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C05)), cpu->dx))); /* add word ds:[bx+-0x3C05], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C03), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C03)), cpu->ax, 16))); /* adc word ds:[bx+-0x3C03], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B864_0001E0;   /* je 0x01E0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B864_0001DA;   /* je 0x01DA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6F88] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2B864_0001E0;   /* je 0x01E0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x460A] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2B864_0001DA:;
//     mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(0x0)); /* mov word ds:[0xBF97], 0x0 */
// L_fn_2B864_0001E0:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* BX = &unpaid[index]: mov bx, index; shl bx, 1; lea ax, unpaid; add bx, ax.
 * index is SI for the loop, or ds:0xBF99 for the hired type. */
static void unpaid_ptr_si(CPU *cpu)
{
    cpu->bx = cpu->si;                       /* mov bx, si */
    cpu->bx = shl16(cpu, cpu->bx, 1);        /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_UNPAID); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
}

/* BX = ds:0xBF99 * 2 (index of the hired staff type). */
static void hired_index_x2(CPU *cpu)
{
    cpu->bx = mem_read16(cpu, cpu->ds, HIRE_TYPE); /* mov bx, word ds:[0xBF99] */
    cpu->bx = shl16(cpu, cpu->bx, 1);        /* shl bx, 0x1 */
}

/* inc / dec / sub word ss:[bx] helpers keep the lift's expansions. */
static void inc_ds16(CPU *cpu, uint16_t at)
{
    int c = cf(cpu);
    mem_write16(cpu, cpu->ds, at, flags_add16(cpu, mem_read16(cpu, cpu->ds, at), 1));
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}
static void dec_ds16(CPU *cpu, uint16_t at)
{
    int c = cf(cpu);
    mem_write16(cpu, cpu->ds, at, flags_sub16(cpu, mem_read16(cpu, cpu->ds, at), 1));
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}
static void inc_reg16_di(CPU *cpu)
{
    int c = cf(cpu);
    cpu->di = flags_add16(cpu, cpu->di, 1);
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}
static void inc_reg16_si(CPU *cpu)
{
    int c = cf(cpu);
    cpu->si = flags_add16(cpu, cpu->si, 1);
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}
static void dec_ss16(CPU *cpu, uint16_t at)
{
    int c = cf(cpu);
    mem_write16(cpu, cpu->ss, at, flags_sub16(cpu, mem_read16(cpu, cpu->ss, at), 1));
    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
}

static void epilogue(CPU *cpu)
{
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* Linear 0x2B864. */
void payroll(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2B864");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x78); /* sub sp, 0x78 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);

    cpu->di = 0x1;                           /* mov di, 0x1 */
    cpu->ax = mem_read16(cpu, cpu->ds, WORK_HI); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = mem_read16(cpu, cpu->ds, WORK_LO); /* mov dx, word ds:[0xBAD4] */
    set_bp16(cpu, LOCAL_BEFORE_HI, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    set_bp16(cpu, LOCAL_BEFORE_LO, cpu->dx); /* mov word ss:[bp+-0x4], dx */

    /* a pending hire is counted in for the duration of payroll */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, HIRE_PENDING), 0x0); /* cmp word ds:[0xBF97], 0x0 */
    if (!cc_e(cpu)) {
        hired_index_x2(cpu);
        inc_ds16(cpu, (uint16_t)(cpu->bx + STAFF_COUNT)); /* inc word ds:[bx+0x6F88] */
        hired_index_x2(cpu);
        inc_ds16(cpu, (uint16_t)(cpu->bx + SAVED_STAFF)); /* inc word ds:[bx+-0x460A] */
    }

    /* unpaid[0..5] = staff counts (12 bytes) */
    cpu->ax = 0xC;                           /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STAFF_COUNT;                   /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_UNPAID); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_04FB8);        /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    /* passes over the staff types while a pass paid someone (DI != 0) */
    for (;;) {
        {
            uint16_t r = cpu->di | cpu->di;  /* or di, di */
            flags_logic16(cpu, r);
            cpu->di = r;
        }
        if (cc_e(cpu))                       /* je 0x017B */
            break;
        RECOMP_TICK(cpu);
        cpu->di = logic16(cpu, cpu->di ^ cpu->di); /* xor di, di */
        cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */
        for (;;) {
            flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp si, word ds:[0x5E63] */
            if (cc_ge(cpu))                  /* jge 0x0174 */
                break;
            RECOMP_TICK(cpu);
            /* pay = (int32)wage[si] / 4 */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
            cpu->dx = 0x4;                   /* mov dx, 0x4 */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->dx);            /* push dx */
            cpu->ax = cpu->si;               /* mov ax, si */
            cpu->dx = 0x36;                  /* mov dx, 0x36 */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->bx = cpu->ax;               /* mov bx, ax */
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_TABLE)); /* mov ax, word ds:[bx+0x5D49] */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            push16(cpu, cpu->dx);            /* push dx */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_28FF, fn_0172F); /* call 0000:172F */
            set_bp16(cpu, LOCAL_PAY_HI, cpu->dx); /* mov word ss:[bp+-0x6], dx */
            set_bp16(cpu, LOCAL_PAY_LO, cpu->ax); /* mov word ss:[bp+-0x8], ax */

            unpaid_ptr_si(cpu);
            flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
            if (cc_ne(cpu)) {
                /* committed cash > pay ? (signed 32-bit) */
                cpu->ax = mem_read16(cpu, cpu->ds, CASH_HI); /* mov ax, word ds:[0x5C3C] */
                cpu->dx = mem_read16(cpu, cpu->ds, CASH_LO); /* mov dx, word ds:[0x5C3A] */
                flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_PAY_HI)); /* cmp ax, word ss:[bp+-0x6] */
                int can_pay;
                if (cc_l(cpu)) {
                    can_pay = 0;
                } else if (cc_g(cpu)) {
                    can_pay = 1;
                } else {
                    flags_cmp16(cpu, cpu->dx, bp16(cpu, LOCAL_PAY_LO)); /* cmp dx, word ss:[bp+-0x8] */
                    can_pay = !cc_be(cpu);
                }
                if (can_pay) {
                    /* pay one employee of this type */
                    cpu->ax = bp16(cpu, LOCAL_PAY_HI); /* mov ax, word ss:[bp+-0x6] */
                    cpu->dx = bp16(cpu, LOCAL_PAY_LO); /* mov dx, word ss:[bp+-0x8] */
                    mem_write16(cpu, cpu->ds, CASH_LO, flags_sub16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx)); /* sub word ds:[0x5C3A], dx */
                    mem_write16(cpu, cpu->ds, CASH_HI, flags_sbb(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16)); /* sbb word ds:[0x5C3C], ax */
                    mem_write16(cpu, cpu->ds, WORK_LO, flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORK_LO), cpu->dx)); /* sub word ds:[0xBAD4], dx */
                    mem_write16(cpu, cpu->ds, WORK_HI, flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORK_HI), cpu->ax, 16)); /* sbb word ds:[0xBAD6], ax */
                    unpaid_ptr_si(cpu);
                    dec_ss16(cpu, cpu->bx);  /* dec word ss:[bx] */
                    inc_reg16_di(cpu);       /* inc di */
                } else {
                    /* cannot pay: the unpaid employees of this type quit */
                    unpaid_ptr_si(cpu);
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x1); /* cmp word ss:[bx], 0x1 */
                    if (!cc_le(cpu)) {
                        cpu->dx = cpu->ds;   /* mov dx, ds */
                        cpu->ax = STR_HAVE;  /* mov ax, 0x7085 */
                    } else {
                        cpu->dx = cpu->ds;   /* mov dx, ds */
                        cpu->ax = STR_HAS;   /* mov ax, 0x708C */
                    }
                    push16(cpu, cpu->dx);    /* push dx */
                    push16(cpu, cpu->ax);    /* push ax */
                    cpu->ax = cpu->si;       /* mov ax, si */
                    cpu->dx = 0x36;          /* mov dx, 0x36 */
                    imul16(cpu, cpu->dx);    /* imul dx */
                    cpu->bx = cpu->ax;       /* mov bx, ax */
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_NAME + 2))); /* push word ds:[bx+0x5D4D] */
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_NAME))); /* push word ds:[bx+0x5D4B] */
                    unpaid_ptr_si(cpu);
                    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
                    cpu->ax = STR_QUIT;      /* mov ax, 0x1B */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_28FF, fn_195ED); /* call 195E:000D */
                    pop_args(cpu, 0x2);      /* add sp, 0x2 */
                    push16(cpu, cpu->dx);    /* push dx */
                    push16(cpu, cpu->ax);    /* push ax */
                    push16(cpu, cpu->ss);    /* push ss */
                    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x6C] */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_28FF, fn_05BE8); /* call 0000:5BE8 */
                    pop_args(cpu, 0x12);     /* add sp, 0x12 */
                    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
                    push16(cpu, cpu->ax);    /* push ax */
                    cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
                    push16(cpu, cpu->ax);    /* push ax */
                    push16(cpu, cpu->dx);    /* push dx */
                    push16(cpu, cpu->ss);    /* push ss */
                    cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x6C] */
                    push16(cpu, cpu->ax);    /* push ax */
                    far_call(cpu, SEG_28FF, fn_13336); /* call 10AE:2856 */
                    pop_args(cpu, 0xA);      /* add sp, 0xA */

                    unpaid_ptr_si(cpu);
                    cpu->ax = mem_read16(cpu, cpu->ss, cpu->bx); /* mov ax, word ss:[bx] */
                    cpu->bx = shl16(cpu, cpu->si, 1); /* mov bx, si; shl bx, 0x1 */
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT), flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT)), cpu->ax)); /* sub word ds:[bx+0x6F88], ax */
                    unpaid_ptr_si(cpu);
                    cpu->ax = mem_read16(cpu, cpu->ss, cpu->bx); /* mov ax, word ss:[bx] */
                    cpu->bx = shl16(cpu, cpu->si, 1); /* mov bx, si; shl bx, 0x1 */
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STAFF), flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STAFF)), cpu->ax)); /* sub word ds:[bx+-0x460A], ax */
                    unpaid_ptr_si(cpu);
                    mem_write16(cpu, cpu->ss, cpu->bx, 0x0); /* mov word ss:[bx], 0x0 */
                }
            }
            inc_reg16_si(cpu);               /* inc si */
        }
    }

    /* ledger[month] += cash_before - working cash */
    cpu->ax = bp16(cpu, LOCAL_BEFORE_HI);    /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = bp16(cpu, LOCAL_BEFORE_LO);    /* mov dx, word ss:[bp+-0x4] */
    cpu->dx = flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORK_LO)); /* sub dx, word ds:[0xBAD4] */
    cpu->ax = flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORK_HI), 16); /* sbb ax, word ds:[0xBAD6] */
    cpu->bx = mem_read16(cpu, cpu->ds, MONTH); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = 0x2;                           /* mov cl, 0x2 */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl);  /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_LO), flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_LO)), cpu->dx)); /* add word ds:[bx+-0x3C05], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_LO + 2), flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEDGER_LO + 2)), cpu->ax, 16)); /* adc word ds:[bx+-0x3C03], ax */

    /* undo the temporary hire count */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, HIRE_PENDING), 0x0); /* cmp word ds:[0xBF97], 0x0 */
    if (cc_e(cpu)) {
        epilogue(cpu);
        return;
    }
    hired_index_x2(cpu);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
    if (cc_e(cpu)) {
        mem_write16(cpu, cpu->ds, HIRE_PENDING, 0x0); /* mov word ds:[0xBF97], 0x0 */
        epilogue(cpu);
        return;
    }
    hired_index_x2(cpu);
    dec_ds16(cpu, (uint16_t)(cpu->bx + STAFF_COUNT)); /* dec word ds:[bx+0x6F88] */
    hired_index_x2(cpu);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STAFF)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
    if (cc_e(cpu)) {
        epilogue(cpu);
        return;
    }
    hired_index_x2(cpu);
    dec_ds16(cpu, (uint16_t)(cpu->bx + SAVED_STAFF)); /* dec word ds:[bx+-0x460A] */
    epilogue(cpu);
}

/* 0x2B864: address shim for existing call sites. */
void fn_2B864(CPU *cpu) { payroll(cpu); }

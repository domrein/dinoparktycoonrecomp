/*
 * setup_critter_screen.c - cleaned body of fn_1FCA3 (linear 0x1FCA3).
 *
 * Far, entry 1D0A:2C03. SI is saved. Sets up the critter/flyby screen.
 *
 *   - ds:[0x3C69] = 1, ds:[0x5EDF] = 0xFFFF; calls fn_0BB0B;
 *   - registers the ds:[0x5C2A] hotspot records at ds:0x5BA4 (stride
 *     0x10) with fn_0B977;
 *   - fn_0BCB4(1, 4, 2, -1); disables hotspots 0x76, 0x75, 0x74, 0x68
 *     and 0x67 with fn_0BA53; refresh_selection_panel;
 *   - reads the brush start; if that fails, ds:[0x5C2E] = 0 and
 *     fn_0BF31(2, 0);
 *   - fn_08F75; loads "sploit22.abt" (ds:0x6105) into ds:0xBA54 and
 *     "beezd.abt" (ds:0x6157) into ds:0xBA50; ds:[0xBA92] = the +0xA word
 *     of the beezd resource;
 *   - ds:[0x5EDD] = random 1..100; ds:[0x5EE7] = 0; ds:[0xBA90] = 0;
 *     returns 0.
 *
 * The lifted body continues after the retf with more routines (the
 * flyby critter placement and movement, which hold the SCREEN_W /
 * SCREEN_H wrap). None of them is reached from this entry: the retf
 * always returns, no jump in the body goes there, and the executable
 * has no near call, jump or relocated far pointer to 0x1FCA4..0x1FE27.
 * They are kept unchanged in the commented lifted copy below.
 *
 * The name setup_critter_screen is inferred from behavior. fn_1FCA3 is
 * a one-line shim.
 *
 * src/recomp/fn_1FCA3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1FCA3(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1FCA3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FCA3_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FCA3_000012:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x5EDF, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EDF], 0xFFFF */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1FCA3_000066;                  /* jmp 0x0066 */
// L_fn_1FCA3_000027:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BB0))); /* push word ds:[bx+0x5BB0] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BAE))); /* push word ds:[bx+0x5BAE] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BAC))); /* push word ds:[bx+0x5BAC] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BAA))); /* push word ds:[bx+0x5BAA] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BA8))); /* push word ds:[bx+0x5BA8] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BA6))); /* push word ds:[bx+0x5BA6] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BA4))); /* push word ds:[bx+0x5BA4] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1FCA3_000066:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5C2A)); /* cmp si, word ds:[0x5C2A] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1FCA3_000027;   /* jl 0x0027 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x76);              /* mov ax, 0x76 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x75);              /* mov ax, 0x75 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1F47F(cpu);                           /* call 0xF7DC */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_00011B;  /* jne 0x011B */
//     mem_write16(cpu, cpu->ds, 0x5C2E, (uint16_t)(0x0)); /* mov word ds:[0x5C2E], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1FCA3_00011B:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6105);            /* mov ax, 0x6105 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA56, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA56], dx */
//     mem_write16(cpu, cpu->ds, 0xBA54, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA54], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6157);            /* mov ax, 0x6157 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA52, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA52], dx */
//     mem_write16(cpu, cpu->ds, 0xBA50, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA50], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C5A(cpu);                           /* call 0862:063A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA92], ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x016B; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FCA3_000190;   /* ja 0x0190 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FCA3_000190:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_00019A;  /* jne 0x019A */
//     goto L_fn_1FCA3_000278;                  /* jmp 0x0278 */
// L_fn_1FCA3_00019A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x11); /* cmp word ds:[0xBA0E], 0x11 */
//     if (cc_g(cpu)) goto L_fn_1FCA3_0001A4;   /* jg 0x01A4 */
//     goto L_fn_1FCA3_00025D;                  /* jmp 0x025D */
// L_fn_1FCA3_0001A4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0x31); /* cmp word ds:[0xBA0C], 0x31 */
//     if (cc_g(cpu)) goto L_fn_1FCA3_0001AE;   /* jg 0x01AE */
//     goto L_fn_1FCA3_00025D;                  /* jmp 0x025D */
// L_fn_1FCA3_0001AE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(0x13A);             /* mov ax, 0x13A */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x96)))); /* sub ax, word es:[bx+0x96] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA0E)); /* cmp ax, word ds:[0xBA0E] */
//     if (cc_a(cpu)) goto L_fn_1FCA3_0001C3;   /* ja 0x01C3 */
//     goto L_fn_1FCA3_00025D;                  /* jmp 0x025D */
// L_fn_1FCA3_0001C3:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98))); /* mov al, byte es:[bx+0x98] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0xB1);              /* mov dx, 0xB1 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFC)); /* add dx, 0xFFFC */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBA0C)); /* cmp dx, word ds:[0xBA0C] */
//     if (cc_g(cpu)) goto L_fn_1FCA3_0001DB;   /* jg 0x01DB */
//     goto L_fn_1FCA3_00025D;                  /* jmp 0x025D */
// L_fn_1FCA3_0001DB:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA56)); /* push word ds:[0xBA56] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA54)); /* push word ds:[0xBA54] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0E)); /* mov dx, word ds:[0xBA0E] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45F0), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45F0], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0C)); /* mov dx, word ds:[0xBA0C] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EE], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE3)); /* mov dx, word ds:[0x5EE3] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EC), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EC], dx */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x5EE5] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 0xA); /* cmp word ds:[0x5EE5], 0xA */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_000246;  /* jne 0x0246 */
//     cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBA16);            /* mov ax, 0xBA16 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBA10);            /* mov ax, 0xBA10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EE5] */
// L_fn_1FCA3_000246:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x024F; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1FCA3_00025D:;
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0x0279 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0271; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
// L_fn_1FCA3_000278:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FCA3_000284;   /* ja 0x0284 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FCA3_000284:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9), 0xFFFF); /* cmp word ds:[0x5EE9], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_000291;  /* jne 0x0291 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
// L_fn_1FCA3_000291:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x029A; recomp_div0("idiv16"); } } /* idiv bx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x02A6; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9), cpu->ax))); /* add word ds:[0x5EE9], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC18)); /* add ax, 0xFC18 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE9)); /* cmp ax, word ds:[0x5EE9] */
//     if (cc_le(cpu)) goto L_fn_1FCA3_0002C6;  /* jle 0x02C6 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC18)); /* add ax, 0xFC18 */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
//     goto L_fn_1FCA3_0002DB;                  /* jmp 0x02DB */
// L_fn_1FCA3_0002C6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E8)); /* add ax, 0x3E8 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE9)); /* cmp ax, word ds:[0x5EE9] */
//     if (cc_ge(cpu)) goto L_fn_1FCA3_0002DB;  /* jge 0x02DB */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E8)); /* add ax, 0x3E8 */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
// L_fn_1FCA3_0002DB:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9)); /* push word ds:[0x5EE9] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA52)); /* push word ds:[0xBA52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA50)); /* push word ds:[0xBA50] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08CCD(cpu);                           /* call 0862:06AD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA52)); /* push word ds:[0xBA52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA50)); /* push word ds:[0xBA50] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08B64(cpu);                           /* call 0862:0544 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FCA3_00030C;   /* ja 0x030C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FCA3_00030C:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_000318;  /* jne 0x0318 */
//     goto L_fn_1FCA3_000543;                  /* jmp 0x0543 */
// L_fn_1FCA3_000318:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1FCA3_000322;   /* je 0x0322 */
//     goto L_fn_1FCA3_0003E2;                  /* jmp 0x03E2 */
// L_fn_1FCA3_000322:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1FCA3_000330;   /* je 0x0330 */
//     goto L_fn_1FCA3_000543;                  /* jmp 0x0543 */
// L_fn_1FCA3_000330:;
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x033F; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA0E], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x034E; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA0C], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA04], ax */
//     mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA02], ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0365; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA06], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0377; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA08], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0389; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_1FCA3_000399;   /* je 0x0399 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0E)); /* mov ax, word ds:[0xBA0E] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA0E], ax */
//     goto L_fn_1FCA3_0003A7;                  /* jmp 0x03A7 */
// L_fn_1FCA3_000399:;
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), SCREEN_W))); /* add word ds:[0xBA0E], 0x140 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA06)); /* mov ax, word ds:[0xBA06] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA06], ax */
// L_fn_1FCA3_0003A7:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x03B0; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_1FCA3_0003C0;   /* je 0x03C0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0C)); /* mov ax, word ds:[0xBA0C] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA0C], ax */
//     goto L_fn_1FCA3_0003CE;                  /* jmp 0x03CE */
// L_fn_1FCA3_0003C0:;
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), SCREEN_H))); /* add word ds:[0xBA0C], 0xC8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA08)); /* mov ax, word ds:[0xBA08] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA08], ax */
// L_fn_1FCA3_0003CE:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x03D7; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0x0279 */
// L_fn_1FCA3_0003E2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x2); /* cmp word ds:[0x5EE7], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_000434;  /* jne 0x0434 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_000410;  /* jne 0x0410 */
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0403; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0x0279 */
//     goto L_fn_1FCA3_000434;                  /* jmp 0x0434 */
// L_fn_1FCA3_000410:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C)); /* push word ds:[0xBA0C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E)); /* push word ds:[0xBA0E] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1FCA3_000434:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0x0279 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), cpu->ax))); /* add word ds:[0xBA0E], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), cpu->ax))); /* add word ds:[0xBA0C], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1FCA3_000483;                  /* jmp 0x0483 */
// L_fn_1FCA3_00044A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
//     if (cc_le(cpu)) goto L_fn_1FCA3_000459;  /* jle 0x0459 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA02] */
//     goto L_fn_1FCA3_000466;                  /* jmp 0x0466 */
// L_fn_1FCA3_000459:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
//     if (cc_ge(cpu)) goto L_fn_1FCA3_000466;  /* jge 0x0466 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA02] */
// L_fn_1FCA3_000466:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
//     if (cc_le(cpu)) goto L_fn_1FCA3_000475;  /* jle 0x0475 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA04), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA04] */
//     goto L_fn_1FCA3_000482;                  /* jmp 0x0482 */
// L_fn_1FCA3_000475:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
//     if (cc_ge(cpu)) goto L_fn_1FCA3_000482;  /* jge 0x0482 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA04), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA04] */
// L_fn_1FCA3_000482:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1FCA3_000483:;
//     flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1FCA3_00044A;   /* jl 0x044A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_0004A4;  /* jne 0x04A4 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x049A; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA06], ax */
// L_fn_1FCA3_0004A4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_0004C0;  /* jne 0x04C0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x04B6; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA08], ax */
// L_fn_1FCA3_0004C0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x154); /* cmp word ds:[0xBA0E], 0x154 */
//     if (cc_g(cpu)) goto L_fn_1FCA3_0004DE;   /* jg 0x04DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0xFFEC); /* cmp word ds:[0xBA0E], 0xFFEC */
//     if (cc_l(cpu)) goto L_fn_1FCA3_0004DE;   /* jl 0x04DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xDC); /* cmp word ds:[0xBA0C], 0xDC */
//     if (cc_g(cpu)) goto L_fn_1FCA3_0004DE;   /* jg 0x04DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xFFEC); /* cmp word ds:[0xBA0C], 0xFFEC */
//     if (cc_ge(cpu)) goto L_fn_1FCA3_0004FB;  /* jge 0x04FB */
// L_fn_1FCA3_0004DE:;
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x04ED; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1FCA3_0004FB:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C)); /* push word ds:[0xBA0C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E)); /* push word ds:[0xBA0E] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1FCA3_000543;  /* jne 0x0543 */
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x2)); /* mov word ds:[0x5EE7], 0x2 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x053C; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
// L_fn_1FCA3_000543:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FCA3_000550;   /* ja 0x0550 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FCA3_000550:;
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D0A0(cpu);                           /* call 0xD3FD */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6161);            /* mov ax, 0x6161 */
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
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97E5], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2605)); /* mov word ds:[0x97E3], 0x2605 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x1D0A)); /* mov word ds:[0x97ED], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x26D3)); /* mov word ds:[0x97EB], 0x26D3 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F1], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x2C03)); /* mov word ds:[0x97EF], 0x2C03 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x1D0A)); /* mov word ds:[0x97F5], 0x1D0A */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x255F)); /* mov word ds:[0x97F3], 0x255F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6149);            /* mov ax, 0x6149 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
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
void setup_critter_screen(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FCA3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1D0A);
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
    mem_write16(cpu, cpu->ds, 0x5EDF, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EDF], 0xFFFF */
    far_call(cpu, SEG_1D0A, fn_0BB0B); /* call 0B29:087B */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5C2A)); /* cmp si, word ds:[0x5C2A] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BB0))); /* push word ds:[bx+0x5BB0] */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BAE))); /* push word ds:[bx+0x5BAE] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BAC))); /* push word ds:[bx+0x5BAC] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BAA))); /* push word ds:[bx+0x5BAA] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BA8))); /* push word ds:[bx+0x5BA8] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BA6))); /* push word ds:[bx+0x5BA6] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5BA4))); /* push word ds:[bx+0x5BA4] */
        far_call(cpu, SEG_1D0A, fn_0B977); /* call 0B29:06E7 */
        pop_args(cpu, 0xE); /* add sp, 0xE */
        { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BCB4); /* call 0B29:0A24 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x76);              /* mov ax, 0x76 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53); /* call 0B29:07C3 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x75);              /* mov ax, 0x75 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53); /* call 0B29:07C3 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53); /* call 0B29:07C3 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53); /* call 0B29:07C3 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53); /* call 0B29:07C3 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    far_call(cpu, SEG_1D0A, fn_1F47F); /* push cs / call near 0xF7DC */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_04F90); /* call 0000:4F90 */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (!cc_ne(cpu)) {
        mem_write16(cpu, cpu->ds, 0x5C2E, (uint16_t)(0x0)); /* mov word ds:[0x5C2E], 0x0 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0BF31); /* call 0B29:0CA1 */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
    }
    far_call(cpu, SEG_1D0A, fn_08F75); /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6105);            /* mov ax, 0x6105 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_08DB7); /* call 0862:0797 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA56, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA56], dx */
    mem_write16(cpu, cpu->ds, 0xBA54, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA54], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6157);            /* mov ax, 0x6157 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_08DB7); /* call 0862:0797 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA52, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA52], dx */
    mem_write16(cpu, cpu->ds, 0xBA50, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA50], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_08C5A); /* call 0862:063A */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    set_bp16(cpu, -0x2, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, -0x4, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = bp16(cpu, -0x4); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA92], ax */
    far_call(cpu, SEG_1D0A, fn_01B4D); /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x016B; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
}

void fn_1FCA3(CPU *cpu) { setup_critter_screen(cpu); }

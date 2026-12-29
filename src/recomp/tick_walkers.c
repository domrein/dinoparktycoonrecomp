/*
 * tick_walkers.c - cleaned body of fn_25C25 (linear 0x25C25).
 *
 * Far, entry 234B:2775, no arguments. Locals: [bp-0xD2] message buffer,
 * [bp-2] banner picture select, [bp-6]/[bp-4] far pointer from fn_0BACC,
 * [bp-0xA]/[bp-8] far pointer to the current walker record.
 *
 *   if ds:[0xBA92] == 0: ds:[0xA8B8] = 1; ds:[0xBA92] = roll % 10 + 10
 *   else ds:[0xBA92] -= 1
 *   if ds:[0xBA90]: [bp-2] = 0 for 0x64, 1 for 0x65 (else unchanged);
 *       p = fn_0BACC(ds:[0xBA90]); fn_0C392([bp-2], 3, p[0], p[1], 0)
 *   if byte ds:[0xBFBA] == 0: byte ds:[0xBFBA] |= 4;
 *       sprintf(buf, fn_195ED(0x82), fn_21D62(far ds:[0x5C3A]));
 *       fn_13336(ss:buf, 0L, 0); ds:[0x3C5C] = 1
 *   else if ds:[0x6873] != 0xFFFF: fn_13336(fn_195ED(ds:[0x6873]), 0L, 0);
 *       ds:[0x6873] = 0xFFFF; fn_1834F(); return
 *   fn_10032(0x46, 0x73, 0x6E, 0x12F)
 *   for i below ds:[0x452C], record r = far ds:[0xBB0C]:[0xBB0A] + i * 16:
 *       if r[0xE]: if --r[0xE] == 0: init_side_walker(i)
 *       else: fn_0C392(r[0] + r[2], 3, r[4], r[6], r[0xC]); r[4] += r[8];
 *             r[2] = (r[2] + 1 == 3) ? 0 : r[2] + 1;
 *             if --r[0xA] == 0: r[0xE] = roll % 200
 *   fn_10032(0, 0, 0xC7, 0x13F)
 *
 * roll is fn_01B4D() (looks like rand). The idiv divisors are the constants
 * 10 and 200, so the lift's divide-error path cannot be taken.
 *
 * The name tick_walkers is inferred from behavior (no symbols or debug info).
 * fn_25C25 is a one-line shim.
 *
 * src/recomp/fn_25C25_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_25C25(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_25C25");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xD2)); /* sub sp, 0xD2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25C25_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25C25_000014:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25C25_000035;  /* jne 0x0035 */
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x002A; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA92], dx */
//     goto L_fn_25C25_000039;                  /* jmp 0x0039 */
// L_fn_25C25_000035:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA92] */
// L_fn_25C25_000039:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 0x0); /* cmp word ds:[0xBA90], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25C25_000088;   /* je 0x0088 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA90)); /* mov ax, word ds:[0xBA90] */
//     flags_cmp16(cpu, cpu->ax, 0x64);         /* cmp ax, 0x64 */
//     if (cc_e(cpu)) goto L_fn_25C25_00004F;   /* je 0x004F */
//     flags_cmp16(cpu, cpu->ax, 0x65);         /* cmp ax, 0x65 */
//     if (cc_e(cpu)) goto L_fn_25C25_000056;   /* je 0x0056 */
//     goto L_fn_25C25_00005B;                  /* jmp 0x005B */
// L_fn_25C25_00004F:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     goto L_fn_25C25_00005B;                  /* jmp 0x005B */
// L_fn_25C25_000056:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
// L_fn_25C25_00005B:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA90)); /* push word ds:[0xBA90] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_25C25_000088:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA)); /* mov al, byte ds:[0xBFBA] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_25C25_0000E1;  /* jne 0x00E1 */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBFBA) | 0x4; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(_r)); } /* or byte ds:[0xBFBA], 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C)); /* push word ds:[0x5C3C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A)); /* push word ds:[0x5C3A] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x82);              /* mov ax, 0x82 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD2)); /* lea ax, word ss:[bp+-0xD2] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD2)); /* lea ax, word ss:[bp+-0xD2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_25C25_000116;                  /* jmp 0x0116 */
// L_fn_25C25_0000E1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6873), 0xFFFF); /* cmp word ds:[0x6873], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_25C25_000116;   /* je 0x0116 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6873)); /* push word ds:[0x6873] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xFFFF)); /* mov word ds:[0x6873], 0xFFFF */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1834F(cpu);                           /* call 17E5:04FF */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_25C25_000116:;
//     cpu->ax = (uint16_t)(0x12F);             /* mov ax, 0x12F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6E);              /* mov ax, 0x6E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x73);              /* mov ax, 0x73 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB0C)); /* mov ax, word ds:[0xBB0C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB0A)); /* mov dx, word ds:[0xBB0A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     goto L_fn_25C25_0001C9;                  /* jmp 0x01C9 */
// L_fn_25C25_000140:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25C25_000161;   /* je 0x0161 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25C25_0001C4;  /* jne 0x01C4 */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_25AAD(cpu);                           /* call 0xFE88 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_25C25_0001C4;                  /* jmp 0x01C4 */
//     goto L_fn_25C25_0001C4;                  /* jmp 0x01C4 */
// L_fn_25C25_000161:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* push word es:[bx+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov si, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)))); /* add ax, word es:[bx+0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->ax))); /* add word es:[bx+0x4], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x2] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 0x3); /* cmp word es:[bx+0x2], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_25C25_0001A4;  /* jne 0x01A4 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
// L_fn_25C25_0001A4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_25C25_0001C4;  /* jne 0x01C4 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xC8);              /* mov bx, 0xC8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x01BB; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xE], dx */
// L_fn_25C25_0001C4:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x10))); /* add word ss:[bp+-0xA], 0x10 */
// L_fn_25C25_0001C9:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x452C)); /* cmp di, word ds:[0x452C] */
//     if (cc_ge(cpu)) goto L_fn_25C25_0001D2;  /* jge 0x01D2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_25C25_000140;                  /* jmp 0x0140 */
// L_fn_25C25_0001D2:;
//     cpu->ax = (uint16_t)(0x13F);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* cwd; idiv bx. BX is 10 or 200 here, so the divide never faults. Flags
 * are untouched, as in the lift. */
static void cwd_idiv_bx(CPU *cpu)
{
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    int32_t n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    int16_t d = (int16_t)cpu->bx;
    cpu->ax = (uint16_t)(int16_t)(n / d);
    cpu->dx = (uint16_t)(int16_t)(n % d);
}

/* les bx, ss:[bp-0xA]: the current walker record. */
static void load_walker(CPU *cpu)
{
    cpu->bx = bp16(cpu, -0xA);
    cpu->es = bp16(cpu, -0x8);
}

static uint16_t wfield(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + off)); }
static void set_wfield(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + off), v); }

/* fn_10032(a, b, c, d) as the lift pushes it (d first). */
static void set_clip(CPU *cpu, uint16_t a, uint16_t b, uint16_t c, uint16_t d)
{
    cpu->ax = d;
    push16(cpu, cpu->ax);
    cpu->ax = c;
    push16(cpu, cpu->ax);
    cpu->ax = b;
    push16(cpu, cpu->ax);
    cpu->ax = a;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_10032);
    pop_args(cpu, 0x8);
}

void tick_walkers(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("tick_walkers");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xD2);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_234B);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0);
    if (cc_e(cpu)) {                                /* countdown ran out */
        mem_write16(cpu, cpu->ds, 0xA8B8, 0x1);
        far_call(cpu, SEG_234B, fn_01B4D);
        cpu->bx = 0xA;
        cwd_idiv_bx(cpu);
        cpu->dx = flags_add16(cpu, cpu->dx, 0xA);
        mem_write16(cpu, cpu->ds, 0xBA92, cpu->dx);
    } else {
        mem_write16(cpu, cpu->ds, 0xBA92, dec16(cpu, mem_read16(cpu, cpu->ds, 0xBA92)));
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA90), 0x0);
    if (!cc_e(cpu)) {                               /* banner */
        cpu->ax = mem_read16(cpu, cpu->ds, 0xBA90);
        flags_cmp16(cpu, cpu->ax, 0x64);
        if (cc_e(cpu)) {
            set_bp16(cpu, -0x2, 0x0);
        } else {
            flags_cmp16(cpu, cpu->ax, 0x65);
            if (cc_e(cpu))
                set_bp16(cpu, -0x2, 0x1);
        }
        push16(cpu, mem_read16(cpu, cpu->ds, 0xBA90));
        far_call(cpu, SEG_234B, fn_0BACC);
        pop_args(cpu, 0x2);
        set_bp16(cpu, -0x4, cpu->dx);
        set_bp16(cpu, -0x6, cpu->ax);
        cpu->ax = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        cpu->bx = bp16(cpu, -0x6);
        cpu->es = bp16(cpu, -0x4);
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
        push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
        cpu->al = 0x3;
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, -0x2));
        far_call(cpu, SEG_234B, fn_0C392);
        pop_args(cpu, 0xA);
    }

    cpu->al = mem_read8(cpu, cpu->ds, 0xBFBA);
    cpu->ah = 0x0;
    cpu->ax = logic16(cpu, cpu->ax);                /* or ax, ax */
    if (cc_e(cpu)) {                                /* first time: show the message */
        mem_write8(cpu, cpu->ds, 0xBFBA, logic8(cpu, (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA) | 0x4)));
        push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C));
        push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A));
        far_call(cpu, SEG_234B, fn_21D62);
        pop_args(cpu, 0x4);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        cpu->ax = 0x82;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_234B, fn_195ED);
        pop_args(cpu, 0x2);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0xD2);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_234B, fn_05BE8);          /* sprintf */
        pop_args(cpu, 0xC);
        cpu->ax = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        cpu->dx = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0xD2);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_234B, fn_13336);          /* show_message_box */
        pop_args(cpu, 0xA);
        { extern void tutorial_on_bank_opening(CPU *cpu); tutorial_on_bank_opening(cpu); }
        mem_write16(cpu, cpu->ds, 0x3C5C, 0x1);
    } else {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6873), 0xFFFF);
        if (!cc_e(cpu)) {                           /* pending message: show it and leave */
            cpu->ax = logic16(cpu, 0);
            push16(cpu, cpu->ax);
            cpu->dx = logic16(cpu, 0);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->dx);
            push16(cpu, mem_read16(cpu, cpu->ds, 0x6873));
            far_call(cpu, SEG_234B, fn_195ED);
            pop_args(cpu, 0x2);
            push16(cpu, cpu->dx);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_234B, fn_13336);      /* show_message_box */
            pop_args(cpu, 0xA);
            mem_write16(cpu, cpu->ds, 0x6873, 0xFFFF);
            far_call(cpu, SEG_234B, fn_1834F);
            cpu->di = pop16(cpu);
            cpu->si = pop16(cpu);
            cpu->sp = cpu->bp;
            cpu->bp = pop16(cpu);
            far_return(cpu);
            return;
        }
    }

    set_clip(cpu, 0x46, 0x73, 0x6E, 0x12F);         /* screen: clip edge 0x12F (303), fixed layout */
    cpu->di = logic16(cpu, 0);
    cpu->ax = mem_read16(cpu, cpu->ds, 0xBB0C);
    cpu->dx = mem_read16(cpu, cpu->ds, 0xBB0A);
    set_bp16(cpu, -0x8, cpu->ax);
    set_bp16(cpu, -0xA, cpu->dx);
    for (;;) {
        flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x452C));
        if (cc_ge(cpu))
            break;
        load_walker(cpu);
        flags_cmp16(cpu, wfield(cpu, 0xE), 0x0);
        if (!cc_e(cpu)) {                           /* waiting */
            set_wfield(cpu, 0xE, dec16(cpu, wfield(cpu, 0xE)));
            flags_cmp16(cpu, wfield(cpu, 0xE), 0x0);
            if (cc_e(cpu)) {
                push16(cpu, cpu->di);
                far_call(cpu, SEG_234B, fn_25AAD);  /* init_side_walker; push cs / call near */
                pop_args(cpu, 0x2);
            }
        } else {                                    /* walking: draw, step, animate */
            load_walker(cpu);
            push16(cpu, wfield(cpu, 0xC));
            push16(cpu, wfield(cpu, 0x6));
            push16(cpu, wfield(cpu, 0x4));
            cpu->al = 0x3;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->es);
            cpu->si = bp16(cpu, -0xA);
            cpu->ax = mem_read16(cpu, cpu->es, cpu->si);
            cpu->es = pop16(cpu);
            cpu->ax = flags_add16(cpu, cpu->ax, wfield(cpu, 0x2));
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_234B, fn_0C392);
            pop_args(cpu, 0xA);
            load_walker(cpu);
            cpu->ax = wfield(cpu, 0x8);
            set_wfield(cpu, 0x4, flags_add16(cpu, wfield(cpu, 0x4), cpu->ax));
            set_wfield(cpu, 0x2, inc16(cpu, wfield(cpu, 0x2)));
            flags_cmp16(cpu, wfield(cpu, 0x2), 0x3);
            if (cc_e(cpu))
                set_wfield(cpu, 0x2, 0x0);
            load_walker(cpu);
            set_wfield(cpu, 0xA, dec16(cpu, wfield(cpu, 0xA)));
            flags_cmp16(cpu, wfield(cpu, 0xA), 0x0);
            if (cc_e(cpu)) {                        /* rest for roll % 200 ticks */
                far_call(cpu, SEG_234B, fn_01B4D);
                cpu->bx = 0xC8;                     /* screen: not SCREEN_H, random delay modulus 200 */
                cwd_idiv_bx(cpu);
                load_walker(cpu);
                set_wfield(cpu, 0xE, cpu->dx);
            }
        }
        cpu->di = inc16(cpu, cpu->di);
        set_bp16(cpu, -0xA, flags_add16(cpu, bp16(cpu, -0xA), 0x10));
    }
    set_clip(cpu, 0x0, 0x0, SCREEN_BOTTOM, SCREEN_RIGHT);           /* screen: full-screen clip, SCREEN_H - 1 (0xC7), SCREEN_W - 1 (0x13F) */
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_25C25(CPU *cpu) { tick_walkers(cpu); }

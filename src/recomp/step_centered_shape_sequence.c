/*
 * step_centered_shape_sequence.c - cleaned body of fn_189BD (linear 0x189BD).
 *
 * Far, no arguments, 4-byte frame (ss:[bp-4] far pointer to the current
 * shape record). step = ds:[0xBB1A], dispatched by the jump table at
 * cs:[0x0CCE] for step 0..3 (now a switch on the table word; an unknown word
 * goes to recomp_dispatch as in the lift). Real table: 0B91, 0BE5, 0BF5, 0BF5.
 *
 * step 0 (0B91): y = ds:[0xBA4E] -= ds:[0x5850]; if ds:[0x5850] > 2 it is
 *   decremented; fn_0C392(0, 3, x, y, 0); if y + h/2 <= 100 (h = byte 2 of
 *   shape record 0, signed /2) step++. (slides record 0 up to the centre line)
 * step 1 (0BE5): fn_08AB8(ds:[0xBA98] far), then as step 2.
 * step 2,3 (0BF5): rec = DG_FONT + step * 0x19; x = 160 - rec.w/2 (unsigned),
 *   y = 100 - rec.h/2 (signed); ds:[0xBA4C] = x, ds:[0xBA4E] = y; on step 3
 *   also fn_10224(3, 2, x, y, 0) and fn_0C33E(x, y, rec.w, rec.h);
 *   fn_0C392(step, 3, x, y, 0); step++.
 * step > 3 (unsigned): if step < 10 (signed) fn_0C392(step, 3, x, y, 0);
 *   step++; if --ds:[0xBB42] == 0, ds:[0x3C5C] = 0xE (next game state).
 *
 * The lift's dead "mov sp, bp / pop bp / retf" after the step-0 return is not
 * represented (unreachable).
 *
 * The name step_centered_shape_sequence is inferred from behavior (no symbols or debug info).
 * fn_189BD is a one-line shim.
 *
 * src/recomp/fn_189BD_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_189BD(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_189BD");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_189BD_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_189BD_000011:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov bx, word ds:[0xBB1A] */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_be(cpu)) goto L_fn_189BD_00001D;  /* jbe 0x001D */
//     goto L_fn_189BD_000123;                  /* jmp 0x0123 */
// L_fn_189BD_00001D:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_17E5, (uint16_t)(cpu->bx + 0xCCE)); /* jmp word cs:[bx+0xCCE] */
//       switch (_t) {
//         case 0x0B91: goto L_fn_189BD_000024;
//         case 0x0BE5: goto L_fn_189BD_000078;
//         case 0x0BF5: goto L_fn_189BD_000088;
//         default: recomp_dispatch(cpu, SEG_17E5, _t); return;
//       } }
// L_fn_189BD_000024:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5850)); /* mov ax, word ds:[0x5850] */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E), cpu->ax))); /* sub word ds:[0xBA4E], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 0x2); /* cmp word ds:[0x5850], 0x2 */
//     if (cc_le(cpu)) goto L_fn_189BD_000036;  /* jle 0x0036 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5850), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5850] */
// L_fn_189BD_000036:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E)); /* push word ds:[0xBA4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4C)); /* push word ds:[0xBA4C] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA4E)); /* mov dx, word ds:[0xBA4E] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     flags_cmp16(cpu, cpu->dx, 0x64);         /* cmp dx, 0x64 */
//     if (cc_le(cpu)) goto L_fn_189BD_00006C;  /* jle 0x006C */
//     goto L_fn_189BD_00015D;                  /* jmp 0x015D */
// L_fn_189BD_00006C:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_189BD_000078:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_189BD_000088:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov dx, word ds:[0x97FB] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ds, 0xBA4C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA4C], dx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA4E], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x3); /* cmp word ds:[0xBB1A], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_189BD_000101;  /* jne 0x0101 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4C)); /* push word ds:[0xBA4C] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E)); /* push word ds:[0xBA4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4C)); /* push word ds:[0xBA4C] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_189BD_000101:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E)); /* push word ds:[0xBA4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4C)); /* push word ds:[0xBA4C] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A)); /* push word ds:[0xBB1A] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_189BD_000123:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xA); /* cmp word ds:[0xBB1A], 0xA */
//     if (cc_ge(cpu)) goto L_fn_189BD_000144;  /* jge 0x0144 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E)); /* push word ds:[0xBA4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4C)); /* push word ds:[0xBA4C] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A)); /* push word ds:[0xBB1A] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_189BD_000144:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB42] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x0); /* cmp word ds:[0xBB42], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_189BD_00015D;  /* jne 0x015D */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xE)); /* mov word ds:[0x3C5C], 0xE */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_189BD_00015D:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
//     { uint16_t _r = cpu->sp | cpu->bp; flags_logic16(cpu, _r); cpu->sp = (uint16_t)(_r); } /* or sp, bp */
//     { uint16_t _r = cpu->si | cpu->bp; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, bp */
//     { uint16_t _r = cpu->si | cpu->bp; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, bp */
//     { uint16_t _r = cpu->di | mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)); flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, word ds:[bx+di] */
//     cpu->al = (uint8_t)(port_in8(cpu, 0x3D)); /* in al, 0x3D */
//     if (cc_a(cpu)) goto L_fn_189BD_000174;   /* ja 0x0174 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_189BD_000174:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x573F);            /* mov ax, 0x573F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x17E5)); /* mov word ds:[0x97E5], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xB6D)); /* mov word ds:[0x97E3], 0xB6D */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0xB3A)); /* mov word ds:[0x97EB], 0xB3A */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xB02)); /* mov word ds:[0x97EF], 0xB02 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5748);            /* mov ax, 0x5748 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56A0);            /* mov ax, 0x56A0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_189BD_000279;   /* ja 0x0279 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_189BD_000279:;
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x1E)); /* mov word ds:[0xBB42], 0x1E */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ds, 0xBA4C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA4C], dx */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(0x34)); /* mov word ds:[0xBA4E], 0x34 */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0x2)); /* mov word ds:[0x5850], 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

#define CENTER_X_160    SCREEN_CX      /* 160: screen-centre x (320 / 2) */
#define CENTER_Y_100    SCREEN_CY      /* 100: screen-centre y (200 / 2) */
#define STEP_TABLE      0x0CCE    /* cs: jump table, steps 0..3 */
#define SHAPE_REC_SIZE  0x19      /* DG_FONT record size */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void dsput(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_17E5);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

/* shl r16, 1 / shr r16, 1 / sar r16, 1 / imul dx, flags as the lift. */
static uint16_t shl_1(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)(v << 1);
    int c = (v >> 15) & 1;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) | ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0);
    flags_shift16(cpu, r);
    return r;
}
static uint16_t shr_1(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)(v >> 1);
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((v & 1) ? FLAG_CF : 0) | (((v >> 15) & 1) ? FLAG_OF : 0);
    flags_shift16(cpu, r);
    return r;
}
static uint16_t sar_1(CPU *cpu, uint16_t v)
{
    int16_t r = (int16_t)((int16_t)v >> 1);
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((v & 1) ? FLAG_CF : 0);
    flags_shift16(cpu, (uint16_t)r);
    return (uint16_t)r;
}
static void imul_dx(CPU *cpu)
{
    int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? FLAG_CF | FLAG_OF : 0);
}

/* AX = byte at es:[bx+2] (record height) halved toward zero: cwd / sub / sar. */
static void half_height(CPU *cpu)
{
    cpu->ax = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->ax = sar_1(cpu, cpu->ax);
}

/* fn_0C392(arg0, 3, ds:[0xBA4C], ds:[0xBA4E], 0); AX is zeroed first and
 * only AL is set to 3, as in the image. */
static void draw_step(CPU *cpu, uint16_t arg0, int arg0_is_step)
{
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, dsw(cpu, 0xBA4E));
    push16(cpu, dsw(cpu, 0xBA4C));
    cpu->al = 0x3;
    push16(cpu, cpu->ax);
    if (arg0_is_step) {
        push16(cpu, dsw(cpu, 0xBB1A));
    } else {
        cpu->ax = 0;
        flags_logic16(cpu, 0);
        push16(cpu, cpu->ax);
    }
    (void)arg0;
    far_call(cpu, fn_0C392, 0xA);
}

static void step_inc(CPU *cpu) { dsput(cpu, 0xBB1A, inc16(cpu, dsw(cpu, 0xBB1A))); }

void step_centered_shape_sequence(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("step_centered_shape_sequence");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);    /* rec far pointer */
    stack_check(cpu, SEG_17E5);

    cpu->bx = dsw(cpu, 0xBB1A);
    flags_cmp16(cpu, cpu->bx, 0x3);
    if (!cc_be(cpu)) {
        /* step > 3: finishing countdown */
        flags_cmp16(cpu, dsw(cpu, 0xBB1A), 0xA);
        if (!cc_ge(cpu))
            draw_step(cpu, 0, 1);
        step_inc(cpu);
        dsput(cpu, 0xBB42, dec16(cpu, dsw(cpu, 0xBB42)));
        flags_cmp16(cpu, dsw(cpu, 0xBB42), 0x0);
        if (!cc_ne(cpu))
            dsput(cpu, 0x3C5C, 0xE);
        goto done;
    }

    cpu->bx = shl_1(cpu, cpu->bx);
    uint16_t target = mem_read16(cpu, SEG_17E5, (uint16_t)(cpu->bx + STEP_TABLE));
    switch (target) {
    case 0x0B91: {                                /* step 0: slide record 0 up */
        cpu->ax = dsw(cpu, 0x5850);
        dsput(cpu, 0xBA4E, flags_sub16(cpu, dsw(cpu, 0xBA4E), cpu->ax));
        flags_cmp16(cpu, dsw(cpu, 0x5850), 0x2);
        if (!cc_le(cpu))
            dsput(cpu, 0x5850, dec16(cpu, dsw(cpu, 0x5850)));
        draw_step(cpu, 0, 0);
        cpu->bx = dsw(cpu, DG_FONT);
        cpu->es = dsw(cpu, (uint16_t)(DG_FONT + 2));
        half_height(cpu);
        cpu->dx = dsw(cpu, 0xBA4E);
        cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
        flags_cmp16(cpu, cpu->dx, CENTER_Y_100);   /* centre reached? */
        if (cc_le(cpu))
            step_inc(cpu);
        goto done;
    }
    case 0x0BE5:                                  /* step 1 */
        push16(cpu, dsw(cpu, 0xBA9A));
        push16(cpu, dsw(cpu, 0xBA98));
        far_call(cpu, fn_08AB8, 4);
        /* fall through */
    case 0x0BF5:                                  /* steps 2, 3 */
        cpu->ax = dsw(cpu, 0xBB1A);
        cpu->dx = SHAPE_REC_SIZE;
        imul_dx(cpu);
        cpu->dx = dsw(cpu, (uint16_t)(DG_FONT + 2));
        cpu->bx = dsw(cpu, DG_FONT);
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), cpu->dx);
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), cpu->bx);
        cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2));
        cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);           /* rec.w */
        cpu->ax = shr_1(cpu, cpu->ax);
        cpu->dx = CENTER_X_160;                                 /* x = 160 - w/2 */
        cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
        dsput(cpu, 0xBA4C, cpu->dx);
        half_height(cpu);
        cpu->dx = CENTER_Y_100;                                 /* y = 100 - h/2 */
        cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
        dsput(cpu, 0xBA4E, cpu->dx);
        flags_cmp16(cpu, dsw(cpu, 0xBB1A), 0x3);
        if (!cc_ne(cpu)) {
            cpu->ax = 0;
            flags_logic16(cpu, 0);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->dx);
            push16(cpu, dsw(cpu, 0xBA4C));
            cpu->ax = 0x2;
            push16(cpu, cpu->ax);
            cpu->ax = 0x3;
            push16(cpu, cpu->ax);
            far_call(cpu, fn_10224, 0xA);
            cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4));
            cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2));
            cpu->ax = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
            push16(cpu, cpu->ax);
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
            push16(cpu, dsw(cpu, 0xBA4E));
            push16(cpu, dsw(cpu, 0xBA4C));
            far_call(cpu, fn_0C33E, 0x8);
        }
        draw_step(cpu, 0, 1);
        step_inc(cpu);
        goto done;
    default:
        recomp_dispatch(cpu, SEG_17E5, target);
        return;
    }

done:
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_189BD(CPU *cpu) { step_centered_shape_sequence(cpu); }

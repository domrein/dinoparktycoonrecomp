/*
 * update_flyby_critter.c - cleaned body of fn_1FFA3 (linear 0x1FFA3).
 *
 * Far, entry 1D0A:2F03, no arguments. Called once per frame from
 * fn_1F6A5 (recomp_011.c, push cs / near call) and reachable through the
 * dispatch table; the test compares everything.
 *
 * A small sprite that now and then crosses the 320x200 screen. Nothing
 * happens unless DG_ANIM (the Animation checkbox byte) is set. State in
 * ds:[0x5EE7], countdown in ds:[0x5EDD]:
 *
 *   0 waiting: count down; at 0 spawn just off a random edge (x = -(r%20)
 *     or SCREEN_W + r%20, y = -(r%20) or SCREEN_H + r%20), velocity 0,
 *     target velocity 10..19 toward the screen, state 1, countdown
 *     r%100+1, call fn_1FF1C, then run the moving step below.
 *   2 perched: count down; at 0 go back to state 1 (countdown r%50+1,
 *     fn_1FF1C) and move; otherwise draw frame 4 in place and return.
 *   1 moving: fn_1FF1C, position += velocity, velocity steps two units
 *     toward the target on each axis, a reached target is re-rolled as
 *     10 - r%20. Out of the box -20..SCREEN_W+20 x -20..SCREEN_H+20:
 *     state 0, countdown r%100+1, fn_08C17, return. Otherwise draw frame
 *     3; when the countdown hits 0, state 2, fn_08C17, countdown r%100+1.
 *
 * r is fn_01B4D (rand). Drawing is fn_0C392(frame, map, x, y, 0) where map
 * is 1 when the dirty-map byte ds:[0x4292] is 0 and 0 otherwise.
 *
 * Widescreen: the spawn edges and the off-screen box use the literal
 * screen width 0x140 and height 0xC8 (named SCREEN_W / SCREEN_H below,
 * values unchanged). They are screen coordinates: the sprite crosses the
 * viewport, not the 640-wide world.
 *
 * src/recomp/fn_1FFA3_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_01B4D, fn_1FF1C, fn_0C392 and fn_08C17 stubbed.
 *
 * The name update_flyby_critter is inferred from behavior (what the
 * sprite depicts is not known). fn_1FFA3 is a one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1FFA3(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1FFA3");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FFA3_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FFA3_00000C:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1FFA3_000018;  /* jne 0x0018 */
//     goto L_fn_1FFA3_000243;                  /* jmp 0x0243 */
// L_fn_1FFA3_000018:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1FFA3_000022;   /* je 0x0022 */
//     goto L_fn_1FFA3_0000E2;                  /* jmp 0x00E2 */
// L_fn_1FFA3_000022:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1FFA3_000030;   /* je 0x0030 */
//     goto L_fn_1FFA3_000243;                  /* jmp 0x0243 */
// L_fn_1FFA3_000030:;
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x003F; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA0E], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x004E; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA0C], dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA04], ax */
//     mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA02], ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0065; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA06], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0077; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA08], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0089; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_1FFA3_000099;   /* je 0x0099 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0E)); /* mov ax, word ds:[0xBA0E] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA0E], ax */
//     goto L_fn_1FFA3_0000A7;                  /* jmp 0x00A7 */
// L_fn_1FFA3_000099:;
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x140))); /* add word ds:[0xBA0E], 0x140 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA06)); /* mov ax, word ds:[0xBA06] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA06], ax */
// L_fn_1FFA3_0000A7:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00B0; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_1FFA3_0000C0;   /* je 0x00C0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0C)); /* mov ax, word ds:[0xBA0C] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA0C], ax */
//     goto L_fn_1FFA3_0000CE;                  /* jmp 0x00CE */
// L_fn_1FFA3_0000C0:;
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xC8))); /* add word ds:[0xBA0C], 0xC8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA08)); /* mov ax, word ds:[0xBA08] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA08], ax */
// L_fn_1FFA3_0000CE:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00D7; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0xFF79 */
// L_fn_1FFA3_0000E2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x2); /* cmp word ds:[0x5EE7], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1FFA3_000134;  /* jne 0x0134 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EDD] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDD), 0x0); /* cmp word ds:[0x5EDD], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1FFA3_000110;  /* jne 0x0110 */
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0103; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0xFF79 */
//     goto L_fn_1FFA3_000134;                  /* jmp 0x0134 */
// L_fn_1FFA3_000110:;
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
// L_fn_1FFA3_000134:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0xFF79 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     mem_write16(cpu, cpu->ds, 0xBA0E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), cpu->ax))); /* add word ds:[0xBA0E], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     mem_write16(cpu, cpu->ds, 0xBA0C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), cpu->ax))); /* add word ds:[0xBA0C], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1FFA3_000183;                  /* jmp 0x0183 */
// L_fn_1FFA3_00014A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
//     if (cc_le(cpu)) goto L_fn_1FFA3_000159;  /* jle 0x0159 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA02] */
//     goto L_fn_1FFA3_000166;                  /* jmp 0x0166 */
// L_fn_1FFA3_000159:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
//     if (cc_ge(cpu)) goto L_fn_1FFA3_000166;  /* jge 0x0166 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA02, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA02), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA02] */
// L_fn_1FFA3_000166:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
//     if (cc_le(cpu)) goto L_fn_1FFA3_000175;  /* jle 0x0175 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA04), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA04] */
//     goto L_fn_1FFA3_000182;                  /* jmp 0x0182 */
// L_fn_1FFA3_000175:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
//     if (cc_ge(cpu)) goto L_fn_1FFA3_000182;  /* jge 0x0182 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA04, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBA04), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBA04] */
// L_fn_1FFA3_000182:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1FFA3_000183:;
//     flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1FFA3_00014A;   /* jl 0x014A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA02)); /* mov ax, word ds:[0xBA02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA06)); /* cmp ax, word ds:[0xBA06] */
//     if (cc_ne(cpu)) goto L_fn_1FFA3_0001A4;  /* jne 0x01A4 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x019A; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ds, 0xBA06, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA06], ax */
// L_fn_1FFA3_0001A4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA04)); /* mov ax, word ds:[0xBA04] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA08)); /* cmp ax, word ds:[0xBA08] */
//     if (cc_ne(cpu)) goto L_fn_1FFA3_0001C0;  /* jne 0x01C0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x01B6; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ds, 0xBA08, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA08], ax */
// L_fn_1FFA3_0001C0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x154); /* cmp word ds:[0xBA0E], 0x154 */
//     if (cc_g(cpu)) goto L_fn_1FFA3_0001DE;   /* jg 0x01DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0xFFEC); /* cmp word ds:[0xBA0E], 0xFFEC */
//     if (cc_l(cpu)) goto L_fn_1FFA3_0001DE;   /* jl 0x01DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xDC); /* cmp word ds:[0xBA0C], 0xDC */
//     if (cc_g(cpu)) goto L_fn_1FFA3_0001DE;   /* jg 0x01DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0xFFEC); /* cmp word ds:[0xBA0C], 0xFFEC */
//     if (cc_ge(cpu)) goto L_fn_1FFA3_0001FB;  /* jge 0x01FB */
// L_fn_1FFA3_0001DE:;
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x01ED; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1FFA3_0001FB:;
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
//     if (cc_ne(cpu)) goto L_fn_1FFA3_000243;  /* jne 0x0243 */
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x2)); /* mov word ds:[0x5EE7], 0x2 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x023C; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
// L_fn_1FFA3_000243:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    MARGIN   = 0x14,    /* 20 px off-screen allowance; 0x154 = SCREEN_W + 20, 0xDC = SCREEN_H + 20 */

    STATE = 0x5EE7, TIMER = 0x5EDD,
    POS_X = 0xBA0E, POS_Y = 0xBA0C,
    VEL_X = 0xBA02, VEL_Y = 0xBA04,
    TGT_X = 0xBA06, TGT_Y = 0xBA08,
    DIRTY_MAP = 0x4292, STACK_LIMIT = 0x3DE4,

    ST_WAITING = 0, ST_MOVING = 1, ST_PERCHED = 2,
    FRAME_FLYING = 3, FRAME_PERCHED = 4
};

static uint16_t g(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void s(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

/* INC/DEC: ADD/SUB 1 with CF kept. */
static uint16_t step16(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void step_mem(CPU *cpu, uint16_t off, int up) { s(cpu, off, step16(cpu, g(cpu, off), up)); }

/* dec word [off] / cmp word [off], 0: true when it reached 0. */
static int count_down(CPU *cpu, uint16_t off)
{
    step_mem(cpu, off, 0);
    flags_cmp16(cpu, g(cpu, off), 0);
    return zf(cpu);
}

static int mem_is(CPU *cpu, uint16_t off, uint16_t v)
{
    flags_cmp16(cpu, g(cpu, off), v);
    return zf(cpu);
}

static void near_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_1D0A);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

#define far_call near_call

/* far call fn_01B4D / mov bx, n / cwd / idiv bx: DX = rand % n.
 * ip is the idiv's offset for the (unreachable) divide-error report. */
static uint16_t rand_mod(CPU *cpu, uint16_t n, uint16_t ip)
{
    int32_t num;
    int16_t d;
    long long q;

    far_call(cpu, fn_01B4D);
    cpu->bx = n;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0;
    num = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    d = (int16_t)cpu->bx;
    q = d ? (long long)num / d : 0;
    if (d && q >= -32768 && q <= 32767) {
        cpu->ax = (uint16_t)(int16_t)q;
        cpu->dx = (uint16_t)(int16_t)((long long)num % d);
    } else {
        cpu->cs = SEG_1D0A;
        cpu->ip = ip;
        recomp_div0("idiv16");
    }
    return cpu->dx;
}

/* rand % n, inc dx, stored as the countdown. */
static void reroll_timer(CPU *cpu, uint16_t n, uint16_t ip)
{
    rand_mod(cpu, n, ip);
    cpu->dx = step16(cpu, cpu->dx, 1);
    s(cpu, TIMER, cpu->dx);
}

/* mov ax, [off] / neg ax / mov [off], ax */
static void negate(CPU *cpu, uint16_t off)
{
    cpu->ax = g(cpu, off);
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);
    s(cpu, off, cpu->ax);
}

/* rand % 2; odd: pos = -pos (near edge, keeps a positive target);
 * even: pos += far edge and the target is negated. */
static void pick_side(CPU *cpu, uint16_t pos, uint16_t far_edge, uint16_t tgt, uint16_t ip)
{
    rand_mod(cpu, 2, ip);
    flags_logic16(cpu, cpu->dx);           /* or dx, dx */
    if (!zf(cpu)) {
        negate(cpu, pos);
    } else {
        s(cpu, pos, flags_add16(cpu, g(cpu, pos), far_edge));
        negate(cpu, tgt);
    }
}

static void spawn(CPU *cpu)
{
    s(cpu, STATE, ST_MOVING);
    s(cpu, POS_X, rand_mod(cpu, 0x14, 0x003F));
    s(cpu, POS_Y, rand_mod(cpu, 0x14, 0x004E));
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
    s(cpu, VEL_Y, cpu->ax);
    s(cpu, VEL_X, cpu->ax);
    rand_mod(cpu, 0xA, 0x0065);
    cpu->dx = flags_add16(cpu, cpu->dx, 0xA);
    s(cpu, TGT_X, cpu->dx);
    rand_mod(cpu, 0xA, 0x0077);
    cpu->dx = flags_add16(cpu, cpu->dx, 0xA);
    s(cpu, TGT_Y, cpu->dx);
    pick_side(cpu, POS_X, SCREEN_W, TGT_X, 0x0089);   /* right edge = screen width */
#ifdef DINO_DYNAMIC_VGA
    {
        int m = wide_wings_margin();
        if (m > 0) {
            int16_t px = (int16_t)g(cpu, POS_X);
            s(cpu, POS_X, (uint16_t)(px <= 0 ? (px - m) : (px + m)));
        }
    }
#endif
    pick_side(cpu, POS_Y, SCREEN_H, TGT_Y, 0x00B0);   /* bottom edge = screen height */
    reroll_timer(cpu, 0x64, 0x00D7);
    near_call(cpu, fn_1FF1C);
}

/* fn_0C392(frame, dirty_map == 0, x, y, 0) */
static void draw(CPU *cpu, uint16_t frame)
{
    flags_logic16(cpu, 0);                  /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, g(cpu, POS_Y));
    push16(cpu, g(cpu, POS_X));
    cpu->al = mem_read8(cpu, cpu->ds, DIRTY_MAP);
    cpu->ah = 0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16);     /* sbb ax, ax */
    cpu->ax = step16(cpu, cpu->ax, 1);                  /* inc ax */
    push16(cpu, cpu->ax);
    cpu->ax = frame;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C392);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
}

/* One unit toward the target; AX is left holding the velocity read. */
static void approach(CPU *cpu, uint16_t vel, uint16_t tgt)
{
    cpu->ax = g(cpu, vel);
    flags_cmp16(cpu, cpu->ax, g(cpu, tgt));
    if (!cc_le(cpu)) {
        step_mem(cpu, vel, 0);
        return;
    }
    cpu->ax = g(cpu, vel);
    flags_cmp16(cpu, cpu->ax, g(cpu, tgt));
    if (!cc_ge(cpu))
        step_mem(cpu, vel, 1);
}

/* Target reached: new target 10 - rand % 20. */
static void retarget(CPU *cpu, uint16_t vel, uint16_t tgt, uint16_t ip)
{
    cpu->ax = g(cpu, vel);
    flags_cmp16(cpu, cpu->ax, g(cpu, tgt));
    if (!zf(cpu))
        return;
    rand_mod(cpu, 0x14, ip);
    cpu->ax = 0xA;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    s(cpu, tgt, cpu->ax);
}

/* The off-screen test: x > SCREEN_W+20, x < -20, y > SCREEN_H+20 or
 * y < -20, evaluated in that order with signed compares. */
static int off_screen(CPU *cpu)
{
    int16_t wing_m = 0;
#ifdef DINO_DYNAMIC_VGA
    wing_m = (int16_t)wide_wings_margin();
#endif
    flags_cmp16(cpu, g(cpu, POS_X), (uint16_t)(SCREEN_W + MARGIN + wing_m));  /* 0x154 + wing_m */
    if (cc_g(cpu)) return 1;
    flags_cmp16(cpu, g(cpu, POS_X), (uint16_t)(-(MARGIN + wing_m)));  /* 0xFFEC - wing_m */
    if (cc_l(cpu)) return 1;
    flags_cmp16(cpu, g(cpu, POS_Y), SCREEN_H + MARGIN);  /* 0xDC: screen height + 20 */
    if (cc_g(cpu)) return 1;
    flags_cmp16(cpu, g(cpu, POS_Y), (uint16_t)-MARGIN);
    return !cc_ge(cpu);
}

static void finish(CPU *cpu)
{
    uint16_t ip, cs;

    cpu->si = pop16(cpu);
    ip = pop16(cpu);
    cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void update_flyby_critter(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("update_flyby_critter");

    push16(cpu, cpu->si);
    flags_cmp16(cpu, g(cpu, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        far_call(cpu, fn_031FF);

    cpu->al = mem_read8(cpu, cpu->ds, DG_ANIM);
    cpu->ah = 0;
    flags_logic16(cpu, cpu->ax);            /* or ax, ax */
    if (zf(cpu)) {
        finish(cpu);
        return;
    }

    if (mem_is(cpu, STATE, ST_WAITING)) {
        if (!count_down(cpu, TIMER)) {
            finish(cpu);
            return;
        }
        spawn(cpu);
    }

    if (mem_is(cpu, STATE, ST_PERCHED)) {
        if (!count_down(cpu, TIMER)) {
            draw(cpu, FRAME_PERCHED);
            finish(cpu);
            return;
        }
        s(cpu, STATE, ST_MOVING);
        reroll_timer(cpu, 0x32, 0x0103);
        near_call(cpu, fn_1FF1C);
    }

    /* moving */
    near_call(cpu, fn_1FF1C);
    cpu->ax = g(cpu, VEL_X);
    s(cpu, POS_X, flags_add16(cpu, g(cpu, POS_X), cpu->ax));
    cpu->ax = g(cpu, VEL_Y);
    s(cpu, POS_Y, flags_add16(cpu, g(cpu, POS_Y), cpu->ax));

    flags_logic16(cpu, 0);                  /* xor si, si */
    cpu->si = 0;
    for (;;) {
        flags_cmp16(cpu, cpu->si, 2);
        if (!cc_l(cpu))
            break;
        approach(cpu, VEL_X, TGT_X);
        approach(cpu, VEL_Y, TGT_Y);
        cpu->si = step16(cpu, cpu->si, 1);
    }
    retarget(cpu, VEL_X, TGT_X, 0x019A);
    retarget(cpu, VEL_Y, TGT_Y, 0x01B6);

    if (off_screen(cpu)) {
        s(cpu, STATE, ST_WAITING);
        reroll_timer(cpu, 0x64, 0x01ED);
        far_call(cpu, fn_08C17);
        finish(cpu);
        return;
    }

    draw(cpu, FRAME_FLYING);
    if (count_down(cpu, TIMER)) {
        s(cpu, STATE, ST_PERCHED);
        far_call(cpu, fn_08C17);
        reroll_timer(cpu, 0x64, 0x023C);
    }
    finish(cpu);
}

void fn_1FFA3(CPU *cpu) { update_flyby_critter(cpu); }

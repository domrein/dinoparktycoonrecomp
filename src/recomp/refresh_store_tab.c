/*
 * refresh_store_tab.c - cleaned body of fn_236F5 (linear 0x236F5).
 *
 * Far, entry 202C:3435. Three push cs / call near callers in recomp_012.c
 * (7127, 7659, 7870). Locals: [bp-2] changed flag, [bp-4] selection state,
 * [bp-0xC] line count, [bp-0xA] / [bp-8] wrap height / width, [bp-6] line
 * width, [bp-0x34] line offsets, [bp-0x5C] line lengths, [bp-0x124] text.
 *
 *   ds:[0x3C58] = DG_SCROLL = 0
 *   if ds:[0x685E]: fn_0C5AC(); ds:[0x685E] = 0
 *   [bp-4] = 0
 *   changed = fn_04F90(ds:0x4384, ds:0xB91C, 0xC8) || fn_04F90(ds:0x6FA6,
 *             ds:0xB914, 8) || fn_04F90(ds:0x689D, ds:0x6895, 8)
 *   switch (ds:[0x685C] - 1)        (the lift's jmp cs:[bx + 0x47E])
 *   case 0: [bp-4] = ds:[0x6862] == -1 ? 0 : fn_234B8((long)ds:[0x687D + sel*2])
 *   case 1: fn_235BF(); [bp-4] = ds:[0x6860] == -1 ? 0 : fn_234B8((long)ds:[0x6875 + sel*2])
 *   case 2: [bp-4] = ds:[0x6864] == -1 ? 0 : fn_234B8(far ds:[0x6885 + sel*4]); fn_2366D()
 *   case 3: text = fn_195ED(ds:[0xBFB7] + 0x8F) copied to [bp-0x124], wrapped
 *           at width 0x6E by wrap_text_lines; each line drawn with fn_1101A
 *           centred on x 0xE1 from y 0x5A, stepping by fn_10F4A() + 2
 *   if byte ds:[0x686B]: changed = 1
 *   if [bp-4] != -1: fn_0BF31(9, [bp-4] != 0)
 *   fn_0BF31(2, changed != 0)
 *
 * The bytes after the retf are the jump table (decoded by the lifter as code
 * that falls into fn_23936); they cannot run, so the cleaned body ends at
 * the retf.
 *
 * The name refresh_store_tab is inferred from behavior (no symbols or debug info).
 * fn_236F5 is a one-line shim.
 *
 * src/recomp/fn_236F5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_236F5(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_236F5");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x124)); /* sub sp, 0x124 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_236F5_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_236F5_000014:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_236F5_00002E;   /* je 0x002E */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
// L_fn_236F5_00002E:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_236F5_000081;  /* jne 0x0081 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_236F5_000081;  /* jne 0x0081 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6895);            /* mov ax, 0x6895 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_236F5_000088;   /* je 0x0088 */
// L_fn_236F5_000081:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
//     goto L_fn_236F5_00008D;                  /* jmp 0x008D */
// L_fn_236F5_000088:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
// L_fn_236F5_00008D:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov bx, word ds:[0x685C] */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_be(cpu)) goto L_fn_236F5_00009A;  /* jbe 0x009A */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
// L_fn_236F5_00009A:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     /* jmp word cs:[bx+0x47E]. Table lives in segment 234B (right after this
//        function's retf) and every target is a body below, still in fn_236F5.
//        Dispatching it as a tail call returned without mov sp, bp, so the
//        0x124-byte frame stayed live and the store's fences tab overflowed. */
//     switch (cpu->bx) {
//     case 0: goto L_fn_236F5_0000A1;
//     case 2: goto L_fn_236F5_0000CD;
//     case 4: goto L_fn_236F5_0000FD;
//     case 6: goto L_fn_236F5_00012C;
//     default: goto L_fn_236F5_0001ED;
//     }
// L_fn_236F5_0000A1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_236F5_0000C2;   /* je 0x00C2 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xFDC3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
// L_fn_236F5_0000C2:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
// L_fn_236F5_0000CD:;
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_235BF(cpu);                           /* call 0xFECA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), 0xFFFF); /* cmp word ds:[0x6860], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_236F5_0000F2;   /* je 0x00F2 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xFDC3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
// L_fn_236F5_0000F2:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
// L_fn_236F5_0000FD:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), 0xFFFF); /* cmp word ds:[0x6864], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_236F5_000120;   /* je 0x0120 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* push word ds:[bx+0x6887] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* push word ds:[bx+0x6885] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xFDC3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_236F5_000125;                  /* jmp 0x0125 */
// L_fn_236F5_000120:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
// L_fn_236F5_000125:;
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2366D(cpu);                           /* call 0xFF78 */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
// L_fn_236F5_00012C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov ax, word ds:[0xBFB7] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8F)); /* add ax, 0x8F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea ax, word ss:[bp+-0x124] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x6E)); /* mov word ss:[bp+-0x8], 0x6E */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5C)); /* lea ax, word ss:[bp+-0x5C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea ax, word ss:[bp+-0x124] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1127F(cpu);                           /* call 10AE:079F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
//     cpu->di = (uint16_t)(0x5A);              /* mov di, 0x5A */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_236F5_0001E6;                  /* jmp 0x01E6 */
// L_fn_236F5_00017E:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5C)); /* lea ax, word ss:[bp+-0x5C] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea dx, word ss:[bp+-0x124] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F77(cpu);                           /* call 10AE:0497 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->al = (uint8_t)(0xB3);               /* mov al, 0xB3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xE1);              /* mov dx, 0xE1 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea dx, word ss:[bp+-0x124] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_236F5_0001E6:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* cmp si, word ss:[bp+-0xC] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_236F5_00017E;   /* jl 0x017E */
//     goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
// L_fn_236F5_0001ED:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x686B), 0x0); /* cmp byte ds:[0x686B], 0x0 */
//     if (cc_e(cpu)) goto L_fn_236F5_0001F9;   /* je 0x01F9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
// L_fn_236F5_0001F9:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_236F5_000219;   /* je 0x0219 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
//     if (cc_e(cpu)) goto L_fn_236F5_00020A;   /* je 0x020A */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_236F5_00020C;                  /* jmp 0x020C */
// L_fn_236F5_00020A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_236F5_00020C:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_236F5_000219:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_236F5_000224;   /* je 0x0224 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_236F5_000226;                  /* jmp 0x0226 */
// L_fn_236F5_000224:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_236F5_000226:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     port_out8(cpu, 0x02, cpu->al);           /* out 0x2, al */
//     cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), 8)); /* adc al, byte ss:[bp+di] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x3)))); /* add si, word ds:[bx+di+0x3] */
//     fn_23936(cpu); return;                   /* fallthrough 0x023936 */
// }

/* fn_04F90(a, b, n) as the lift pushes it; returns the or ax, ax flags. */
static void compare_block(CPU *cpu, uint16_t a, uint16_t b, uint16_t n)
{
    cpu->ax = n;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = b;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = a;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_04F90);
    pop_args(cpu, 0xA);
    cpu->ax = logic16(cpu, cpu->ax);            /* or ax, ax */
}

/* [bp-4] = fn_234B8((long)ds:[table + sel * 2]) (cwd; push dx; push ax). */
static void select_word(CPU *cpu, uint16_t sel_addr, uint16_t table)
{
    cpu->bx = mem_read16(cpu, cpu->ds, sel_addr);
    cpu->bx = shl16(cpu, cpu->bx, 0x1);
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + table));
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_234B8);          /* push cs / call near */
    pop_args(cpu, 0x4);
    set_bp16(cpu, -0x4, cpu->ax);
}

/* AX = ss:[bp + base + SI * 2] as the lift computes it in BX. */
static uint16_t line_word(CPU *cpu, int base)
{
    cpu->bx = cpu->si;
    cpu->bx = shl16(cpu, cpu->bx, 0x1);
    cpu->ax = (uint16_t)(cpu->bp + base);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    return mem_read16(cpu, cpu->ss, cpu->bx);
}

/* fn_0BF31(id, flag != 0): AX = 1 or (xor ax, ax) 0. */
static void set_button(CPU *cpu, uint16_t id, int on)
{
    if (on)
        cpu->ax = 0x1;
    else
        cpu->ax = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    cpu->ax = id;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0BF31);
    pop_args(cpu, 0x4);
}

void refresh_store_tab(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("refresh_store_tab");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x124);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_202C);

    cpu->ax = logic16(cpu, 0);
    mem_write16(cpu, cpu->ds, 0x3C58, cpu->ax);     /* screen: scroll mirror = 0, left edge (max 0x140) */
    mem_write16(cpu, cpu->ds, 0x3DEE, cpu->ax);     /* screen: DG_SCROLL = 0, left edge (max 0x140) */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0);
    if (!cc_e(cpu)) {
        far_call(cpu, SEG_202C, fn_0C5AC);
        mem_write16(cpu, cpu->ds, 0x685E, 0x0);
    }
    set_bp16(cpu, -0x4, 0x0);

    compare_block(cpu, 0x4384, 0xB91C, 0xC8);       /* screen: not SCREEN_H, 200-byte block (see fn_1DD42) */
    if (cc_e(cpu)) {
        compare_block(cpu, 0x6FA6, 0xB914, 0x8);
        if (cc_e(cpu))
            compare_block(cpu, 0x689D, 0x6895, 0x8);
    }
    set_bp16(cpu, -0x2, cc_e(cpu) ? 0x0 : 0x1);     /* changed */

    cpu->bx = mem_read16(cpu, cpu->ds, 0x685C);     /* current tab, 1..4 */
    cpu->bx = dec16(cpu, cpu->bx);
    flags_cmp16(cpu, cpu->bx, 0x3);
    if (cc_be(cpu)) {
        cpu->bx = shl16(cpu, cpu->bx, 0x1);
        switch (cpu->bx) {                          /* jmp word cs:[bx+0x47E] */
        case 0:
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF);
            if (!cc_e(cpu))
                select_word(cpu, 0x6862, 0x687D);
            else
                set_bp16(cpu, -0x4, 0x0);
            break;
        case 2:
            far_call(cpu, SEG_202C, fn_235BF);      /* push cs / call near */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), 0xFFFF);
            if (!cc_e(cpu))
                select_word(cpu, 0x6860, 0x6875);
            else
                set_bp16(cpu, -0x4, 0x0);
            break;
        case 4:
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), 0xFFFF);
            if (!cc_e(cpu)) {
                cpu->bx = mem_read16(cpu, cpu->ds, 0x6864);
                cpu->cl = 0x2;
                cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887)));
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885)));
                far_call(cpu, SEG_202C, fn_234B8);  /* push cs / call near */
                pop_args(cpu, 0x4);
                set_bp16(cpu, -0x4, cpu->ax);
            } else {
                set_bp16(cpu, -0x4, 0x0);
            }
            far_call(cpu, SEG_202C, fn_2366D);      /* push cs / call near */
            break;
        case 6:                                     /* info text */
            cpu->ax = mem_read16(cpu, cpu->ds, 0xBFB7);
            cpu->ax = flags_add16(cpu, cpu->ax, 0x8F);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_202C, fn_195ED);
            pop_args(cpu, 0x2);
            push16(cpu, cpu->dx);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x124);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_202C, fn_05E79);
            pop_args(cpu, 0x8);
            set_bp16(cpu, -0x8, 0x6E);              /* wrap width 110, fixed layout */
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0xC);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0xA);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x8);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x5C);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x34);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x124);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_202C, fn_1127F);      /* wrap_text_lines */
            pop_args(cpu, 0x18);
            cpu->di = 0x5A;                         /* first line y */
            cpu->si = logic16(cpu, 0);
            for (;;) {
                flags_cmp16(cpu, cpu->si, bp16(cpu, -0xC));
                if (!cc_l(cpu))
                    break;
                push16(cpu, line_word(cpu, -0x5C)); /* line width */
                cpu->ax = line_word(cpu, -0x34);
                cpu->dx = (uint16_t)(cpu->bp - 0x124);
                cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
                push16(cpu, cpu->ss);
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_202C, fn_10F77);
                pop_args(cpu, 0x6);
                set_bp16(cpu, -0x6, cpu->ax);
                cpu->al = 0xB3;                     /* draw the line centred on x 0xE1 */
                push16(cpu, cpu->ax);
                cpu->ax = 0x2;
                push16(cpu, cpu->ax);
                push16(cpu, cpu->di);
                cpu->ax = bp16(cpu, -0x6);
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
                cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
                cpu->ax = sar16(cpu, cpu->ax, 0x1);
                cpu->dx = 0xE1;                     /* screen: panel centre x 225, fixed layout (not SCREEN_CX) */
                cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
                push16(cpu, cpu->dx);
                push16(cpu, cpu->ss);
                cpu->ax = line_word(cpu, -0x34);
                cpu->dx = (uint16_t)(cpu->bp - 0x124);
                cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_202C, fn_1101A);
                pop_args(cpu, 0xC);
                far_call(cpu, SEG_202C, fn_10F4A);
                cpu->ax = flags_add16(cpu, cpu->ax, 0x2);
                cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
                cpu->si = inc16(cpu, cpu->si);
            }
            break;
        }
    }

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x686B), 0x0);
    if (!cc_e(cpu))
        set_bp16(cpu, -0x2, 0x1);
    flags_cmp16(cpu, bp16(cpu, -0x4), 0xFFFF);
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, bp16(cpu, -0x4), 0x0);
        set_button(cpu, 0x9, !cc_e(cpu));
    }
    flags_cmp16(cpu, bp16(cpu, -0x2), 0x0);
    set_button(cpu, 0x2, !cc_e(cpu));
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_236F5(CPU *cpu) { refresh_store_tab(cpu); }

/*
 * handle_object_panel_control.c - cleaned body of fn_1ECE4 (linear 0x1ECE4).
 *
 * Far, entry 1D0A:1C44. Arguments: [bp+6] control id (DI), [bp+8] event.
 * Returns 0 in AX. Locals [bp-4]/[bp-2]: far pointer from fn_0BACC.
 * rec(n) is the 0x36-byte record at ds:0x5D49 + n * 0x36; sel = ds:[0x5C2C].
 *
 *   event 3, by id (the lift's two cs: jump tables; their entries are read
 *   from memory at run time and an unknown entry goes to recomp_dispatch):
 *     1:     if DG_SCROLL == 0x140: fn_1EC32(0).  sel = -1; ds:[0x3C5C] = 5
 *     2:     if DG_SCROLL == 0x140: fn_1EC32(0); close(sel)
 *            else: fn_04FB8(ds:0x6F88, ds:0xB9F6, 0xC); ds:[0x5C3C/0x5C3A] =
 *                  ds:[0xBAD6/0xBAD4]; ds:[0x3C5C] = 1; 32-bit ds:[0x5A3A] =
 *                  sum over i < ds:[0x5E63] of fn_0163F(long rec(i)+0, long w[-0x460A + 2i])
 *     4:     if DG_SCROLL == 0x140: fn_1EC32(0); close(sel);
 *                  fn_04FB8(ds:0xB9F6, ds:0x6F88, 0xC); fn_1E74D()
 *            else if fn_1D600(): ds:[0x3C5C] = 1
 *     13/14: w[-0x460A + 2*sel] += 1 (while below 0x63) / -= 1 (while not 0); fn_1E74D()
 *     0x69..0x6E: if sel != -1: rec(sel)+6 = 1, +0xA = 0, else fn_1EC32(1);
 *            sel = id - 0x69; if sel != 5 and byte ds:[0x3DFE]: fn_1E556(sel), +6 = 3
 *            else +0xA = 0, +6 = 2; then +0xA = 0; fn_1E74D(); DG_SCROLL = 0x140
 *     other ids: nothing
 *   close(sel): ds:[0x3C58] = DG_SCROLL = 0; rec(sel)+6 = 1, +0xA = 0; sel = -1
 *   event 1, id 0x70: p = fn_0BACC(id); fn_1F1E2(p[0], p[1]); fn_1005A(3);
 *            while ds:[0x9AAF]: fn_07793()
 *   always at the end: if byte ds:[0x6FC8]: fn_1E74D()
 *
 * fn_1EC32 / fn_1E74D / fn_1D600 / fn_1E556 / fn_1F1E2 are push cs / near
 * calls in this segment. The bytes after the retf are the two jump tables
 * (the lift decodes them as instructions); they are not code.
 *
 * The name handle_object_panel_control is inferred from behavior (no symbols or debug info).
 * fn_1ECE4 is a one-line shim.
 *
 * src/recomp/fn_1ECE4_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1ECE4(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1ECE4");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1ECE4_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1ECE4_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
//     if (cc_e(cpu)) goto L_fn_1ECE4_00001F;   /* je 0x001F */
//     goto L_fn_1ECE4_000273;                  /* jmp 0x0273 */
// L_fn_1ECE4_00001F:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     flags_cmp16(cpu, cpu->bx, 0x69);         /* cmp bx, 0x69 */
//     if (cc_ne(cpu)) goto L_fn_1ECE4_000029;  /* jne 0x0029 */
//     goto L_fn_1ECE4_00018E;                  /* jmp 0x018E */
// L_fn_1ECE4_000029:;
//     if (cc_g(cpu)) goto L_fn_1ECE4_00003B;   /* jg 0x003B */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     flags_cmp16(cpu, cpu->bx, 0xD);          /* cmp bx, 0xD */
//     if (cc_be(cpu)) goto L_fn_1ECE4_000034;  /* jbe 0x0034 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_000034:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x1F1D)); /* jmp word cs:[bx+0x1F1D] */
//       switch (_t) {
//         case 0x1C91: goto L_fn_1ECE4_00004D;
//         case 0x1CB2: goto L_fn_1ECE4_00006E;
//         case 0x1F00: goto L_fn_1ECE4_0002BC;
//         case 0x1D61: goto L_fn_1ECE4_00011D;
//         case 0x1E76: goto L_fn_1ECE4_000232;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1ECE4_00003B:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x6A)); /* sub bx, 0x6A */
//     flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
//     if (cc_be(cpu)) goto L_fn_1ECE4_000046;  /* jbe 0x0046 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_000046:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x1F13)); /* jmp word cs:[bx+0x1F13] */
//       switch (_t) {
//         case 0x1DD2: goto L_fn_1ECE4_00018E;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1ECE4_00004D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
//     if (cc_ne(cpu)) goto L_fn_1ECE4_00005F;  /* jne 0x005F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1EC32(cpu);                           /* call 0xFF4E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1ECE4_00005F:;
//     mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(0xFFFF)); /* mov word ds:[0x5C2C], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_00006E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
//     if (cc_ne(cpu)) goto L_fn_1ECE4_0000B1;  /* jne 0x00B1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1EC32(cpu);                           /* call 0xFF4E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x1)); /* mov word ds:[bx+0x5D4F], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(0xFFFF)); /* mov word ds:[0x5C2C], 0xFFFF */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_0000B1:;
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x5A3C, (uint16_t)(0x0)); /* mov word ds:[0x5A3C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5A3A, (uint16_t)(0x0)); /* mov word ds:[0x5A3A], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1ECE4_000114;                  /* jmp 0x0114 */
// L_fn_1ECE4_0000EB:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A))); /* mov ax, word ds:[bx+-0x460A] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x36);              /* mov bx, 0x36 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0x5A3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5A3A), cpu->ax))); /* add word ds:[0x5A3A], ax */
//     mem_write16(cpu, cpu->ds, 0x5A3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5A3C), cpu->dx, 16))); /* adc word ds:[0x5A3C], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1ECE4_000114:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1ECE4_0000EB;   /* jl 0x00EB */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_00011D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x140); /* cmp word ds:[0x3DEE], 0x140 */
//     if (cc_ne(cpu)) goto L_fn_1ECE4_00017A;  /* jne 0x017A */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1EC32(cpu);                           /* call 0xFF4E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x1)); /* mov word ds:[bx+0x5D4F], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(0xFFFF)); /* mov word ds:[0x5C2C], 0xFFFF */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E74D(cpu);                           /* call 0xFA69 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_00017A:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D600(cpu);                           /* call 0xE91C */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1ECE4_000185;  /* jne 0x0185 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_000185:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_00018E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 0xFFFF); /* cmp word ds:[0x5C2C], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1ECE4_0001B7;   /* je 0x01B7 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x1)); /* mov word ds:[bx+0x5D4F], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
//     goto L_fn_1ECE4_0001C2;                  /* jmp 0x01C2 */
// L_fn_1ECE4_0001B7:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1EC32(cpu);                           /* call 0xFF4E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1ECE4_0001C2:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF97)); /* add ax, 0xFF97 */
//     mem_write16(cpu, cpu->ds, 0x5C2C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C2C], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 0x5); /* cmp word ds:[0x5C2C], 0x5 */
//     if (cc_e(cpu)) goto L_fn_1ECE4_0001F2;   /* je 0x01F2 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1ECE4_0001F2;   /* je 0x01F2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E556(cpu);                           /* call 0xF872 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x3)); /* mov word ds:[bx+0x5D4F], 0x3 */
//     goto L_fn_1ECE4_000212;                  /* jmp 0x0212 */
// L_fn_1ECE4_0001F2:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x2)); /* mov word ds:[bx+0x5D4F], 0x2 */
// L_fn_1ECE4_000212:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov ax, word ds:[0x5C2C] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E74D(cpu);                           /* call 0xFA69 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_000232:;
//     flags_cmp16(cpu, cpu->di, 0xD);          /* cmp di, 0xD */
//     if (cc_ne(cpu)) goto L_fn_1ECE4_000252;  /* jne 0x0252 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x63); /* cmp word ds:[bx+-0x460A], 0x63 */
//     if (cc_ge(cpu)) goto L_fn_1ECE4_000269;  /* jge 0x0269 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x460A] */
//     goto L_fn_1ECE4_000269;                  /* jmp 0x0269 */
//     goto L_fn_1ECE4_000269;                  /* jmp 0x0269 */
// L_fn_1ECE4_000252:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1ECE4_000269;   /* je 0x0269 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x460A] */
// L_fn_1ECE4_000269:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E74D(cpu);                           /* call 0xFA69 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_000273:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x1); /* cmp word ss:[bp+0x8], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1ECE4_0002BC;  /* jne 0x02BC */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     flags_cmp16(cpu, cpu->ax, 0x70);         /* cmp ax, 0x70 */
//     if (cc_e(cpu)) goto L_fn_1ECE4_000282;   /* je 0x0282 */
//     goto L_fn_1ECE4_0002BC;                  /* jmp 0x02BC */
// L_fn_1ECE4_000282:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1F1E2(cpu);                           /* call 0x04FE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1005A(cpu);                           /* call 0F0B:0FAA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1ECE4_0002B5;                  /* jmp 0x02B5 */
// L_fn_1ECE4_0002B0:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07793(cpu);                           /* call 0693:0E63 */
// L_fn_1ECE4_0002B5:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0); /* cmp word ds:[0x9AAF], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1ECE4_0002B0;  /* jne 0x02B0 */
// L_fn_1ECE4_0002BC:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x6FC8), 0x0); /* cmp byte ds:[0x6FC8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1ECE4_0002C7;   /* je 0x02C7 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E74D(cpu);                           /* call 0xFA69 */
// L_fn_1ECE4_0002C7:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
//     { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
//     { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
//     { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
//     { uint8_t _v = (uint8_t)mem_read8(cpu, cpu->ds, cpu->di); uint8_t _n = (cpu->cl) & 0x1F; if (_n) { uint8_t _c = _n % 9; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x100ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (9 - _c)))) & 0x1FFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 8) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)((uint8_t)_r)); } } /* rcr byte ds:[di], cl */
//     { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
//     cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0xB2, 8)); /* sbb al, 0xB2 */
//     cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x0, 8)); /* sbb al, 0x0 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, 0x1F00, 16)); /* sbb ax, 0x1F00 */
//     mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
//     mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
//     mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
//     mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
//     mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
//     mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
//     mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bl))); /* add byte ds:[bx], bl */
//     if (cc_be(cpu)) { recomp_dispatch(cpu, 0x1EFF, 0x5); return; } /* tail-jcc 0x01EFF5 */ /* jbe 0x0311 */
//     if (cc_be(cpu)) { recomp_dispatch(cpu, 0x1EFF, 0x7); return; } /* tail-jcc 0x01EFF7 */ /* jbe 0x0313 */
//     fn_1EFD9(cpu); return;                   /* fallthrough 0x01EFD9 */
// }

/* BX = sel * 0x36 as the lift computes it (mov ax, ds:[0x5C2C];
 * mov dx, 0x36; imul dx; mov bx, ax). Records are at ds:0x5D49. */
static void sel_record(CPU *cpu)
{
    cpu->ax = mem_read16(cpu, cpu->ds, 0x5C2C);
    cpu->dx = 0x36;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
}

/* ds:[0x3C58] = DG_SCROLL = 0; record sel: +6 = 1, +0xA = 0; sel = -1. */
static void close_selection(CPU *cpu)
{
    cpu->ax = logic16(cpu, 0);
    mem_write16(cpu, cpu->ds, 0x3C58, cpu->ax);
    mem_write16(cpu, cpu->ds, 0x3DEE, cpu->ax);     /* screen: DG_SCROLL = 0, left edge of the scroll range */
    sel_record(cpu);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), 0x1);
    sel_record(cpu);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), 0x0);
    mem_write16(cpu, cpu->ds, 0x5C2C, 0xFFFF);
}

/* fn_1EC32(arg): xor ax, ax (arg 0) or mov ax, 1; push ax; push cs; call. */
static void call_1EC32(CPU *cpu, uint16_t arg)
{
    cpu->ax = arg ? arg : logic16(cpu, 0);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_1EC32);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x2);
}

/* fn_04FB8(ds:dst, ds:src, 0xC), pushed as the lift does. */
static void copy_12(CPU *cpu, uint16_t dst, uint16_t src)
{
    cpu->ax = 0xC;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = src;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = dst;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_04FB8);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
}

/* One step of the id-2 total: ds:[0x5A3A] (32-bit) += fn_0163F(dx:ax, cx:bx)
 * with dx:ax = (long)rec(si)+0 and cx:bx = (long)w[-0x460A + 2*si]. */
static void add_record_total(CPU *cpu)
{
    cpu->bx = shl16(cpu, cpu->si, 1);
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A));
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);
    cpu->ax = cpu->si;
    cpu->bx = 0x36;
    push16(cpu, cpu->dx);
    imul16(cpu, cpu->bx);
    cpu->bx = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49));
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = pop16(cpu);
    cpu->bx = pop16(cpu);
    far_call(cpu, SEG_1D0A, fn_0163F);              /* 32-bit multiply */
    mem_write16(cpu, cpu->ds, 0x5A3A, flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5A3A), cpu->ax));
    mem_write16(cpu, cpu->ds, 0x5A3C, (uint16_t)flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5A3C), cpu->dx, 16));
}

/* The event-3 jump: returns the lift's target offset (0x4D, 0x6E, 0x11D,
 * 0x18E, 0x232, or 0x2BC = nothing to do), or -1 after an unknown table
 * entry went to recomp_dispatch. The tables are read from memory, as in
 * the lift; in the game image cs:0x1F1D holds, for ids 1..14:
 * 1C91 1CB2 1F00 1D61 1F00 x8 1E76 1E76, and cs:0x1F13 holds 1DD2 x5. */
static int control_target(CPU *cpu)
{
    uint16_t t;
    cpu->bx = cpu->di;
    flags_cmp16(cpu, cpu->bx, 0x69);
    if (cc_e(cpu))
        return 0x18E;
    if (!cc_g(cpu)) {
        cpu->bx = dec16(cpu, cpu->bx);
        flags_cmp16(cpu, cpu->bx, 0xD);
        if (!cc_be(cpu))
            return 0x2BC;
        cpu->bx = shl16(cpu, cpu->bx, 1);
        t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x1F1D));   /* ids 1..14 */
        switch (t) {
        case 0x1C91: return 0x4D;
        case 0x1CB2: return 0x6E;
        case 0x1F00: return 0x2BC;
        case 0x1D61: return 0x11D;
        case 0x1E76: return 0x232;
        }
    } else {
        cpu->bx = flags_sub16(cpu, cpu->bx, 0x6A);
        flags_cmp16(cpu, cpu->bx, 0x4);
        if (!cc_be(cpu))
            return 0x2BC;
        cpu->bx = shl16(cpu, cpu->bx, 1);
        t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x1F13));   /* ids 0x6A..0x6E */
        if (t == 0x1DD2)
            return 0x18E;
    }
    recomp_dispatch(cpu, SEG_1D0A, t);
    return -1;
}

void handle_object_panel_control(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("handle_object_panel_control");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, 0x6);                       /* control id */
    stack_check(cpu, SEG_1D0A);

    flags_cmp16(cpu, bp16(cpu, 0x8), 0x3);
    if (cc_e(cpu)) {                                /* event 3: run the control */
        { extern int tutorial_staff_block_click(CPU *cpu, uint16_t id);
          if (tutorial_staff_block_click(cpu, cpu->di)) goto tutorial_blocked; }
        switch (control_target(cpu)) {
        case -1:
            return;                                 /* unknown table entry: dispatched, as in the lift */
        case 0x4D:                                  /* id 1 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), SCROLL_MAX);   /* screen: DG_SCROLL at scroll max 0x140 (WORLD_W - SCREEN_W) */
            if (cc_e(cpu))
                call_1EC32(cpu, 0);
            mem_write16(cpu, cpu->ds, 0x5C2C, 0xFFFF);
            mem_write16(cpu, cpu->ds, 0x3C5C, 0x5);
            break;
        case 0x6E:                                  /* id 2 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), SCROLL_MAX);   /* screen: DG_SCROLL at scroll max 0x140 (WORLD_W - SCREEN_W) */
            if (cc_e(cpu)) {
                call_1EC32(cpu, 0);
                close_selection(cpu);
            } else {
                copy_12(cpu, 0x6F88, 0xB9F6);
                cpu->ax = mem_read16(cpu, cpu->ds, 0xBAD6);
                cpu->dx = mem_read16(cpu, cpu->ds, 0xBAD4);
                mem_write16(cpu, cpu->ds, 0x5C3C, cpu->ax);
                mem_write16(cpu, cpu->ds, 0x5C3A, cpu->dx);
                mem_write16(cpu, cpu->ds, 0x3C5C, 0x1);
                mem_write16(cpu, cpu->ds, 0x5A3C, 0x0);
                mem_write16(cpu, cpu->ds, 0x5A3A, 0x0);
                cpu->si = logic16(cpu, 0);
                for (;;) {
                    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63));
                    if (!cc_l(cpu))
                        break;
                    add_record_total(cpu);
                    cpu->si = inc16(cpu, cpu->si);
                }
            }
            break;
        case 0x11D:                                 /* id 4 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), SCROLL_MAX);   /* screen: DG_SCROLL at scroll max 0x140 (WORLD_W - SCREEN_W) */
            if (cc_e(cpu)) {
                call_1EC32(cpu, 0);
                close_selection(cpu);
                copy_12(cpu, 0xB9F6, 0x6F88);
                far_call(cpu, SEG_1D0A, fn_1E74D);
            } else {
                far_call(cpu, SEG_1D0A, fn_1D600);
                cpu->ax = logic16(cpu, cpu->ax);    /* or ax, ax */
                if (!cc_e(cpu))
                    mem_write16(cpu, cpu->ds, 0x3C5C, 0x1);
            }
            break;
        case 0x18E:                                 /* ids 0x69..0x6E: select record id - 0x69 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 0xFFFF);
            if (!cc_e(cpu)) {
                sel_record(cpu);
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), 0x1);
                sel_record(cpu);
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), 0x0);
            } else {
                call_1EC32(cpu, 1);
            }
            cpu->ax = flags_add16(cpu, cpu->di, 0xFF97);                 /* id - 0x69 */
            mem_write16(cpu, cpu->ds, 0x5C2C, cpu->ax);
            {
                int open = 0;
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 0x5);
                if (!cc_e(cpu)) {
                    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0);
                    open = !cc_e(cpu);
                }
                if (open) {
                    push16(cpu, cpu->ax);
                    far_call(cpu, SEG_1D0A, fn_1E556);
                    cpu->sp = flags_add16(cpu, cpu->sp, 0x2);
                    sel_record(cpu);
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), 0x3);
                } else {
                    sel_record(cpu);
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), 0x0);
                    sel_record(cpu);
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), 0x2);
                }
            }
            sel_record(cpu);
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), 0x0);
            far_call(cpu, SEG_1D0A, fn_1E74D);
            cpu->ax = SCROLL_MAX;                        /* screen: scroll max 0x140 (WORLD_W - SCREEN_W) */
            mem_write16(cpu, cpu->ds, 0x3C58, cpu->ax);
            mem_write16(cpu, cpu->ds, 0x3DEE, cpu->ax);                  /* screen: DG_SCROLL = 0x140, right edge */
            break;
        case 0x232:                                 /* ids 13 / 14: step the count up / down */
            flags_cmp16(cpu, cpu->di, 0xD);
            if (cc_e(cpu)) {
                cpu->bx = shl16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 1);
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x63);
                if (!cc_ge(cpu)) {
                    cpu->bx = shl16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 1);
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A),
                                inc16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A))));
                }
            } else {
                cpu->bx = shl16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 1);
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0);
                if (!cc_e(cpu)) {
                    cpu->bx = shl16(cpu, mem_read16(cpu, cpu->ds, 0x5C2C), 1);
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A),
                                dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A))));
                }
            }
            far_call(cpu, SEG_1D0A, fn_1E74D);
            break;
        default:                                    /* 0x2BC: nothing to do */
            break;
        }
    } else {
        flags_cmp16(cpu, bp16(cpu, 0x8), 0x1);
        if (cc_e(cpu)) {                            /* event 1 */
            cpu->ax = cpu->di;
            flags_cmp16(cpu, cpu->ax, 0x70);
            if (cc_e(cpu)) {                        /* id 0x70: help text */
                push16(cpu, cpu->di);
                far_call(cpu, SEG_1D0A, fn_0BACC);
                cpu->sp = flags_add16(cpu, cpu->sp, 0x2);
                set_bp16(cpu, -0x2, cpu->dx);
                set_bp16(cpu, -0x4, cpu->ax);
                cpu->bx = bp16(cpu, -0x4);          /* les bx, [bp-4] */
                cpu->es = bp16(cpu, -0x2);
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
                push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
                far_call(cpu, SEG_1D0A, fn_1F1E2);
                cpu->sp = flags_add16(cpu, cpu->sp, 0x4);
                cpu->al = 0x3;
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_1D0A, fn_1005A);
                cpu->sp = flags_add16(cpu, cpu->sp, 0x2);
                for (;;) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0);
                    if (cc_e(cpu))
                        break;
                    far_call(cpu, SEG_1D0A, fn_07793);
                }
            }
        }
    }

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x6FC8), 0x0);
    if (!cc_e(cpu))
        far_call(cpu, SEG_1D0A, fn_1E74D);
tutorial_blocked:
    cpu->ax = logic16(cpu, 0);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1ECE4(CPU *cpu) { handle_object_panel_control(cpu); }

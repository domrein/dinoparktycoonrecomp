/*
 * animate_dinomart_scene.c - cleaned body of fn_248B2 (linear 0x248B2).
 *
 * Far, entry 234B:1462. No arguments, no locals. SI (saved difference) and
 * DI (next sprite frame) are saved. Animation tick of the DinoMart dino
 * shop (inferred role).
 *
 *   store busy ds:0x685E != 0: fn_1D11F(); nop; fn_24D83(); return
 *   mouse buttons ds:0x3DFE changed since ds:0x68A7:
 *       fn_1A4A6(-1, buttons == 0 ? 1 : 0); byte ds:0xB047 = 0;
 *       ds:0x68A7 = buttons
 *   fn_24896()
 *   selected species ds:0x68A5 != -1:
 *       no animation (ds:0xBB1A == -1): show_price(species price)
 *       draw sprites species + 0x19 at (x, y) and species + 0x2D at
 *       (x + 0xB, y + 0x27)   [x = ds:0xBB1E, y = ds:0xBB1C]
 *   if ds:0xBB1A != -1 (animation active):
 *     moving, ds:0xBB18 < ds:0xBB14:
 *       frame ds:0xBB12 in 0x11..0x17 (walk cycle):
 *         frame 0x11: play sound ds:0xBAA4/6
 *         speed ds:0xBB10 += 3 while < 300
 *         ds:0xBB18 += speed / 8
 *         past DG_SCROLL + SCREEN_W: fn_08C17(); fn_0C596(); fn_24646(0)
 *         next frame: 0x17 -> 0x16 (sound ds:0xBAA8/A unless busy), else
 *         frame + 1
 *       other frames:
 *         within 50 pixels of the target: speed = difference / 5 if that
 *         is larger than the sign of the difference, else the sign
 *         ds:0xBB18 += speed
 *         past DG_SCROLL + SCREEN_W: Vegasaurus (0x13): clear selection and
 *         animation, fn_0BF31(2, 1); else fn_08C17(); fn_0C596(); fn_24646(0)
 *       if the store became busy: return
 *       draw frame at (ds:0xBB18, ds:0xBB16); ds:0xBB12 = next frame; return
 *     arrived:
 *       draw frame; step 0: fn_08C17(); step 4: sound ds:0xBA98/A
 *       other species:
 *         step != 0x63: draw step + 1 at (x + 8, y + 9)
 *         step == 0xA: sound ds:0xBA9C/E
 *         step < 0xE: step++; return
 *         step == 0xE: fn_247FA(species); start walk-away (frame 0x11,
 *             draw y -= 0xB, pos++, speed 0x10, target 0x2B2, step 0);
 *             return
 *       Vegasaurus:
 *         step < 0xB: draw step + 1; 0xB..0x11: draw step + 0x3D (step
 *         0xE: sound ds:0xBAA0/2); 0x12: draw 0x4E, sprite 0x4E, font
 *         glyph at +0x79E; 0x13..0x18: draw step + 0x2E at (x, 0x7B);
 *         0x19: draw 0x47, sprite 0x47, glyph +0x6EF, fn_24781(), frame 0,
 *         target 0x2B2, speed 0xA, refund species price to working cash,
 *         step = 0x63
 *         step != 0x63: step++
 *
 * SCREEN_W is the widescreen viewport width (original constant 0x140).
 * The duplicate epilogues after two internal returns are unreachable and
 * kept verbatim. The name animate_dinomart_scene is inferred from
 * behavior. fn_248B2 is a one-line shim.
 *
 * src/recomp/fn_248B2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "screen.h"

#define STORE_BUSY         0x685E
#define MOUSE_BUTTONS      0x3DFE   /* byte */
#define LAST_MOUSE_BUTTONS 0x68A7
#define CURSOR_DIRTY       0xB047   /* byte */
#define SELECTED_SPECIES   0x68A5
#define VEGASAURUS         0x13
#define ANIM_STEP          0xBB1A
#define SPRITE_Y           0xBB1C
#define SPRITE_X           0xBB1E
#define SPRITE_POS         0xBB18
#define TARGET_POS         0xBB14
#define SPRITE_FRAME       0xBB12
#define MOVE_SPEED         0xBB10
#define SPRITE_DRAW_Y      0xBB16
#define DG_SCROLL          0x3DEE
#define SPECIES_PRICE_LO   0x4550   /* species[i].price, int32; stride 0x1A */
#define SPECIES_PRICE_HI   0x4552
#define WORKING_CASH_LO    0xBAD4
#define WORKING_CASH_HI    0xBAD6
#define SOUND_BAA4_LO      0xBAA4
#define SOUND_BAA4_HI      0xBAA6
#define SOUND_BAA8_LO      0xBAA8
#define SOUND_BAA8_HI      0xBAAA
#define SOUND_BA98_LO      0xBA98
#define SOUND_BA98_HI      0xBA9A
#define SOUND_BA9C_LO      0xBA9C
#define SOUND_BA9C_HI      0xBA9E
#define SOUND_BAA0_LO      0xBAA0
#define SOUND_BAA0_HI      0xBAA2

// Old lifted code, kept for review:
//
// void fn_248B2(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_248B2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_248B2_000010;   /* ja 0x0010 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_248B2_000010:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_248B2_000025;   /* je 0x0025 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D11F(cpu);                           /* call 1D0A:007F */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24D83(cpu);                           /* call 0x04D1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_248B2_000025:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x68A7)); /* cmp ax, word ds:[0x68A7] */
//     if (cc_e(cpu)) goto L_fn_248B2_000067;   /* je 0x0067 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_248B2_00004B;  /* jne 0x004B */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4A6(cpu);                           /* call 1984:0C66 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_248B2_00005A;                  /* jmp 0x005A */
// L_fn_248B2_00004B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4A6(cpu);                           /* call 1984:0C66 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_248B2_00005A:;
//     mem_write8(cpu, cpu->ds, 0xB047, (uint8_t)(0x0)); /* mov byte ds:[0xB047], 0x0 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x68A7, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A7], ax */
// L_fn_248B2_000067:;
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24896(cpu);                           /* call 0xFFE4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0xFFFF); /* cmp word ds:[0x68A5], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_248B2_0000D2;   /* je 0x00D2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_248B2_000092;  /* jne 0x0092 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* push word ds:[bx+0x4552] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* push word ds:[bx+0x4550] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xEC06 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_248B2_000092:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1C)); /* push word ds:[0xBB1C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x19)); /* add ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x27)); /* add ax, 0x27 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB)); /* add ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2D)); /* add ax, 0x2D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_248B2_0000D2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_248B2_0000DC;  /* jne 0x00DC */
//     goto L_fn_248B2_0004CD;                  /* jmp 0x04CD */
// L_fn_248B2_0000DC:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB18)); /* mov ax, word ds:[0xBB18] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB14)); /* cmp ax, word ds:[0xBB14] */
//     if (cc_l(cpu)) goto L_fn_248B2_0000E8;   /* jl 0x00E8 */
//     goto L_fn_248B2_000249;                  /* jmp 0x0249 */
// L_fn_248B2_0000E8:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x11); /* cmp word ds:[0xBB12], 0x11 */
//     if (cc_ge(cpu)) goto L_fn_248B2_0000F2;  /* jge 0x00F2 */
//     goto L_fn_248B2_000183;                  /* jmp 0x0183 */
// L_fn_248B2_0000F2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x17); /* cmp word ds:[0xBB12], 0x17 */
//     if (cc_le(cpu)) goto L_fn_248B2_0000FC;  /* jle 0x00FC */
//     goto L_fn_248B2_000183;                  /* jmp 0x0183 */
// L_fn_248B2_0000FC:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x11); /* cmp word ds:[0xBB12], 0x11 */
//     if (cc_ne(cpu)) goto L_fn_248B2_000113;  /* jne 0x0113 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_248B2_000113:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB10), 0x12C); /* cmp word ds:[0xBB10], 0x12C */
//     if (cc_ge(cpu)) goto L_fn_248B2_000120;  /* jge 0x0120 */
//     mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB10), 0x3))); /* add word ds:[0xBB10], 0x3 */
// L_fn_248B2_000120:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB10)); /* mov ax, word ds:[0xBB10] */
//     cpu->bx = (uint16_t)(0x8);               /* mov bx, 0x8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0127; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB18), cpu->ax))); /* add word ds:[0xBB18], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB18)); /* cmp ax, word ds:[0xBB18] */
//     if (cc_ge(cpu)) goto L_fn_248B2_00014D;  /* jge 0x014D */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24646(cpu);                           /* call 0xFD94 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_248B2_00014D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x17); /* cmp word ds:[0xBB12], 0x17 */
//     if (cc_ne(cpu)) goto L_fn_248B2_000177;  /* jne 0x0177 */
//     cpu->di = (uint16_t)(0x16);              /* mov di, 0x16 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_248B2_000161;   /* je 0x0161 */
//     goto L_fn_248B2_000219;                  /* jmp 0x0219 */
// L_fn_248B2_000161:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAAA)); /* push word ds:[0xBAAA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA8)); /* push word ds:[0xBAA8] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08B64(cpu);                           /* call 0862:0544 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_248B2_000219;                  /* jmp 0x0219 */
//     goto L_fn_248B2_000219;                  /* jmp 0x0219 */
// L_fn_248B2_000177:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB12)); /* mov ax, word ds:[0xBB12] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_248B2_000219;                  /* jmp 0x0219 */
//     goto L_fn_248B2_000219;                  /* jmp 0x0219 */
// L_fn_248B2_000183:;
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB12)); /* mov di, word ds:[0xBB12] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB14)); /* mov ax, word ds:[0xBB14] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB18))); /* sub ax, word ds:[0xBB18] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_ge(cpu)) goto L_fn_248B2_0001CD;  /* jge 0x01CD */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x01A0; recomp_div0("idiv16"); } } /* idiv bx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_248B2_0001AC;  /* jge 0x01AC */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     goto L_fn_248B2_0001AF;                  /* jmp 0x01AF */
// L_fn_248B2_0001AC:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_248B2_0001AF:;
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
//     if (cc_le(cpu)) goto L_fn_248B2_0001BE;  /* jle 0x01BE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x01BA; recomp_div0("idiv16"); } } /* idiv bx */
//     goto L_fn_248B2_0001CA;                  /* jmp 0x01CA */
// L_fn_248B2_0001BE:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_248B2_0001C7;  /* jge 0x01C7 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     goto L_fn_248B2_0001CA;                  /* jmp 0x01CA */
// L_fn_248B2_0001C7:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_248B2_0001CA:;
//     mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB10], ax */
// L_fn_248B2_0001CD:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB10)); /* mov ax, word ds:[0xBB10] */
//     mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB18), cpu->ax))); /* add word ds:[0xBB18], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB18)); /* cmp ax, word ds:[0xBB18] */
//     if (cc_ge(cpu)) goto L_fn_248B2_000219;  /* jge 0x0219 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_248B2_000205;  /* jne 0x0205 */
//     mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(0xFFFF)); /* mov word ds:[0x68A5], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_248B2_000219;                  /* jmp 0x0219 */
// L_fn_248B2_000205:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24646(cpu);                           /* call 0xFD94 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_248B2_000219:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_248B2_000223;   /* je 0x0223 */
//     goto L_fn_248B2_0004CD;                  /* jmp 0x04CD */
// L_fn_248B2_000223:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB16)); /* push word ds:[0xBB16] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB18)); /* push word ds:[0xBB18] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB12)); /* push word ds:[0xBB12] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(cpu->di)); /* mov word ds:[0xBB12], di */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_248B2_000249:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB16)); /* push word ds:[0xBB16] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB18)); /* push word ds:[0xBB18] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB12)); /* push word ds:[0xBB12] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x0); /* cmp word ds:[0xBB1A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_248B2_000271;  /* jne 0x0271 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     goto L_fn_248B2_000288;                  /* jmp 0x0288 */
// L_fn_248B2_000271:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x4); /* cmp word ds:[0xBB1A], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_248B2_000288;  /* jne 0x0288 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_248B2_000288:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_248B2_000292;  /* jne 0x0292 */
//     goto L_fn_248B2_00031E;                  /* jmp 0x031E */
// L_fn_248B2_000292:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x63); /* cmp word ds:[0xBB1A], 0x63 */
//     if (cc_e(cpu)) goto L_fn_248B2_0002BA;   /* je 0x02BA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_248B2_0002BA:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xA); /* cmp word ds:[0xBB1A], 0xA */
//     if (cc_ne(cpu)) goto L_fn_248B2_0002D1;  /* jne 0x02D1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_248B2_0002D1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xE); /* cmp word ds:[0xBB1A], 0xE */
//     if (cc_ge(cpu)) goto L_fn_248B2_0002E0;  /* jge 0x02E0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_248B2_0002E0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xE); /* cmp word ds:[0xBB1A], 0xE */
//     if (cc_e(cpu)) goto L_fn_248B2_0002EA;   /* je 0x02EA */
//     goto L_fn_248B2_0004CD;                  /* jmp 0x04CD */
// L_fn_248B2_0002EA:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_247FA(cpu);                           /* call 0xFF48 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(0x11)); /* mov word ds:[0xBB12], 0x11 */
//     mem_write16(cpu, cpu->ds, 0xBB16, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB16), 0xB))); /* sub word ds:[0xBB16], 0xB */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB18), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB18] */
//     mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(0x10)); /* mov word ds:[0xBB10], 0x10 */
//     mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(0x2B2)); /* mov word ds:[0xBB14], 0x2B2 */
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_248B2_00031E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xB); /* cmp word ds:[0xBB1A], 0xB */
//     if (cc_ge(cpu)) goto L_fn_248B2_000349;  /* jge 0x0349 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
// L_fn_248B2_000349:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x12); /* cmp word ds:[0xBB1A], 0x12 */
//     if (cc_ge(cpu)) goto L_fn_248B2_000393;  /* jge 0x0393 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3D)); /* add ax, 0x3D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xE); /* cmp word ds:[0xBB1A], 0xE */
//     if (cc_e(cpu)) goto L_fn_248B2_00037D;   /* je 0x037D */
//     goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
// L_fn_248B2_00037D:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA2)); /* push word ds:[0xBAA2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA0)); /* push word ds:[0xBAA0] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
//     goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
// L_fn_248B2_000393:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x12); /* cmp word ds:[0xBB1A], 0x12 */
//     if (cc_ne(cpu)) goto L_fn_248B2_000405;  /* jne 0x0405 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4E);              /* mov ax, 0x4E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4E);              /* mov ax, 0x4E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7A0))); /* mov al, byte es:[bx+0x7A0] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x79E))); /* push word es:[bx+0x79E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
// L_fn_248B2_000405:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x19); /* cmp word ds:[0xBB1A], 0x19 */
//     if (cc_ge(cpu)) goto L_fn_248B2_00042C;  /* jge 0x042C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2E)); /* add ax, 0x2E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
// L_fn_248B2_00042C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x19); /* cmp word ds:[0xBB1A], 0x19 */
//     if (cc_e(cpu)) goto L_fn_248B2_000436;   /* je 0x0436 */
//     goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
// L_fn_248B2_000436:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6F1))); /* mov al, byte es:[bx+0x6F1] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF))); /* push word es:[bx+0x6EF] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1C)); /* push word ds:[0xBB1C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24781(cpu);                           /* call 0xFECF */
//     mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(0x0)); /* mov word ds:[0xBB12], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(0x2B2)); /* mov word ds:[0xBB14], 0x2B2 */
//     mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(0xA)); /* mov word ds:[0xBB10], 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x63)); /* mov word ds:[0xBB1A], 0x63 */
// L_fn_248B2_0004C2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x63); /* cmp word ds:[0xBB1A], 0x63 */
//     if (cc_e(cpu)) goto L_fn_248B2_0004CD;   /* je 0x04CD */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
// L_fn_248B2_0004CD:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void animate_dinomart_scene(CPU *cpu)
{
    /* Prologue: no locals, SI and DI saved, stack check. */
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_248B2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_234B);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
    if (!cc_e(cpu)) {
        /* Store busy (sell mode): fn_1D11F(); fn_24D83(); return. */
    far_call(cpu, SEG_234B, fn_1D11F);       /* call 1D0A:007F */
    /* nop */                                /* nop */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_24D83);            /* call 0x04D1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
        return;
    }

    /* Mouse button ds:MOUSE_BUTTONS changed since ds:LAST_MOUSE_BUTTONS: update the cursor. */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, MOUSE_BUTTONS)); /* mov al, byte ds:[MOUSE_BUTTONS] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LAST_MOUSE_BUTTONS)); /* cmp ax, word ds:[LAST_MOUSE_BUTTONS] */
    if (!cc_e(cpu)) {
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, MOUSE_BUTTONS)); /* mov al, byte ds:[MOUSE_BUTTONS] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_1A4A6);       /* call 1984:0C66 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        } else {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_1A4A6);       /* call 1984:0C66 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
    mem_write8(cpu, cpu->ds, CURSOR_DIRTY, (uint8_t)(0x0)); /* mov byte ds:[CURSOR_DIRTY], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, MOUSE_BUTTONS)); /* mov al, byte ds:[MOUSE_BUTTONS] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, LAST_MOUSE_BUTTONS, (uint16_t)(cpu->ax)); /* mov word ds:[LAST_MOUSE_BUTTONS], ax */
    }
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_24896);            /* call 0xFFE4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES), 0xFFFF); /* cmp word ds:[SELECTED_SPECIES], 0xFFFF */
    if (!cc_e(cpu)) {
        /* A species is selected: show its price unless an animation runs, and draw it. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xFFFF); /* cmp word ds:[ANIM_STEP], 0xFFFF */
        if (cc_e(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* push word ds:[bx+SPECIES_PRICE_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* push word ds:[bx+SPECIES_PRICE_LO] */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_234B8);            /* call 0xEC06 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_Y)); /* push word ds:[SPRITE_Y] */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_X)); /* push word ds:[SPRITE_X] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x19)); /* add ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_Y)); /* mov ax, word ds:[SPRITE_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x27)); /* add ax, 0x27 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB)); /* add ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2D)); /* add ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xFFFF); /* cmp word ds:[ANIM_STEP], 0xFFFF */
    if (cc_ne(cpu)) {
        /* An animation step is active (ds:ANIM_STEP != -1). */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_POS)); /* mov ax, word ds:[SPRITE_POS] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, TARGET_POS)); /* cmp ax, word ds:[TARGET_POS] */
        if (cc_l(cpu)) {
            /* Moving: ds:SPRITE_POS < target ds:TARGET_POS. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SPRITE_FRAME), 0x11); /* cmp word ds:[SPRITE_FRAME], 0x11 */
            int walk_frames;
            if (cc_ge(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SPRITE_FRAME), 0x17); /* cmp word ds:[SPRITE_FRAME], 0x17 */
                walk_frames = cc_le(cpu);
            } else {
                walk_frames = 0;
            }
            if (walk_frames) {
                /* Walk frames 0x11..0x17: accelerate, move speed/8, loop frames. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SPRITE_FRAME), 0x11); /* cmp word ds:[SPRITE_FRAME], 0x11 */
                if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA4_HI)); /* push word ds:[SOUND_BAA4_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA4_LO)); /* push word ds:[SOUND_BAA4_LO] */
    far_call(cpu, SEG_234B, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MOVE_SPEED), 0x12C); /* cmp word ds:[MOVE_SPEED], 0x12C */
                if (!cc_ge(cpu)) {
    mem_write16(cpu, cpu->ds, MOVE_SPEED, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, MOVE_SPEED), 0x3))); /* add word ds:[MOVE_SPEED], 0x3 */
                }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MOVE_SPEED)); /* mov ax, word ds:[MOVE_SPEED] */
    cpu->bx = (uint16_t)(0x8);               /* mov bx, 0x8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0127; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, SPRITE_POS, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, SPRITE_POS), cpu->ax))); /* add word ds:[SPRITE_POS], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SCROLL)); /* mov ax, word ds:[DG_SCROLL] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, SPRITE_POS)); /* cmp ax, word ds:[SPRITE_POS] */
                if (!cc_ge(cpu)) {
                    /* Moved past the right edge: fn_08C17(); fn_0C596(); open_item_screen(0). */
    far_call(cpu, SEG_234B, fn_08C17);       /* call 0862:05F7 */
    far_call(cpu, SEG_234B, fn_0C596);       /* call 0B29:1306 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_24646);            /* call 0xFD94 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SPRITE_FRAME), 0x17); /* cmp word ds:[SPRITE_FRAME], 0x17 */
                if (cc_e(cpu)) {
    cpu->di = (uint16_t)(0x16);              /* mov di, 0x16 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
                    if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA8_HI)); /* push word ds:[SOUND_BAA8_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA8_LO)); /* push word ds:[SOUND_BAA8_LO] */
    far_call(cpu, SEG_234B, fn_08B64);       /* call 0862:0544 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                    }
                } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_FRAME)); /* mov ax, word ds:[SPRITE_FRAME] */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
                }
            } else {
                /* Other frames: ease toward the target when within 50 pixels. */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_FRAME)); /* mov di, word ds:[SPRITE_FRAME] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, TARGET_POS)); /* mov ax, word ds:[TARGET_POS] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, SPRITE_POS))); /* sub ax, word ds:[SPRITE_POS] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
                if (!cc_ge(cpu)) {
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x01A0; recomp_div0("idiv16"); } } /* idiv bx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
                    if (cc_ge(cpu)) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                    } else {
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
                    }
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
                    if (!cc_le(cpu)) {
                        /* Step = difference / 5. */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x01BA; recomp_div0("idiv16"); } } /* idiv bx */
                    } else {
                        /* Step = sign of the difference. */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
                        if (cc_ge(cpu)) {
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                        } else {
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
                        }
                    }
    mem_write16(cpu, cpu->ds, MOVE_SPEED, (uint16_t)(cpu->ax)); /* mov word ds:[MOVE_SPEED], ax */
                }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MOVE_SPEED)); /* mov ax, word ds:[MOVE_SPEED] */
    mem_write16(cpu, cpu->ds, SPRITE_POS, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, SPRITE_POS), cpu->ax))); /* add word ds:[SPRITE_POS], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SCROLL)); /* mov ax, word ds:[DG_SCROLL] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, SPRITE_POS)); /* cmp ax, word ds:[SPRITE_POS] */
                if (!cc_ge(cpu)) {
                    /* Moved past the right edge. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES), 0x13); /* cmp word ds:[SELECTED_SPECIES], 0x13 */
                    if (cc_e(cpu)) {
                        /* Vegasaurus: clear the selection and enable icon 2. */
    mem_write16(cpu, cpu->ds, SELECTED_SPECIES, (uint16_t)(0xFFFF)); /* mov word ds:[SELECTED_SPECIES], 0xFFFF */
    mem_write16(cpu, cpu->ds, ANIM_STEP, (uint16_t)(0xFFFF)); /* mov word ds:[ANIM_STEP], 0xFFFF */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                    } else {
    far_call(cpu, SEG_234B, fn_08C17);       /* call 0862:05F7 */
    far_call(cpu, SEG_234B, fn_0C596);       /* call 0B29:1306 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_24646);            /* call 0xFD94 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    }
                }
            }
            /* Draw the moving sprite unless the store became busy; advance the frame. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[STORE_BUSY], 0x0 */
            if (cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_DRAW_Y)); /* push word ds:[SPRITE_DRAW_Y] */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_POS)); /* push word ds:[SPRITE_POS] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_FRAME)); /* push word ds:[SPRITE_FRAME] */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, SPRITE_FRAME, (uint16_t)(cpu->di)); /* mov word ds:[SPRITE_FRAME], di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
                return;
            }
            /* Unreachable duplicate epilogue, kept verbatim. */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
        } else {
            /* Arrived: ds:SPRITE_POS >= target. Draw the sprite. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_DRAW_Y)); /* push word ds:[SPRITE_DRAW_Y] */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_POS)); /* push word ds:[SPRITE_POS] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_FRAME)); /* push word ds:[SPRITE_FRAME] */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x0); /* cmp word ds:[ANIM_STEP], 0x0 */
            if (cc_e(cpu)) {
    far_call(cpu, SEG_234B, fn_08C17);       /* call 0862:05F7 */
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x4); /* cmp word ds:[ANIM_STEP], 0x4 */
                if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA98_HI)); /* push word ds:[SOUND_BA98_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA98_LO)); /* push word ds:[SOUND_BA98_LO] */
    far_call(cpu, SEG_234B, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                }
            }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES), 0x13); /* cmp word ds:[SELECTED_SPECIES], 0x13 */
            if (!cc_e(cpu)) {
                /* Other species: step ds:ANIM_STEP up to 0xE, then start the walk-away. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x63); /* cmp word ds:[ANIM_STEP], 0x63 */
                if (!cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_Y)); /* mov ax, word ds:[SPRITE_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ANIM_STEP)); /* mov ax, word ds:[ANIM_STEP] */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xA); /* cmp word ds:[ANIM_STEP], 0xA */
                if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_HI)); /* push word ds:[SOUND_BA9C_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_LO)); /* push word ds:[SOUND_BA9C_LO] */
    far_call(cpu, SEG_234B, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xE); /* cmp word ds:[ANIM_STEP], 0xE */
                if (!cc_ge(cpu)) {
    mem_write16(cpu, cpu->ds, ANIM_STEP, inc16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP))); /* inc word ds:[ANIM_STEP] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
                    return;
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xE); /* cmp word ds:[ANIM_STEP], 0xE */
                if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* push word ds:[SELECTED_SPECIES] */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_247FA);            /* call 0xFF48 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, SPRITE_FRAME, (uint16_t)(0x11)); /* mov word ds:[SPRITE_FRAME], 0x11 */
    mem_write16(cpu, cpu->ds, SPRITE_DRAW_Y, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, SPRITE_DRAW_Y), 0xB))); /* sub word ds:[SPRITE_DRAW_Y], 0xB */
    mem_write16(cpu, cpu->ds, SPRITE_POS, inc16(cpu, mem_read16(cpu, cpu->ds, SPRITE_POS))); /* inc word ds:[SPRITE_POS] */
    mem_write16(cpu, cpu->ds, MOVE_SPEED, (uint16_t)(0x10)); /* mov word ds:[MOVE_SPEED], 0x10 */
    mem_write16(cpu, cpu->ds, TARGET_POS, (uint16_t)(0x2B2)); /* mov word ds:[TARGET_POS], 0x2B2 */
    mem_write16(cpu, cpu->ds, ANIM_STEP, (uint16_t)(0x0)); /* mov word ds:[ANIM_STEP], 0x0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
                    return;
                    /* Unreachable duplicate epilogue, kept verbatim. */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
                }
            } else {
                /* Vegasaurus (species 0x13): longer animation sequence. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xB); /* cmp word ds:[ANIM_STEP], 0xB */
                if (!cc_ge(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_Y)); /* mov ax, word ds:[SPRITE_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ANIM_STEP)); /* mov ax, word ds:[ANIM_STEP] */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x12); /* cmp word ds:[ANIM_STEP], 0x12 */
                    if (!cc_ge(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_Y)); /* mov ax, word ds:[SPRITE_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ANIM_STEP)); /* mov ax, word ds:[ANIM_STEP] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3D)); /* add ax, 0x3D */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0xE); /* cmp word ds:[ANIM_STEP], 0xE */
                        if (cc_e(cpu)) {
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA0_HI)); /* push word ds:[SOUND_BAA0_HI] */
    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BAA0_LO)); /* push word ds:[SOUND_BAA0_LO] */
    far_call(cpu, SEG_234B, fn_08AB8);       /* call 0862:0498 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                        }
                    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x12); /* cmp word ds:[ANIM_STEP], 0x12 */
                        if (cc_e(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_Y)); /* mov ax, word ds:[SPRITE_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4E);              /* mov ax, 0x4E */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_Y)); /* mov ax, word ds:[SPRITE_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4E);              /* mov ax, 0x4E */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_10224);       /* call 0F0B:1174 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, DG_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[DG_FONT] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7A0))); /* mov al, byte es:[bx+0x7A0] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x79E))); /* push word es:[bx+0x79E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_Y)); /* mov ax, word ds:[SPRITE_Y] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SPRITE_X)); /* mov ax, word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C33E);       /* call 0B29:10AE */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                        } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x19); /* cmp word ds:[ANIM_STEP], 0x19 */
                            if (!cc_ge(cpu)) {
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_X)); /* push word ds:[SPRITE_X] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ANIM_STEP)); /* mov ax, word ds:[ANIM_STEP] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2E)); /* add ax, 0x2E */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x19); /* cmp word ds:[ANIM_STEP], 0x19 */
                                if (cc_e(cpu)) {
                                    /* Step 0x19: finish, refund the species price to working cash. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_X)); /* push word ds:[SPRITE_X] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_X)); /* push word ds:[SPRITE_X] */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_10224);       /* call 0F0B:1174 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, DG_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[DG_FONT] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6F1))); /* mov al, byte es:[bx+0x6F1] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF))); /* push word es:[bx+0x6EF] */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_Y)); /* push word ds:[SPRITE_Y] */
    push16(cpu, mem_read16(cpu, cpu->ds, SPRITE_X)); /* push word ds:[SPRITE_X] */
    far_call(cpu, SEG_234B, fn_0C33E);       /* call 0B29:10AE */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    push16(cpu, SEG_234B);                   /* push cs */
    near_call(cpu, fn_24781);            /* call 0xFECF */
    mem_write16(cpu, cpu->ds, SPRITE_FRAME, (uint16_t)(0x0)); /* mov word ds:[SPRITE_FRAME], 0x0 */
    mem_write16(cpu, cpu->ds, TARGET_POS, (uint16_t)(0x2B2)); /* mov word ds:[TARGET_POS], 0x2B2 */
    mem_write16(cpu, cpu->ds, MOVE_SPEED, (uint16_t)(0xA)); /* mov word ds:[MOVE_SPEED], 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SELECTED_SPECIES)); /* mov ax, word ds:[SELECTED_SPECIES] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov ax, word ds:[bx+SPECIES_PRICE_HI] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov dx, word ds:[bx+SPECIES_PRICE_LO] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx))); /* add word ds:[WORKING_CASH_LO], dx */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16))); /* adc word ds:[WORKING_CASH_HI], ax */
    mem_write16(cpu, cpu->ds, ANIM_STEP, (uint16_t)(0x63)); /* mov word ds:[ANIM_STEP], 0x63 */
                                }
                            }
                        }
                    }
                }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP), 0x63); /* cmp word ds:[ANIM_STEP], 0x63 */
                if (!cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, ANIM_STEP, inc16(cpu, mem_read16(cpu, cpu->ds, ANIM_STEP))); /* inc word ds:[ANIM_STEP] */
                }
            }
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}



void fn_248B2(CPU *cpu) { animate_dinomart_scene(cpu); }

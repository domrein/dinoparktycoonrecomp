/*
 * update_mall_scene.c - cleaned body of fn_1BDA2 (linear 0x1BDA2).
 *
 * Far (retf), entry 1B5D:07D2. No arguments. Frame of 0x18 bytes. SI and
 * DI saved. Stack check. Installed as the mall scene animation handler
 * ds:[0x97E3] = 1B5D:07D2 by the mall setup (linear 0x1B828).
 *
 * One animation step of the mall scene (inferred):
 *   draw_bottom_cash_caption()
 *   night ds:[0x5848] != 0: tick_script_flag_timer(0), (1); else (2)
 *   tick_script_flag_timer(3), (4); tick_script_flag_timer(ds:[0xB8E7])
 *   animate_mall_object(); update_mall_sound()
 *   if fn_08B4A() != 0 and ds:[0xA8BC] == 0 and ds:[0xA8B8] == 0: fn_08C17()
 *   if ds:[0xA8BC] != 0: volume from object ds:0x91D1 + 0x1D4 word +0x89:
 *     v = 0x7F - abs(x)/2 (0 when negative), capped at 0x7F (computed
 *     twice, as compiled); play_sound_effect(v)
 *   object ds:0x91D1 + 0x492 byte +0xCF: if ds:[0x6FB6] == 0 and byte != 0:
 *     update_hotspot(0x6A, -1, -1, 0), byte = 0; else if ds:[0x6FB6] != 0
 *     and byte == 0 and get_state_changed() == 0: update_hotspot(0x6A,
 *     -1, -1, 1), byte = 1
 *   if byte ds:[0x584C] != 0: decrement it and return
 *   ds:[0x584C] = 0x48; ds:[0x590F] = (ds:[0x590F] + 1) % 3
 *   t = time(); tm = localtime(&t)
 *   display mode ds:[0x590F] == 0: sprintf(buf, "%d:%02d", hour % 12 or 12,
 *     minute)
 *   otherwise: unless palette hour ds:[0x5910] == tm hour and ds:[0x584A]
 *     != 0: if tm hour == 0 or ds:[0x584A] == 0: ds:[0xB8D2] = 0x50 -
 *     8*abs(tm +8 - 6) + rand() % 15; if ds:[0x584A] == 0: ds:[0x584A] =
 *     ds:[0xB8D2], advance_day_night_palette(); then while palette hour !=
 *     tm hour: adjust ds:[0x584A] by day/night side, palette hour =
 *     (palette hour + 1) % 24, advance_day_night_palette()
 *     sprintf(buf, "%d~%c", value, mode == 1 ? 'F' : 'C'), value =
 *     (ds:[0x584A] * 5 - 0xA0) / 9 when mode == 2
 *   select_font(1); fill_rect_on_page(2, 0xA4, 0x74, 0x19, 7, 0xF9)
 *   draw_string(buf, 0xB0 - width/2, ...); select_font(0)
 *   mark_dirty_rect_both(0xA4, 0x74, 0x19, 7)
 *
 * The name update_mall_scene is inferred from behavior. fn_1BDA2 is a
 * one-line shim.
 *
 * src/recomp/fn_1BDA2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1BDA2(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1BDA2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1BDA2_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1BDA2_000013:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D14B(cpu);                           /* call 1D0A:00AB */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BDA2_000038;   /* je 0x0038 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1C161(cpu);                           /* call 0x03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1C161(cpu);                           /* call 0x03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1BDA2_000044;                  /* jmp 0x0044 */
// L_fn_1BDA2_000038:;
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1C161(cpu);                           /* call 0x03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1BDA2_000044:;
//     cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
//     goto L_fn_1BDA2_000053;                  /* jmp 0x0053 */
// L_fn_1BDA2_000049:;
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1C161(cpu);                           /* call 0x03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1BDA2_000053:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_1BDA2_000049;  /* jle 0x0049 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E7)); /* push word ds:[0xB8E7] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1C161(cpu);                           /* call 0x03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1CE0B(cpu);                           /* call 0x1069 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1CD27(cpu);                           /* call 0x0F85 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08B4A(cpu);                           /* call 0862:052A */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1BDA2_00008A;   /* je 0x008A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_00008A;  /* jne 0x008A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8B8), 0x0); /* cmp word ds:[0xA8B8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_00008A;  /* jne 0x008A */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
// L_fn_1BDA2_00008A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000094;  /* jne 0x0094 */
//     goto L_fn_1BDA2_000113;                  /* jmp 0x0113 */
// L_fn_1BDA2_000094:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1D4)); /* add dx, 0x1D4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     if (cc_ge(cpu)) goto L_fn_1BDA2_0000BD;  /* jge 0x00BD */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_1BDA2_0000D1;                  /* jmp 0x00D1 */
// L_fn_1BDA2_0000BD:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
// L_fn_1BDA2_0000D1:;
//     flags_cmp16(cpu, cpu->ax, 0x7F);         /* cmp ax, 0x7F */
//     if (cc_ge(cpu)) goto L_fn_1BDA2_000104;  /* jge 0x0104 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     if (cc_ge(cpu)) goto L_fn_1BDA2_0000EE;  /* jge 0x00EE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_1BDA2_000102;                  /* jmp 0x0102 */
// L_fn_1BDA2_0000EE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
// L_fn_1BDA2_000102:;
//     goto L_fn_1BDA2_000107;                  /* jmp 0x0107 */
// L_fn_1BDA2_000104:;
//     cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
// L_fn_1BDA2_000107:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08FB5(cpu);                           /* call 0862:0995 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1BDA2_000113:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x492)); /* add dx, 0x492 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000155;  /* jne 0x0155 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF)), 0x0); /* cmp byte es:[bx+0xCF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BDA2_000155;   /* je 0x0155 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x0)); /* mov byte es:[bx+0xCF], 0x0 */
//     goto L_fn_1BDA2_000190;                  /* jmp 0x0190 */
// L_fn_1BDA2_000155:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BDA2_000190;   /* je 0x0190 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF))); /* mov al, byte es:[bx+0xCF] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000190;  /* jne 0x0190 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000190;  /* jne 0x0190 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x1)); /* mov byte es:[bx+0xCF], 0x1 */
// L_fn_1BDA2_000190:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 0x0); /* cmp byte ds:[0x584C], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BDA2_0001A1;   /* je 0x01A1 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x584C] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1BDA2_0001A1:;
//     mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(0x48)); /* mov byte ds:[0x584C], 0x48 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x590F] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x3); /* cmp byte ds:[0x590F], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_0001B6;  /* jne 0x01B6 */
//     mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(0x0)); /* mov byte ds:[0x590F], 0x0 */
// L_fn_1BDA2_0001B6:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D09(cpu);                           /* call 0000:1D09 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_037A4(cpu);                           /* call 0000:37A4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x590F)); /* mov al, byte ds:[0x590F] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000212;  /* jne 0x0212 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x01EA; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_0001F5;  /* jne 0x01F5 */
//     cpu->di = (uint16_t)(0xC);               /* mov di, 0xC */
// L_fn_1BDA2_0001F5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5A08);            /* mov ax, 0x5A08 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_1BDA2_00033C;                  /* jmp 0x033C */
// L_fn_1BDA2_000212:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_00022A;  /* jne 0x022A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BDA2_00022A;   /* je 0x022A */
//     goto L_fn_1BDA2_0002FC;                  /* jmp 0x02FC */
// L_fn_1BDA2_00022A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp word es:[bx+0x4], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BDA2_00023E;   /* je 0x023E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BDA2_00023E;   /* je 0x023E */
//     goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
// L_fn_1BDA2_00023E:;
//     mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(0x50)); /* mov byte ds:[0xB8D2], 0x50 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFA)); /* add ax, 0xFFFA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
//     { uint8_t _v = cpu->al; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, cl */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov dl, byte ds:[0xB8D2] */
//     cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
//     mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->dl)); /* mov byte ds:[0xB8D2], dl */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0269; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
//     cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, cpu->dl)); /* add al, dl */
//     mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->al)); /* mov byte ds:[0xB8D2], al */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_0002EE;  /* jne 0x02EE */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(cpu->ax)); /* mov word ds:[0x584A], ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1CB77(cpu);                           /* call 0x0DD5 */
//     goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
//     goto L_fn_1BDA2_0002EE;                  /* jmp 0x02EE */
// L_fn_1BDA2_000288:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x11); /* cmp byte ds:[0x5910], 0x11 */
//     if (cc_ae(cpu)) goto L_fn_1BDA2_000296;  /* jae 0x0296 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x3); /* cmp byte ds:[0x5910], 0x3 */
//     if (cc_a(cpu)) goto L_fn_1BDA2_0002B8;   /* ja 0x02B8 */
// L_fn_1BDA2_000296:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x2); /* cmp word ds:[0x584A], 0x2 */
//     if (cc_le(cpu)) goto L_fn_1BDA2_0002AE;  /* jle 0x02AE */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02A6; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* sub word ds:[0x584A], dx */
//     goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
// L_fn_1BDA2_0002AE:;
//     mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(0x1)); /* mov word ds:[0x584A], 0x1 */
//     goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
//     goto L_fn_1BDA2_0002D9;                  /* jmp 0x02D9 */
// L_fn_1BDA2_0002B8:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0xD); /* cmp byte ds:[0x5910], 0xD */
//     if (cc_a(cpu)) goto L_fn_1BDA2_0002D9;   /* ja 0x02D9 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x584A)); /* cmp ax, word ds:[0x584A] */
//     if (cc_le(cpu)) goto L_fn_1BDA2_0002D9;  /* jle 0x02D9 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02D3; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* add word ds:[0x584A], dx */
// L_fn_1BDA2_0002D9:;
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x5910] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x18); /* cmp byte ds:[0x5910], 0x18 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_0002E9;  /* jne 0x02E9 */
//     mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(0x0)); /* mov byte ds:[0x5910], 0x0 */
// L_fn_1BDA2_0002E9:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1CB77(cpu);                           /* call 0x0DD5 */
// L_fn_1BDA2_0002EE:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000288;  /* jne 0x0288 */
// L_fn_1BDA2_0002FC:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x1); /* cmp byte ds:[0x590F], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000308;  /* jne 0x0308 */
//     cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
//     goto L_fn_1BDA2_00030B;                  /* jmp 0x030B */
// L_fn_1BDA2_000308:;
//     cpu->ax = (uint16_t)(0x43);              /* mov ax, 0x43 */
// L_fn_1BDA2_00030B:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x2); /* cmp byte ds:[0x590F], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1BDA2_000326;  /* jne 0x0326 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
//     cpu->dx = (uint16_t)(0x5);               /* mov dx, 0x5 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF60)); /* add ax, 0xFF60 */
//     cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0322; recomp_div0("idiv16"); } } /* idiv bx */
//     goto L_fn_1BDA2_000329;                  /* jmp 0x0329 */
// L_fn_1BDA2_000326:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
// L_fn_1BDA2_000329:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5A10);            /* mov ax, 0x5A10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_1BDA2_00033C:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xFB);               /* mov al, 0xFB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xB0);              /* mov dx, 0xB0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void update_mall_scene(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1BDA2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1B5D);
    far_call(cpu, SEG_1B5D, fn_1D14B);                           /* call 1D0A:00AB */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x0038 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1C161);                           /* call 0x03BF */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1C161);                           /* call 0x03BF */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    } else {
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1C161);                           /* call 0x03BF */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    }
    cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
    for (;;) {
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
        if (!cc_le(cpu))                     /* jle 0x0049 */
            break;
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1C161);                           /* call 0x03BF */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E7)); /* push word ds:[0xB8E7] */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1C161);                           /* call 0x03BF */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1CE0B);                           /* call 0x1069 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1CD27);                           /* call 0x0F85 */
    far_call(cpu, SEG_1B5D, fn_08B4A);                           /* call 0862:052A */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (!cc_e(cpu)) {                        /* je 0x008A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
        if (cc_e(cpu)) {                     /* jne 0x008A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8B8), 0x0); /* cmp word ds:[0xA8B8], 0x0 */
            if (cc_e(cpu)) {                 /* jne 0x008A */
    far_call(cpu, SEG_1B5D, fn_08C17);                           /* call 0862:05F7 */
            }
        }
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
    if (cc_ne(cpu)) {                        /* jne 0x0094 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1D4)); /* add dx, 0x1D4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
        if (cc_ge(cpu)) {                    /* jge 0x00BD */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        } else {
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        }
    flags_cmp16(cpu, cpu->ax, 0x7F);         /* cmp ax, 0x7F */
        if (!cc_ge(cpu)) {                   /* jge 0x0104 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
            if (cc_ge(cpu)) {                /* jge 0x00EE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
            } else {
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            }
        } else {
    cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
        }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_08FB5);                           /* call 0862:0995 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x492)); /* add dx, 0x492 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    int disabled = 0;
    if (cc_e(cpu)) {                         /* jne 0x0155 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF)), 0x0); /* cmp byte es:[bx+0xCF], 0x0 */
        if (!cc_e(cpu)) {                    /* je 0x0155 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0BA53);                           /* call 0B29:07C3 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x0)); /* mov byte es:[bx+0xCF], 0x0 */
            disabled = 1;
        }
    }
    if (!disabled) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x0190 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF))); /* mov al, byte es:[bx+0xCF] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_e(cpu)) {                     /* jne 0x0190 */
    far_call(cpu, SEG_1B5D, fn_0C5D0);                           /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (cc_e(cpu)) {                 /* jne 0x0190 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0BA53);                           /* call 0B29:07C3 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(0x1)); /* mov byte es:[bx+0xCF], 0x1 */
            }
        }
    }
    }
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 0x0); /* cmp byte ds:[0x584C], 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x01A1 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x584C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x584C] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    }
    mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(0x48)); /* mov byte ds:[0x584C], 0x48 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x590F] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x3); /* cmp byte ds:[0x590F], 0x3 */
    if (cc_e(cpu)) {                         /* jne 0x01B6 */
    mem_write8(cpu, cpu->ds, 0x590F, (uint8_t)(0x0)); /* mov byte ds:[0x590F], 0x0 */
    }
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_01D09);                           /* call 0000:1D09 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_037A4);                           /* call 0000:37A4 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x590F)); /* mov al, byte ds:[0x590F] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) {                         /* jne 0x0212: display mode 0, clock */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x01EA; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
        if (cc_e(cpu)) {                     /* jne 0x01F5 */
    cpu->di = (uint16_t)(0xC);               /* mov di, 0xC */
        }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5A08);            /* mov ax, 0x5A08 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_05BE8);                           /* call 0000:5BE8 */
    pop_args(cpu, 0xC); /* add sp, 0xC */
    } else {
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
        int skip_catch_up = 0;
        if (cc_e(cpu)) {                     /* jne 0x022A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
            if (!cc_e(cpu))                  /* je 0x022A */
                skip_catch_up = 1;           /* jmp 0x02FC */
        }
        if (!skip_catch_up) {
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp word es:[bx+0x4], 0x0 */
            int reset = 0;
            if (cc_e(cpu)) {                 /* je 0x023E */
                reset = 1;
            } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
                if (cc_e(cpu))               /* je 0x023E */
                    reset = 1;
            }
            if (reset) {
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(0x50)); /* mov byte ds:[0xB8D2], 0x50 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFA)); /* add ax, 0xFFFA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
    { uint8_t _v = cpu->al; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, cl */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov dl, byte ds:[0xB8D2] */
    cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->dl)); /* mov byte ds:[0xB8D2], dl */
    far_call(cpu, SEG_1B5D, fn_01B4D);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0269; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, cpu->dl)); /* add al, dl */
    mem_write8(cpu, cpu->ds, 0xB8D2, (uint8_t)(cpu->al)); /* mov byte ds:[0xB8D2], al */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x0); /* cmp word ds:[0x584A], 0x0 */
                if (cc_e(cpu)) {             /* jne 0x02EE */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(cpu->ax)); /* mov word ds:[0x584A], ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1CB77);                           /* call 0x0DD5 */
                }
            }
            for (;;) {
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5910)); /* mov al, byte ds:[0x5910] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
    RECOMP_TICK(cpu);
                if (!cc_ne(cpu))             /* jne 0x0288 */
                    break;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x11); /* cmp byte ds:[0x5910], 0x11 */
                int night_side;
                if (cc_ae(cpu)) {            /* jae 0x0296 */
                    night_side = 1;
                } else {
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x3); /* cmp byte ds:[0x5910], 0x3 */
                    night_side = !cc_a(cpu); /* ja 0x02B8 */
                }
                if (night_side) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584A), 0x2); /* cmp word ds:[0x584A], 0x2 */
                    if (!cc_le(cpu)) {       /* jle 0x02AE */
    far_call(cpu, SEG_1B5D, fn_01B4D);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02A6; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* sub word ds:[0x584A], dx */
                    } else {
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(0x1)); /* mov word ds:[0x584A], 0x1 */
                    }
                } else {
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0xD); /* cmp byte ds:[0x5910], 0xD */
                    if (!cc_a(cpu)) {        /* ja 0x02D9 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xB8D2)); /* mov al, byte ds:[0xB8D2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x584A)); /* cmp ax, word ds:[0x584A] */
                        if (!cc_le(cpu)) {   /* jle 0x02D9 */
    far_call(cpu, SEG_1B5D, fn_01B4D);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02D3; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x584A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x584A), cpu->dx))); /* add word ds:[0x584A], dx */
                        }
                    }
                }
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x5910] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5910), 0x18); /* cmp byte ds:[0x5910], 0x18 */
                if (cc_e(cpu)) {             /* jne 0x02E9 */
    mem_write8(cpu, cpu->ds, 0x5910, (uint8_t)(0x0)); /* mov byte ds:[0x5910], 0x0 */
                }
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    near_call(cpu, fn_1CB77);                           /* call 0x0DD5 */
            }
        }
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x1); /* cmp byte ds:[0x590F], 0x1 */
        if (cc_e(cpu)) {                     /* jne 0x0308 */
    cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
        } else {
    cpu->ax = (uint16_t)(0x43);              /* mov ax, 0x43 */
        }
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590F), 0x2); /* cmp byte ds:[0x590F], 0x2 */
        if (cc_e(cpu)) {                     /* jne 0x0326 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
    cpu->dx = (uint16_t)(0x5);               /* mov dx, 0x5 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF60)); /* add ax, 0xFF60 */
    cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0322; recomp_div0("idiv16"); } } /* idiv bx */
        } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584A)); /* mov ax, word ds:[0x584A] */
        }
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5A10);            /* mov ax, 0x5A10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_05BE8);                           /* call 0000:5BE8 */
    pop_args(cpu, 0xC); /* add sp, 0xC */
    }
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_10F17);                           /* call 10AE:0437 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0FA1E);                           /* call 0F0B:096E */
    pop_args(cpu, 0xC); /* add sp, 0xC */
    cpu->al = (uint8_t)(0xFB);               /* mov al, 0xFB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_10FD9);                           /* call 10AE:04F9 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0xB0);              /* mov dx, 0xB0 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_1101A);                           /* call 10AE:053A */
    pop_args(cpu, 0xC); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_10F17);                           /* call 10AE:0437 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x74);              /* mov ax, 0x74 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0C33E);                           /* call 0B29:10AE */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */

}

/* 0x1BDA2: address shim for existing call sites. */
void fn_1BDA2(CPU *cpu) { update_mall_scene(cpu); }

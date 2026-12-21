/*
 * advance_day_night_palette.c - cleaned body of fn_1CB77 (linear 0x1CB77).
 *
 * Far (SEG_1B5D), entry 1B5D:15A7. No arguments. Frame of 8 bytes: the
 * time_t from fn_01D09(0, 0) at [bp-4] and the struct tm * returned by
 * fn_037A4(&[bp-4]) at [bp-8]. SI and DI saved. Called from
 * start_day_report (fn_1BA8F, push cs / near call) and recomp_011.c.
 *
 * Advances the day/night palette fade hour by hour from the palette hour
 * byte ds:[0x584D] until it equals the current hour (tm+4):
 *   ds:[0x5848] != 0 (night): only while the current hour is 6..9 (signed).
 *     For i = 0..2: ds:0x9B52[i] moves toward ds:0xB90B[i] (up by 2 when
 *     i == 0, else by 1; down by 1) and ds:0x9B4F[i] moves toward
 *     ds:0xB90B[i] by 1; DI counts the changes. No change: ds:[0x5848] = 0
 *     and, if sound_effect_playing (fn_09054) is 0, fn_08AB8(ds:0xBA9C far).
 *   ds:[0x5848] == 0 (day): only while the current hour is 18..20 (signed).
 *     ds:0x9B52[i] moves toward ds:0xB911[i] and ds:0x9B4F[i] toward
 *     ds:0xB90E[i], by 1. No change: ds:[0x5848] = 1, ds:[0xA8BA] = 1.
 *   Outside those hours it returns at once. After each step the palette
 *   hour is incremented, wrapping 0x18 -> 0.
 * When the hours are equal: unless ds:[0x3DF2] (faded) is set,
 * set_palette_range (fn_101F0) uploads ds:0x9ABF entries 0x31..0x31 and
 * 0x30..0x30.
 *
 * The unreachable duplicate epilogue after the dawn sound call is omitted.
 *
 * The name advance_day_night_palette is inferred from behavior. fn_1CB77 is kept as a one-line shim.
 *
 * src/recomp/fn_1CB77_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1CB77(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1CB77");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1CB77_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1CB77_000013:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D09(cpu);                           /* call 0000:1D09 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_037A4(cpu);                           /* call 0000:37A4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_1CB77_00016C;                  /* jmp 0x016C */
// L_fn_1CB77_00003D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1CB77_000047;  /* jne 0x0047 */
//     goto L_fn_1CB77_0000E7;                  /* jmp 0x00E7 */
// L_fn_1CB77_000047:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x6); /* cmp word es:[bx+0x4], 0x6 */
//     if (cc_ge(cpu)) goto L_fn_1CB77_000054;  /* jge 0x0054 */
//     goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
// L_fn_1CB77_000054:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x9); /* cmp word es:[bx+0x4], 0x9 */
//     if (cc_le(cpu)) goto L_fn_1CB77_00005E;  /* jle 0x005E */
//     goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
// L_fn_1CB77_00005E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_1CB77_0000B5;                  /* jmp 0x00B5 */
// L_fn_1CB77_000066:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
//     if (cc_ae(cpu)) goto L_fn_1CB77_000085;  /* jae 0x0085 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_1CB77_000079;   /* je 0x0079 */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     goto L_fn_1CB77_00007B;                  /* jmp 0x007B */
// L_fn_1CB77_000079:;
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
// L_fn_1CB77_00007B:;
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, cpu->al)); /* add dl, al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(cpu->dl)); /* mov byte ds:[si+-0x64AE], dl */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     goto L_fn_1CB77_000094;                  /* jmp 0x0094 */
// L_fn_1CB77_000085:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
//     if (cc_be(cpu)) goto L_fn_1CB77_000094;  /* jbe 0x0094 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64AE] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1CB77_000094:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
//     if (cc_ae(cpu)) goto L_fn_1CB77_0000A5;  /* jae 0x00A5 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[si+-0x64B1] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     goto L_fn_1CB77_0000B4;                  /* jmp 0x00B4 */
// L_fn_1CB77_0000A5:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F5))); /* cmp al, byte ds:[si+-0x46F5] */
//     if (cc_be(cpu)) goto L_fn_1CB77_0000B4;  /* jbe 0x00B4 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64B1] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1CB77_0000B4:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1CB77_0000B5:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1CB77_000066;   /* jl 0x0066 */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_e(cpu)) goto L_fn_1CB77_0000C1;   /* je 0x00C1 */
//     goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
// L_fn_1CB77_0000C1:;
//     mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x0)); /* mov word ds:[0x5848], 0x0 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09054(cpu);                           /* call 0862:0A34 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1CB77_0000D3;   /* je 0x00D3 */
//     goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
// L_fn_1CB77_0000D3:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
//     goto L_fn_1CB77_00015C;                  /* jmp 0x015C */
// L_fn_1CB77_0000E7:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x12); /* cmp word es:[bx+0x4], 0x12 */
//     if (cc_ge(cpu)) goto L_fn_1CB77_0000F4;  /* jge 0x00F4 */
//     goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
// L_fn_1CB77_0000F4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x14); /* cmp word es:[bx+0x4], 0x14 */
//     if (cc_le(cpu)) goto L_fn_1CB77_0000FE;  /* jle 0x00FE */
//     goto L_fn_1CB77_0001AA;                  /* jmp 0x01AA */
// L_fn_1CB77_0000FE:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_1CB77_000147;                  /* jmp 0x0147 */
// L_fn_1CB77_000106:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46EF))); /* cmp al, byte ds:[si+-0x46EF] */
//     if (cc_be(cpu)) goto L_fn_1CB77_000117;  /* jbe 0x0117 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64AE] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     goto L_fn_1CB77_000126;                  /* jmp 0x0126 */
// L_fn_1CB77_000117:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE))); /* mov al, byte ds:[si+-0x64AE] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46EF))); /* cmp al, byte ds:[si+-0x46EF] */
//     if (cc_ae(cpu)) goto L_fn_1CB77_000126;  /* jae 0x0126 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64AE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[si+-0x64AE] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1CB77_000126:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F2))); /* cmp al, byte ds:[si+-0x46F2] */
//     if (cc_ae(cpu)) goto L_fn_1CB77_000137;  /* jae 0x0137 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[si+-0x64B1] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     goto L_fn_1CB77_000146;                  /* jmp 0x0146 */
// L_fn_1CB77_000137:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1))); /* mov al, byte ds:[si+-0x64B1] */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x46F2))); /* cmp al, byte ds:[si+-0x46F2] */
//     if (cc_be(cpu)) goto L_fn_1CB77_000146;  /* jbe 0x0146 */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x64B1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[si+-0x64B1] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1CB77_000146:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1CB77_000147:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1CB77_000106;   /* jl 0x0106 */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_1CB77_00015C;  /* jne 0x015C */
//     mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x1)); /* mov word ds:[0x5848], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xA8BA, (uint16_t)(0x1)); /* mov word ds:[0xA8BA], 0x1 */
// L_fn_1CB77_00015C:;
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x584D, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x584D), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ds:[0x584D] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x584D), 0x18); /* cmp byte ds:[0x584D], 0x18 */
//     if (cc_ne(cpu)) goto L_fn_1CB77_00016C;  /* jne 0x016C */
//     mem_write8(cpu, cpu->ds, 0x584D, (uint8_t)(0x0)); /* mov byte ds:[0x584D], 0x0 */
// L_fn_1CB77_00016C:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x584D)); /* mov al, byte ds:[0x584D] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_e(cpu)) goto L_fn_1CB77_00017D;   /* je 0x017D */
//     RECOMP_TICK(cpu);
//     goto L_fn_1CB77_00003D;                  /* jmp 0x003D */
// L_fn_1CB77_00017D:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1CB77_0001AA;  /* jne 0x01AA */
//     cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_101F0(cpu);                           /* call 0F0B:1140 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_101F0(cpu);                           /* call 0F0B:1140 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1CB77_0001AA:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Frame slots */
#define LOCAL_TIME_HI       (-0x2)      /* time_t from fn_01D09(0): high word */
#define LOCAL_TIME_LO       (-0x4)      /* time_t from fn_01D09(0): low word */
#define LOCAL_TM_SEG        (-0x6)      /* struct tm * from fn_037A4: segment */
#define LOCAL_TM_OFF        (-0x8)      /* struct tm * from fn_037A4: offset */
#define FRAME_LOCALS        0x8

/* DGROUP globals */
#define DG_DAYTIME          0x5848      /* word: 0 by day, 1 at night */
#define DG_PALETTE_HOUR     0x584D      /* byte: hour the palette has been advanced to */
#define FADED               0x3DF2      /* byte: 1 while faded to black */
#define PAL_A               0x9B52      /* byte[3]: palette entry being faded (ds:[si-0x64AE]) */
#define PAL_B               0x9B4F      /* byte[3]: palette entry being faded (ds:[si-0x64B1]) */
#define DAY_A               0xB90B      /* byte[3]: saved day colours for PAL_A and PAL_B (ds:[si-0x46F5]) */
#define NIGHT_A             0xB911      /* byte[3]: saved night colours for PAL_A (ds:[si-0x46EF]) */
#define NIGHT_B             0xB90E      /* byte[3]: saved night colours for PAL_B (ds:[si-0x46F2]) */
#define NIGHT_FLAG          0xA8BA      /* word: set to 1 when the fade to night ends */
#define SOUND_BA9C_LO       0xBA9C      /* far pointer to a sound (rooster.abt, inferred) */
#define SOUND_BA9C_HI       0xBA9E
#define SRC_PALETTE         0x9ABF      /* source palette, 0x300 bytes */
#define HOURS_PER_DAY       0x18
#define DAWN_FIRST          0x6
#define DAWN_LAST           0x9
#define DUSK_FIRST          0x12
#define DUSK_LAST           0x14
#define PAL_ENTRY_COUNT     0x3
#define TM_HOUR             0x4         /* struct tm: hour */

/* Epilogue: restore DI and SI, drop the frame, retf. */
#define EPILOGUE(cpu) do { \
    (cpu)->di = pop16(cpu); \
    (cpu)->si = pop16(cpu); \
    (cpu)->sp = (cpu)->bp; \
    (cpu)->bp = pop16(cpu); \
    far_return(cpu); \
} while (0)

#define LES_TM(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_TM_OFF); (cpu)->es = bp16((cpu), LOCAL_TM_SEG); } while (0)

/* Move byte ds:[idx] one step toward byte ds:[target] (both unsigned). Returns 1 if it moved. */
static int step_toward(CPU *cpu, uint16_t idx, uint16_t target)
{
    cpu->al = mem_read8(cpu, cpu->ds, idx);
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, target));
    if (cc_b(cpu)) {
        mem_write8(cpu, cpu->ds, idx, inc8(cpu, mem_read8(cpu, cpu->ds, idx)));
        return 1;
    }
    cpu->al = mem_read8(cpu, cpu->ds, idx);
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, target));
    if (cc_a(cpu)) {
        mem_write8(cpu, cpu->ds, idx, dec8(cpu, mem_read8(cpu, cpu->ds, idx)));
        return 1;
    }
    return 0;
}

/* Linear 0x1CB77. */
void advance_day_night_palette(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1CB77");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_1B5D);

    /* [bp-4] = fn_01D09(0, 0); [bp-8] = fn_037A4(&[bp-4]) (localtime, inferred). */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    far_call(cpu, SEG_1B5D, fn_01D09);       /* call 0000:1D09 */
    pop_args(cpu, 0x4);
    set_bp16(cpu, LOCAL_TIME_HI, cpu->dx);
    set_bp16(cpu, LOCAL_TIME_LO, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x4);    /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1B5D, fn_037A4);       /* call 0000:37A4 */
    pop_args(cpu, 0x4);
    set_bp16(cpu, LOCAL_TM_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_TM_OFF, cpu->ax);

    /* Advance the palette hour by hour until it reaches the current hour. */
    for (;;) {
        cpu->al = mem_read8(cpu, cpu->ds, DG_PALETTE_HOUR);
        cpu->ah = 0;
        LES_TM(cpu);
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + TM_HOUR)));
        if (cc_e(cpu)) {
            break;
        }
        RECOMP_TICK(cpu);

        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_DAYTIME), 0x0);
        if (cc_ne(cpu)) {
            /* Night: fade to day during hours 6..9. */
            LES_TM(cpu);
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + TM_HOUR)), DAWN_FIRST);
            if (cc_l(cpu)) {
                EPILOGUE(cpu);
                return;
            }
            LES_TM(cpu);
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + TM_HOUR)), DAWN_LAST);
            if (cc_g(cpu)) {
                EPILOGUE(cpu);
                return;
            }
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            cpu->di = cpu->ax;
            cpu->si = cpu->ax;
            for (;;) {
                flags_cmp16(cpu, cpu->si, PAL_ENTRY_COUNT);
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) {
                    break;
                }
                /* PAL_A moves toward DAY_A: up by 2 for the first component, else by 1; down by 1. */
                cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + PAL_A));
                flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + DAY_A)));
                if (cc_b(cpu)) {
                    push16(cpu, cpu->ax);
                    cpu->si = logic16(cpu, cpu->si | cpu->si); /* or si, si */
                    cpu->al = cc_ne(cpu) ? 0x1 : 0x2;
                    cpu->dx = pop16(cpu);
                    cpu->dl = flags_add8(cpu, cpu->dl, cpu->al);
                    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + PAL_A), cpu->dl);
                    cpu->di = inc16(cpu, cpu->di);
                } else {
                    cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + PAL_A));
                    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + DAY_A)));
                    if (cc_a(cpu)) {
                        mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + PAL_A), dec8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + PAL_A))));
                        cpu->di = inc16(cpu, cpu->di);
                    }
                }
                /* PAL_B moves toward DAY_A by 1. */
                if (step_toward(cpu, (uint16_t)(cpu->si + PAL_B), (uint16_t)(cpu->si + DAY_A))) {
                    cpu->di = inc16(cpu, cpu->di);
                }
                cpu->si = inc16(cpu, cpu->si);
            }
            cpu->di = logic16(cpu, cpu->di | cpu->di); /* or di, di */
            if (cc_e(cpu)) {
                /* Fade to day finished: play the sound unless one is playing. */
                mem_write16(cpu, cpu->ds, DG_DAYTIME, 0x0);
                far_call(cpu, SEG_1B5D, fn_09054);       /* call 0862:0A34 */
                cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
                if (cc_e(cpu)) {
                    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_HI));
                    push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_LO));
                    far_call(cpu, SEG_1B5D, fn_08AB8);       /* call 0862:0498 */
                    pop_args(cpu, 0x4);
                }
            }
        } else {
            /* Day: fade to night during hours 18..20. */
            LES_TM(cpu);
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + TM_HOUR)), DUSK_FIRST);
            if (cc_l(cpu)) {
                EPILOGUE(cpu);
                return;
            }
            LES_TM(cpu);
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + TM_HOUR)), DUSK_LAST);
            if (cc_g(cpu)) {
                EPILOGUE(cpu);
                return;
            }
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            cpu->di = cpu->ax;
            cpu->si = cpu->ax;
            for (;;) {
                flags_cmp16(cpu, cpu->si, PAL_ENTRY_COUNT);
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) {
                    break;
                }
                if (step_toward(cpu, (uint16_t)(cpu->si + PAL_A), (uint16_t)(cpu->si + NIGHT_A))) {
                    cpu->di = inc16(cpu, cpu->di);
                }
                if (step_toward(cpu, (uint16_t)(cpu->si + PAL_B), (uint16_t)(cpu->si + NIGHT_B))) {
                    cpu->di = inc16(cpu, cpu->di);
                }
                cpu->si = inc16(cpu, cpu->si);
            }
            cpu->di = logic16(cpu, cpu->di | cpu->di); /* or di, di */
            if (cc_e(cpu)) {
                mem_write16(cpu, cpu->ds, DG_DAYTIME, 0x1);
                mem_write16(cpu, cpu->ds, NIGHT_FLAG, 0x1);
            }
        }

        /* Next palette hour, wrapping 23 -> 0. */
        mem_write8(cpu, cpu->ds, DG_PALETTE_HOUR, inc8(cpu, mem_read8(cpu, cpu->ds, DG_PALETTE_HOUR)));
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_PALETTE_HOUR), HOURS_PER_DAY);
        if (cc_e(cpu)) {
            mem_write8(cpu, cpu->ds, DG_PALETTE_HOUR, 0x0);
        }
    }

    /* Caught up with the clock: upload palette entries 0x31 and 0x30 unless faded. */
    cpu->al = mem_read8(cpu, cpu->ds, FADED);
    cpu->ah = 0;
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (cc_e(cpu)) {
        push16(cpu, 0x31);
        push16(cpu, 0x31);
        push16(cpu, cpu->ds);
        push16(cpu, SRC_PALETTE);
        far_call(cpu, SEG_1B5D, fn_101F0);       /* call 0F0B:1140 */
        pop_args(cpu, 0x8);
        push16(cpu, 0x30);
        push16(cpu, 0x30);
        push16(cpu, cpu->ds);
        push16(cpu, SRC_PALETTE);
        far_call(cpu, SEG_1B5D, fn_101F0);       /* call 0F0B:1140 */
        pop_args(cpu, 0x8);
    }

    EPILOGUE(cpu);
}

/* 0x1CB77: address shim for existing call sites. */
void fn_1CB77(CPU *cpu) { advance_day_night_palette(cpu); }

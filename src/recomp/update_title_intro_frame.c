/*
 * update_title_intro_frame.c - cleaned body of fn_1872E (linear 0x1872E).
 *
 * Far. Entry 17E5:00CE (linear 0x1872E). No arguments. Names are
 * inferred.
 *
 * frame = ds:[0xBB1A].
 * 1. frame 1: fn_08B64(far ds:[0xBA98]); frame 25: fn_08AB8(far
 *    ds:[0xBA9C]) (sounds, inferred).
 * 2. frame < 27 (signed): fn_0C392(frame, 3, 0x2E, 0, 0) (byte 3 pushed as
 *    mov al, 3; push ax after xor ax, ax). frame == 27: fn_10224(0x1B, 2,
 *    0x2E, 0, 0), fn_10224(0x1B, 3, 0x2E, 0, 0), fn_0C33E(0x2E, 0, 0xE6,
 *    0x32), ds:[0x3C69] = 1.
 * 3. frame + 1; above 360 (signed) ds:[0x3C5C] = 0x12.
 * 4. fn_0EEDB(1, 0xEC, 0xEF, 0xFFFF); when ds:[0xBB42] != 0xFFFF,
 *    fn_18662(0xEB, 0xEB) (push cs; near call).
 * 5. fn_1D14B().
 *
 * Exit: flags as left by fn_1D14B, which gets them from add sp, 4 or the
 * compare of ds:[0xBB42] (kept as helpers). BP popped.
 *
 * The bytes after the retf are fn_18824 and place_title_logo (fn_18952),
 * each with its own dispatch entry, so the cleaned body stops at the retf
 * (playbook section 4, case b). The survey's 0xA0 hit for this row is in
 * place_title_logo.
 *
 * Widescreen: no screen constant in this body.
 *
 * The name update_title_intro_frame is inferred from behavior (no symbols or debug info).
 * fn_1872E is a one-line shim.
 *
 * src/recomp/fn_1872E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_1872E(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_1872E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1872E_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1872E_00000E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x1); /* cmp word ds:[0xBB1A], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1872E_000027;  /* jne 0x0027 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08B64(cpu);                           /* call 0862:0544 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1872E_00003E;                  /* jmp 0x003E */
// L_fn_1872E_000027:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x19); /* cmp word ds:[0xBB1A], 0x19 */
//     if (cc_ne(cpu)) goto L_fn_1872E_00003E;  /* jne 0x003E */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1872E_00003E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x1B); /* cmp word ds:[0xBB1A], 0x1B */
//     if (cc_ge(cpu)) goto L_fn_1872E_00005E;  /* jge 0x005E */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2E);              /* mov ax, 0x2E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A)); /* push word ds:[0xBB1A] */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_1872E_0000B2;                  /* jmp 0x00B2 */
// L_fn_1872E_00005E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x1B); /* cmp word ds:[0xBB1A], 0x1B */
//     if (cc_ne(cpu)) goto L_fn_1872E_0000B2;  /* jne 0x00B2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2E);              /* mov ax, 0x2E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1B);              /* mov ax, 0x1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2E);              /* mov ax, 0x2E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1B);              /* mov ax, 0x1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xE6);              /* mov ax, 0xE6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2E);              /* mov ax, 0x2E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
// L_fn_1872E_0000B2:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x168); /* cmp word ds:[0xBB1A], 0x168 */
//     if (cc_le(cpu)) goto L_fn_1872E_0000C4;  /* jle 0x00C4 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
// L_fn_1872E_0000C4:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xEF);              /* mov ax, 0xEF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xEC);              /* mov ax, 0xEC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EEDB(cpu);                           /* call 0D88:165B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0xFFFF); /* cmp word ds:[0xBB42], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1872E_0000EF;   /* je 0x00EF */
//     cpu->ax = (uint16_t)(0xEB);              /* mov ax, 0xEB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_18662(cpu);                           /* call 0xFF34 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1872E_0000EF:;
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D14B(cpu);                           /* call 1D0A:00AB */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1872E_000101;   /* ja 0x0101 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1872E_000101:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5711);            /* mov ax, 0x5711 */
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
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x8DE)); /* mov word ds:[0x97E3], 0x8DE */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x17E5)); /* mov word ds:[0x97ED], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x7EE)); /* mov word ds:[0x97EB], 0x7EE */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x17E5)); /* mov word ds:[0x97F1], 0x17E5 */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x676)); /* mov word ds:[0x97EF], 0x676 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x571C);            /* mov ax, 0x571C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5727);            /* mov ax, 0x5727 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5733);            /* mov ax, 0x5733 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B354(cpu);                           /* call 0B29:00C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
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
//     if (cc_a(cpu)) goto L_fn_1872E_00022F;   /* ja 0x022F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1872E_00022F:;
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x1E)); /* mov word ds:[0xBB42], 0x1E */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0xE)); /* mov word ds:[0x5850], 0xE */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ds, 0xBA4C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA4C], dx */
//     mem_write16(cpu, cpu->ds, 0xBA4E, (uint16_t)(0xBE)); /* mov word ds:[0xBA4E], 0xBE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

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

#define INTRO_FRAME 0xBB1A   /* word: title intro frame counter (inferred) */
#define FRAME_FINAL 0x1B     /* frame 27: final two-layer draw */
#define FRAME_LAST  0x168    /* after frame 360 the mode changes */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }
static void set_ds(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->ds, off, v); }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_17E5);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* mov ax, v; push ax */
static void push_ax(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

void update_title_intro_frame(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("update_title_intro_frame");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_17E5);

    if (dsw(cpu, INTRO_FRAME) == 1) {
        push16(cpu, dsw(cpu, 0xBA9A));
        push16(cpu, dsw(cpu, 0xBA98));
        far_call(cpu, fn_08B64);
        cpu->sp = flags_add16(cpu, cpu->sp, 4);
    } else if (dsw(cpu, INTRO_FRAME) == 0x19) {
        push16(cpu, dsw(cpu, 0xBA9E));
        push16(cpu, dsw(cpu, 0xBA9C));
        far_call(cpu, fn_08AB8);
        cpu->sp = flags_add16(cpu, cpu->sp, 4);
    }

    if ((int16_t)dsw(cpu, INTRO_FRAME) < FRAME_FINAL) {
        /* fn_0C392(frame, 3, 0x2E, 0, 0) */
        cpu->ax = 0;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push_ax(cpu, 0x2E);
        cpu->al = 3;
        push16(cpu, cpu->ax);
        push16(cpu, dsw(cpu, INTRO_FRAME));
        far_call(cpu, fn_0C392);
        cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
    } else if (dsw(cpu, INTRO_FRAME) == FRAME_FINAL) {
        push_ax(cpu, 0);
        push16(cpu, cpu->ax);
        push_ax(cpu, 0x2E);
        push_ax(cpu, 2);
        push_ax(cpu, FRAME_FINAL);
        far_call(cpu, fn_10224);
        cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
        push_ax(cpu, 0);
        push16(cpu, cpu->ax);
        push_ax(cpu, 0x2E);
        push_ax(cpu, 3);
        push_ax(cpu, FRAME_FINAL);
        far_call(cpu, fn_10224);
        cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
        push_ax(cpu, 0x32);
        push_ax(cpu, 0xE6);
        push_ax(cpu, 0);
        push_ax(cpu, 0x2E);
        far_call(cpu, fn_0C33E);
        cpu->sp = flags_add16(cpu, cpu->sp, 8);
        set_ds(cpu, 0x3C69, 1);
    }

    set_ds(cpu, INTRO_FRAME, (uint16_t)(dsw(cpu, INTRO_FRAME) + 1));
    if ((int16_t)dsw(cpu, INTRO_FRAME) > FRAME_LAST)
        set_ds(cpu, 0x3C5C, 0x12);

    push_ax(cpu, 0xFFFF);
    push_ax(cpu, 0xEF);
    push_ax(cpu, 0xEC);
    push_ax(cpu, 1);
    far_call(cpu, fn_0EEDB);
    cpu->sp = flags_add16(cpu, cpu->sp, 8);

    flags_cmp16(cpu, dsw(cpu, 0xBB42), 0xFFFF);      /* flags reach the exit */
    if (dsw(cpu, 0xBB42) != 0xFFFF) {
        push_ax(cpu, 0xEB);
        push16(cpu, cpu->ax);
        push16(cpu, SEG_17E5);                       /* push cs; near call */
        push16(cpu, 0xFFFF);
        fn_18662(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 4);
    }

    far_call(cpu, fn_1D14B);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1872E(CPU *cpu) { update_title_intro_frame(cpu); }

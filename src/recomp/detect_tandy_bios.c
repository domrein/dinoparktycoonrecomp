/*
 * detect_tandy_bios.c - cleaned body of fn_1B51C (linear 0x1B51C).
 *
 * Far, entry 1A4E:0ACE (called with push cs / near calls). No arguments.
 * ES is saved. No stack check.
 *
 * Scans the ROM BIOS F000:C000 .. F000:FFEF (CX = 0x3FF0) for 'T':
 *   - repnz scasb; if no 'T' is left, AL = 0;
 *   - otherwise compare the 4 bytes after the 'T', each OR 0x20, with
 *     the 4 bytes "andy" at ds:0x5844 (read from the image), counting
 *     mismatches in AH;
 *   - no mismatch: AL = 0xFF ("Tandy" found);
 *   - else loop (CX--) and scan on; when CX reaches 0, AL = 0.
 * The video detection routines fn_1B2AC and fn_1B55B call it and treat
 * AL != 0 as Tandy.
 *
 * The name detect_tandy_bios is inferred from behavior. fn_1B51C is a
 * one-line shim.
 *
 * src/recomp/fn_1B51C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define BIOS_ROM_SEG       0xF000
#define BIOS_ROM_START     0xC000
#define BIOS_ROM_SCAN_LEN  0x3FF0
#define STR_ANDY           0x5844  /* "andy" */
#define STR_ANDY_LEN       0x4
#define LOWERCASE_BIT      0x20


// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1B51C(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1B51C");
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->ax = (uint16_t)(0xF000);            /* mov ax, 0xF000 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(0xC000);            /* mov di, 0xC000 */
//     cpu->cx = (uint16_t)(0x3FF0);            /* mov cx, 0x3FF0 */
//     cpu->flags &= ~FLAG_DF;                  /* cld */
// L_fn_1B51C_00000D:;
//     cpu->al = (uint8_t)(0x54);               /* mov al, 0x54 */
//     while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
//         flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
//         if (zf(cpu)) break;
//     }
//     if (cc_e(cpu)) goto L_fn_1B51C_000017;   /* je 0x0017 */
//     { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
//     goto L_fn_1B51C_00003D;                  /* jmp 0x003D */
// L_fn_1B51C_000017:;
//     cpu->si = (uint16_t)(0x5844);            /* mov si, 0x5844 */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->cx = (uint16_t)(0x4);               /* mov cx, 0x4 */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
// L_fn_1B51C_000020:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
//     { uint8_t _r = cpu->al | 0x20; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x20 */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, cpu->si)); /* cmp al, byte ds:[si] */
//     if (cc_e(cpu)) goto L_fn_1B51C_00002B;   /* je 0x002B */
//     { int _cf = cf(cpu); cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ah */
// L_fn_1B51C_00002B:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_1B51C_000020; /* loop 0x0020 */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1B51C_000039;  /* jne 0x0039 */
//     cpu->al = (uint8_t)(0xFF);               /* mov al, 0xFF */
//     goto L_fn_1B51C_00003D;                  /* jmp 0x003D */
// L_fn_1B51C_000039:;
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_1B51C_00000D; /* loop 0x000D */
//     { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
// L_fn_1B51C_00003D:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void detect_tandy_bios(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1B51C");
    push16(cpu, cpu->es);                    /* push es */

    /* Scan the ROM BIOS area F000:C000 for 0x3FF0 bytes, forward */
    cpu->ax = (uint16_t)(BIOS_ROM_SEG);      /* mov ax, 0xF000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(BIOS_ROM_START);    /* mov di, 0xC000 */
    cpu->cx = (uint16_t)(BIOS_ROM_SCAN_LEN); /* mov cx, 0x3FF0 */
    cpu->flags &= ~FLAG_DF;                  /* cld */

    for (;;) {
        /* Find the next 'T' (repnz scasb leaves DI after the match) */
        cpu->al = (uint8_t)('T');            /* mov al, 0x54 */
        while (cpu->cx != 0) { cpu->cx--;    /* repnz scasb */
            flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
            if (zf(cpu)) break;
        }
        if (!cc_e(cpu)) {                    /* je 0x0017 */
            cpu->al = logic8(cpu, cpu->al ^ cpu->al); /* xor al, al */
            break;
        }

        /* Compare the next 4 ROM bytes, lower-cased (or 0x20), with the
         * 4 bytes "andy" at ds:0x5844; AH counts the mismatches */
        cpu->si = (uint16_t)(STR_ANDY);      /* mov si, 0x5844 */
        push16(cpu, cpu->cx);                /* push cx */
        cpu->cx = (uint16_t)(STR_ANDY_LEN);  /* mov cx, 0x4 */
        cpu->ah = logic8(cpu, cpu->ah ^ cpu->ah); /* xor ah, ah */
        do {
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
            cpu->al = logic8(cpu, cpu->al | LOWERCASE_BIT); /* or al, 0x20 */
            flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, cpu->si)); /* cmp al, byte ds:[si] */
            if (!cc_e(cpu))                  /* je 0x002B */
                cpu->ah = inc8(cpu, cpu->ah); /* inc ah */
            cpu->di = inc16(cpu, cpu->di);   /* inc di */
            cpu->si = inc16(cpu, cpu->si);   /* inc si */
            RECOMP_TICK(cpu);
            cpu->cx--;                       /* loop 0x0020 */
        } while (cpu->cx != 0);
        cpu->cx = (uint16_t)(pop16(cpu));    /* pop cx */

        /* All 4 matched: "Tandy" found, AL = 0xFF */
        flags_cmp8(cpu, cpu->ah, 0x0);       /* cmp ah, 0x0 */
        if (cc_e(cpu)) {                     /* jne 0x0039 */
            cpu->al = (uint8_t)(0xFF);       /* mov al, 0xFF */
            break;
        }

        /* Otherwise keep scanning; when the count runs out, AL = 0 */
        RECOMP_TICK(cpu);
        cpu->cx--;                           /* loop 0x000D */
        if (cpu->cx == 0) {
            cpu->al = logic8(cpu, cpu->al ^ cpu->al); /* xor al, al */
            break;
        }
    }

    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    far_return(cpu);                         /* retf */
}

void fn_1B51C(CPU *cpu) { detect_tandy_bios(cpu); }

/*
 * set_month_widget.c - cleaned body of fn_0B354 (linear 0x0B354).
 *
 * Far, entry 0B29:00C4. One word argument ss:[bp+6] (a byte value). BP
 * saved. Stack check.
 *
 * Turns the optional leading "month" widget of the bottom icon bar on or
 * off: byte ds:[0x3C68] = the argument, then update_hotspot fn_0BA53(0xF,
 * 0xFFFF, 0xFFFF, argument) (near call with CS pushed). Callers pass 0 or
 * 1 (setup_screen_hotspots, start_park_screen, start_park_view), or the
 * saved byte ds:[0x3C68] to restore it (run_picker_screen).
 *
 * The lifted body runs on past its retf into copies of fn_0B37E and
 * fn_0B40A (which have their own bodies further down recomp_006.c);
 * nothing in this body jumps there, so the cleaned body stops at the
 * retf. The tail stays only in the commented lifted copy.
 *
 * The name set_month_widget is inferred from behavior. fn_0B354 is a
 * one-line shim.
 *
 * src/recomp/fn_0B354_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_SHOW        0x6
#define DG_MONTH_WIDGET 0x3C68 /* byte: leading month widget shown */
#define HOTSPOT_MONTH   0xF

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B354(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B354");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B354_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B354_00000E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->ds, 0x3C68, (uint8_t)(cpu->al)); /* mov byte ds:[0x3C68], al */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BA53(cpu);                           /* call 0x06FF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B354_000036;   /* ja 0x0036 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B354_000036:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0B354_0000B4;   /* je 0x00B4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x27)); /* add ax, 0x27 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0x32);         /* cmp si, 0x32 */
//     if (cc_le(cpu)) goto L_fn_0B354_00004F;  /* jle 0x004F */
//     cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
// L_fn_0B354_00004F:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95EB)); /* push word ds:[0x95EB] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95ED))); /* add ax, word ds:[0x95ED] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x103E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 0xFFFF); /* cmp word ds:[0x3C6F], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0B354_0000AF;   /* je 0x00AF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95EB)); /* push word ds:[0x95EB] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95ED))); /* add ax, word ds:[0x95ED] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C6F)); /* mov ax, word ds:[0x3C6F] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x21)); /* add ax, 0x21 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x103E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C6F] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 0x6); /* cmp word ds:[0x3C6F], 0x6 */
//     if (cc_l(cpu)) goto L_fn_0B354_0000AF;   /* jl 0x00AF */
//     mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C6F], 0xFFFF */
// L_fn_0B354_0000AF:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
// L_fn_0B354_0000B4:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B354_0000C2;   /* ja 0x00C2 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B354_0000C2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B354_0000CC;   /* je 0x00CC */
//     goto L_fn_0B354_000176;                  /* jmp 0x0176 */
// L_fn_0B354_0000CC:;
//     cpu->si = (uint16_t)(0x89 + ((SCREEN_W - 320) >> 1)); /* mov si, 0x89 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x8); /* cmp word ds:[0x3C5A], 0x8 */
//     if (cc_e(cpu)) goto L_fn_0B354_0000DD;   /* je 0x00DD */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x3); /* cmp word ds:[0x3C5A], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_0B354_0000E1;  /* jne 0x00E1 */
// L_fn_0B354_0000DD:;
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add si, word ds:[0x3DEE] */
// L_fn_0B354_0000E1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 0x0); /* cmp word ds:[0x91CF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B354_000112;   /* je 0x0112 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x91CF] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x91CF), 0x0); /* cmp word ds:[0x91CF], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0B354_000151;  /* jne 0x0151 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x33); /* cmp word ds:[0x3C64], 0x33 */
//     if (cc_e(cpu)) goto L_fn_0B354_000108;   /* je 0x0108 */
//     mem_write16(cpu, cpu->ds, 0x3C66, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C66], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(0x35)); /* mov word ds:[0x3C64], 0x35 */
//     goto L_fn_0B354_000151;                  /* jmp 0x0151 */
// L_fn_0B354_000108:;
//     mem_write16(cpu, cpu->ds, 0x3C66, (uint16_t)(0x1)); /* mov word ds:[0x3C66], 0x1 */
//     goto L_fn_0B354_000151;                  /* jmp 0x0151 */
//     goto L_fn_0B354_000151;                  /* jmp 0x0151 */
// L_fn_0B354_000112:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C66)); /* mov ax, word ds:[0x3C66] */
//     mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), cpu->ax))); /* add word ds:[0x3C64], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x36); /* cmp word ds:[0x3C64], 0x36 */
//     if (cc_ne(cpu)) goto L_fn_0B354_00013A;  /* jne 0x013A */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x9);               /* mov bx, 0x9 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0129; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x36)); /* add dx, 0x36 */
//     mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(cpu->dx)); /* mov word ds:[0x3C64], dx */
//     mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(0xA)); /* mov word ds:[0x91CF], 0xA */
//     goto L_fn_0B354_000151;                  /* jmp 0x0151 */
// L_fn_0B354_00013A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C64), 0x33); /* cmp word ds:[0x3C64], 0x33 */
//     if (cc_ne(cpu)) goto L_fn_0B354_000151;  /* jne 0x0151 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x014A; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(cpu->dx)); /* mov word ds:[0x91CF], dx */
// L_fn_0B354_000151:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3C64)); /* push word ds:[0x3C64] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x103E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
// L_fn_0B354_000176:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B354_000183;   /* ja 0x0183 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B354_000183:;
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02353(cpu);                           /* call 0000:2353 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax & 0x4; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B354_00019E;   /* ja 0x019E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B354_00019E:;
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B4CC(cpu);                           /* call 0x0178 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0B354_0001A9;  /* jne 0x01A9 */
//     goto L_fn_0B354_00024B;                  /* jmp 0x024B */
// L_fn_0B354_0001A9:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
//     flags_cmp16(cpu, cpu->ax, 0x2F);         /* cmp ax, 0x2F */
//     if (cc_ne(cpu)) goto L_fn_0B354_0001B4;  /* jne 0x01B4 */
//     goto L_fn_0B354_000236;                  /* jmp 0x0236 */
// L_fn_0B354_0001B4:;
//     if (cc_g(cpu)) goto L_fn_0B354_0001C1;   /* jg 0x01C1 */
//     flags_cmp16(cpu, cpu->ax, 0x1F);         /* cmp ax, 0x1F */
//     if (cc_e(cpu)) goto L_fn_0B354_0001CD;   /* je 0x01CD */
//     flags_cmp16(cpu, cpu->ax, 0x2D);         /* cmp ax, 0x2D */
//     if (cc_e(cpu)) goto L_fn_0B354_0001C7;   /* je 0x01C7 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B354_0001C1:;
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_0B354_000230;   /* je 0x0230 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B354_0001C7:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0CC2C(cpu);                           /* call 0C6A:058C */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B354_0001CD:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B354_00020E;   /* je 0x020E */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEA), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B354_0001E7;   /* je 0x01E7 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08A72(cpu);                           /* call 0862:0452 */
//     mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(0x0)); /* mov byte ds:[0x3DEA], 0x0 */
//     goto L_fn_0B354_00020E;                  /* jmp 0x020E */
// L_fn_0B354_0001E7:;
//     mem_write8(cpu, cpu->ds, 0x3DEA, (uint8_t)(0x1)); /* mov byte ds:[0x3DEA], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_089F8(cpu);                           /* call 0862:03D8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x9);               /* mov dx, 0x9 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_087F5(cpu);                           /* call 0862:01D5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0B354_00020E:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B354_00024B;   /* je 0x024B */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEB), 0x0); /* cmp byte ds:[0x3DEB], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B354_000221;   /* je 0x0221 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
// L_fn_0B354_000221:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B354_000230:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07488(cpu);                           /* call 0693:0B58 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B354_000236:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3D1B);            /* mov ax, 0x3D1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0B354_00024B:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void set_month_widget(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B354");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0B29);

    /* ds:[0x3C68] = argument (low byte) */
    cpu->al = bp8(cpu, ARG_SHOW);            /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->ds, DG_MONTH_WIDGET, cpu->al); /* mov byte ds:[0x3C68], al */

    /* update_hotspot(0xF, 0xFFFF, 0xFFFF, argument) */
    push16(cpu, bp16(cpu, ARG_SHOW));        /* push word ss:[bp+0x6] */
    cpu->ax = 0xFFFF;                        /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = HOTSPOT_MONTH;                 /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29);                   /* push cs */
    near_call(cpu, fn_0BA53);                /* call 0x06FF */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0B354(CPU *cpu) { set_month_widget(cpu); }

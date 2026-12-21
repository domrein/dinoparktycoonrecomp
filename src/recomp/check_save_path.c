/*
 * check_save_path.c - cleaned body of fn_0CCD7 (linear 0x0CCD7).
 *
 * Far, entry 0C6A:0637. Argument: which ss:[bp+6] selects a path buffer:
 * 0 -> ds:0x9A0A, 1 -> ds:0x99BA, 2 -> ds:0x996A (other values: none).
 * SI is saved. Called around save/load (fn_2A6EC and neighbours pass 2,
 * the startup code in recomp_007.c passes 1).
 *
 *   no path or empty path: return 1
 *   fn_04266 splits the path into drive [bp-8], directory [bp-0x5A],
 *     name [bp-0x12], extension [bp-0x18]
 *   a trailing '\\' is removed from the directory
 *   SI = fn_012C1(toupper(drive) - 0x40)
 *   if the directory is not empty: SI = chdir (fn_012A9, int 21h/3Bh)
 *   return SI != 0 ? 0 : 1
 *
 * The lifted body is followed by unreachable code past its second retf: a
 * duplicate of run_game_state_machine (fn_0CDDB, whose widescreen
 * full-screen rectangle is the reason this row is tagged widescreen) and
 * data. It cannot run from this entry, so the cleaned body ends at the
 * retf. This function itself has no screen constant.
 *
 * The name check_save_path is inferred from behavior. fn_0CCD7 is a
 * one-line shim.
 *
 * src/recomp/fn_0CCD7_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_WHICH   0x6
#define PATH_SEG    (-0x2)   /* local far pointer to the chosen path */
#define PATH_OFF    (-0x4)
#define LOC_DRIVE   (-0x8)
#define LOC_NAME    (-0x12)
#define LOC_EXT     (-0x18)
#define LOC_DIR     (-0x5A)
#define PATH_BUF_0  0x9A0A
#define PATH_BUF_1  0x99BA
#define PATH_BUF_2  0x996A

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0CCD7(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0CCD7");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x5A)); /* sub sp, 0x5A */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0CCD7_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0CCD7_000012:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0CCD7_00002F;   /* je 0x002F */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_0CCD7_000039;   /* je 0x0039 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_0CCD7_000043;   /* je 0x0043 */
//     goto L_fn_0CCD7_00004B;                  /* jmp 0x004B */
// L_fn_0CCD7_00002F:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9A0A)); /* mov word ss:[bp+-0x4], 0x9A0A */
//     goto L_fn_0CCD7_00004B;                  /* jmp 0x004B */
// L_fn_0CCD7_000039:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x99BA)); /* mov word ss:[bp+-0x4], 0x99BA */
//     goto L_fn_0CCD7_00004B;                  /* jmp 0x004B */
// L_fn_0CCD7_000043:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x996A)); /* mov word ss:[bp+-0x4], 0x996A */
// L_fn_0CCD7_00004B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_ne(cpu)) goto L_fn_0CCD7_000056;  /* jne 0x0056 */
//     goto L_fn_0CCD7_0000FC;                  /* jmp 0x00FC */
// L_fn_0CCD7_000056:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0CCD7_00006B;  /* jne 0x006B */
//     goto L_fn_0CCD7_0000FC;                  /* jmp 0x00FC */
// L_fn_0CCD7_00006B:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5A)); /* lea ax, word ss:[bp+-0x5A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04266(cpu);                           /* call 0000:4266 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5A)); /* lea ax, word ss:[bp+-0x5A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x5A)); /* lea dx, word ss:[bp+-0x5A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, cpu->bx), 0x5C); /* cmp byte ss:[bx], 0x5C */
//     if (cc_ne(cpu)) goto L_fn_0CCD7_0000C1;  /* jne 0x00C1 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5A)); /* lea ax, word ss:[bp+-0x5A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x5A)); /* lea dx, word ss:[bp+-0x5A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x0)); /* mov byte ss:[bx], 0x0 */
// L_fn_0CCD7_0000C1:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D61(cpu);                           /* call 0000:1D61 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFC0)); /* add ax, 0xFFC0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_012C1(cpu);                           /* call 0000:12C1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5A)), 0x0); /* cmp byte ss:[bp+-0x5A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0CCD7_0000F1;   /* je 0x00F1 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5A)); /* lea ax, word ss:[bp+-0x5A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_012A9(cpu);                           /* call 0000:12A9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_0CCD7_0000F1:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_0CCD7_0000FC;   /* je 0x00FC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0CCD7_0000FC:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0CCD7_00010F;   /* ja 0x010F */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0CCD7_00010F:;
//     cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FD31(cpu);                           /* call 0F0B:0C81 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B299(cpu);                           /* call 0B29:0009 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_290BC(cpu);                           /* call 28FF:00CC */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3EF8);            /* mov ax, 0x3EF8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x9AAB, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAB], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x190))); /* mov ax, word es:[bx+0x190] */
//     mem_write16(cpu, cpu->ds, 0x95F7, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F7], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x192))); /* mov al, byte es:[bx+0x192] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x95F5, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F5], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3F01);            /* mov ax, 0x3F01 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x9964, (uint16_t)(cpu->ax)); /* mov word ds:[0x9964], ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DFC), 0x0); /* cmp word ds:[0x3DFC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0CCD7_000179;   /* je 0x0179 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18186(cpu);                           /* call 17E5:0336 */
// L_fn_0CCD7_000179:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18228(cpu);                           /* call 17E5:03D8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D09(cpu);                           /* call 0000:1D09 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x91D9, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D9], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B3C(cpu);                           /* call 0000:1B3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001AA:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov bx, word ds:[0x3C5C] */
//     flags_cmp16(cpu, cpu->bx, 0x14);         /* cmp bx, 0x14 */
//     if (cc_be(cpu)) goto L_fn_0CCD7_0001BB;  /* jbe 0x01BB */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001BB:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_0C6A, (uint16_t)(cpu->bx + 0x8AB)); /* jmp word cs:[bx+0x8AB] */
//       switch (_t) {
//         case 0x07F9: goto L_fn_0CCD7_0001C2;
//         case 0x0806: goto L_fn_0CCD7_0001CF;
//         case 0x080E: goto L_fn_0CCD7_0001D7;
//         case 0x0816: goto L_fn_0CCD7_0001DF;
//         case 0x081D: goto L_fn_0CCD7_0001E6;
//         case 0x0824: goto L_fn_0CCD7_0001ED;
//         case 0x082B: goto L_fn_0CCD7_0001F4;
//         case 0x0832: goto L_fn_0CCD7_0001FB;
//         case 0x0839: goto L_fn_0CCD7_000202;
//         case 0x089B: goto L_fn_0CCD7_000264;
//         case 0x0840: goto L_fn_0CCD7_000209;
//         case 0x0847: goto L_fn_0CCD7_000210;
//         case 0x084F: goto L_fn_0CCD7_000218;
//         case 0x0856: goto L_fn_0CCD7_00021F;
//         case 0x085D: goto L_fn_0CCD7_000226;
//         case 0x0864: goto L_fn_0CCD7_00022D;
//         case 0x0872: goto L_fn_0CCD7_00023B;
//         case 0x0887: goto L_fn_0CCD7_000250;
//         case 0x088E: goto L_fn_0CCD7_000257;
//         default: recomp_dispatch(cpu, SEG_0C6A, _t); return;
//       } }
// L_fn_0CCD7_0001C2:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17B50(cpu);                           /* call 13C5:3F00 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001CF:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1B793(cpu);                           /* call 1B5D:01C3 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001D7:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E2C1(cpu);                           /* call 1D0A:1221 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001DF:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1F360(cpu);                           /* call 1D0A:22C0 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001E6:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_201E8(cpu);                           /* call 1D0A:3148 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001ED:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_208E6(cpu);                           /* call 202C:0626 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001F4:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_23373(cpu);                           /* call 202C:30B3 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_0001FB:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_24532(cpu);                           /* call 234B:1082 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_000202:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_256B5(cpu);                           /* call 234B:2205 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_000209:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_28DF1(cpu);                           /* call 27B0:12F1 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_000210:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_000218:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18824(cpu);                           /* call 17E5:09D4 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_00021F:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_25FE2(cpu);                           /* call 234B:2B32 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_000226:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18B26(cpu);                           /* call 17E5:0CD6 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_00022D:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_18D26(cpu);                           /* call 17E5:0ED6 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
//     goto L_fn_0CCD7_00023B;                  /* jmp 0x023B */
// L_fn_0CCD7_000236:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
// L_fn_0CCD7_00023B:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0CCD7_000236;  /* jne 0x0236 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19224(cpu);                           /* call 17E5:13D4 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_000250:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19509(cpu);                           /* call 17E5:16B9 */
//     goto L_fn_0CCD7_000264;                  /* jmp 0x0264 */
// L_fn_0CCD7_000257:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3F0E);            /* mov ax, 0x3F0E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07683(cpu);                           /* call 0693:0D53 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0CCD7_000264:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0x63); /* cmp word ds:[0x3C5C], 0x63 */
//     if (cc_e(cpu)) goto L_fn_0CCD7_00026E;   /* je 0x026E */
//     RECOMP_TICK(cpu);
//     goto L_fn_0CCD7_0001AA;                  /* jmp 0x01AA */
// L_fn_0CCD7_00026E:;
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10EEB(cpu);                           /* call 10AE:040B */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, 0x1608) | cpu->cl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x1608, (uint8_t)(_r)); } /* or byte ds:[0x1608], cl */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->di) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(_r)); } /* or byte ds:[di], bl */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->si) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(_r)); } /* or byte ds:[si], ah */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)) | cpu->ch; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(_r)); } /* or byte ss:[bp+di], ch */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)) | cpu->dh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(_r)); } /* or byte ss:[bp+si], dh */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)) | cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(_r)); } /* or byte ds:[bx+di], bh */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4008)) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4008), (uint8_t)(_r)); } /* or byte ss:[bp+di+0x4008], bl */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8), (uint8_t)(_r)); } /* or byte ds:[bx+0x8], al */
//     /* wait */                               /* wait */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4F08)) | cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4F08), (uint8_t)(_r)); } /* or byte ss:[bp+di+0x4F08], bl */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)) | cpu->dl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint8_t)(_r)); } /* or byte ss:[bp+0x8], dl */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8)) | cpu->ah; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8), (uint8_t)(_r)); } /* or byte ds:[si+0x8], ah */
//     if (cc_b(cpu)) { recomp_dispatch(cpu, 0xCF7, 0x9); return; } /* tail-jcc 0x00CF79 */ /* jb 0x02A2 */
//     { uint16_t _t = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cpu->cx)); cpu->cx = (uint16_t)(_t); } /* xchg word ds:[bx+si], cx */
//     cpu->cs = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))); /* mov cs, word ds:[bx+si] */
//     fn_0CF75(cpu); return;                   /* fallthrough 0x00CF75 */
// }

void check_save_path(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0CCD7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x5A)); /* sub sp, 0x5A */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_0C6A);

    /* local far pointer = the path buffer chosen by the argument:
     * 0 -> ds:0x9A0A, 1 -> ds:0x99BA, 2 -> ds:0x996A, else 0:0 */
    set_bp16(cpu, PATH_SEG, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    set_bp16(cpu, PATH_OFF, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_WHICH)); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) {
        set_bp16(cpu, PATH_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
        set_bp16(cpu, PATH_OFF, (uint16_t)(PATH_BUF_0)); /* mov word ss:[bp+-0x4], 0x9A0A */
    } else {
        flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
        if (cc_e(cpu)) {
            set_bp16(cpu, PATH_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
            set_bp16(cpu, PATH_OFF, (uint16_t)(PATH_BUF_1)); /* mov word ss:[bp+-0x4], 0x99BA */
        } else {
            flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
            if (cc_e(cpu)) {
                set_bp16(cpu, PATH_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
                set_bp16(cpu, PATH_OFF, (uint16_t)(PATH_BUF_2)); /* mov word ss:[bp+-0x4], 0x996A */
            }
        }
    }

    /* returns 1 (cannot use) when there is no path or it is empty */
    cpu->ax = (uint16_t)(bp16(cpu, PATH_OFF)); /* mov ax, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->ax | bp16(cpu, PATH_SEG); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_ne(cpu)) {
        push16(cpu, bp16(cpu, PATH_SEG)); /* push word ss:[bp+-0x2] */
        push16(cpu, bp16(cpu, PATH_OFF)); /* push word ss:[bp+-0x4] */
        far_call(cpu, SEG_0C6A, fn_05EE3); /* call 0000:5EE3 */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_ne(cpu)) {
            /* split the path into drive [bp-8], directory [bp-0x5A], ... */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOC_EXT)); /* lea ax, word ss:[bp+-0x18] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOC_NAME)); /* lea ax, word ss:[bp+-0x12] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOC_DIR)); /* lea ax, word ss:[bp+-0x5A] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOC_DRIVE)); /* lea ax, word ss:[bp+-0x8] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, bp16(cpu, PATH_SEG)); /* push word ss:[bp+-0x2] */
            push16(cpu, bp16(cpu, PATH_OFF)); /* push word ss:[bp+-0x4] */
            far_call(cpu, SEG_0C6A, fn_04266); /* call 0000:4266 */
            pop_args(cpu, 0x14); /* add sp, 0x14 */
            /* drop a trailing backslash from the directory */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOC_DIR)); /* lea ax, word ss:[bp+-0x5A] */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_0C6A, fn_05EE3); /* call 0000:5EE3 */
            pop_args(cpu, 0x4); /* add sp, 0x4 */
            { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
            cpu->dx = (uint16_t)((uint16_t)(cpu->bp + LOC_DIR)); /* lea dx, word ss:[bp+-0x5A] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            flags_cmp8(cpu, mem_read8(cpu, cpu->ss, cpu->bx), 0x5C); /* cmp byte ss:[bx], 0x5C */
            if (cc_e(cpu)) {
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOC_DIR)); /* lea ax, word ss:[bp+-0x5A] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_0C6A, fn_05EE3); /* call 0000:5EE3 */
                pop_args(cpu, 0x4); /* add sp, 0x4 */
                { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
                cpu->dx = (uint16_t)((uint16_t)(cpu->bp + LOC_DIR)); /* lea dx, word ss:[bp+-0x5A] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x0)); /* mov byte ss:[bx], 0x0 */
            }
            /* SI = result of checking the drive (toupper(drive) - 0x40) */
            cpu->al = (uint8_t)(bp8(cpu, LOC_DRIVE)); /* mov al, byte ss:[bp+-0x8] */
            cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_0C6A, fn_01D61); /* call 0000:1D61 */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFC0)); /* add ax, 0xFFC0 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_0C6A, fn_012C1); /* call 0000:12C1 */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
            /* a non-empty directory: SI = chdir(directory) instead */
            flags_cmp8(cpu, bp8(cpu, LOC_DIR), 0x0); /* cmp byte ss:[bp+-0x5A], 0x0 */
            if (cc_ne(cpu)) {
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOC_DIR)); /* lea ax, word ss:[bp+-0x5A] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_0C6A, fn_012A9); /* call 0000:12A9 */
                pop_args(cpu, 0x4); /* add sp, 0x4 */
                cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
            }
            { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
            if (cc_ne(cpu)) {
                /* the drive/directory could not be reached: return 0 */
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
                return;
            }
        }
    }
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0CCD7(CPU *cpu) { check_save_path(cpu); }

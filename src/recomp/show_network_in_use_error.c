/*
 * show_network_in_use_error.c - cleaned body of fn_2ED17 (linear 0x2ED17).
 *
 * Far (retf), entry 2E79:0587. One argument: a far pointer to the
 * product.pf record at ss:[bp+6..bp+8]. BP saved. Stack check.
 *
 * The startup error shown by verify_product_license (fn_2E79A) when the
 * license is single-user (pf_info +0xA) and not network-ok (+0xC):
 * fn_02378 is called, then fn_0527D (printf-like) prints
 *   ds:0x72EA "PROGRAM IS NOT AVAILABLE\n\n"
 *   ds:0x7307 "This product is licensed for use by a single computer\n"
 *   ds:0x733E "at a time.  It is currently being used by someone else\n"
 *   ds:0x7376 "on the network.\n\n"
 *   ds:0x7388 "Please try again later.\n\n"
 *   ds:0x73A2 "The network version of this program may be licensed\n"
 *   ds:0x73D7 "from MECC.  Please call MECC at %s for\n" with the far
 *     string at the argument pointer + 0x91,
 *   ds:0x73FF "details.\n\n"
 * and press_any_key_and_exit (fn_2EDA3, near call) waits for a key and
 * exits.
 *
 * The lifted body continues past its retf into press_any_key_and_exit
 * (0x2EDA3), the routine at 0x2EDD8 and a copy of init_memory_manager
 * (0x2EE1A); nothing in this body reaches them. That dead tail is kept
 * only in the commented lifted copy.
 *
 * The name show_network_in_use_error is inferred from behavior.
 * fn_2ED17 is a one-line shim.
 *
 * src/recomp/fn_2ED17_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PF_OFF        0x6    /* far pointer to the product.pf record */
#define ARG_PF_SEG        0x8
#define PF_PHONE_OFFSET   0x91   /* phone string within the record */

#define STR_NOT_AVAILABLE    0x72EA /* "PROGRAM IS NOT AVAILABLE\n\n" */
#define STR_LICENSED_SINGLE  0x7307 /* "This product is licensed for use by a single computer\n" */
#define STR_USED_BY_OTHER    0x733E /* "at a time.  It is currently being used by someone else\n" */
#define STR_ON_NETWORK       0x7376 /* "on the network.\n\n" */
#define STR_TRY_AGAIN_LATER  0x7388 /* "Please try again later.\n\n" */
#define STR_NETWORK_VERSION  0x73A2 /* "The network version of this program may be licensed\n" */
#define STR_CALL_MECC        0x73D7 /* "from MECC.  Please call MECC at %s for\n" */
#define STR_DETAILS          0x73FF /* "details.\n\n" */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2ED17(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2ED17");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2ED17_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2ED17_00000E:;
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02378(cpu);                           /* call 0000:2378 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x72EA);            /* mov ax, 0x72EA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7307);            /* mov ax, 0x7307 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x733E);            /* mov ax, 0x733E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7376);            /* mov ax, 0x7376 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7388);            /* mov ax, 0x7388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x73A2);            /* mov ax, 0x73A2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x91)); /* add ax, 0x91 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x73D7);            /* mov ax, 0x73D7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x73FF);            /* mov ax, 0x73FF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EDA3(cpu);                           /* call 0x008C */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2ED17_000097;   /* ja 0x0097 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2ED17_000097:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x740A);            /* mov ax, 0x740A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_027A6(cpu);                           /* call 0000:27A6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2ED17_0000B2;  /* jne 0x00B2 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_027A6(cpu);                           /* call 0000:27A6 */
// L_fn_2ED17_0000B2:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x741E);            /* mov ax, 0x741E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2ED17_0000CC;   /* ja 0x00CC */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2ED17_0000CC:;
//     cpu->ax = (uint16_t)(0x180);             /* mov ax, 0x180 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8104);            /* mov ax, 0x8104 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ge(cpu)) goto L_fn_2ED17_0000F4;  /* jge 0x00F4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2ED17_0000F4:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* add byte ds:[di+-0x75], dl */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(0x743A);            /* mov si, 0x743A */
//     mem_write16(cpu, cpu->ds, 0x7438, (uint16_t)(0x7442)); /* mov word ds:[0x7438], 0x7442 */
//     cpu->di = (uint16_t)(0xA);               /* mov di, 0xA */
// L_fn_2ED17_000115:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di))); /* mov bx, word ss:[bp+di] */
//     flags_cmp16(cpu, cpu->bx, 0xFFFF);       /* cmp bx, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2ED17_000154;   /* je 0x0154 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2ED17_000154;   /* je 0x0154 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))); /* mov bx, word ds:[bx+si] */
//     push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2E79, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8))); /* call word ds:[bx+0x8] */
//     if (cc_b(cpu)) goto L_fn_2ED17_00014F;   /* jb 0x014F */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2E79, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4))); /* call word ds:[bx+0x4] */
//     if (cc_b(cpu)) goto L_fn_2ED17_00014F;   /* jb 0x014F */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word ds:[bx+0xC] */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* sub word ss:[bp+0x8], ax */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7438)); /* mov bx, word ds:[0x7438] */
//     mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ds:[bx], ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x7438, (uint16_t)(cpu->bx)); /* mov word ds:[0x7438], bx */
// L_fn_2ED17_00014F:;
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x2)); /* add di, 0x2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2ED17_000115;                  /* jmp 0x0115 */
// L_fn_2ED17_000154:;
//     cpu->bx = (uint16_t)(0xFFFF);            /* mov bx, 0xFFFF */
//     cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x7432))); /* sub bx, word ds:[0x7432] */
//     cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
//     cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
//     dos_int21(cpu);                          /* int 0x21 */
//     mem_write16(cpu, cpu->ds, 0x7424, (uint16_t)(cpu->ax)); /* mov word ds:[0x7424], ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ds, 0x742E, (uint16_t)(cpu->ax)); /* mov word ds:[0x742E], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     { uint16_t _r = cpu->ax | 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0xF */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7424))); /* add ax, word ds:[0x7424] */
//     cpu->bx = (uint16_t)(0x7442);            /* mov bx, 0x7442 */
// L_fn_2ED17_000189:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov si, word ds:[bx] */
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2ED17_000198;   /* je 0x0198 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F984(cpu);                           /* call 0x0C6D */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2ED17_000189;                  /* jmp 0x0189 */
// L_fn_2ED17_000198:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ds, 0x742A, (uint16_t)(cpu->ax)); /* mov word ds:[0x742A], ax */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F48A(cpu);                           /* call 0x0773 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742E)); /* mov dx, word ds:[0x742E] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
//     { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->cx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_2E79; cpu->ip = 0x01C9; recomp_div0("div16"); } } /* div cx */
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->dx)); /* sub di, dx */
//     mem_write16(cpu, cpu->ds, 0x7428, (uint16_t)(cpu->di)); /* mov word ds:[0x7428], di */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(0xA0)); /* mov byte es:[di+0x4], 0xA0 */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(0x10);              /* mov bx, 0x10 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void show_network_in_use_error(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2ED17");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_2E79);

    far_call(cpu, SEG_2E79, fn_02378);

    /* Print the "program is not available" / network-in-use notice. */
    static const uint16_t lines[] = {
        STR_NOT_AVAILABLE, STR_LICENSED_SINGLE, STR_USED_BY_OTHER,
        STR_ON_NETWORK, STR_TRY_AGAIN_LATER, STR_NETWORK_VERSION,
    };
    for (unsigned k = 0; k < sizeof lines / sizeof lines[0]; k++) {
        push16(cpu, cpu->ds);
        cpu->ax = lines[k];
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_2E79, fn_0527D);
        pop_args(cpu, 0x4);
    }

    /* "from MECC.  Please call MECC at %s for" with the phone string at
     * the caller's far pointer + 0x91. */
    cpu->ax = bp16(cpu, ARG_PF_OFF);
    cpu->ax = flags_add16(cpu, cpu->ax, PF_PHONE_OFFSET);
    push16(cpu, bp16(cpu, ARG_PF_SEG));
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = STR_CALL_MECC;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E79, fn_0527D);
    pop_args(cpu, 0x8);

    push16(cpu, cpu->ds);
    cpu->ax = STR_DETAILS;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E79, fn_0527D);
    pop_args(cpu, 0x4);

    /* nop */
    push16(cpu, SEG_2E79); /* push cs: near call */
    near_call(cpu, fn_2EDA3); /* press_any_key_and_exit */
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2ED17: address shim for existing call sites. */
void fn_2ED17(CPU *cpu) { show_network_in_use_error(cpu); }

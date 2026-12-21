/*
 * verify_product_license.c - cleaned body of fn_2E79A (linear 0x2E79A).
 *
 * Far (retf), entry 2E79:000A. Four arguments:
 *   ss:[bp+6]  product_id_lo (word)
 *   ss:[bp+8]  product_id_hi (word)
 *   ss:[bp+0xA] exit_on_error (word; loaded into SI — nonzero displays an
 *              error screen and exits, zero returns 0)
 *   ss:[bp+0xC..0xE] pf_info (far pointer to 0x15E-byte product.pf record)
 * BP and SI saved; no locals. Stack check.
 *
 * Validates the MECC "product.pf" license file at ds:0xCD10:
 *   1. Checks existence via fn_033BB(ds:0xCD10, 0) and reads pf_info via
 *      read_product_pf (fn_2EB23). On failure, calls show_disk_damaged_error
 *      (fn_2EC25) if exit_on_error != 0, else returns 0.
 *   2. If pf_info->check_name_flag (+0x4) != 0, checks that the string at
 *      pf_info+0xBA is non-empty via far_strlen_or_zero (fn_05EE3). On
 *      failure, calls show_bad_duplication_error (fn_2EC83) or returns 0.
 *   3. If (product_id_lo | product_id_hi) != 0, verifies pf_info->id_hi
 *      (+0x2) == product_id_hi and pf_info->id_lo (+0x0) == product_id_lo.
 *      On mismatch, calls show_bad_duplication_error (fn_2EC83) or returns 0.
 *   4. If pf_info->is_demo (+0x6) != 0: if pf_info->demo_uses (+0xE) != 0,
 *      decrements it and persists via write_product_pf (fn_2EBB5); else
 *      calls show_demo_expired_error (fn_2ECCD) or returns 0.
 *   5. If pf_info->single_user (+0xA) != 0 and pf_info->network_ok (+0xC)
 *      == 0, calls fn_2ED17(pf_info) or returns 0.
 *   6. Returns 1.
 *
 * The lifted body continues past its retf into the following two routines
 * (0x2E89F and 0x2E8CC), which nothing in this body reaches. That dead
 * tail is kept only in the commented lifted copy.
 *
 * The name verify_product_license is inferred from behavior. fn_2E79A is
 * a one-line shim.
 *
 * src/recomp/fn_2E79A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PRODUCT_ID_LO      0x6
#define ARG_PRODUCT_ID_HI      0x8
#define ARG_EXIT_ON_ERROR      0xA
#define ARG_PF_OFF             0xC
#define ARG_PF_SEG             0xE

#define DGROUP_PRODUCT_PF_PATH 0xCD10

#define PF_OFF_PRODUCT_ID_LO   0x0
#define PF_OFF_PRODUCT_ID_HI   0x2
#define PF_OFF_CHECK_NAME      0x4
#define PF_OFF_IS_DEMO         0x6
#define PF_OFF_SINGLE_USER     0xA
#define PF_OFF_NETWORK_OK      0xC
#define PF_OFF_DEMO_USES       0xE
#define PF_OFF_NAME_STR        0xBA

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2E79A(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2E79A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E79A_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E79A_000012:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2E79A_000038;  /* jne 0x0038 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EB23(cpu);                           /* call 0x0389 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2E79A_000048;  /* jne 0x0048 */
// L_fn_2E79A_000038:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2E79A_000043;   /* je 0x0043 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EC25(cpu);                           /* call 0x048B */
//     goto L_fn_2E79A_000048;                  /* jmp 0x0048 */
// L_fn_2E79A_000043:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E79A_000048:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp word es:[bx+0x4], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2E79A_000078;   /* je 0x0078 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xBA)); /* add ax, 0xBA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2E79A_000078;  /* jne 0x0078 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2E79A_000073;   /* je 0x0073 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EC83(cpu);                           /* call 0x04E9 */
//     goto L_fn_2E79A_000078;                  /* jmp 0x0078 */
// L_fn_2E79A_000073:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E79A_000078:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
//     if (cc_e(cpu)) goto L_fn_2E79A_0000A4;   /* je 0x00A4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
//     if (cc_ne(cpu)) goto L_fn_2E79A_000094;  /* jne 0x0094 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp dx, word ss:[bp+0x6] */
//     if (cc_e(cpu)) goto L_fn_2E79A_0000A4;   /* je 0x00A4 */
// L_fn_2E79A_000094:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2E79A_00009F;   /* je 0x009F */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EC83(cpu);                           /* call 0x04E9 */
//     goto L_fn_2E79A_0000A4;                  /* jmp 0x00A4 */
// L_fn_2E79A_00009F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E79A_0000A4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2E79A_0000D7;   /* je 0x00D7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2E79A_0000C7;   /* je 0x00C7 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EBB5(cpu);                           /* call 0x041B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_2E79A_0000D7;                  /* jmp 0x00D7 */
// L_fn_2E79A_0000C7:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2E79A_0000D2;   /* je 0x00D2 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2ECCD(cpu);                           /* call 0x0533 */
//     goto L_fn_2E79A_0000D7;                  /* jmp 0x00D7 */
// L_fn_2E79A_0000D2:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E79A_0000D7:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2E79A_0000FF;   /* je 0x00FF */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x0); /* cmp word es:[bx+0xC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2E79A_0000FF;  /* jne 0x00FF */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2E79A_0000FA;   /* je 0x00FA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->bx);                    /* push bx */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2ED17(cpu);                           /* call 0x057D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_2E79A_0000FF;                  /* jmp 0x00FF */
// L_fn_2E79A_0000FA:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E79A_0000FF:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E79A_000111;   /* ja 0x0111 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E79A_000111:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EA04(cpu);                           /* call 0x026A */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2E79A_00012E;   /* je 0x012E */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EA5D(cpu);                           /* call 0x02C3 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2E79A_00012A;   /* je 0x012A */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2E927(cpu);                           /* call 0x018D */
// L_fn_2E79A_00012A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2E79A_00012E:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E79A_00013F;   /* ja 0x013F */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E79A_00013F:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EA04(cpu);                           /* call 0x026A */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2E79A_00018B;   /* je 0x018B */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2E79A_00018B;  /* jne 0x018B */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_l(cpu)) goto L_fn_2E79A_00018B;   /* jl 0x018B */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD60);            /* mov ax, 0xCD60 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01BEC(cpu);                           /* call 0000:1BEC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2E79A_00018B:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static inline void return_zero(CPU *cpu)
{
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void verify_product_license(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2E79A");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, ARG_EXIT_ON_ERROR);
    stack_check(cpu, SEG_2E79);

    /* 1. Check product.pf exists and read it into pf_info. */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_PRODUCT_PF_PATH;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E79, fn_033BB);
    pop_args(cpu, 0x6);

    int pf_loaded = 0;
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (cc_e(cpu)) {
        push16(cpu, bp16(cpu, ARG_PF_SEG));
        push16(cpu, bp16(cpu, ARG_PF_OFF));
        far_call(cpu, SEG_2E79, fn_2EB23); /* read_product_pf */
        pop_args(cpu, 0x4);
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
        if (!cc_e(cpu))
            pf_loaded = 1;
    }
    if (!pf_loaded) {
        cpu->si = logic16(cpu, cpu->si | cpu->si);
        if (cc_e(cpu)) {
            return_zero(cpu);
            return;
        }
        far_call(cpu, SEG_2E79, fn_2EC25); /* show_disk_damaged_error */
    }

    /* 2. If name check is enabled, require non-empty string at pf_info+0xBA. */
    cpu->bx = bp16(cpu, ARG_PF_OFF);
    cpu->es = bp16(cpu, ARG_PF_SEG);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_CHECK_NAME)), 0x0);
    if (!cc_e(cpu)) {
        cpu->ax = bp16(cpu, ARG_PF_OFF);
        cpu->ax = flags_add16(cpu, cpu->ax, PF_OFF_NAME_STR);
        push16(cpu, bp16(cpu, ARG_PF_SEG));
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_2E79, fn_05EE3); /* far_strlen_or_zero */
        pop_args(cpu, 0x4);
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
        if (cc_e(cpu)) {
            cpu->si = logic16(cpu, cpu->si | cpu->si);
            if (cc_e(cpu)) {
                return_zero(cpu);
                return;
            }
            far_call(cpu, SEG_2E79, fn_2EC83); /* show_bad_duplication_error */
        }
    }

    /* 3. If a non-zero expected product ID was given, verify it matches. */
    cpu->ax = bp16(cpu, ARG_PRODUCT_ID_LO);
    cpu->ax = logic16(cpu, cpu->ax | bp16(cpu, ARG_PRODUCT_ID_HI));
    if (!cc_e(cpu)) {
        cpu->bx = bp16(cpu, ARG_PF_OFF);
        cpu->es = bp16(cpu, ARG_PF_SEG);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_PRODUCT_ID_HI));
        cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_PRODUCT_ID_LO));
        int id_ok = 0;
        flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_PRODUCT_ID_HI));
        if (cc_e(cpu)) {
            flags_cmp16(cpu, cpu->dx, bp16(cpu, ARG_PRODUCT_ID_LO));
            if (cc_e(cpu))
                id_ok = 1;
        }
        if (!id_ok) {
            cpu->si = logic16(cpu, cpu->si | cpu->si);
            if (cc_e(cpu)) {
                return_zero(cpu);
                return;
            }
            far_call(cpu, SEG_2E79, fn_2EC83); /* show_bad_duplication_error */
        }
    }

    /* 4. Demo copy: decrement remaining uses and save, or report expired. */
    cpu->bx = bp16(cpu, ARG_PF_OFF);
    cpu->es = bp16(cpu, ARG_PF_SEG);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_IS_DEMO)), 0x0);
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_DEMO_USES)), 0x0);
        if (!cc_e(cpu)) {
            uint16_t uses = dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_DEMO_USES)));
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_DEMO_USES), uses);
            push16(cpu, bp16(cpu, ARG_PF_SEG));
            push16(cpu, cpu->bx);
            far_call(cpu, SEG_2E79, fn_2EBB5); /* write_product_pf */
            pop_args(cpu, 0x4);
        } else {
            cpu->si = logic16(cpu, cpu->si | cpu->si);
            if (cc_e(cpu)) {
                return_zero(cpu);
                return;
            }
            far_call(cpu, SEG_2E79, fn_2ECCD); /* show_demo_expired_error */
        }
    }

    /* 5. Single-user network check: fail if network_ok is 0. */
    cpu->bx = bp16(cpu, ARG_PF_OFF);
    cpu->es = bp16(cpu, ARG_PF_SEG);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_SINGLE_USER)), 0x0);
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_NETWORK_OK)), 0x0);
        if (cc_e(cpu)) {
            cpu->si = logic16(cpu, cpu->si | cpu->si);
            if (cc_e(cpu)) {
                return_zero(cpu);
                return;
            }
            push16(cpu, bp16(cpu, ARG_PF_SEG));
            push16(cpu, cpu->bx);
            far_call(cpu, SEG_2E79, fn_2ED17);
            pop_args(cpu, 0x4);
        }
    }

    cpu->ax = 0x1;
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_2E79A(CPU *cpu) { verify_product_license(cpu); }

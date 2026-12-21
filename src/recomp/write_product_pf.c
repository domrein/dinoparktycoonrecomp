/*
 * write_product_pf.c - cleaned body of fn_2EBB5 (linear 0x2EBB5).
 *
 * Far (retf), entry 2E79:0425; also reached by near calls that push CS and
 * 0xFFFF. One far pointer argument:
 *   ss:[bp+6..8] pf_info (source buffer of 0x15E bytes)
 * BP and SI saved; no locals. Stack check.
 *
 * Persists an updated product.pf record (e.g. after decrementing demo uses
 * in verify_product_license):
 *   - If pf_info->writable (+0x8) == 0, returns 0.
 *   - Opens ds:0xCD10 with mode 0x8004 (fn_050BF); returns 0 if handle is -1.
 *   - Writes 0x15E bytes from pf_info (fn_068C1), closes handle (fn_034A5),
 *     and returns 1 if all 0x15E bytes were written or 0 otherwise.
 *
 * The lifted body continues past its retf into the three following error
 * routines (0x2EC25, 0x2EC83, 0x2ECCD), which nothing in this body reaches.
 * That dead tail is kept only in the commented lifted copy.
 *
 * The name write_product_pf is inferred from behavior. fn_2EBB5 is a
 * one-line shim.
 *
 * src/recomp/fn_2EBB5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PF_OFF             0x6
#define ARG_PF_SEG             0x8

#define DGROUP_PRODUCT_PF_PATH 0xCD10

#define OPEN_FLAGS_WRITE_PF    0x8004
#define PF_RECORD_SIZE         0x015E
#define PF_OFF_WRITABLE        0x8

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EBB5(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2EBB5");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EBB5_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EBB5_00000F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2EBB5_00001E;  /* jne 0x001E */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EBB5_00001E:;
//     cpu->ax = (uint16_t)(0x8004);            /* mov ax, 0x8004 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_2EBB5_00003B;  /* jne 0x003B */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EBB5_00003B:;
//     cpu->ax = (uint16_t)(0x15E);             /* mov ax, 0x15E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_068C1(cpu);                           /* call 0000:68C1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, cpu->ax, 0x15E);        /* cmp ax, 0x15E */
//     if (cc_e(cpu)) goto L_fn_2EBB5_000061;   /* je 0x0061 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EBB5_000061:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EBB5_00007B;   /* ja 0x007B */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EBB5_00007B:;
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02378(cpu);                           /* call 0000:2378 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7164);            /* mov ax, 0x7164 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x715E);            /* mov ax, 0x715E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x718C);            /* mov ax, 0x718C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7160);            /* mov ax, 0x7160 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x719F);            /* mov ax, 0x719F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x715F);            /* mov ax, 0x715F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x71CD);            /* mov ax, 0x71CD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x71C7);            /* mov ax, 0x71C7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EDA3(cpu);                           /* call 0x01EE */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EBB5_0000D9;   /* ja 0x00D9 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EBB5_0000D9:;
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02378(cpu);                           /* call 0000:2378 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x71DE);            /* mov ax, 0x71DE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x720E);            /* mov ax, 0x720E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7241);            /* mov ax, 0x7241 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x726A);            /* mov ax, 0x726A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EDA3(cpu);                           /* call 0x01EE */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EBB5_000123;   /* ja 0x0123 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EBB5_000123:;
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02378(cpu);                           /* call 0000:2378 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x7284);            /* mov ax, 0x7284 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x72AE);            /* mov ax, 0x72AE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x72BC);            /* mov ax, 0x72BC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x72D9);            /* mov ax, 0x72D9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0527D(cpu);                           /* call 0000:527D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2EDA3(cpu);                           /* call 0x01EE */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void write_product_pf(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EBB5");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_2E79);

    /* Abort if record is marked non-writable. */
    cpu->bx = bp16(cpu, ARG_PF_OFF);
    cpu->es = bp16(cpu, ARG_PF_SEG);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_WRITABLE)), 0x0);
    if (cc_e(cpu)) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        cpu->si = pop16(cpu);
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }

    /* Open product.pf for writing. */
    cpu->ax = OPEN_FLAGS_WRITE_PF;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_PRODUCT_PF_PATH;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E79, fn_050BF);
    pop_args(cpu, 0x6);

    cpu->si = cpu->ax;
    flags_cmp16(cpu, cpu->ax, 0xFFFF);
    if (cc_e(cpu)) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        cpu->si = pop16(cpu);
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }

    /* Write 0x15E bytes and close handle. */
    cpu->ax = PF_RECORD_SIZE;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_PF_SEG));
    push16(cpu, bp16(cpu, ARG_PF_OFF));
    push16(cpu, cpu->si);
    far_call(cpu, SEG_2E79, fn_068C1);
    pop_args(cpu, 0x8);

    flags_cmp16(cpu, cpu->ax, PF_RECORD_SIZE);
    if (!cc_e(cpu)) {
        push16(cpu, cpu->si);
        far_call(cpu, SEG_2E79, fn_034A5);
        pop_args(cpu, 0x2);

        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        cpu->si = pop16(cpu);
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }

    push16(cpu, cpu->si);
    far_call(cpu, SEG_2E79, fn_034A5);
    pop_args(cpu, 0x2);

    cpu->ax = 0x1;
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_2EBB5(CPU *cpu) { write_product_pf(cpu); }

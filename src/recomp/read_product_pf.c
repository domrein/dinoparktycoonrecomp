/*
 * read_product_pf.c - cleaned body of fn_2EB23 (linear 0x2EB23).
 *
 * Far (retf), entry 2E79:0393; also reached by near calls that push CS and
 * 0xFFFF. One far pointer argument:
 *   ss:[bp+6..8] pf_info (destination buffer of 0x15E bytes)
 * BP and SI saved; no locals. Stack check.
 *
 * Opens the product.pf file at ds:0xCD10 (mode 0x8001, perm 0), reads its
 * 4-byte DOS file timestamp into ds:0xCD60 (fn_016D2), and reads 0x15E
 * bytes into pf_info (fn_05789). Closes the handle (fn_034A5); returns 0
 * if open failed or fewer than 0x15E bytes were read.
 * If pf_info->single_user (+0xA) is nonzero, sets pf_info->network_ok
 * (+0xC) to acquire_network_use_stamp() (fn_2E89F); otherwise sets it to 1.
 * Returns 1 on success.
 *
 * The name read_product_pf is inferred from behavior. fn_2EB23 is a
 * one-line shim.
 *
 * src/recomp/fn_2EB23_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PF_OFF             0x6
#define ARG_PF_SEG             0x8

#define DGROUP_PRODUCT_PF_PATH 0xCD10
#define DGROUP_NET_STAMP_BUF   0xCD60

#define OPEN_FLAGS_READ_PF     0x8001
#define PF_RECORD_SIZE         0x015E
#define PF_OFF_SINGLE_USER     0xA
#define PF_OFF_NETWORK_OK      0xC

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EB23(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2EB23");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EB23_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EB23_00000F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8001);            /* mov ax, 0x8001 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_2EB23_00002F;  /* jne 0x002F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EB23_00002F:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD60);            /* mov ax, 0xCD60 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_016D2(cpu);                           /* call 0000:16D2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0x15E);             /* mov ax, 0x15E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05789(cpu);                           /* call 0000:5789 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, cpu->ax, 0x15E);        /* cmp ax, 0x15E */
//     if (cc_e(cpu)) goto L_fn_2EB23_000063;   /* je 0x0063 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EB23_000063:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2EB23_000083;   /* je 0x0083 */
//     push16(cpu, SEG_2E79);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2E89F(cpu);                           /* call 0xFD7C */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xC], ax */
//     goto L_fn_2EB23_00008C;                  /* jmp 0x008C */
// L_fn_2EB23_000083:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x1)); /* mov word es:[bx+0xC], 0x1 */
// L_fn_2EB23_00008C:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void read_product_pf(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EB23");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_2E79);

    /* Open product.pf for reading. */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = OPEN_FLAGS_READ_PF;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_PRODUCT_PF_PATH;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E79, fn_050BF);
    pop_args(cpu, 0x8);

    cpu->si = cpu->ax;
    flags_cmp16(cpu, cpu->ax, 0xFFFF);
    if (cc_e(cpu)) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        cpu->si = pop16(cpu);
        cpu->bp = pop16(cpu);
        far_return(cpu);
        return;
    }

    /* Read 4-byte file timestamp into ds:0xCD60 and 0x15E-byte record. */
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_NET_STAMP_BUF;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->si);
    far_call(cpu, SEG_2E79, fn_016D2);
    pop_args(cpu, 0x6);

    cpu->ax = PF_RECORD_SIZE;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_PF_SEG));
    push16(cpu, bp16(cpu, ARG_PF_OFF));
    push16(cpu, cpu->si);
    far_call(cpu, SEG_2E79, fn_05789);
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

    /* Populate network_ok field (+0xC) based on single_user flag (+0xA). */
    cpu->bx = bp16(cpu, ARG_PF_OFF);
    cpu->es = bp16(cpu, ARG_PF_SEG);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_SINGLE_USER)), 0x0);
    if (!cc_e(cpu)) {
        far_call(cpu, SEG_2E79, fn_2E89F); /* acquire_network_use_stamp */
        cpu->bx = bp16(cpu, ARG_PF_OFF);
        cpu->es = bp16(cpu, ARG_PF_SEG);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_NETWORK_OK), cpu->ax);
    } else {
        cpu->bx = bp16(cpu, ARG_PF_OFF);
        cpu->es = bp16(cpu, ARG_PF_SEG);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_OFF_NETWORK_OK), 0x1);
    }

    cpu->ax = 0x1;
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_2EB23(CPU *cpu) { read_product_pf(cpu); }

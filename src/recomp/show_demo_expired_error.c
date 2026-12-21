/*
 * show_demo_expired_error.c - cleaned body of fn_2ECCD (linear 0x2ECCD).
 *
 * Far (retf), entry 2E79:053D; also reached by near calls that push CS and
 * 0xFFFF. No arguments, no BP frame. Stack check.
 *
 * Called from verify_product_license (fn_2E79A) when a MECC demo copy has
 * 0 remaining uses. Clears the text screen (fn_02378), prints the four-line
 * "This is a MECC Demo product whose ... has run out..." message via
 * fn_0527D, and exits via press_any_key_and_exit (fn_2EDA3).
 *
 * The name show_demo_expired_error is inferred from behavior. fn_2ECCD is
 * a one-line shim.
 *
 * src/recomp/fn_2ECCD_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define STR_DEMO_EXPIRED_1     0x7284  /* "This is a MECC Demo product whos..." */
#define STR_DEMO_EXPIRED_2     0x72AE  /* "has run out." */
#define STR_DEMO_EXPIRED_3     0x72BC  /* "Please call MECC to obtain" */
#define STR_DEMO_EXPIRED_4     0x72D9  /* "a legal copy." */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2ECCD(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2ECCD");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2ECCD_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2ECCD_00000B:;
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
//     fn_2EDA3(cpu);                           /* call 0x00D6 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static inline void print_line(CPU *cpu, uint16_t str)
{
    push16(cpu, cpu->ds);
    cpu->ax = str;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E79, fn_0527D);
    pop_args(cpu, 0x4);
}

void show_demo_expired_error(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2ECCD");
    stack_check(cpu, SEG_2E79);

    far_call(cpu, SEG_2E79, fn_02378);
    print_line(cpu, STR_DEMO_EXPIRED_1);
    print_line(cpu, STR_DEMO_EXPIRED_2);
    print_line(cpu, STR_DEMO_EXPIRED_3);
    print_line(cpu, STR_DEMO_EXPIRED_4);
    far_call(cpu, SEG_2E79, fn_2EDA3); /* press_any_key_and_exit */
    far_return(cpu);
}

void fn_2ECCD(CPU *cpu) { show_demo_expired_error(cpu); }

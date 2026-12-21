/*
 * show_bad_duplication_error.c - cleaned body of fn_2EC83 (linear 0x2EC83).
 *
 * Far (retf), entry 2E79:04F3; also reached by near calls that push CS and
 * 0xFFFF. No arguments, no BP frame. Stack check.
 *
 * Called from verify_product_license (fn_2E79A) when product.pf fails its
 * name or product-ID check. Clears the text screen (fn_02378), prints the
 * four-line "This is a MECC Membership product ... has not been properly
 * duplicated..." message via fn_0527D, and exits via press_any_key_and_exit
 * (fn_2EDA3).
 *
 * The name show_bad_duplication_error is inferred from behavior. fn_2EC83
 * is a one-line shim.
 *
 * src/recomp/fn_2EC83_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define STR_BAD_DUP_1          0x71DE  /* "This is a MECC Membership produc..." */
#define STR_BAD_DUP_2          0x720E  /* "has not been properly duplicated..." */
#define STR_BAD_DUP_3          0x7241  /* "Please use the MECC duplication p..." */
#define STR_BAD_DUP_4          0x726A  /* "to make working copies." */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EC83(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2EC83");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EC83_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EC83_00000B:;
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
//     fn_2EDA3(cpu);                           /* call 0x0120 */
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

void show_bad_duplication_error(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EC83");
    stack_check(cpu, SEG_2E79);

    far_call(cpu, SEG_2E79, fn_02378);
    print_line(cpu, STR_BAD_DUP_1);
    print_line(cpu, STR_BAD_DUP_2);
    print_line(cpu, STR_BAD_DUP_3);
    print_line(cpu, STR_BAD_DUP_4);
    far_call(cpu, SEG_2E79, fn_2EDA3); /* press_any_key_and_exit */
    far_return(cpu);
}

void fn_2EC83(CPU *cpu) { show_bad_duplication_error(cpu); }

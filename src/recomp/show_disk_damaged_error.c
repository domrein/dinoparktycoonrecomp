/*
 * show_disk_damaged_error.c - cleaned body of fn_2EC25 (linear 0x2EC25).
 *
 * Far (retf), entry 2E79:0495; also reached by near calls that push CS and
 * 0xFFFF. No arguments, no BP frame. Stack check.
 *
 * Called from verify_product_license (fn_2E79A) when product.pf is missing
 * or unreadable. Clears the text screen (fn_02378), prints the four-line
 * "This disk appears to be damaged or files are missing..." message via
 * fn_0527D, and exits via press_any_key_and_exit (fn_2EDA3).
 *
 * The name show_disk_damaged_error is inferred from behavior. fn_2EC25 is
 * a one-line shim.
 *
 * src/recomp/fn_2EC25_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define STR_FMT_LINE1          0x715E
#define STR_FMT_LINE2          0x7160
#define STR_FMT_LINE3          0x715F
#define STR_FMT_LINE4          0x71C7
#define STR_DISK_DAMAGED_1     0x7164  /* "This disk appears to be damaged o..." */
#define STR_DISK_DAMAGED_2     0x718C  /* "files are missing." */
#define STR_DISK_DAMAGED_3     0x719F  /* "Please check your disk, use your..." */
#define STR_DISK_DAMAGED_4     0x71CD  /* "or contact MECC." */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EC25(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2EC25");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EC25_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EC25_00000B:;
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
//     fn_2EDA3(cpu);                           /* call 0x017E */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static inline void print_fmt_str(CPU *cpu, uint16_t fmt, uint16_t str)
{
    push16(cpu, cpu->ds);
    cpu->ax = str;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = fmt;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2E79, fn_0527D);
    pop_args(cpu, 0x8);
}

void show_disk_damaged_error(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EC25");
    stack_check(cpu, SEG_2E79);

    far_call(cpu, SEG_2E79, fn_02378);
    print_fmt_str(cpu, STR_FMT_LINE1, STR_DISK_DAMAGED_1);
    print_fmt_str(cpu, STR_FMT_LINE2, STR_DISK_DAMAGED_2);
    print_fmt_str(cpu, STR_FMT_LINE3, STR_DISK_DAMAGED_3);
    print_fmt_str(cpu, STR_FMT_LINE4, STR_DISK_DAMAGED_4);
    far_call(cpu, SEG_2E79, fn_2EDA3); /* press_any_key_and_exit */
    far_return(cpu);
}

void fn_2EC25(CPU *cpu) { show_disk_damaged_error(cpu); }

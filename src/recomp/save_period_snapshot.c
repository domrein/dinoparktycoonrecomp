/*
 * save_period_snapshot.c - cleaned body of fn_1D0A0 (linear 0x1D0A0).
 *
 * Far, entry SEG_1D0A, no arguments. 15 far call sites in 13 callers
 * (recomp_007.c, recomp_011.c, recomp_012.c, recomp_014.c); none reads a
 * register or flag after the call (each continues with its own loads), and
 * it is also in the dispatch table, so the test compares everything.
 *
 * Unless ds:[0x3C5E] == 5 it copies a set of DGROUP values into a second
 * set:
 *   dword ds:[0x5C3A] -> ds:[0xBAD4]   (0xBAD4 is the long cash total in
 *                                       GLOBALS.md)
 *   word  ds:[0x6FAE] -> ds:[0xBA96]
 *   then four block copies through fn_04FB8 (dst far, src far, length;
 *   the caller drops the 10 argument bytes):
 *     ds:0x6F88 -> ds:0xB9F6, 0x0C bytes
 *     ds:0x6F94 -> ds:0xB9E4, 0x12 bytes
 *     ds:0x4384 -> ds:0xB91C, 0xC8 bytes
 *     ds:0x6FA6 -> ds:0xB914, 0x08 bytes
 *
 * Widescreen: the survey flagged the 0xC8 (200) here. It is the byte
 * length of the third block copy, not a screen height. Unchanged.
 *
 * Stack check: cmp ds:[0x3DE4], sp / ja over a far call to fn_031FF,
 * kept as a call.
 *
 * src/recomp/fn_1D0A0_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF and fn_04FB8 stubbed and recorded.
 *
 * The name save_period_snapshot is inferred from behavior (it copies live
 * values into a parallel set). fn_1D0A0 is a one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1D0A0(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D0A0");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D0A0_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D0A0_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
//     if (cc_e(cpu)) goto L_fn_1D0A0_00007E;   /* je 0x007E */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov ax, word ds:[0x6FAE] */
//     mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1D0A0_00007E:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* fn_04FB8(dst far, src far, length), both in DS; caller pops 10 bytes. */
static void copy_block(CPU *cpu, uint16_t dst, uint16_t src, uint16_t len)
{
    cpu->ax = len;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = src;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = dst;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_1D0A);
    push16(cpu, 0xFFFF);
    fn_04FB8(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xA);
}

void save_period_snapshot(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("save_period_snapshot");

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_1D0A);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 5);
    if (!zf(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, 0x5C3C);
        cpu->dx = mem_read16(cpu, cpu->ds, 0x5C3A);
        mem_write16(cpu, cpu->ds, 0xBAD6, cpu->ax);
        mem_write16(cpu, cpu->ds, 0xBAD4, cpu->dx);
        cpu->ax = mem_read16(cpu, cpu->ds, 0x6FAE);
        mem_write16(cpu, cpu->ds, 0xBA96, cpu->ax);

        copy_block(cpu, 0xB9F6, 0x6F88, 0x0C);
        copy_block(cpu, 0xB9E4, 0x6F94, 0x12);
        copy_block(cpu, 0xB91C, 0x4384, 0xC8);   /* 200 bytes, not a screen height */
        copy_block(cpu, 0xB914, 0x6FA6, 0x08);
    }

    retf_no_cs(cpu);
}

void fn_1D0A0(CPU *cpu) { save_period_snapshot(cpu); }

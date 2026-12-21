/*
 * read_key_extended.c - cleaned body of fn_138F1 (linear 0x138F1).
 *
 * Far, entry 10AE:2E11; reached by near calls that push CS and 0xFFFF.
 * No arguments. SI saved. Stack check.
 *
 * Reads one key with fn_027A6 (getch: INT 21h AH=07, or a pushed-back
 * character):
 *   - SI = fn_027A6();
 *   - if SI == 0 (extended key prefix), SI = fn_027A6() + 0xFF, so the
 *     scan code is returned as 0xFF + scan;
 *   - returns AX = SI.
 * Callers: fn_13916 (waits for a key while blinking a cursor line) and
 * text_edit (0x139AC, drains pending keys).
 *
 * The name read_key_extended is inferred from behavior. fn_138F1 is a
 * one-line shim.
 *
 * src/recomp/fn_138F1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_138F1(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_138F1");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_138F1_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_138F1_00000C:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_027A6(cpu);                           /* call 0000:27A6 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_138F1_000021;  /* jne 0x0021 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_027A6(cpu);                           /* call 0000:27A6 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF)); /* add ax, 0xFF */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_138F1_000021:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void read_key_extended(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_138F1");
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_10AE);

    /* SI = getch() */
    far_call(cpu, SEG_10AE, fn_027A6);        /* call 0000:27A6 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) {                         /* jne 0x0021 */
        /* Extended key: second byte is the scan code; return 0xFF + scan */
        far_call(cpu, SEG_10AE, fn_027A6);    /* call 0000:27A6 */
        cpu->ax = flags_add16(cpu, cpu->ax, 0xFF); /* add ax, 0xFF */
        cpu->si = (uint16_t)(cpu->ax);       /* mov si, ax */
    }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    far_return(cpu);                         /* retf */
}

void fn_138F1(CPU *cpu) { read_key_extended(cpu); }

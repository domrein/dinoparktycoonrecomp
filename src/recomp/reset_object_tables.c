/*
 * reset_object_tables.c - cleaned body of fn_0BB0B (linear 0x0BB0B).
 *
 * Far, entry 0B29:087B. No arguments, no frame. Called when a screen is
 * entered (setup_critter_screen, enter_picture_view, ...).
 *
 * Clears the object and icon lists:
 *   - word ds:[0x3C54] = 0 (object count, 16-byte records at ds:0x95FD);
 *   - word ds:[0x3C56] = 0 (icon count, 10-byte records at ds:0x9139);
 *   - word ds:[0x95F3] = 0xFFFF (first icon of the bottom bar: none).
 *
 * The name reset_object_tables is inferred from behavior. fn_0BB0B is a
 * one-line shim.
 *
 * src/recomp/fn_0BB0B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define OBJ_COUNT      0x3C54   /* word: objects in the table ds:0x95FD */
#define ICON_COUNT     0x3C56   /* word: icons in the table ds:0x9139 */
#define ICON_BAR_FIRST 0x95F3   /* word: first bottom-bar icon, 0xFFFF none */

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BB0B(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BB0B");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BB0B_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BB0B_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(0x0)); /* mov word ds:[0x3C54], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(0x0)); /* mov word ds:[0x3C56], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(0xFFFF)); /* mov word ds:[0x95F3], 0xFFFF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void reset_object_tables(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BB0B");
    stack_check(cpu, SEG_0B29);

    /* Clear the object list, the icon list and the bottom-bar icon */
    mem_write16(cpu, cpu->ds, OBJ_COUNT, (uint16_t)(0x0)); /* mov word ds:[0x3C54], 0x0 */
    mem_write16(cpu, cpu->ds, ICON_COUNT, (uint16_t)(0x0)); /* mov word ds:[0x3C56], 0x0 */
    mem_write16(cpu, cpu->ds, ICON_BAR_FIRST, (uint16_t)(0xFFFF)); /* mov word ds:[0x95F3], 0xFFFF */
    far_return(cpu);                         /* retf */
}

void fn_0BB0B(CPU *cpu) { reset_object_tables(cpu); }

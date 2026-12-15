/*
 * ems_free_handle.c - cleaned body of fn_2FA52 (linear 0x2FA52).
 *
 * Near, SEG_2EE1:0x0C42. Four instructions: load the EMS handle from
 * ds:[DG_EMS_HANDLE], set AH to 0x45 (deallocate pages), INT 67h, near
 * ret. AL is left as it arrived. The interrupt's register results are
 * the function's results; this body does not read them.
 *
 * The name ems_free_handle is inferred from behavior. fn_2FA52 is a
 * one-line shim.
 *
 * fn_2FA1A stores that handle after INT 67h AH=0x43 (allocate). fn_2FB1A
 * loads it again before AH=0x44 (map a page). No direct caller. The
 * dispatch entry is 0x2FA52.
 *
 * src/recomp/fn_2FA52_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2FA52(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FA52");
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7467)); /* mov dx, word ds:[0x7467] */
//     cpu->ah = (uint8_t)(0x45);               /* mov ah, 0x45 */
//     int_handler(cpu, 0x67);                  /* int 0x67 */
//     cpu->sp += 2; return;                    /* ret */
// }

/* EMS function 0x45: deallocate the handle in DX. AH is set with a byte
 * move, so AL survives into the interrupt. The near ret drops the return
 * word and leaves IP where the caller planted it. */
void ems_free_handle(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("ems_free_handle");
    cpu->dx = mem_read16(cpu, cpu->ds, DG_EMS_HANDLE);
    cpu->ah = 0x45;
    int_handler(cpu, 0x67);
    cpu->sp += 2;
}

void fn_2FA52(CPU *cpu) { ems_free_handle(cpu); }

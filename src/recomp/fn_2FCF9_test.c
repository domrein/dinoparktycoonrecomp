/*
 * Fidelity test for free_xms_block (fn_2FCF9).
 * Near. No register arguments. Calls the XMS driver far ds:[0x749C] with AH=0Ah
 * and DX = ds:[0x7498]; the far call is recorded by dispatch_far with the target
 * and SP. The stack is at 8000:F000. Full CPU (including flags and carry), full
 * memory image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void free_xms_block(CPU *cpu);

static void fn_2FCF9_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FCF9");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov dx, word ds:[0x7498] */
    cpu->ah = (uint8_t)(0xA);                /* mov ah, 0xA */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FCF90001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        (void)i;
        fid_poke16(c.ds, 0x7498, fid_rand16());
        fid_poke16(c.ds, 0x749C, fid_rand16());
        fid_poke16(c.ds, 0x749E, fid_rand16());
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FCF9_lifted, free_xms_block, &c);
    }
    fid_done("fn_2FCF9");
    return 0;
}

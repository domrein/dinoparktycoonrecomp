/*
 * Fidelity test for probe_xms_driver (fn_2FE4B).
 * Near. No register arguments; BX and ES are saved and restored. INT 2Fh AX=4300h
 * checks for XMS; if AL = 80h, AX=4310h gets the driver entry stored in
 * ds:[0x749C]. Result in CF. The interrupts are recorded with their registers and
 * return random results, so both outcomes occur. The stack is at 8000:F000. Full
 * CPU (including flags and carry), full memory image and event logs compared
 * against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void probe_xms_driver(CPU *cpu);

static void fn_2FE4B_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FE4B");
    cpu->ax = (uint16_t)(0x4300);            /* mov ax, 0x4300 */
    int_handler(cpu, 0x2F);                  /* int 0x2F */
    flags_cmp8(cpu, cpu->al, 0x80);          /* cmp al, 0x80 */
    if (cc_ne(cpu)) goto L_fn_2FE4B_00001C;  /* jne 0x001C */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0x4310);            /* mov ax, 0x4310 */
    int_handler(cpu, 0x2F);                  /* int 0x2F */
    mem_write16(cpu, cpu->ds, 0x749C, (uint16_t)(cpu->bx)); /* mov word ds:[0x749C], bx */
    mem_write16(cpu, cpu->ds, 0x749E, (uint16_t)(cpu->es)); /* mov word ds:[0x749E], es */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->sp += 2; return;                    /* ret */
L_fn_2FE4B_00001C:;
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FE4B0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        (void)i;
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FE4B_lifted, probe_xms_driver, &c);
    }
    fid_done("fn_2FE4B");
    return 0;
}

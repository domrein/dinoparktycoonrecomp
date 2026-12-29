/*
 * Fidelity test for init_swap_file_loader (fn_2FB80).
 * Near. Register arguments: DX = budget, BX = loader descriptor. Result CF = 0.
 * Writes ds:[bx+0xC] and ds:[bx+0xA]. BX is kept inside DS so the writes stay
 * in the data segment. The stack is at 8000:F000. Full CPU (including flags and
 * carry), full memory image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void init_swap_file_loader(CPU *cpu);

static void fn_2FB80_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB80");
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0xC], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0xA], ax */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FB800001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.bx = (uint16_t)(0x7400 + (fid_rand() % 0x100));
        switch (i % 5) { case 0: c.dx = 0; break; case 1: c.dx = 0xFFFF; break; case 2: c.dx = 0x8000; break; default: break; }
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FB80_lifted, init_swap_file_loader, &c);
    }
    fid_done("fn_2FB80");
    return 0;
}

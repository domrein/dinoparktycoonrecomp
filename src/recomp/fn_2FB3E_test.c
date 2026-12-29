/*
 * Fidelity test for probe_ems_driver (fn_2FB3E).
 * Near. No register arguments; BX is saved and restored. Result in CF.
 * The INT 21h and INT 67h calls are recorded by int_handler with AX, BX,
 * CX, DX and DS. Results are scripted per case: the outcome class i % 9
 * picks which DOS/EMS call fails (open, get info, not a device, output
 * status, not ready, close, EMS error) or lets all succeed, so every exit
 * is reached; other results are random. The stack is at 8000:F000.
 * Full CPU (including flags and carry), full memory image and event logs
 * compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define int_handler fid_default_int_handler
#include "test/harness.h"
#undef int_handler

void probe_ems_driver(CPU *cpu);

static int mode;
static int ncalls;

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void int_handler(CPU *cpu, int vec)
{
    uint32_t r;
    uint16_t fn = cpu->ax;
    fid_rec(cpu, 'I', (uint32_t)vec, cpu->ax);
    fid_rec(cpu, 'i', cpu->bx | ((uint32_t)cpu->cx << 16), cpu->dx | ((uint32_t)cpu->ds << 16));
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->bx = (uint16_t)(r >> 16);
    r = fid_input();
    cpu->cx = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~FLAG_CF) | ((r & 0x100) ? FLAG_CF : 0));
    if (mode == 8) {
        /* all succeed */
        cpu->flags &= ~FLAG_CF;
        if (vec == 0x21 && fn == 0x4400) cpu->dx |= 0x80;
        if (vec == 0x21 && fn == 0x4407) cpu->al |= 1;
        if (vec == 0x67) cpu->ah = 0;
    } else if (mode != 0) {
        cpu->flags &= ~FLAG_CF;
        if (vec == 0x21 && fn == 0x4400) cpu->dx |= 0x80;
        if (vec == 0x21 && fn == 0x4407) cpu->al |= 1;
        if (vec == 0x67) cpu->ah = 0;
        if (mode == 1 && fn == 0x3D00) cpu->flags |= FLAG_CF;
        if (mode == 2 && fn == 0x4400) cpu->flags |= FLAG_CF;
        if (mode == 3 && fn == 0x4400) cpu->dx &= ~0x80;
        if (mode == 4 && fn == 0x4407) cpu->flags |= FLAG_CF;
        if (mode == 5 && fn == 0x4407) cpu->al = 0;
        if (mode == 6 && cpu->ah == 0x3E && ncalls == 4) cpu->flags |= FLAG_CF;
        if (mode == 7 && vec == 0x67) cpu->ah = 0x80;
    }
    ncalls++;
}

static void fn_2FB3E_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB3E");
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->dx = (uint16_t)(0x745C);            /* mov dx, 0x745C */
    cpu->ax = (uint16_t)(0x3D00);            /* mov ax, 0x3D00 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_2FB3E_00003F;   /* jb 0x003F */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(0x4400);            /* mov ax, 0x4400 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_2FB3E_00003B;   /* jb 0x003B */
    { uint16_t _r = cpu->dx & 0x80; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0x80 */
    if (cc_e(cpu)) goto L_fn_2FB3E_00003B;   /* je 0x003B */
    cpu->ax = (uint16_t)(0x4407);            /* mov ax, 0x4407 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_2FB3E_00003B;   /* jb 0x003B */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_2FB3E_00003B;   /* je 0x003B */
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_2FB3E_00003B;   /* jb 0x003B */
    cpu->ah = (uint8_t)(0x41);               /* mov ah, 0x41 */
    int_handler(cpu, 0x67);                  /* int 0x67 */
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_ne(cpu)) goto L_fn_2FB3E_00003F;  /* jne 0x003F */
    mem_write16(cpu, cpu->ds, 0x7469, (uint16_t)(cpu->bx)); /* mov word ds:[0x7469], bx */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
L_fn_2FB3E_00003B:;
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
L_fn_2FB3E_00003F:;
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FB3E0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        mode = i % 9;
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        ncalls = 0;
        fid_run(fn_2FB3E_lifted, probe_ems_driver, &c);
    }
    fid_done("fn_2FB3E");
    return 0;
}

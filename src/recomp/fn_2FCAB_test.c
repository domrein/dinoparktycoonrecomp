/*
 * Fidelity test for misaligned_init_xms_loader (fn_2FCAB).
 * Near, but the lifted entry 0x2FCAB is one byte before the real entry 0x2FCAC
 * (the XMS loader descriptor's init slot holds 0x0E9C): the padding byte 00 and
 * the real push si / push di decode as add ss:[bp+0x57], dl. Register arguments
 * of the real routine: BX = loader descriptor, AX = minimum, DX = budget.
 * Calls the XMS driver far ds:[0x749C] (AH=08h query, AH=09h allocate), recorded
 * by dispatch_far, which scripts AX and DX. The stack is at 8000:F000. Full CPU
 * (including flags and carry), full memory image and event logs compared against
 * a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define dispatch_far fid_default_dispatch_far
#include "test/harness.h"
#undef dispatch_far
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

/* The XMS driver, called far through ds:[0x749C]: recorded with the target
 * and SP, the far frame (CS, 0xFFFF) popped as its retf would, AX and DX
 * scripted. */
void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    uint32_t r;
    fid_rec(cpu, 'F', seg, off);
    fid_rec(cpu, 'a', cpu->ax, cpu->dx | ((uint32_t)cpu->si << 16));
    (void)pop16(cpu);
    (void)pop16(cpu);
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    /* AH=09h allocate: AX = 0 means failure; force it on some calls. */
    if ((r & 0x30000) == 0 && (fid_case % 3) == 0)
        cpu->ax = 0;
}
void misaligned_init_xms_loader(CPU *cpu);

static void fn_2FCAB_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FCAB");
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57)), cpu->dl))); /* add byte ss:[bp+0x57], dl */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ah = (uint8_t)(0x8);                /* mov ah, 0x8 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_b(cpu)) goto L_fn_2FCAB_000048;   /* jb 0x0048 */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_b(cpu)) goto L_fn_2FCAB_00001F;   /* jb 0x001F */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
L_fn_2FCAB_00001F:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xC], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xA], ax */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ah = (uint8_t)(0x9);                /* mov ah, 0x9 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_e(cpu)) goto L_fn_2FCAB_000048;   /* je 0x0048 */
    mem_write16(cpu, cpu->ds, 0x7498, (uint16_t)(cpu->dx)); /* mov word ds:[0x7498], dx */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    goto L_fn_2FCAB_000049;                  /* jmp 0x0049 */
    /* nop */                                /* nop */
L_fn_2FCAB_000048:;
    cpu->flags |= FLAG_CF;                   /* stc */
L_fn_2FCAB_000049:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FCAB0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.bx = 0x7486;
        switch (i % 6) {
        case 0: c.ax = 0; break;
        case 1: c.ax = 1; break;
        case 2: c.dx = 0; break;
        case 3: c.ax = 0xFFFF; break;
        default: break;
        }
        fid_poke16(c.ds, 0x749C, fid_rand16());
        fid_poke16(c.ds, 0x749E, fid_rand16());
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FCAB_lifted, misaligned_init_xms_loader, &c);
    }
    fid_done("fn_2FCAB");
    return 0;
}

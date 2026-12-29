/*
 * Fidelity test for misaligned_init_extmem_loader (fn_2FE69).
 * Near, but the lifted entry 0x2FE69 is one byte before the real entry 0x2FE6A
 * (the extended-memory loader descriptor's init slot holds 0x105A): the padding
 * byte 00 and the real push si / push di decode as add ss:[bp+0x57], dl.
 * Register arguments of the real routine: BX = loader descriptor, AX = minimum,
 * DX = budget. INT 15h (AH=88h size, AH=87h move) and INT 21h (AX=3515h get
 * vector, AX=2515h set vector) are recorded with their registers. The stack is
 * at 8000:F000. Full CPU (including flags and carry), full memory image and
 * event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define int_handler fid_default_int_handler
#include "test/harness.h"
#undef int_handler
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static int mode;


/* INT 15h / INT 21h recorded with their registers. AX=8800h (INT 15h
 * AH=88h) returns a scripted extended-memory size so that the compare
 * against the minimum (DI) and the budget (DX) takes every branch; other
 * interrupts return random registers. */
void int_handler(CPU *cpu, int vec)
{
    uint32_t r;
    uint8_t ah = cpu->ah;
    fid_rec(cpu, 'I', (uint32_t)vec, cpu->ax);
    fid_rec(cpu, 'i', cpu->bx | ((uint32_t)cpu->cx << 16), cpu->dx | ((uint32_t)cpu->ds << 16));
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->bx = (uint16_t)(r >> 16);
    r = fid_input();
    cpu->cx = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~FLAG_CF) | ((r & 0x100) ? FLAG_CF : 0));
    if (vec == 0x15 && ah == 0x88) {
        switch (mode) {
        case 0: cpu->ax = 0; break;
        case 1: cpu->ax = 0x0100; break;
        case 2: cpu->ax = 0x7FFF; break;
        case 3: cpu->ax = 0xFFFF; break;
        default: break;
        }
    }
}
void misaligned_init_extmem_loader(CPU *cpu);

static void fn_2FE69_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FE69");
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57)), cpu->dl))); /* add byte ss:[bp+0x57], dl */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x74E2), 0x0); /* cmp word ds:[0x74E2], 0x0 */
    if (cc_e(cpu)) goto L_fn_2FE69_000019;   /* je 0x0019 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x400)); /* add ax, 0x400 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x74E0))); /* sub ax, word ds:[0x74E0] */
L_fn_2FE69_000019:;
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_ae(cpu)) goto L_fn_2FE69_000024;  /* jae 0x0024 */
    goto L_fn_2FE69_0000DE;                  /* jmp 0x00DE */
L_fn_2FE69_000024:;
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_b(cpu)) goto L_fn_2FE69_00002A;   /* jb 0x002A */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
L_fn_2FE69_00002A:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xC], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xA], ax */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74E4, (uint16_t)(cpu->ax)); /* mov word ds:[0x74E4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x74E2), 0x0); /* cmp word ds:[0x74E2], 0x0 */
    if (cc_e(cpu)) goto L_fn_2FE69_0000AA;   /* je 0x00AA */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E0)); /* mov cx, word ds:[0x74E0] */
    mem_write16(cpu, cpu->ds, 0x7516, (uint16_t)(cpu->cx)); /* mov word ds:[0x7516], cx */
    mem_write16(cpu, cpu->ds, 0x74E0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74E0), cpu->ax))); /* add word ds:[0x74E0], ax */
    cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E2)); /* mov cx, word ds:[0x74E2] */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->di = (uint16_t)(0x2C);              /* mov di, 0x2C */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->di), cpu->ax))); /* add word es:[di], ax */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint8_t)(flags_adc(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2)), cpu->dl, 8))); /* adc byte es:[di+0x2], dl */
    push16(cpu, cpu->si);                    /* push si */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x10), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x10], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x18), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x18], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1A), (uint16_t)(0x0)); /* mov word ds:[si+0x1A], 0x0 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1C), (uint8_t)(0x10)); /* mov byte ds:[si+0x1C], 0x10 */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x14), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x14], bl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x74C2)); /* add ax, 0x74C2 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x12), (uint16_t)(cpu->ax)); /* mov word ds:[si+0x12], ax */
    cpu->cx = (uint16_t)(0x10);              /* mov cx, 0x10 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    goto L_fn_2FE69_0000DF;                  /* jmp 0x00DF */
    /* nop */                                /* nop */
L_fn_2FE69_0000AA:;
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    mem_write16(cpu, SEG_2EE1, 0x114F, (uint16_t)(cpu->ax)); /* mov word cs:[0x114F], ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x400)); /* add ax, 0x400 */
    mem_write16(cpu, cpu->ds, 0x7516, (uint16_t)(cpu->ax)); /* mov word ds:[0x7516], ax */
    cpu->ax = (uint16_t)(0x3515);            /* mov ax, 0x3515 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, SEG_2EE1, 0x1151, (uint16_t)(cpu->bx)); /* mov word cs:[0x1151], bx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, SEG_2EE1, 0x1153, (uint16_t)(cpu->ax)); /* mov word cs:[0x1153], ax */
    cpu->dx = (uint16_t)(0x1155);            /* mov dx, 0x1155 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SEG_2EE1);          /* mov ax, cs */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x2515);            /* mov ax, 0x2515 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    goto L_fn_2FE69_0000DF;                  /* jmp 0x00DF */
    /* nop */                                /* nop */
L_fn_2FE69_0000DE:;
    cpu->flags |= FLAG_CF;                   /* stc */
L_fn_2FE69_0000DF:;
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7516)); /* mov ax, word ds:[0x7516] */
    cpu->cx = (uint16_t)(0x400);             /* mov cx, 0x400 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul cx */
    mem_write8(cpu, cpu->ds, 0x7516, (uint8_t)(cpu->ah)); /* mov byte ds:[0x7516], ah */
    mem_write8(cpu, cpu->ds, 0x7517, (uint8_t)(cpu->dl)); /* mov byte ds:[0x7517], dl */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FE690001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.bx = 0x74B2;
        mode = i % 5;
        fid_poke16(c.ds, 0x74E2, (i % 2) ? (uint16_t)(0x5000 + (fid_rand() % 0x1000)) : 0);
        fid_poke16(c.ds, 0x74E0, (i % 3) ? (uint16_t)(0x400 + (fid_rand() % 0x100)) : fid_rand16());
        fid_poke16(c.ds, 0x7516, fid_rand16());
        if (i % 7 == 0) c.ax = 0;
        if (i % 7 == 1) c.dx = 0x7FFF;
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FE69_lifted, misaligned_init_extmem_loader, &c);
    }
    fid_done("fn_2FE69");
    return 0;
}

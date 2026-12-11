#include "recomp_all.h"

void fn_2FB3E(CPU *cpu)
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

void fn_2FB80(CPU *cpu)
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

void fn_2FB90(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB90");
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7482)); /* mov bx, word ds:[0x7482] */
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FB9B(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB9B");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(cpu->dx)); /* mov word ds:[0x7484], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2FB9B_000014:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9C0(cpu);                           /* call 0xFE25 */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2FB9B_000029;   /* je 0x0029 */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    goto L_fn_2FB9B_00002B;                  /* jmp 0x002B */
    /* nop */                                /* nop */
L_fn_2FB9B_000029:;
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
L_fn_2FB9B_00002B:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x7484)); /* cmp cx, word ds:[0x7484] */
    if (cc_b(cpu)) goto L_fn_2FB9B_000038;   /* jb 0x0038 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7484)); /* mov cx, word ds:[0x7484] */
L_fn_2FB9B_000038:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2FC6C(cpu);                           /* call 0x00D1 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7484), cpu->cx))); /* sub word ds:[0x7484], cx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FB9B_000014;  /* jne 0x0014 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FC0D(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FC0D");
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(cpu->dx)); /* mov word ds:[0x7484], dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->si);                    /* push si */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, cpu->es);                    /* push es */
L_fn_2FC0D_00000F:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x7484)); /* cmp cx, word ds:[0x7484] */
    if (cc_b(cpu)) goto L_fn_2FC0D_00001C;   /* jb 0x001C */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7484)); /* mov cx, word ds:[0x7484] */
L_fn_2FC0D_00001C:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2FC6C(cpu);                           /* call 0x005F */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ah = (uint8_t)(0x3F);               /* mov ah, 0x3F */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7484), cpu->cx))); /* sub word ds:[0x7484], cx */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(0xFFFF)); /* mov word es:[si], 0xFFFF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->flags = pop16(cpu);                 /* popf */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FC0D_00000F;  /* jne 0x000F */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FC6C(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FC6C");
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7482)); /* mov bx, word ds:[0x7482] */
    cpu->ax = (uint16_t)(0x4200);            /* mov ax, 0x4200 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FC9C(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FC9C");
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x747E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x747E + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x747E] */
    cpu->ax = (uint16_t)(0x3D02);            /* mov ax, 0x3D02 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    mem_write16(cpu, cpu->ds, 0x7482, (uint16_t)(cpu->ax)); /* mov word ds:[0x7482], ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FCAB(CPU *cpu)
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

void fn_2FCF9(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FCF9");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov dx, word ds:[0x7498] */
    cpu->ah = (uint8_t)(0xA);                /* mov ah, 0xA */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FD04(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FD04");
    mem_write16(cpu, cpu->ds, 0x74A2, (uint16_t)(0x0)); /* mov word ds:[0x74A2], 0x0 */
    mem_write16(cpu, cpu->ds, 0x74A4, (uint16_t)(0x0)); /* mov word ds:[0x74A4], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov ax, word ds:[0x7498] */
    mem_write16(cpu, cpu->ds, 0x74AA, (uint16_t)(cpu->ax)); /* mov word ds:[0x74AA], ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(cpu->dx)); /* mov word ds:[0x74B0], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ds, 0x74A8, (uint16_t)(cpu->ax)); /* mov word ds:[0x74A8], ax */
    mem_write16(cpu, cpu->ds, 0x74A6, (uint16_t)(0x0)); /* mov word ds:[0x74A6], 0x0 */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2FD04_00002D:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9C0(cpu);                           /* call 0xFCBC */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2FD04_000040;   /* je 0x0040 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
    goto L_fn_2FD04_000042;                  /* jmp 0x0042 */
    /* nop */                                /* nop */
L_fn_2FD04_000040:;
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
L_fn_2FD04_000042:;
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74AC, (uint16_t)(cpu->dx)); /* mov word ds:[0x74AC], dx */
    mem_write16(cpu, cpu->ds, 0x74AE, (uint16_t)(cpu->cx)); /* mov word ds:[0x74AE], cx */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x74B0)); /* cmp cx, word ds:[0x74B0] */
    if (cc_b(cpu)) goto L_fn_2FD04_00007A;   /* jb 0x007A */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74B0)); /* mov cx, word ds:[0x74B0] */
L_fn_2FD04_00007A:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74A0, (uint16_t)(cpu->cx)); /* mov word ds:[0x74A0], cx */
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    cpu->si = (uint16_t)(0x74A0);            /* mov si, 0x74A0 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, 0x74A8, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74A8), cpu->cx))); /* add word ds:[0x74A8], cx */
    mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x74B0), cpu->cx))); /* sub word ds:[0x74B0], cx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FD04_00002D;  /* jne 0x002D */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FDAF(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FDAF");
    mem_write16(cpu, cpu->ds, 0x74A2, (uint16_t)(0x0)); /* mov word ds:[0x74A2], 0x0 */
    mem_write16(cpu, cpu->ds, 0x74AA, (uint16_t)(0x0)); /* mov word ds:[0x74AA], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov ax, word ds:[0x7498] */
    mem_write16(cpu, cpu->ds, 0x74A4, (uint16_t)(cpu->ax)); /* mov word ds:[0x74A4], ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(cpu->dx)); /* mov word ds:[0x74B0], dx */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    mem_write16(cpu, cpu->ds, 0x74AE, (uint16_t)(cpu->ax)); /* mov word ds:[0x74AE], ax */
    mem_write16(cpu, cpu->ds, 0x74AC, (uint16_t)(0x0)); /* mov word ds:[0x74AC], 0x0 */
L_fn_2FDAF_000028:;
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74A6, (uint16_t)(cpu->dx)); /* mov word ds:[0x74A6], dx */
    mem_write16(cpu, cpu->ds, 0x74A8, (uint16_t)(cpu->cx)); /* mov word ds:[0x74A8], cx */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x74B0)); /* cmp cx, word ds:[0x74B0] */
    if (cc_b(cpu)) goto L_fn_2FDAF_000060;   /* jb 0x0060 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74B0)); /* mov cx, word ds:[0x74B0] */
L_fn_2FDAF_000060:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74A0, (uint16_t)(cpu->cx)); /* mov word ds:[0x74A0], cx */
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    cpu->si = (uint16_t)(0x74A0);            /* mov si, 0x74A0 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, 0x74AE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74AE), cpu->cx))); /* add word ds:[0x74AE], cx */
    mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x74B0), cpu->cx))); /* sub word ds:[0x74B0], cx */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFF)); /* mov word es:[di], 0xFFFF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->flags = pop16(cpu);                 /* popf */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FDAF_000028;  /* jne 0x0028 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FE4B(CPU *cpu)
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

void fn_2FE69(CPU *cpu)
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

void fn_2FF5F(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FF5F");
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    flags_cmp8(cpu, cpu->ah, 0x88);          /* cmp ah, 0x88 */
    if (cc_e(cpu)) goto L_fn_2FF5F_000012;   /* je 0x0012 */
    cpu->flags = pop16(cpu);                 /* popf */
    { uint16_t _o=0x1151; uint16_t _s=SEG_2EE1; recomp_dispatch(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); return; } /* jmp far word cs:[0x1151] */
L_fn_2FF5F_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_2EE1, 0x114F)); /* mov ax, word cs:[0x114F] */
    /* iret - return from interrupt */       /* iret */
    return;
}

void fn_2FF76(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FF76");
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E4)); /* mov ax, word ds:[0x74E4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x74E2), 0x0); /* cmp word ds:[0x74E2], 0x0 */
    if (cc_e(cpu)) goto L_fn_2FF76_000063;   /* je 0x0063 */
    mem_write16(cpu, cpu->ds, 0x74E0, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x74E0), cpu->ax))); /* sub word ds:[0x74E0], ax */
    cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E2)); /* mov cx, word ds:[0x74E2] */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->di = (uint16_t)(0x2C);              /* mov di, 0x2C */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->di), cpu->ax))); /* sub word es:[di], ax */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2)), cpu->dl, 8))); /* sbb byte es:[di+0x2], dl */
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
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
L_fn_2FF76_000063:;
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, SEG_2EE1, 0x1151); uint16_t _s = mem_read16(cpu, SEG_2EE1, (uint16_t)(0x1151 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word cs:[0x1151] */
    cpu->ax = (uint16_t)(0x2515);            /* mov ax, 0x2515 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FFE7(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FFE7");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(cpu->dx)); /* mov word ds:[0x751D], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74F8, (uint16_t)(cpu->ax)); /* mov word ds:[0x74F8], ax */
    mem_write8(cpu, cpu->ds, 0x74FA, (uint8_t)(cpu->cl)); /* mov byte ds:[0x74FA], cl */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2FFE7_00002B:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9C0(cpu);                           /* call 0xF9D9 */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2FFE7_00003E;   /* je 0x003E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
    goto L_fn_2FFE7_000040;                  /* jmp 0x0040 */
    /* nop */                                /* nop */
L_fn_2FFE7_00003E:;
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
L_fn_2FFE7_000040:;
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->si = (uint16_t)(0x7500);            /* lea si, word ds:[0x7500] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_30100(cpu);                           /* call 0x0119 */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x751D)); /* cmp cx, word ds:[0x751D] */
    if (cc_b(cpu)) goto L_fn_2FFE7_000055;   /* jb 0x0055 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x751D)); /* mov cx, word ds:[0x751D] */
L_fn_2FFE7_000055:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74F6, (uint16_t)(cpu->cx)); /* mov word ds:[0x74F6], cx */
    mem_write16(cpu, cpu->ds, 0x74FE, (uint16_t)(cpu->cx)); /* mov word ds:[0x74FE], cx */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0x74F8, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74F8), cpu->cx))); /* add word ds:[0x74F8], cx */
    mem_write8(cpu, cpu->ds, 0x74FA, (uint8_t)(flags_adc(cpu, mem_read8(cpu, cpu->ds, 0x74FA), 0x0, 8))); /* adc byte ds:[0x74FA], 0x0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x751D), cpu->cx))); /* sub word ds:[0x751D], cx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FFE7_00002B;  /* jne 0x002B */
    cpu->sp += 2; return;                    /* ret */
}

void fn_3007A(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_3007A");
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(cpu->dx)); /* mov word ds:[0x751D], dx */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7500, (uint16_t)(cpu->ax)); /* mov word ds:[0x7500], ax */
    mem_write8(cpu, cpu->ds, 0x7502, (uint8_t)(cpu->cl)); /* mov byte ds:[0x7502], cl */
L_fn_3007A_000026:;
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->si = (uint16_t)(0x74F8);            /* lea si, word ds:[0x74F8] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_30100(cpu);                           /* call 0x0086 */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x751D)); /* cmp cx, word ds:[0x751D] */
    if (cc_b(cpu)) goto L_fn_3007A_00003B;   /* jb 0x003B */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x751D)); /* mov cx, word ds:[0x751D] */
L_fn_3007A_00003B:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74F6, (uint16_t)(cpu->cx)); /* mov word ds:[0x74F6], cx */
    mem_write16(cpu, cpu->ds, 0x74FE, (uint16_t)(cpu->cx)); /* mov word ds:[0x74FE], cx */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0x7500, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7500), cpu->cx))); /* add word ds:[0x7500], cx */
    mem_write8(cpu, cpu->ds, 0x7502, (uint8_t)(flags_adc(cpu, mem_read8(cpu, cpu->ds, 0x7502), 0x0, 8))); /* adc byte ds:[0x7502], 0x0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x751D), cpu->cx))); /* sub word ds:[0x751D], cx */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFF)); /* mov word es:[di], 0xFFFF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->flags = pop16(cpu);                 /* popf */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_3007A_000026;  /* jne 0x0026 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
}

void fn_30100(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_30100");
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, mem_read8(cpu, cpu->ds, 0x7516))); /* add ah, byte ds:[0x7516] */
    cpu->cl = (uint8_t)(flags_adc(cpu, cpu->cl, mem_read8(cpu, cpu->ds, 0x7517), 8)); /* adc cl, byte ds:[0x7517] */
    mem_write16(cpu, cpu->ds, cpu->si, (uint16_t)(cpu->ax)); /* mov word ds:[si], ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2), (uint8_t)(cpu->cl)); /* mov byte ds:[si+0x2], cl */
    cpu->sp += 2; return;                    /* ret */
}

void fn_30132(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_30132");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    flags_cmp8(cpu, cpu->ah, 0x88);          /* cmp ah, 0x88 */
    if (cc_e(cpu)) goto L_fn_30132_000011;   /* je 0x0011 */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_ne(cpu)) goto L_fn_30132_000014;  /* jne 0x0014 */
L_fn_30132_000011:;
    goto L_fn_30132_0000BE;                  /* jmp 0x00BE */
L_fn_30132_000014:;
    cpu->ax = (uint16_t)(0x3519);            /* mov ax, 0x3519 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0x74E2, (uint16_t)(cpu->ax)); /* mov word ds:[0x74E2], ax */
    cpu->di = (uint16_t)(0x12);              /* mov di, 0x12 */
    cpu->si = (uint16_t)(0x7518);            /* mov si, 0x7518 */
    cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    if (cc_e(cpu)) goto L_fn_30132_000034;   /* je 0x0034 */
    mem_write16(cpu, cpu->ds, 0x74E2, (uint16_t)(0x0)); /* mov word ds:[0x74E2], 0x0 */
    goto L_fn_30132_0000B9;                  /* jmp 0x00B9 */
L_fn_30132_000034:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x10), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x10], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x18), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x18], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x12), (uint16_t)(0x0)); /* mov word ds:[si+0x12], 0x0 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x14), (uint8_t)(0x10)); /* mov byte ds:[si+0x14], 0x10 */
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
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1C), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x1C], bl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x74C2)); /* add ax, 0x74C2 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1A), (uint16_t)(cpu->ax)); /* mov word ds:[si+0x1A], ax */
    cpu->cx = (uint16_t)(0x10);              /* mov cx, 0x10 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    if (cc_b(cpu)) goto L_fn_30132_0000BE;   /* jb 0x00BE */
    cpu->di = (uint16_t)(0x74C5);            /* mov di, 0x74C5 */
    cpu->si = (uint16_t)(0x7518);            /* mov si, 0x7518 */
    cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    if (cc_ne(cpu)) goto L_fn_30132_0000BE;  /* jne 0x00BE */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E0)); /* mov ax, word ds:[0x74E0] */
    cpu->cx = (uint16_t)(0x400);             /* mov cx, 0x400 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E2)); /* mov cx, word ds:[0x74E2] */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->di = (uint16_t)(0x2C);              /* mov di, 0x2C */
    flags_cmp8(cpu, cpu->dl, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* cmp dl, byte es:[di+0x2] */
    if (cc_ne(cpu)) goto L_fn_30132_00009C;  /* jne 0x009C */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->di)); /* cmp ax, word es:[di] */
    if (cc_e(cpu)) goto L_fn_30132_0000B9;   /* je 0x00B9 */
L_fn_30132_00009C:;
    if (cc_l(cpu)) goto L_fn_30132_0000A8;   /* jl 0x00A8 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint8_t)(cpu->dl)); /* mov byte es:[di+0x2], dl */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->ax)); /* mov word es:[di], ax */
    goto L_fn_30132_0000B9;                  /* jmp 0x00B9 */
    /* nop */                                /* nop */
L_fn_30132_0000A8:;
    { uint8_t _r = cpu->dh ^ cpu->dh; flags_logic8(cpu, _r); cpu->dh = (uint8_t)(_r); } /* xor dh, dh */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dl, byte es:[di+0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov ax, word es:[di] */
    cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->cx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_2EE1; cpu->ip = 0x00B4; recomp_div0("div16"); } } /* div cx */
    mem_write16(cpu, cpu->ds, 0x74E0, (uint16_t)(cpu->ax)); /* mov word ds:[0x74E0], ax */
L_fn_30132_0000B9:;
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->sp += 2; return;                    /* ret */
L_fn_30132_0000BE:;
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->sp += 2; return;                    /* ret */
}

void fn_301F5(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_301F5");
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F)), cpu->al))); /* add byte ss:[bp+si+0x6F], al */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0x3027, 0x4); return; } /* tail-jcc 0x030274 */ /* jb 0x007F */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
    { uint8_t _r = mem_read8(cpu, cpu->fs, (uint16_t)(cpu->bp + cpu->di + 0x2B)) & cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->fs, (uint16_t)(cpu->bp + cpu->di + 0x2B), (uint8_t)(_r)); } /* and byte fs:[bp+di+0x2B], al */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)))); /* sub sp, word ds:[bx+si] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x4320)); /* sub ax, 0x4320 */
    port_out16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; /* outsw */
    if (cc_o(cpu)) { recomp_dispatch(cpu, 0x3028, 0xF); return; } /* tail-jcc 0x03028F */ /* jo 0x009A */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0x3028, 0x1); return; } /* tail-jcc 0x030281 */ /* jb 0x008C */
    push16(cpu, 0x2074);                     /* push 0x2074 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)) ^ cpu->di; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(_r)); } /* xor word ds:[bx+di], di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->si); /* cmp word ds:[bx+di], si */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F)) & cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F), (uint8_t)(_r)); } /* and byte ss:[bp+si+0x6F], al */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0x3029, 0x1); return; } /* tail-jcc 0x030291 */ /* jb 0x009C */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
    { uint8_t _r = mem_read8(cpu, cpu->fs, (uint16_t)(cpu->bx + cpu->di + 0x6E)) & cpu->cl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->fs, (uint16_t)(cpu->bx + cpu->di + 0x6E), (uint8_t)(_r)); } /* and byte fs:[bx+di+0x6E], cl */
    if (cc_e(cpu)) { recomp_dispatch(cpu, 0x3029, 0x9); return; } /* tail-jcc 0x030299 */ /* je 0x00A4 */
    mem_write8(cpu, SEG_2EE1, (uint16_t)(cpu->si + 0x69), (uint8_t)(flags_add8(cpu, mem_read8(cpu, SEG_2EE1, (uint16_t)(cpu->si + 0x69)), cpu->al))); /* add byte cs:[si+0x69], al */
    if (cc_be(cpu)) { recomp_dispatch(cpu, 0x3029, 0xC); return; } /* tail-jcc 0x03029C */ /* jbe 0x00A7 */
    recomp_dispatch(cpu, 0x3023, 0x3); return; /* fallthrough 0x030233 */
}

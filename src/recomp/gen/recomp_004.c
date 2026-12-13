#include "recomp_all.h"

void fn_0527D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0527D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x545D);            /* mov ax, 0x545D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7644);            /* mov ax, 0x7644 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xA)); /* lea ax, word ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DBD(cpu);                           /* call 0xCB40 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05298(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05298");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_052B4(cpu);                           /* call 0x001C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_052B4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_052B4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->ds, 0xCE2C, (uint8_t)(cpu->al)); /* mov byte ds:[0xCE2C], al */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xFFFF); /* cmp word es:[bx], 0xFFFF */
    if (cc_ge(cpu)) goto L_fn_052B4_000067;  /* jge 0x0067 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCE2C)); /* mov dl, byte ds:[0xCE2C] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write8(cpu, cpu->es, cpu->si, (uint8_t)(cpu->dl)); /* mov byte es:[si], dl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov es, word ss:[bp+0xA] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x8); /* test word es:[bx+0x2], 0x8 */
    if (cc_ne(cpu)) goto L_fn_052B4_000039;  /* jne 0x0039 */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_000039:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xCE2C), 0xA); /* cmp byte ds:[0xCE2C], 0xA */
    if (cc_e(cpu)) goto L_fn_052B4_00004A;   /* je 0x004A */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xCE2C), 0xD); /* cmp byte ds:[0xCE2C], 0xD */
    if (cc_e(cpu)) goto L_fn_052B4_00004A;   /* je 0x004A */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_00004A:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xED3B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_052B4_00005E;  /* jne 0x005E */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_00005E:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_052B4_000192;                  /* jmp 0x0192 */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_000067:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x90); /* test word es:[bx+0x2], 0x90 */
    if (cc_ne(cpu)) goto L_fn_052B4_00007A;  /* jne 0x007A */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x2); /* test word es:[bx+0x2], 0x2 */
    if (cc_ne(cpu)) goto L_fn_052B4_000084;  /* jne 0x0084 */
L_fn_052B4_00007A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x10; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x10 */
    RECOMP_TICK(cpu);
    goto L_fn_052B4_00005E;                  /* jmp 0x005E */
L_fn_052B4_000084:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x100; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x100 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_052B4_000103;   /* je 0x0103 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_052B4_0000A9;   /* je 0x00A9 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xED3B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_052B4_00005E;  /* jne 0x005E */
L_fn_052B4_0000A9:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCE2C)); /* mov dl, byte ds:[0xCE2C] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write8(cpu, cpu->es, cpu->si, (uint8_t)(cpu->dl)); /* mov byte es:[si], dl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov es, word ss:[bp+0xA] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x8); /* test word es:[bx+0x2], 0x8 */
    if (cc_ne(cpu)) goto L_fn_052B4_0000D8;  /* jne 0x00D8 */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_0000D8:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xCE2C), 0xA); /* cmp byte ds:[0xCE2C], 0xA */
    if (cc_e(cpu)) goto L_fn_052B4_0000E9;   /* je 0x00E9 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xCE2C), 0xD); /* cmp byte ds:[0xCE2C], 0xD */
    if (cc_e(cpu)) goto L_fn_052B4_0000E9;   /* je 0x00E9 */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_0000E9:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xED3B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_052B4_0000FD;  /* jne 0x00FD */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_0000FD:;
    RECOMP_TICK(cpu);
    goto L_fn_052B4_00005E;                  /* jmp 0x005E */
    goto L_fn_052B4_00018D;                  /* jmp 0x018D */
L_fn_052B4_000103:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x800); /* test word ds:[bx+0x77C2], 0x800 */
    if (cc_e(cpu)) goto L_fn_052B4_000132;   /* je 0x0132 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xC755 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_052B4_000132:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xCE2C), 0xA); /* cmp byte ds:[0xCE2C], 0xA */
    if (cc_ne(cpu)) goto L_fn_052B4_000160;  /* jne 0x0160 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x40); /* test word es:[bx+0x2], 0x40 */
    if (cc_ne(cpu)) goto L_fn_052B4_000160;  /* jne 0x0160 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B10);            /* mov ax, 0x7B10 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06885(cpu);                           /* call 0x15D1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_052B4_00017F;  /* jne 0x017F */
L_fn_052B4_000160:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCE2C);            /* mov ax, 0xCE2C */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06885(cpu);                           /* call 0x15D1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_052B4_00018D;   /* je 0x018D */
L_fn_052B4_00017F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x200); /* test word es:[bx+0x2], 0x200 */
    if (cc_ne(cpu)) goto L_fn_052B4_00018D;  /* jne 0x018D */
    RECOMP_TICK(cpu);
    goto L_fn_052B4_00007A;                  /* jmp 0x007A */
L_fn_052B4_00018D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCE2C)); /* mov al, byte ds:[0xCE2C] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
L_fn_052B4_000192:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05449(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05449");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7644);            /* mov ax, 0x7644 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_052B4(cpu);                           /* call 0xFE6B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0545D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0545D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x2], di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x8); /* test word es:[bx+0x2], 0x8 */
    if (cc_e(cpu)) goto L_fn_0545D_000047;   /* je 0x0047 */
    goto L_fn_0545D_00003D;                  /* jmp 0x003D */
L_fn_0545D_00001B:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_052B4(cpu);                           /* call 0xFE57 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_0545D_00003D;  /* jne 0x003D */
L_fn_0545D_000038:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0545D_0001FB;                  /* jmp 0x01FB */
L_fn_0545D_00003D:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0545D_00001B;  /* jne 0x001B */
    goto L_fn_0545D_0001F8;                  /* jmp 0x01F8 */
L_fn_0545D_000047:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x40); /* test word es:[bx+0x2], 0x40 */
    if (cc_ne(cpu)) goto L_fn_0545D_000055;  /* jne 0x0055 */
    goto L_fn_0545D_00017D;                  /* jmp 0x017D */
L_fn_0545D_000055:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0545D_00005F;  /* jne 0x005F */
    goto L_fn_0545D_00012A;                  /* jmp 0x012A */
L_fn_0545D_00005F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), cpu->di); /* cmp word es:[bx+0x6], di */
    if (cc_ae(cpu)) goto L_fn_0545D_0000CE;  /* jae 0x00CE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_0545D_00007A;   /* je 0x007A */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xEB92 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0545D_000038;  /* jne 0x0038 */
L_fn_0545D_00007A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x800); /* test word ds:[bx+0x77C2], 0x800 */
    if (cc_e(cpu)) goto L_fn_0545D_0000A9;   /* je 0x00A9 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xC5AC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0545D_0000A9:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06885(cpu);                           /* call 0x1428 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_ne(cpu)) goto L_fn_0545D_0000C8;  /* jne 0x00C8 */
    goto L_fn_0545D_0001F8;                  /* jmp 0x01F8 */
L_fn_0545D_0000C8:;
    RECOMP_TICK(cpu);
    goto L_fn_0545D_000038;                  /* jmp 0x0038 */
    goto L_fn_0545D_0001F8;                  /* jmp 0x01F8 */
L_fn_0545D_0000CE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    if (cc_l(cpu)) goto L_fn_0545D_0000FE;   /* jl 0x00FE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0545D_0000EA;  /* jne 0x00EA */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* sub ax, word es:[bx+0x6] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    goto L_fn_0545D_0000FE;                  /* jmp 0x00FE */
L_fn_0545D_0000EA:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xEB92 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0545D_0000FE;   /* je 0x00FE */
    RECOMP_TICK(cpu);
    goto L_fn_0545D_000038;                  /* jmp 0x0038 */
L_fn_0545D_0000FE:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* push word es:[bx+0xE] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* push word es:[bx+0xC] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04FB8(cpu);                           /* call 0xFB5B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), cpu->di))); /* add word es:[bx+0xC], di */
    goto L_fn_0545D_0001F8;                  /* jmp 0x01F8 */
L_fn_0545D_00012A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x800); /* test word ds:[bx+0x77C2], 0x800 */
    if (cc_e(cpu)) goto L_fn_0545D_000159;   /* je 0x0159 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xC5AC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0545D_000159:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06885(cpu);                           /* call 0x1428 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_ne(cpu)) goto L_fn_0545D_000178;  /* jne 0x0178 */
    goto L_fn_0545D_0001F8;                  /* jmp 0x01F8 */
L_fn_0545D_000178:;
    RECOMP_TICK(cpu);
    goto L_fn_0545D_000038;                  /* jmp 0x0038 */
    goto L_fn_0545D_0001F8;                  /* jmp 0x01F8 */
L_fn_0545D_00017D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_0545D_0001D9;   /* je 0x01D9 */
    goto L_fn_0545D_0001D0;                  /* jmp 0x01D0 */
L_fn_0545D_000189:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx] */
    if (cc_ge(cpu)) goto L_fn_0545D_0001B1;  /* jge 0x01B1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xA] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write8(cpu, cpu->es, cpu->si, (uint8_t)(cpu->dl)); /* mov byte es:[si], dl */
    cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    goto L_fn_0545D_0001C8;                  /* jmp 0x01C8 */
L_fn_0545D_0001B1:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05298(cpu);                           /* call 0xFE3B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
L_fn_0545D_0001C8:;
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_0545D_0001D0;  /* jne 0x01D0 */
    RECOMP_TICK(cpu);
    goto L_fn_0545D_000038;                  /* jmp 0x0038 */
L_fn_0545D_0001D0:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0545D_000189;  /* jne 0x0189 */
    goto L_fn_0545D_0001F8;                  /* jmp 0x01F8 */
L_fn_0545D_0001D9:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06734(cpu);                           /* call 0x12D7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_e(cpu)) goto L_fn_0545D_0001F8;   /* je 0x01F8 */
    RECOMP_TICK(cpu);
    goto L_fn_0545D_000038;                  /* jmp 0x0038 */
L_fn_0545D_0001F8:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
L_fn_0545D_0001FB:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
}

void fn_05660(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05660");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_05660_000010;  /* jne 0x0010 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_05660_000055;                  /* jmp 0x0055 */
L_fn_05660_000010:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x0883 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7644);            /* mov ax, 0x7644 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0545D(cpu);                           /* call 0xFDFD */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_e(cpu)) goto L_fn_05660_000037;   /* je 0x0037 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_05660_000055;                  /* jmp 0x0055 */
L_fn_05660_000037:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7644);            /* mov ax, 0x7644 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_052B4(cpu);                           /* call 0xFC54 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
    if (cc_e(cpu)) goto L_fn_05660_000052;   /* je 0x0052 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_05660_000055;                  /* jmp 0x0055 */
L_fn_05660_000052:;
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
L_fn_05660_000055:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_056B8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_056B8");
L_fn_056B8_000000:;
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp ax, word ds:[0x77C0] */
    if (cc_b(cpu)) goto L_fn_056B8_00001B;   /* jb 0x001B */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xC253 */
    goto L_fn_056B8_0000CB;                  /* jmp 0x00CB */
L_fn_056B8_00001B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_b(cpu)) goto L_fn_056B8_000031;   /* jb 0x0031 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x200); /* test word ds:[bx+0x77C2], 0x200 */
    if (cc_e(cpu)) goto L_fn_056B8_000036;   /* je 0x0036 */
L_fn_056B8_000031:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_056B8_0000CB;                  /* jmp 0x00CB */
L_fn_056B8_000036:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01B73(cpu);                           /* call 0xC4BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_b(cpu)) goto L_fn_056B8_000060;   /* jb 0x0060 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x4000); /* test word ds:[bx+0x77C2], 0x4000 */
    if (cc_ne(cpu)) goto L_fn_056B8_000065;  /* jne 0x0065 */
L_fn_056B8_000060:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    goto L_fn_056B8_0000CB;                  /* jmp 0x00CB */
L_fn_056B8_000065:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov cx, word ss:[bp+-0x2] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
L_fn_056B8_000070:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
    if (cc_e(cpu)) goto L_fn_056B8_0000A6;   /* je 0x00A6 */
    flags_cmp8(cpu, cpu->al, 0xD);           /* cmp al, 0xD */
    if (cc_e(cpu)) goto L_fn_056B8_00007F;   /* je 0x007F */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_056B8_000070; /* loop 0x0070 */
    goto L_fn_056B8_00009E;                  /* jmp 0x009E */
L_fn_056B8_00007F:;
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_056B8_000070; /* loop 0x0070 */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3)); /* lea ax, word ss:[bp+-0x3] */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01B73(cpu);                           /* call 0xC4BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
L_fn_056B8_00009E:;
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_ne(cpu)) goto L_fn_056B8_0000A4;  /* jne 0x00A4 */
    RECOMP_TICK(cpu);
    goto L_fn_056B8_000036;                  /* jmp 0x0036 */
L_fn_056B8_0000A4:;
    goto L_fn_056B8_0000C8;                  /* jmp 0x00C8 */
L_fn_056B8_0000A6:;
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->cx = (uint16_t)(flags_sub16(cpu, 0, cpu->cx)); /* neg cx */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xC351 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) | 0x200; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(_r)); } /* or word ds:[bx+0x77C2], 0x200 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
L_fn_056B8_0000C8:;
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->bx)); /* sub di, bx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->di); cpu->di = (uint16_t)(_t); } /* xchg ax, di */
L_fn_056B8_0000CB:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    RECOMP_TICK(cpu);
    goto L_fn_056B8_000000;                  /* jmp 0x0000 */
}

void fn_05789(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05789");
    fn_056B8(cpu); return; /* tail-jmp 0x0056B8 */ /* jmp 0xFF2F */
}

void fn_0578C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0578C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_046A1(cpu);                           /* call 0xEF15 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0578C_000024;  /* jne 0x0024 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0xFFEF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* and word es:[bx+0x2], 0xFFEF */
L_fn_0578C_000024:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_057B2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_057B2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov di, word ss:[bp+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov si, word ss:[bp+0x10] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
    if (cc_ne(cpu)) goto L_fn_057B2_000022;  /* jne 0x0022 */
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_g(cpu)) goto L_fn_057B2_000022;   /* jg 0x0022 */
    flags_cmp16(cpu, cpu->si, 0x7FFF);       /* cmp si, 0x7FFF */
    if (cc_be(cpu)) goto L_fn_057B2_000028;  /* jbe 0x0028 */
L_fn_057B2_000022:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_057B2_000119;                  /* jmp 0x0119 */
L_fn_057B2_000028:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B14), 0x0); /* cmp word ds:[0x7B14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_057B2_00003E;  /* jne 0x003E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x7644); /* cmp word ss:[bp+0x6], 0x7644 */
    if (cc_ne(cpu)) goto L_fn_057B2_00003E;  /* jne 0x003E */
    mem_write16(cpu, cpu->ds, 0x7B14, (uint16_t)(0x1)); /* mov word ds:[0x7B14], 0x1 */
    goto L_fn_057B2_000052;                  /* jmp 0x0052 */
L_fn_057B2_00003E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B12), 0x0); /* cmp word ds:[0x7B12], 0x0 */
    if (cc_ne(cpu)) goto L_fn_057B2_000052;  /* jne 0x0052 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x7630); /* cmp word ss:[bp+0x6], 0x7630 */
    if (cc_ne(cpu)) goto L_fn_057B2_000052;  /* jne 0x0052 */
    mem_write16(cpu, cpu->ds, 0x7B12, (uint16_t)(0x1)); /* mov word ds:[0x7B12], 0x1 */
L_fn_057B2_000052:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_057B2_000071;   /* je 0x0071 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_046A1(cpu);                           /* call 0xEEEF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_057B2_000071:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x4); /* test word es:[bx+0x2], 0x4 */
    if (cc_e(cpu)) goto L_fn_057B2_00008B;   /* je 0x008B */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_057B2_00008B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0xFFF3; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* and word es:[bx+0x2], 0xFFF3 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x0)); /* mov word es:[bx+0x6], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xC], dx */
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_e(cpu)) goto L_fn_057B2_000117;   /* je 0x0117 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_be(cpu)) goto L_fn_057B2_000117;  /* jbe 0x0117 */
    mem_write16(cpu, cpu->ds, 0x7626, (uint16_t)(0x0)); /* mov word ds:[0x7626], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7624, (uint16_t)(0x6901)); /* mov word ds:[0x7624], 0x6901 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_ne(cpu)) goto L_fn_057B2_0000F0;  /* jne 0x00F0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EFE1(cpu);                           /* call 2EE1:01D1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xC], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_057B2_0000E3;  /* jne 0x00E3 */
    RECOMP_TICK(cpu);
    goto L_fn_057B2_000022;                  /* jmp 0x0022 */
L_fn_057B2_0000E3:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x4; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x4 */
    goto L_fn_057B2_0000F0;                  /* jmp 0x00F0 */
    RECOMP_TICK(cpu);
    goto L_fn_057B2_000022;                  /* jmp 0x0022 */
L_fn_057B2_0000F0:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xC], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
    if (cc_ne(cpu)) goto L_fn_057B2_000117;  /* jne 0x0117 */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x8; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x8 */
L_fn_057B2_000117:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_057B2_000119:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_058CF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_058CF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov si, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_e(cpu)) goto L_fn_058CF_000054;   /* je 0x0054 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x0614 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_b(cpu)) goto L_fn_058CF_000040;   /* jb 0x0040 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05F9D(cpu);                           /* call 0x06CE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    goto L_fn_058CF_000054;                  /* jmp 0x0054 */
L_fn_058CF_000040:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0x05AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_058CF_000054:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
}

void fn_05928(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05928");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x2E); /* cmp byte es:[bx+-0x1], 0x2E */
    if (cc_ne(cpu)) goto L_fn_05928_000013;  /* jne 0x0013 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+0x4] */
L_fn_05928_000013:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->cx = (uint16_t)(0x4);               /* mov cx, 0x4 */
    cpu->bx = (uint16_t)(0x5978);            /* mov bx, 0x5978 */
L_fn_05928_000026:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_0000, cpu->bx)); /* mov ax, word cs:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_05928_000035;   /* je 0x0035 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_05928_000026; /* loop 0x0026 */
    goto L_fn_05928_000048;                  /* jmp 0x0048 */
L_fn_05928_000035:;
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x8)); /* jmp word cs:[bx+0x8] */
      switch (_t) {
        case 0x596B: goto L_fn_05928_000043;
        case 0x5961: goto L_fn_05928_000039;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
L_fn_05928_000039:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2)), 0x0); /* cmp byte es:[bx+-0x2], 0x0 */
    if (cc_ne(cpu)) goto L_fn_05928_000048;  /* jne 0x0048 */
L_fn_05928_000043:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_05928_00004A;                  /* jmp 0x004A */
L_fn_05928_000048:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_05928_00004A:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x6; return;                  /* ret 0x4 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    bcd_das(cpu);                            /* das */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->bh))); /* add byte ss:[bp+si], bh */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->bl))); /* add byte ds:[si], bl */
    { long long _r = (long long)(int16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x6B))) * (int16_t)(0x59); cpu->bx = (uint16_t)((uint16_t)_r); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((_r != (int16_t)_r) ? (FLAG_CF|FLAG_OF) : 0); } /* imul bx, 0x59 */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { long long _r = (long long)(int16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x55))) * (int16_t)(0xFF8B); cpu->bx = (uint16_t)((uint16_t)_r); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((_r != (int16_t)_r) ? (FLAG_CF|FLAG_OF) : 0); } /* imul bx, 0xFF8B */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x58)); /* sub sp, 0x58 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_e(cpu)) goto L_fn_05928_000079;   /* je 0x0079 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05928_000079:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x10] */
    if (cc_e(cpu)) goto L_fn_05928_000088;   /* je 0x0088 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05928_000088:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x14] */
    if (cc_e(cpu)) goto L_fn_05928_000097;   /* je 0x0097 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05928_000097:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x18] */
    if (cc_e(cpu)) goto L_fn_05928_0000A6;   /* je 0x00A6 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x16] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05928_0000A6:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x58)); /* lea ax, word ss:[bp+-0x58] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_05928_0000B4;                  /* jmp 0x00B4 */
L_fn_05928_0000B1:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
L_fn_05928_0000B4:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20); /* cmp byte es:[bx], 0x20 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_05928_0000B1;   /* je 0x00B1 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x05BB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->ax, 0x50);         /* cmp ax, 0x50 */
    if (cc_le(cpu)) goto L_fn_05928_0000D2;  /* jle 0x00D2 */
    cpu->si = (uint16_t)(0x50);              /* mov si, 0x50 */
L_fn_05928_0000D2:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05F9D(cpu);                           /* call 0x0675 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->si))); /* add word ss:[bp+-0x4], si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_05928_0000FD:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->cx = (uint16_t)(0x7);               /* mov cx, 0x7 */
    cpu->bx = (uint16_t)(0x5B62);            /* mov bx, 0x5B62 */
L_fn_05928_000110:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_0000, cpu->bx)); /* mov ax, word cs:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_e(cpu)) goto L_fn_05928_00011F;   /* je 0x011F */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_05928_000110; /* loop 0x0110 */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_00011F:;
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0xE)); /* jmp word cs:[bx+0xE] */
      switch (_t) {
        case 0x5A9A: goto L_fn_05928_000172;
        case 0x5B29: goto L_fn_05928_000201;
        case 0x5A4B: goto L_fn_05928_000123;
        case 0x5ACC: goto L_fn_05928_0001A4;
        case 0x5A8B: goto L_fn_05928_000163;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
L_fn_05928_000123:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_05928_00013A;  /* jne 0x013A */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)), 0x0); /* cmp byte es:[bx+0x1], 0x0 */
    if (cc_ne(cpu)) goto L_fn_05928_00013A;  /* jne 0x013A */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05928(cpu);                           /* call 0x0000 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_05928_00013A:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05928_0000FD;  /* jne 0x00FD */
    flags_logic16(cpu, cpu->di & 0x2);       /* test di, 0x2 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05928_0000FD;  /* jne 0x00FD */
    { uint16_t _r = cpu->di | 0x2; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* push word ss:[bp+0x18] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* push word ss:[bp+0x16] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFFA7 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_000163:;
    cpu->ax = (uint16_t)(cpu->ss);           /* mov ax, ss */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x56)); /* lea dx, word ss:[bp+-0x56] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05928_0000FD;  /* jne 0x00FD */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05928_0000FD;  /* jne 0x00FD */
L_fn_05928_000172:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_05928_0001A4;   /* je 0x01A4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_05928_000185;   /* je 0x0185 */
    { uint16_t _r = cpu->di | 0x8; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x8 */
L_fn_05928_000185:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x41);              /* mov ax, 0x41 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFFA7 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
    goto L_fn_05928_00020E;                  /* jmp 0x020E */
L_fn_05928_0001A4:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_05928_0001AB;   /* je 0x01AB */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_0001AB:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_05928_0001BB;   /* je 0x01BB */
    { uint16_t _r = cpu->di | 0x4; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x4 */
L_fn_05928_0001BB:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFFA7 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_05928_00020E;   /* je 0x020E */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3A); /* cmp byte es:[bx], 0x3A */
    if (cc_e(cpu)) goto L_fn_05928_0001EA;   /* je 0x01EA */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_0001EA:;
    cpu->ax = (uint16_t)(cpu->ss);           /* mov ax, ss */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x56)); /* lea dx, word ss:[bp+-0x56] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_05928_0001F7;   /* je 0x01F7 */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_0001F7:;
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
    if (cc_e(cpu)) goto L_fn_05928_0001FF;   /* je 0x01FF */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_0001FF:;
    goto L_fn_05928_00020E;                  /* jmp 0x020E */
L_fn_05928_000201:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_05928_000208;   /* je 0x0208 */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_000208:;
    { uint16_t _r = cpu->di | 0x1; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_05928_0000FD;                  /* jmp 0x00FD */
L_fn_05928_00020E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3A); /* cmp byte es:[bx], 0x3A */
    if (cc_ne(cpu)) goto L_fn_05928_000232;  /* jne 0x0232 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x57)), 0x0); /* cmp byte ss:[bp+-0x57], 0x0 */
    if (cc_e(cpu)) goto L_fn_05928_000220;   /* je 0x0220 */
    { uint16_t _r = cpu->di | 0x10; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x10 */
L_fn_05928_000220:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x57)); /* lea ax, word ss:[bp+-0x57] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFFA7 */
L_fn_05928_000232:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)))); /* sub al, byte ds:[bx+si] */
    mem_write8(cpu, SEG_0000, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, SEG_0000, cpu->bx), cpu->ch))); /* add byte cs:[bx], ch */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->bh))); /* add byte ss:[bp+si], bh */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bh))); /* add byte ds:[bx], bh */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->bl))); /* add byte ds:[si], bl */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    far_4B5B_295A(cpu);                      /* call 4B5B:295A */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    int_handler(cpu, 0x03);                  /* int 0x3 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x29))); /* mov bx, word ss:[bp+si+0x29] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    int_handler(cpu, 0x03);                  /* int 0x3 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    fn_05B7E(cpu); return;                   /* fallthrough 0x005B7E */
}

void fn_05988(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05988");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x58)); /* sub sp, 0x58 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_e(cpu)) goto L_fn_05988_000019;   /* je 0x0019 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05988_000019:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x10] */
    if (cc_e(cpu)) goto L_fn_05988_000028;   /* je 0x0028 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05988_000028:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x14] */
    if (cc_e(cpu)) goto L_fn_05988_000037;   /* je 0x0037 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05988_000037:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x18] */
    if (cc_e(cpu)) goto L_fn_05988_000046;   /* je 0x0046 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x16] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
L_fn_05988_000046:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x58)); /* lea ax, word ss:[bp+-0x58] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_05988_000054;                  /* jmp 0x0054 */
L_fn_05988_000051:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
L_fn_05988_000054:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20); /* cmp byte es:[bx], 0x20 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_05988_000051;   /* je 0x0051 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x055B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->ax, 0x50);         /* cmp ax, 0x50 */
    if (cc_le(cpu)) goto L_fn_05988_000072;  /* jle 0x0072 */
    cpu->si = (uint16_t)(0x50);              /* mov si, 0x50 */
L_fn_05988_000072:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05F9D(cpu);                           /* call 0x0615 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->si))); /* add word ss:[bp+-0x4], si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_05988_00009D:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->cx = (uint16_t)(0x7);               /* mov cx, 0x7 */
    cpu->bx = (uint16_t)(0x5B62);            /* mov bx, 0x5B62 */
L_fn_05988_0000B0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_0000, cpu->bx)); /* mov ax, word cs:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_e(cpu)) goto L_fn_05988_0000BF;   /* je 0x00BF */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_05988_0000B0; /* loop 0x00B0 */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_0000BF:;
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0xE)); /* jmp word cs:[bx+0xE] */
      switch (_t) {
        case 0x5A9A: goto L_fn_05988_000112;
        case 0x5B29: goto L_fn_05988_0001A1;
        case 0x5A4B: goto L_fn_05988_0000C3;
        case 0x5ACC: goto L_fn_05988_000144;
        case 0x5A8B: goto L_fn_05988_000103;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
L_fn_05988_0000C3:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_05988_0000DA;  /* jne 0x00DA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)), 0x0); /* cmp byte es:[bx+0x1], 0x0 */
    if (cc_ne(cpu)) goto L_fn_05988_0000DA;  /* jne 0x00DA */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05928(cpu);                           /* call 0xFFA0 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_05988_0000DA:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05988_00009D;  /* jne 0x009D */
    flags_logic16(cpu, cpu->di & 0x2);       /* test di, 0x2 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05988_00009D;  /* jne 0x009D */
    { uint16_t _r = cpu->di | 0x2; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* push word ss:[bp+0x18] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* push word ss:[bp+0x16] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFF47 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_000103:;
    cpu->ax = (uint16_t)(cpu->ss);           /* mov ax, ss */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x56)); /* lea dx, word ss:[bp+-0x56] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05988_00009D;  /* jne 0x009D */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05988_00009D;  /* jne 0x009D */
L_fn_05988_000112:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_05988_000144;   /* je 0x0144 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_05988_000125;   /* je 0x0125 */
    { uint16_t _r = cpu->di | 0x8; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x8 */
L_fn_05988_000125:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x41);              /* mov ax, 0x41 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFF47 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
    goto L_fn_05988_0001AE;                  /* jmp 0x01AE */
L_fn_05988_000144:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_05988_00014B;   /* je 0x014B */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_00014B:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_05988_00015B;   /* je 0x015B */
    { uint16_t _r = cpu->di | 0x4; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x4 */
L_fn_05988_00015B:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFF47 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_05988_0001AE;   /* je 0x01AE */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3A); /* cmp byte es:[bx], 0x3A */
    if (cc_e(cpu)) goto L_fn_05988_00018A;   /* je 0x018A */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_00018A:;
    cpu->ax = (uint16_t)(cpu->ss);           /* mov ax, ss */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x56)); /* lea dx, word ss:[bp+-0x56] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_05988_000197;   /* je 0x0197 */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_000197:;
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
    if (cc_e(cpu)) goto L_fn_05988_00019F;   /* je 0x019F */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_00019F:;
    goto L_fn_05988_0001AE;                  /* jmp 0x01AE */
L_fn_05988_0001A1:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_05988_0001A8;   /* je 0x01A8 */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_0001A8:;
    { uint16_t _r = cpu->di | 0x1; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_05988_00009D;                  /* jmp 0x009D */
L_fn_05988_0001AE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3A); /* cmp byte es:[bx], 0x3A */
    if (cc_ne(cpu)) goto L_fn_05988_0001D2;  /* jne 0x01D2 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x57)), 0x0); /* cmp byte ss:[bp+-0x57], 0x0 */
    if (cc_e(cpu)) goto L_fn_05988_0001C0;   /* je 0x01C0 */
    { uint16_t _r = cpu->di | 0x10; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0x10 */
L_fn_05988_0001C0:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x57)); /* lea ax, word ss:[bp+-0x57] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_058CF(cpu);                           /* call 0xFF47 */
L_fn_05988_0001D2:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)))); /* sub al, byte ds:[bx+si] */
    mem_write8(cpu, SEG_0000, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, SEG_0000, cpu->bx), cpu->ch))); /* add byte cs:[bx], ch */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->bh))); /* add byte ss:[bp+si], bh */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->bh))); /* add byte ds:[bx], bh */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->bl))); /* add byte ds:[si], bl */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    far_4B5B_295A(cpu);                      /* call 4B5B:295A */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    int_handler(cpu, 0x03);                  /* int 0x3 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x29))); /* mov bx, word ss:[bp+si+0x29] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    int_handler(cpu, 0x03);                  /* int 0x3 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    fn_05B7E(cpu); return;                   /* fallthrough 0x005B7E */
}

void fn_05B7E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05B7E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* push word ss:[bp+0x18] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* push word ss:[bp+0x16] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05988(cpu);                           /* call 0xFE0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05BA8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05BA8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04FB8(cpu);                           /* call 0xF410 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si))); /* add word es:[bx], si */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov es, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
}

void fn_05C0A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05C0A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    cpu->ax = (uint16_t)(0x5BA8);            /* mov ax, 0x5BA8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0x6)); /* lea ax, word ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DBD(cpu);                           /* call 0xC1B3 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05C2B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05C2B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x36)); /* sub sp, 0x36 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x36)); /* lea dx, word ss:[bp+-0x36] */
    cpu->ah = (uint8_t)(0x1A);               /* mov ah, 0x1A */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_05C2B_000026;   /* jb 0x0026 */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(0x16);              /* mov cx, 0x16 */
    cpu->ah = (uint8_t)(0x4E);               /* mov ah, 0x4E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_05C2B_000026;   /* jb 0x0026 */
    goto L_fn_05C2B_0000DF;                  /* jmp 0x00DF */
L_fn_05C2B_000026:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B16);            /* mov ax, 0x7B16 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05FCE(cpu);                           /* call 0x03A3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_05C2B_000043;  /* jne 0x0043 */
    goto L_fn_05C2B_0000D6;                  /* jmp 0x00D6 */
L_fn_05C2B_000043:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0481C(cpu);                           /* call 0xEBF1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_05C2B_000064;  /* jne 0x0064 */
    goto L_fn_05C2B_0000D6;                  /* jmp 0x00D6 */
L_fn_05C2B_000064:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3))); /* mov al, byte es:[bx+0x3] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_05C2B_0000B9;  /* jne 0x00B9 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x61); /* cmp word ss:[bp+-0x8], 0x61 */
    if (cc_l(cpu)) goto L_fn_05C2B_000095;   /* jl 0x0095 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x7A); /* cmp word ss:[bp+-0x8], 0x7A */
    if (cc_g(cpu)) goto L_fn_05C2B_000095;   /* jg 0x0095 */
    cpu->al = (uint8_t)(0x61);               /* mov al, 0x61 */
    goto L_fn_05C2B_000097;                  /* jmp 0x0097 */
L_fn_05C2B_000095:;
    cpu->al = (uint8_t)(0x41);               /* mov al, 0x41 */
L_fn_05C2B_000097:;
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dl, byte ss:[bp+-0x8] */
    cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x36], dl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(0x0)); /* mov word ss:[bp+-0x20], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(0x21)); /* mov word ss:[bp+-0x1E], 0x21 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1A], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1C], 0x0 */
    cpu->si = (uint16_t)(0x4140);            /* mov si, 0x4140 */
    goto L_fn_05C2B_000155;                  /* jmp 0x0155 */
L_fn_05C2B_0000B9:;
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+-0x6] */
    cpu->cx = (uint16_t)(0x16);              /* mov cx, 0x16 */
    cpu->ah = (uint8_t)(0x4E);               /* mov ah, 0x4E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->flags = pop16(cpu);                 /* popf */
    if (cc_ae(cpu)) goto L_fn_05C2B_0000DF;  /* jae 0x00DF */
L_fn_05C2B_0000D6:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xBCE0 */
    goto L_fn_05C2B_00019C;                  /* jmp 0x019C */
L_fn_05C2B_0000DF:;
    flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x21)) & 0x40); /* test byte ss:[bp+-0x21], 0x40 */
    if (cc_ne(cpu)) goto L_fn_05C2B_00012C;  /* jne 0x012C */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36)), 0x1A); /* cmp byte ss:[bp+-0x36], 0x1A */
    if (cc_le(cpu)) goto L_fn_05C2B_00012C;  /* jle 0x012C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0481C(cpu);                           /* call 0xEBF1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_e(cpu)) goto L_fn_05C2B_00012C;   /* je 0x012C */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x61); /* cmp byte es:[bx], 0x61 */
    if (cc_l(cpu)) goto L_fn_05C2B_00011D;   /* jl 0x011D */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x7A); /* cmp byte es:[bx], 0x7A */
    if (cc_g(cpu)) goto L_fn_05C2B_00011D;   /* jg 0x011D */
    cpu->al = (uint8_t)(0x61);               /* mov al, 0x61 */
    goto L_fn_05C2B_00011F;                  /* jmp 0x011F */
L_fn_05C2B_00011D:;
    cpu->al = (uint8_t)(0x41);               /* mov al, 0x41 */
L_fn_05C2B_00011F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dl */
    cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x36], dl */
L_fn_05C2B_00012C:;
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x21))); /* mov dl, byte ss:[bp+-0x21] */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->si)); /* sub si, si */
    flags_logic8(cpu, cpu->dl & 0x40);       /* test dl, 0x40 */
    if (cc_ne(cpu)) goto L_fn_05C2B_000161;  /* jne 0x0161 */
    { uint16_t _r = cpu->si | 0x100; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, 0x100 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x36] */
    flags_logic8(cpu, cpu->dl & 0x10);       /* test dl, 0x10 */
    if (cc_ne(cpu)) goto L_fn_05C2B_000151;  /* jne 0x0151 */
    { uint16_t _r = cpu->si | 0x8100; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, 0x8100 */
    flags_logic8(cpu, cpu->dl & 0x1);        /* test dl, 0x1 */
    if (cc_ne(cpu)) goto L_fn_05C2B_000155;  /* jne 0x0155 */
    { uint16_t _r = cpu->si | 0x80; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, 0x80 */
    goto L_fn_05C2B_000155;                  /* jmp 0x0155 */
L_fn_05C2B_000151:;
    { uint16_t _r = cpu->si | 0x4040; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, 0x4040 */
L_fn_05C2B_000155:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* push word ss:[bp+-0x1E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_014D6(cpu);                           /* call 0xB8AB */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    goto L_fn_05C2B_00016E;                  /* jmp 0x016E */
L_fn_05C2B_000161:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x36], 0xFFFF */
    { uint16_t _r = cpu->si | 0x2180; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, 0x2180 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->cx)); /* sub cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
L_fn_05C2B_00016E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* mov al, byte ss:[bp+-0x36] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->ax)); /* sub ax, ax */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov ax, word ss:[bp+-0x1C] */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* mov ax, word ss:[bp+-0x1A] */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_05C2B_00019C:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05DCD(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05DCD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = (uint16_t)((uint16_t)(cpu->di - 0x1)); /* lea si, word ds:[di+-0x1] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->cx)); /* sub di, cx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint16_t _t = cpu->di; cpu->di = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg di, si */
    flags_logic16(cpu, cpu->si & 0x1);       /* test si, 0x1 */
    if (cc_e(cpu)) goto L_fn_05DCD_000030;   /* je 0x0030 */
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_05DCD_000030:;
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    if (cc_ae(cpu)) goto L_fn_05DCD_000037;  /* jae 0x0037 */
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
L_fn_05DCD_000037:;
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05E0C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05E0C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bl, byte ss:[bp+0xA] */
    flags_logic16(cpu, cpu->si & 0x1);       /* test si, 0x1 */
    if (cc_e(cpu)) goto L_fn_05E0C_00001B;   /* je 0x001B */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, cpu->bl);       /* cmp al, bl */
    if (cc_e(cpu)) goto L_fn_05E0C_000033;   /* je 0x0033 */
    { uint8_t _r = cpu->al & cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, al */
    if (cc_e(cpu)) goto L_fn_05E0C_00002C;   /* je 0x002C */
L_fn_05E0C_00001B:;
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    flags_cmp8(cpu, cpu->al, cpu->bl);       /* cmp al, bl */
    if (cc_e(cpu)) goto L_fn_05E0C_000034;   /* je 0x0034 */
    { uint8_t _r = cpu->al & cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, al */
    if (cc_e(cpu)) goto L_fn_05E0C_00002C;   /* je 0x002C */
    flags_cmp8(cpu, cpu->ah, cpu->bl);       /* cmp ah, bl */
    if (cc_e(cpu)) goto L_fn_05E0C_000033;   /* je 0x0033 */
    { uint8_t _r = cpu->ah & cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* and ah, ah */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05E0C_00001B;  /* jne 0x001B */
L_fn_05E0C_00002C:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_05E0C_00003A;                  /* jmp 0x003A */
L_fn_05E0C_000033:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_05E0C_000034:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->si - 0x2)); /* lea ax, word ds:[si+-0x2] */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
L_fn_05E0C_00003A:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05E49(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05E49");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1))); /* mov al, byte ds:[si+-0x1] */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di - 0x1))); /* mov bl, byte es:[di+-0x1] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05E79(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05E79");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05EA2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05EA2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cx = (uint16_t)(0x617A);            /* mov cx, 0x617A */
L_fn_05EA2_000015:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov bl, byte es:[di] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_05EA2_000039;   /* je 0x0039 */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_05EA2_000015;   /* je 0x0015 */
    flags_cmp8(cpu, cpu->al, cpu->ch);       /* cmp al, ch */
    if (cc_b(cpu)) goto L_fn_05EA2_00002A;   /* jb 0x002A */
    flags_cmp8(cpu, cpu->al, cpu->cl);       /* cmp al, cl */
    if (cc_a(cpu)) goto L_fn_05EA2_00002A;   /* ja 0x002A */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x20)); /* sub al, 0x20 */
L_fn_05EA2_00002A:;
    flags_cmp8(cpu, cpu->bl, cpu->ch);       /* cmp bl, ch */
    if (cc_b(cpu)) goto L_fn_05EA2_000035;   /* jb 0x0035 */
    flags_cmp8(cpu, cpu->bl, cpu->cl);       /* cmp bl, cl */
    if (cc_a(cpu)) goto L_fn_05EA2_000035;   /* ja 0x0035 */
    cpu->bl = (uint8_t)(flags_sub8(cpu, cpu->bl, 0x20)); /* sub bl, 0x20 */
L_fn_05EA2_000035:;
    flags_cmp8(cpu, cpu->al, cpu->bl);       /* cmp al, bl */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_05EA2_000015;   /* je 0x0015 */
L_fn_05EA2_000039:;
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05EE3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05EE3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_05EE3_000012;  /* jne 0x0012 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_e(cpu)) goto L_fn_05EE3_00001C;   /* je 0x001C */
L_fn_05EE3_000012:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    cpu->ax = (uint16_t)(~cpu->ax);          /* not ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
L_fn_05EE3_00001C:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05F02(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05F02");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov di, word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0xFFE1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0xFFE1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    if (cc_be(cpu)) goto L_fn_05F02_000030;  /* jbe 0x0030 */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
L_fn_05F02_000030:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0501F(cpu);                           /* call 0xF11D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05F65(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05F65");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    if (cpu->cx == 0) goto L_fn_05F65_000032; /* jcxz 0x0032 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->cx)); /* sub bx, cx */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1))); /* mov al, byte ds:[si+-0x1] */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di - 0x1))); /* mov bl, byte es:[di+-0x1] */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->bh = (uint8_t)(cpu->ah);            /* mov bh, ah */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
L_fn_05F65_000032:;
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05F9D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05F9D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->cx)); /* sub bx, cx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->di = (uint16_t)(cpu->es);           /* mov di, es */
    cpu->ds = (uint16_t)(cpu->di);           /* mov ds, di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg bx, cx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05FCE(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05FCE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    goto L_fn_05FCE_00003B;                  /* jmp 0x003B */
L_fn_05FCE_000008:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_05FCE_00002F;                  /* jmp 0x002F */
L_fn_05FCE_000016:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->bx)); /* cmp al, byte es:[bx] */
    if (cc_ne(cpu)) goto L_fn_05FCE_00002C;  /* jne 0x002C */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    goto L_fn_05FCE_000048;                  /* jmp 0x0048 */
L_fn_05FCE_00002C:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_05FCE_00002F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05FCE_000016;  /* jne 0x0016 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
L_fn_05FCE_00003B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_05FCE_000008;  /* jne 0x0008 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_05FCE_000048:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0601A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0601A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    flags_cmp16(cpu, cpu->cx, 0xFFFE);       /* cmp cx, 0xFFFE */
    if (cc_e(cpu)) goto L_fn_0601A_00002C;   /* je 0x002C */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { uint16_t _t = cpu->di; cpu->di = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg di, si */
    goto L_fn_0601A_000028;                  /* jmp 0x0028 */
L_fn_0601A_000022:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->di)); /* mov al, byte ds:[di] */
    { uint8_t _t = mem_read8(cpu, cpu->ds, cpu->si); mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(cpu->al)); cpu->al = (uint8_t)(_t); } /* xchg byte ds:[si], al */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
L_fn_0601A_000028:;
    flags_cmp16(cpu, cpu->di, cpu->si);      /* cmp di, si */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_0601A_000022;   /* jb 0x0022 */
L_fn_0601A_00002C:;
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0604E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0604E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_e(cpu)) goto L_fn_0604E_000053;   /* je 0x0053 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xCE30, (uint16_t)(cpu->ax)); /* mov word ds:[0xCE30], ax */
    mem_write16(cpu, cpu->ds, 0xCE2E, (uint16_t)(cpu->dx)); /* mov word ds:[0xCE2E], dx */
    goto L_fn_0604E_000053;                  /* jmp 0x0053 */
L_fn_0604E_00001D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_0604E_00003D;                  /* jmp 0x003D */
L_fn_0604E_00002B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xCE2E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xCE2E + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xCE2E] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->bx)); /* cmp al, byte es:[bx] */
    if (cc_e(cpu)) goto L_fn_0604E_000046;   /* je 0x0046 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_0604E_00003D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0604E_00002B;  /* jne 0x002B */
L_fn_0604E_000046:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_0604E_00005D;   /* je 0x005D */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCE2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCE2E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCE2E] */
L_fn_0604E_000053:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xCE2E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xCE2E + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xCE2E] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0604E_00001D;  /* jne 0x001D */
L_fn_0604E_00005D:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xCE2E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xCE2E + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xCE2E] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0604E_00006D;  /* jne 0x006D */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0604E_0000C3;                  /* jmp 0x00C3 */
L_fn_0604E_00006D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCE30)); /* mov ax, word ds:[0xCE30] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCE2E)); /* mov dx, word ds:[0xCE2E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    goto L_fn_0604E_0000B3;                  /* jmp 0x00B3 */
L_fn_0604E_00007C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_0604E_0000A6;                  /* jmp 0x00A6 */
L_fn_0604E_00008A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xCE2E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xCE2E + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xCE2E] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->bx)); /* cmp al, byte es:[bx] */
    if (cc_ne(cpu)) goto L_fn_0604E_0000A3;  /* jne 0x00A3 */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCE2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCE2E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCE2E] */
    goto L_fn_0604E_0000BD;                  /* jmp 0x00BD */
L_fn_0604E_0000A3:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_0604E_0000A6:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0604E_00008A;  /* jne 0x008A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCE2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCE2E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCE2E] */
L_fn_0604E_0000B3:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xCE2E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xCE2E + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xCE2E] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0604E_00007C;  /* jne 0x007C */
L_fn_0604E_0000BD:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
L_fn_0604E_0000C3:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06115(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06115");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    goto L_fn_06115_000018;                  /* jmp 0x0018 */
L_fn_06115_00000D:;
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x61)); /* sub al, 0x61 */
    flags_cmp8(cpu, cpu->al, 0x19);          /* cmp al, 0x19 */
    if (cc_a(cpu)) goto L_fn_06115_000018;   /* ja 0x0018 */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x41)); /* add al, 0x41 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1), (uint8_t)(cpu->al)); /* mov byte ds:[si+-0x1], al */
L_fn_06115_000018:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al & cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_06115_00000D;  /* jne 0x000D */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06139(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06139");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06467(cpu);                           /* call 0x032E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B4A)); /* mov ax, word ds:[0x7B4A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B48)); /* mov dx, word ds:[0x7B48] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA600)); /* add dx, 0xA600 */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0x12CE, 16)); /* adc ax, 0x12CE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov si, word es:[bx] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0xF844)); /* add si, 0xF844 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(0x786);             /* mov dx, 0x786 */
    cpu->ax = (uint16_t)(0x1F80);            /* mov ax, 0x1F80 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xB9AF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0x3; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(0x1E1);             /* mov dx, 0x1E1 */
    cpu->ax = (uint16_t)(0x3380);            /* mov ax, 0x3380 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xB9AF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    flags_logic16(cpu, cpu->si & 0x3);       /* test si, 0x3 */
    if (cc_e(cpu)) goto L_fn_06139_00006C;   /* je 0x006C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x5180))); /* add word ss:[bp+-0x4], 0x5180 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x1, 16))); /* adc word ss:[bp+-0x2], 0x1 */
L_fn_06139_00006C:;
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3))); /* mov al, byte es:[bx+0x3] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_06139_000083;                  /* jmp 0x0083 */
L_fn_06139_00007B:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x7B1A))); /* mov al, byte ds:[si+0x7B1A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
L_fn_06139_000083:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_06139_00007B;   /* jg 0x007B */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)), 0x2); /* cmp byte es:[bx+0x3], 0x2 */
    if (cc_le(cpu)) goto L_fn_06139_0000A1;  /* jle 0x00A1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, cpu->bx) & 0x3); /* test word es:[bx], 0x3 */
    if (cc_ne(cpu)) goto L_fn_06139_0000A1;  /* jne 0x00A1 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
L_fn_06139_0000A1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov al, byte es:[bx+0x1] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B4C), 0x0); /* cmp word ds:[0x7B4C], 0x0 */
    if (cc_e(cpu)) goto L_fn_06139_0000DB;   /* je 0x00DB */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov al, byte es:[bx+0x1] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF84E)); /* add ax, 0xF84E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06655(cpu);                           /* call 0x051C */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_06139_0000DB;   /* je 0x00DB */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
L_fn_06139_0000DB:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xE10);             /* mov ax, 0xE10 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xB9AF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xB9AF */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3))); /* mov bl, byte es:[bx+0x3] */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->cx))); /* add word ss:[bp+-0x4], cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->bx, 16))); /* adc word ss:[bp+-0x2], bx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06263(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06263");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06467(cpu);                           /* call 0x0204 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B4A)); /* mov ax, word ds:[0x7B4A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B48)); /* mov dx, word ds:[0x7B48] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA600)); /* add dx, 0xA600 */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0x12CE, 16)); /* adc ax, 0x12CE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), cpu->dx))); /* sub word ss:[bp+0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax, 16))); /* sbb word ss:[bp+0x8], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint8_t)(0x0)); /* mov byte es:[bx+0x2], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xB4D8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x3], al */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xB4C9 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xB4D8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xB4C9 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x88F8);            /* mov dx, 0x88F8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xB4C9 */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7BC)); /* add ax, 0x7BC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x88F8);            /* mov dx, 0x88F8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xB4D8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_l(cpu)) goto L_fn_06263_0000FA;   /* jl 0x00FA */
    if (cc_ne(cpu)) goto L_fn_06263_0000BF;  /* jne 0x00BF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2250); /* cmp word ss:[bp+0x6], 0x2250 */
    if (cc_b(cpu)) goto L_fn_06263_0000FA;   /* jb 0x00FA */
L_fn_06263_0000BF:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2250))); /* sub word ss:[bp+0x6], 0x2250 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0, 16))); /* sbb word ss:[bp+0x8], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x2238);            /* mov dx, 0x2238 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xB4C9 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* add word es:[bx], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x2238);            /* mov dx, 0x2238 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xB4D8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
L_fn_06263_0000FA:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B4C), 0x0); /* cmp word ds:[0x7B4C], 0x0 */
    if (cc_e(cpu)) goto L_fn_06263_00013F;   /* je 0x013F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xB4D8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xB4C9 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF84E)); /* add ax, 0xF84E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06655(cpu);                           /* call 0x03F2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_06263_00013F;   /* je 0x013F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1))); /* add word ss:[bp+0x6], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0, 16))); /* adc word ss:[bp+0x8], 0x0 */
L_fn_06263_00013F:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xB4D8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x1], al */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xB4C9 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1))); /* add word ss:[bp+0x6], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0, 16))); /* adc word ss:[bp+0x8], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, cpu->bx) & 0x3); /* test word es:[bx], 0x3 */
    if (cc_ne(cpu)) goto L_fn_06263_0001B1;  /* jne 0x01B1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_l(cpu)) goto L_fn_06263_000196;   /* jl 0x0196 */
    if (cc_g(cpu)) goto L_fn_06263_00018C;   /* jg 0x018C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3C); /* cmp word ss:[bp+0x6], 0x3C */
    if (cc_be(cpu)) goto L_fn_06263_000196;  /* jbe 0x0196 */
L_fn_06263_00018C:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1))); /* sub word ss:[bp+0x6], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0, 16))); /* sbb word ss:[bp+0x8], 0x0 */
    goto L_fn_06263_0001B1;                  /* jmp 0x01B1 */
L_fn_06263_000196:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06263_0001B1;  /* jne 0x01B1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3C); /* cmp word ss:[bp+0x6], 0x3C */
    if (cc_ne(cpu)) goto L_fn_06263_0001B1;  /* jne 0x01B1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint8_t)(0x2)); /* mov byte es:[bx+0x3], 0x2 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint8_t)(0x1D)); /* mov byte es:[bx+0x2], 0x1D */
    goto L_fn_06263_000202;                  /* jmp 0x0202 */
L_fn_06263_0001B1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint8_t)(0x0)); /* mov byte es:[bx+0x3], 0x0 */
    goto L_fn_06263_0001D8;                  /* jmp 0x01D8 */
L_fn_06263_0001BB:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3))); /* mov al, byte es:[bx+0x3] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B1A))); /* mov al, byte ds:[bx+0x7B1A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), cpu->ax))); /* sub word ss:[bp+0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->dx, 16))); /* sbb word ss:[bp+0x8], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte es:[bx+0x3] */
L_fn_06263_0001D8:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3))); /* mov al, byte es:[bx+0x3] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B1A))); /* mov al, byte ds:[bx+0x7B1A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp dx, word ss:[bp+0x8] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_06263_0001BB;   /* jl 0x01BB */
    if (cc_ne(cpu)) goto L_fn_06263_0001F4;  /* jne 0x01F4 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_06263_0001BB;   /* jb 0x01BB */
L_fn_06263_0001F4:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte es:[bx+0x3] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x2], al */
L_fn_06263_000202:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06467(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06467");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B4E);            /* mov ax, 0x7B4E */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04DDF(cpu);                           /* call 0xE978 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_06467_000020;  /* jne 0x0020 */
    goto L_fn_06467_0000B5;                  /* jmp 0x00B5 */
L_fn_06467_000020:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0xFA7C */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_ae(cpu)) goto L_fn_06467_000033;  /* jae 0x0033 */
    goto L_fn_06467_0000B5;                  /* jmp 0x00B5 */
L_fn_06467_000033:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523))); /* mov al, byte ds:[bx+0x7523] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_logic16(cpu, cpu->ax & 0xC);       /* test ax, 0xC */
    if (cc_e(cpu)) goto L_fn_06467_0000B5;   /* je 0x00B5 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov al, byte es:[bx+0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523))); /* mov al, byte ds:[bx+0x7523] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_logic16(cpu, cpu->ax & 0xC);       /* test ax, 0xC */
    if (cc_e(cpu)) goto L_fn_06467_0000B5;   /* je 0x00B5 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523))); /* mov al, byte ds:[bx+0x7523] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_logic16(cpu, cpu->ax & 0xC);       /* test ax, 0xC */
    if (cc_e(cpu)) goto L_fn_06467_0000B5;   /* je 0x00B5 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)), 0x2D); /* cmp byte es:[bx+0x3], 0x2D */
    if (cc_e(cpu)) goto L_fn_06467_00008D;   /* je 0x008D */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)), 0x2B); /* cmp byte es:[bx+0x3], 0x2B */
    if (cc_e(cpu)) goto L_fn_06467_00008D;   /* je 0x008D */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3))); /* mov al, byte es:[bx+0x3] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523)) & 0x2); /* test byte ds:[bx+0x7523], 0x2 */
    if (cc_e(cpu)) goto L_fn_06467_0000B5;   /* je 0x00B5 */
L_fn_06467_00008D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3))); /* mov al, byte es:[bx+0x3] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523))); /* mov al, byte ds:[bx+0x7523] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_logic16(cpu, cpu->ax & 0x2);       /* test ax, 0x2 */
    if (cc_ne(cpu)) goto L_fn_06467_0000F4;  /* jne 0x00F4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523))); /* mov al, byte ds:[bx+0x7523] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_logic16(cpu, cpu->ax & 0x2);       /* test ax, 0x2 */
    if (cc_ne(cpu)) goto L_fn_06467_0000F4;  /* jne 0x00F4 */
L_fn_06467_0000B5:;
    mem_write16(cpu, cpu->ds, 0x7B4C, (uint16_t)(0x1)); /* mov word ds:[0x7B4C], 0x1 */
    mem_write16(cpu, cpu->ds, 0x7B4A, (uint16_t)(0x0)); /* mov word ds:[0x7B4A], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7B48, (uint16_t)(0x4650)); /* mov word ds:[0x7B48], 0x4650 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B51);            /* mov ax, 0x7B51 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B42)); /* push word ds:[0x7B42] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B40)); /* push word ds:[0x7B40] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0xFA12 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B55);            /* mov ax, 0x7B55 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B46)); /* push word ds:[0x7B46] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B44)); /* push word ds:[0x7B44] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0xFA12 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_06467_0001E9;                  /* jmp 0x01E9 */
L_fn_06467_0000F4:;
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B46)); /* push word ds:[0x7B46] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B44)); /* push word ds:[0x7B44] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05000(cpu);                           /* call 0xEB99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B42)); /* push word ds:[0x7B42] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B40)); /* push word ds:[0x7B40] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05F9D(cpu);                           /* call 0xFB36 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7B40); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7B40 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7B40] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint8_t)(0x0)); /* mov byte es:[bx+0x3], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_033F2(cpu);                           /* call 0xCF8B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xE10);             /* mov ax, 0xE10 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xB681 */
    mem_write16(cpu, cpu->ds, 0x7B4A, (uint16_t)(cpu->dx)); /* mov word ds:[0x7B4A], dx */
    mem_write16(cpu, cpu->ds, 0x7B48, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B48], ax */
    mem_write16(cpu, cpu->ds, 0x7B4C, (uint16_t)(0x0)); /* mov word ds:[0x7B4C], 0x0 */
    cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
    goto L_fn_06467_0001DB;                  /* jmp 0x01DB */
L_fn_06467_00015D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523)) & 0xC); /* test byte ds:[bx+0x7523], 0xC */
    if (cc_e(cpu)) goto L_fn_06467_0001DA;   /* je 0x01DA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0xFA7C */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_b(cpu)) goto L_fn_06467_0001E9;   /* jb 0x01E9 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->si + 0x1))); /* mov al, byte es:[bx+si+0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523))); /* mov al, byte ds:[bx+0x7523] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_logic16(cpu, cpu->ax & 0xC);       /* test ax, 0xC */
    if (cc_e(cpu)) goto L_fn_06467_0001E9;   /* je 0x01E9 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->si + 0x2))); /* mov al, byte es:[bx+si+0x2] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523))); /* mov al, byte ds:[bx+0x7523] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_logic16(cpu, cpu->ax & 0xC);       /* test ax, 0xC */
    if (cc_e(cpu)) goto L_fn_06467_0001E9;   /* je 0x01E9 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B46)); /* push word ds:[0x7B46] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B44)); /* push word ds:[0x7B44] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05F9D(cpu);                           /* call 0xFB36 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7B44); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7B44 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7B44] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3), (uint8_t)(0x0)); /* mov byte es:[bx+0x3], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7B4C, (uint16_t)(0x1)); /* mov word ds:[0x7B4C], 0x1 */
    goto L_fn_06467_0001E9;                  /* jmp 0x01E9 */
L_fn_06467_0001DA:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_06467_0001DB:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_06467_0001E9;   /* je 0x01E9 */
    RECOMP_TICK(cpu);
    goto L_fn_06467_00015D;                  /* jmp 0x015D */
L_fn_06467_0001E9:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06655(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06655");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06655_000036;  /* jne 0x0036 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3B); /* cmp word ss:[bp+0x8], 0x3B */
    if (cc_b(cpu)) goto L_fn_06655_00001F;   /* jb 0x001F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x46)); /* add ax, 0x46 */
    flags_logic16(cpu, cpu->ax & 0x3);       /* test ax, 0x3 */
    if (cc_ne(cpu)) goto L_fn_06655_00001F;  /* jne 0x001F */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
L_fn_06655_00001F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+0x6], 0x0 */
    goto L_fn_06655_000029;                  /* jmp 0x0029 */
L_fn_06655_000026:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
L_fn_06655_000029:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B26)), cpu->si); /* cmp word ds:[bx+0x7B26], si */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_06655_000026;  /* jbe 0x0026 */
    goto L_fn_06655_000057;                  /* jmp 0x0057 */
L_fn_06655_000036:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B26))); /* mov ax, word ds:[bx+0x7B26] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* add word ss:[bp+0x8], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp word ss:[bp+0x6], 0x3 */
    if (cc_be(cpu)) goto L_fn_06655_000057;  /* jbe 0x0057 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x46)); /* add ax, 0x46 */
    flags_logic16(cpu, cpu->ax & 0x3);       /* test ax, 0x3 */
    if (cc_ne(cpu)) goto L_fn_06655_000057;  /* jne 0x0057 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x8] */
L_fn_06655_000057:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x4); /* cmp word ss:[bp+0x6], 0x4 */
    if (cc_b(cpu)) goto L_fn_06655_0000D8;   /* jb 0x00D8 */
    if (cc_e(cpu)) goto L_fn_06655_000067;   /* je 0x0067 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0xA); /* cmp word ss:[bp+0x6], 0xA */
    if (cc_a(cpu)) goto L_fn_06655_0000D8;   /* ja 0x00D8 */
    if (cc_ne(cpu)) goto L_fn_06655_0000D3;  /* jne 0x00D3 */
L_fn_06655_000067:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x10); /* cmp word ss:[bp+0x4], 0x10 */
    if (cc_le(cpu)) goto L_fn_06655_000081;  /* jle 0x0081 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x4); /* cmp word ss:[bp+0x6], 0x4 */
    if (cc_ne(cpu)) goto L_fn_06655_000081;  /* jne 0x0081 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B24))); /* mov cx, word ds:[bx+0x7B24] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 0x7)); /* add cx, 0x7 */
    goto L_fn_06655_000085;                  /* jmp 0x0085 */
L_fn_06655_000081:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B26))); /* mov cx, word ds:[bx+0x7B26] */
L_fn_06655_000085:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x7B2)); /* add bx, 0x7B2 */
    flags_logic8(cpu, cpu->bl & 0x3);        /* test bl, 0x3 */
    if (cc_e(cpu)) goto L_fn_06655_000092;   /* je 0x0092 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_06655_000092:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int16_t _v = (int16_t)cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->bx = (uint16_t)((uint16_t)_r); } } /* sar bx, 0x1 */
    { int16_t _v = (int16_t)cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->bx = (uint16_t)((uint16_t)_r); } } /* sar bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    cpu->ax = (uint16_t)(0x16D);             /* mov ax, 0x16D */
    { uint32_t _r = (uint32_t)cpu->ax * mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x00AC; recomp_div0("div16"); } } /* div bx */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->dx)); /* sub cx, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x4); /* cmp word ss:[bp+0x6], 0x4 */
    if (cc_ne(cpu)) goto L_fn_06655_0000C7;  /* jne 0x00C7 */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    if (cc_a(cpu)) goto L_fn_06655_0000D3;   /* ja 0x00D3 */
    if (cc_ne(cpu)) goto L_fn_06655_0000D8;  /* jne 0x00D8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x2); /* cmp byte ss:[bp+0xA], 0x2 */
    if (cc_b(cpu)) goto L_fn_06655_0000D8;   /* jb 0x00D8 */
    goto L_fn_06655_0000D3;                  /* jmp 0x00D3 */
L_fn_06655_0000C7:;
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    if (cc_b(cpu)) goto L_fn_06655_0000D3;   /* jb 0x00D3 */
    if (cc_ne(cpu)) goto L_fn_06655_0000D8;  /* jne 0x00D8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x1); /* cmp byte ss:[bp+0xA], 0x1 */
    if (cc_a(cpu)) goto L_fn_06655_0000D8;   /* ja 0x00D8 */
L_fn_06655_0000D3:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_06655_0000DA;                  /* jmp 0x00DA */
L_fn_06655_0000D8:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_06655_0000DA:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xA; return;                  /* ret 0x8 */
}

void fn_06734(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06734");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8E)); /* sub sp, 0x8E */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp di, word ds:[0x77C0] */
    if (cc_b(cpu)) goto L_fn_06734_00001C;   /* jb 0x001C */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xB1D7 */
    goto L_fn_06734_00014B;                  /* jmp 0x014B */
L_fn_06734_00001C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_ae(cpu)) goto L_fn_06734_00002A;  /* jae 0x002A */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_06734_00014B;                  /* jmp 0x014B */
L_fn_06734_00002A:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x800); /* test word ds:[bx+0x77C2], 0x800 */
    if (cc_e(cpu)) goto L_fn_06734_000049;   /* je 0x0049 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xB2D5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_06734_000049:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x4000); /* test word ds:[bx+0x77C2], 0x4000 */
    if (cc_ne(cpu)) goto L_fn_06734_00006A;  /* jne 0x006A */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06885(cpu);                           /* call 0x0151 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_06734_00014B;                  /* jmp 0x014B */
L_fn_06734_00006A:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0xFDFF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(_r)); } /* and word ds:[bx+0x77C2], 0xFDFF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    goto L_fn_06734_0000FD;                  /* jmp 0x00FD */
L_fn_06734_000088:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x7], al */
    flags_cmp8(cpu, cpu->al, 0xA);           /* cmp al, 0xA */
    if (cc_ne(cpu)) goto L_fn_06734_0000A5;  /* jne 0x00A5 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0xD)); /* mov byte es:[bx], 0xD */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_06734_0000A5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7))); /* mov al, byte ss:[bp+-0x7] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8E)); /* lea ax, word ss:[bp+-0x8E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, 0x0, 16)); /* sbb bx, 0x0 */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_l(cpu)) goto L_fn_06734_000107;   /* jl 0x0107 */
    if (cc_ne(cpu)) goto L_fn_06734_0000CB;  /* jne 0x00CB */
    flags_cmp16(cpu, cpu->dx, 0x80);         /* cmp dx, 0x80 */
    if (cc_b(cpu)) goto L_fn_06734_000107;   /* jb 0x0107 */
L_fn_06734_0000CB:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8E)); /* lea ax, word ss:[bp+-0x8E] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov si, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->ax)); /* sub si, ax */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06885(cpu);                           /* call 0x0151 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_e(cpu)) goto L_fn_06734_0000FD;   /* je 0x00FD */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_06734_0000F5;  /* jne 0x00F5 */
L_fn_06734_0000F0:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_06734_000146;                  /* jmp 0x0146 */
L_fn_06734_0000F5:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* sub ax, word ss:[bp+-0x6] */
    goto L_fn_06734_000142;                  /* jmp 0x0142 */
L_fn_06734_0000FD:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8E)); /* lea ax, word ss:[bp+-0x8E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
L_fn_06734_000107:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_06734_000110;   /* je 0x0110 */
    RECOMP_TICK(cpu);
    goto L_fn_06734_000088;                  /* jmp 0x0088 */
L_fn_06734_000110:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8E)); /* lea ax, word ss:[bp+-0x8E] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov si, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->ax)); /* sub si, ax */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_be(cpu)) goto L_fn_06734_000148;  /* jbe 0x0148 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8E)); /* lea ax, word ss:[bp+-0x8E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06885(cpu);                           /* call 0x0151 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_e(cpu)) goto L_fn_06734_000148;   /* je 0x0148 */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_06734_0000F0;   /* je 0x00F0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
L_fn_06734_000142:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
L_fn_06734_000146:;
    goto L_fn_06734_00014B;                  /* jmp 0x014B */
L_fn_06734_000148:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
L_fn_06734_00014B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06885(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06885");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x1); /* test word ds:[bx+0x77C2], 0x1 */
    if (cc_e(cpu)) goto L_fn_06885_000016;   /* je 0x0016 */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    goto L_fn_06885_000037;                  /* jmp 0x0037 */
L_fn_06885_000016:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x8] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_06885_000036;   /* jb 0x0036 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) | 0x1000; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(_r)); } /* or word ds:[bx+0x77C2], 0x1000 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    goto L_fn_06885_00003A;                  /* jmp 0x003A */
L_fn_06885_000036:;
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_06885_000037:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xB086 */
L_fn_06885_00003A:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    fn_06734(cpu); return; /* tail-jmp 0x006734 */ /* jmp 0xFEAF */
}

void fn_068C1(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_068C1");
    fn_06734(cpu); return; /* tail-jmp 0x006734 */ /* jmp 0xFE73 */
}

void fn_068C4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_068C4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7630)); /* mov word ss:[bp+-0x4], 0x7630 */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp si, word ds:[0x77C0] */
    if (cc_ae(cpu)) goto L_fn_068C4_000038;  /* jae 0x0038 */
L_fn_068C4_000017:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x3); /* test word es:[bx+0x2], 0x3 */
    if (cc_e(cpu)) goto L_fn_068C4_00002D;   /* je 0x002D */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03F37(cpu);                           /* call 0xD673 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_068C4_00002D:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x14))); /* add word ss:[bp+-0x4], 0x14 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp si, word ds:[0x77C0] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_068C4_000017;   /* jb 0x0017 */
L_fn_068C4_000038:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06901(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_06901");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0x4);               /* mov si, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7630)); /* mov word ss:[bp+-0x4], 0x7630 */
    goto L_fn_06901_00002F;                  /* jmp 0x002F */
L_fn_06901_000014:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x3); /* test word es:[bx+0x2], 0x3 */
    if (cc_e(cpu)) goto L_fn_06901_00002A;   /* je 0x002A */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xD6EE */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_06901_00002A:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x14))); /* add word ss:[bp+-0x4], 0x14 */
L_fn_06901_00002F:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_06901_000014;  /* jne 0x0014 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06939(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06939");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06939_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06939_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06939_000039;  /* jle 0x0039 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_06939_000039:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_000043;   /* je 0x0043 */
    goto L_fn_06939_0000D3;                  /* jmp 0x00D3 */
L_fn_06939_000043:;
    /* Capture the hamburger with the background, so a later restore
     * puts the plaque back instead of the park that was under it. */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(0xFC80)); /* mov word ds:[0x7B88], 0xFC80 */
    mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(0xFDE8)); /* mov word ds:[0x7B86], 0xFDE8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
    if (cc_l(cpu)) goto L_fn_06939_000070;   /* jl 0x0070 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06939_000070:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_06939_000076;  /* jge 0x0076 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_06939_000076:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_00009D;   /* je 0x009D */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06939_0000B4;                  /* jmp 0x00B4 */
L_fn_06939_00009D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o=0xA250; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA250] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06939_0000B4:;
    mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->si)); /* mov word ds:[0xA9], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
    mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->di)); /* mov word ds:[0xAD], di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_072B0(cpu);                           /* call 0x0977 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x1)); /* mov word ds:[0xAF], 0x1 */
L_fn_06939_0000D3:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06939_0000E5;   /* ja 0x00E5 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06939_0000E5:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06939_0000FF;  /* jle 0x00FF */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_06939_0000FF:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_000152;   /* je 0x0152 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x0)); /* mov word ds:[0xAF], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06939_000136;   /* je 0x0136 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06939_000136:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06939_000152:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06A12(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06A12");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06A12_00000C;   /* ja 0x000C */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06A12_00000C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06A12_000026;  /* jle 0x0026 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_06A12_000026:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A12_000079;   /* je 0x0079 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x0)); /* mov word ds:[0xAF], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A12_00005D;   /* je 0x005D */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06A12_00005D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06A12_000079:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06A8D(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06A8D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06A8D_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06A8D_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06A8D_000039;  /* jle 0x0039 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_06A8D_000039:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06A8D_000043;  /* jne 0x0043 */
    goto L_fn_06A8D_0000D4;                  /* jmp 0x00D4 */
L_fn_06A8D_000043:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_079CB(cpu);                           /* call 0x0F3E */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_06A8D_000057;  /* jge 0x0057 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_06A8D_000057:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
    if (cc_le(cpu)) goto L_fn_06A8D_00006F;  /* jle 0x006F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06A8D_00006F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A8D_00009B;   /* je 0x009B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B86)); /* push word ds:[0x7B86] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06A8D_0000BA;                  /* jmp 0x00BA */
L_fn_06A8D_00009B:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o=0xA24C; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA24C] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
L_fn_06A8D_0000BA:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_072B0(cpu);                           /* call 0x0823 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->si)); /* mov word ds:[0xB1], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0xB3, (uint16_t)(cpu->ax)); /* mov word ds:[0xB3], ax */
    mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->di)); /* mov word ds:[0xB5], di */
L_fn_06A8D_0000D4:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06A8D_0000E7;   /* ja 0x00E7 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06A8D_0000E7:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06A8D_000101;  /* jle 0x0101 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06A8D_000101:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06A8D_00010B;  /* jne 0x010B */
    goto L_fn_06A8D_0001B3;                  /* jmp 0x01B3 */
L_fn_06A8D_00010B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A8D_000148;   /* je 0x0148 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B88)); /* mov si, word ds:[0x7B88] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B86)); /* mov ax, word ds:[0x7B86] */
    mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B88], ax */
    mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(cpu->si)); /* mov word ds:[0x7B86], si */
    goto L_fn_06A8D_000173;                  /* jmp 0x0173 */
L_fn_06A8D_000148:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06A8D_000173;  /* jne 0x0173 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA244; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA244] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
L_fn_06A8D_000173:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
    mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4295)); /* mov ax, word ds:[0x4295] */
    mem_write16(cpu, cpu->ds, 0xB7, (uint16_t)(cpu->ax)); /* mov word ds:[0xB7], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
    if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07A43(cpu);                           /* call 0x0FB6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5911), 0x0); /* cmp word ds:[0x5911], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x1)); /* mov word ds:[0x4295], 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06A8D_0001AD:;
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
L_fn_06A8D_0001B3:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06B67(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06B67");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06B67_00000D;   /* ja 0x000D */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06B67_00000D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06B67_000027;  /* jle 0x0027 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06B67_000027:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06B67_000031;  /* jne 0x0031 */
    goto L_fn_06B67_0000D9;                  /* jmp 0x00D9 */
L_fn_06B67_000031:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06B67_00006E;   /* je 0x006E */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B88)); /* mov si, word ds:[0x7B88] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B86)); /* mov ax, word ds:[0x7B86] */
    mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B88], ax */
    mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(cpu->si)); /* mov word ds:[0x7B86], si */
    goto L_fn_06B67_000099;                  /* jmp 0x0099 */
L_fn_06B67_00006E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06B67_000099;  /* jne 0x0099 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA244; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA244] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
L_fn_06B67_000099:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
    mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4295)); /* mov ax, word ds:[0x4295] */
    mem_write16(cpu, cpu->ds, 0xB7, (uint16_t)(cpu->ax)); /* mov word ds:[0xB7], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
    if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07A43(cpu);                           /* call 0x0EDC */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5911), 0x0); /* cmp word ds:[0x5911], 0x0 */
    if (cc_e(cpu)) goto L_fn_06B67_0000D3;   /* je 0x00D3 */
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x1)); /* mov word ds:[0x4295], 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06B67_0000D3:;
    mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
L_fn_06B67_0000D9:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06C43(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06C43");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06C43_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06C43_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_00001D;  /* jne 0x001D */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_00001D:;
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000077;   /* je 0x0077 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075AA(cpu);                           /* call 0x0967 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x9A) & 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(_r)); } /* and word ds:[0x9A], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00004A;   /* je 0x004A */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_00004A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BB0)); /* cmp ax, word ds:[0x7BB0] */
    if (cc_ne(cpu)) goto L_fn_06C43_00005C;  /* jne 0x005C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BAE)); /* cmp ax, word ds:[0x7BAE] */
    if (cc_e(cpu)) goto L_fn_06C43_000077;   /* je 0x0077 */
L_fn_06C43_00005C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BB0)); /* mov ax, word ds:[0x7BB0] */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BAE)); /* mov ax, word ds:[0x7BAE] */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_079CB(cpu);                           /* call 0x0D88 */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    goto L_fn_06C43_000077;                  /* jmp 0x0077 */
    goto L_fn_06C43_000077;                  /* jmp 0x0077 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06C43_000077:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000081;   /* je 0x0081 */
    goto L_fn_06C43_000173;                  /* jmp 0x0173 */
L_fn_06C43_000081:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB29(cpu);                           /* call 0B29:0899 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9A), 0x0); /* cmp word ds:[0x9A], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_0000A1;   /* je 0x00A1 */
    goto L_fn_06C43_000124;                  /* jmp 0x0124 */
L_fn_06C43_0000A1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9E), 0x0); /* cmp word ds:[0x9E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000124;   /* je 0x0124 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABD), 0xFFFF); /* cmp word ds:[0x9ABD], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_0000D7;   /* je 0x00D7 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9ABD)); /* mov bx, word ds:[0x9ABD] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BBB0(cpu);                           /* call 0B29:0920 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_0000D7;   /* je 0x00D7 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(cpu->ax)); /* mov word ds:[0x98], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
L_fn_06C43_0000D7:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x9ABD)); /* cmp si, word ds:[0x9ABD] */
    if (cc_e(cpu)) goto L_fn_06C43_0000E0;   /* je 0x00E0 */
    goto L_fn_06C43_00016D;                  /* jmp 0x016D */
L_fn_06C43_0000E0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB9), cpu->si); /* cmp word ds:[0xB9], si */
    if (cc_ne(cpu)) goto L_fn_06C43_000108;  /* jne 0x0108 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA0))); /* sub dx, word ds:[0xA0] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2), 16)); /* sbb ax, word ds:[0xA2] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_g(cpu)) goto L_fn_06C43_000108;   /* jg 0x0108 */
    if (cc_l(cpu)) goto L_fn_06C43_000100;   /* jl 0x0100 */
    flags_cmp16(cpu, cpu->dx, 0x9);          /* cmp dx, 0x9 */
    if (cc_ae(cpu)) goto L_fn_06C43_000108;  /* jae 0x0108 */
L_fn_06C43_000100:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x2)); /* mov word ds:[0x9ABB], 0x2 */
    goto L_fn_06C43_00010E;                  /* jmp 0x010E */
L_fn_06C43_000108:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
L_fn_06C43_00010E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->ds, 0xA2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2], ax */
    mem_write16(cpu, cpu->ds, 0xA0, (uint16_t)(cpu->dx)); /* mov word ds:[0xA0], dx */
    mem_write16(cpu, cpu->ds, 0xB9, (uint16_t)(cpu->si)); /* mov word ds:[0xB9], si */
    goto L_fn_06C43_00016D;                  /* jmp 0x016D */
    goto L_fn_06C43_00016D;                  /* jmp 0x016D */
L_fn_06C43_000124:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9A), 0x0); /* cmp word ds:[0x9A], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00016D;   /* je 0x016D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9E), 0x0); /* cmp word ds:[0x9E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_00016D;  /* jne 0x016D */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_00015D;   /* je 0x015D */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BBB0(cpu);                           /* call 0B29:0920 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_06C43_00015D;   /* je 0x015D */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(cpu->ax)); /* mov word ds:[0x98], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x2)); /* mov word ss:[bp+-0x4], 0x2 */
L_fn_06C43_00015D:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x9ABD)); /* cmp si, word ds:[0x9ABD] */
    if (cc_e(cpu)) goto L_fn_06C43_00016D;   /* je 0x016D */
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x0)); /* mov word ds:[0x9ABB], 0x0 */
    mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(cpu->si)); /* mov word ds:[0x9ABD], si */
L_fn_06C43_00016D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9A)); /* mov ax, word ds:[0x9A] */
    mem_write16(cpu, cpu->ds, 0x9E, (uint16_t)(cpu->ax)); /* mov word ds:[0x9E], ax */
L_fn_06C43_000173:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00017D;   /* je 0x017D */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_00017D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->ax)); /* mov word ds:[0xB1], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB1), 0x0); /* cmp word ds:[0xB1], 0x0 */
    if (cc_ge(cpu)) goto L_fn_06C43_000196;  /* jge 0x0196 */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(0x0)); /* mov word ds:[0xB1], 0x0 */
    goto L_fn_06C43_0001AD;                  /* jmp 0x01AD */
L_fn_06C43_000196:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB1)); /* cmp ax, word ds:[0xB1] */
    if (cc_ge(cpu)) goto L_fn_06C43_0001AD;  /* jge 0x01AD */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->ax)); /* mov word ds:[0xB1], ax */
L_fn_06C43_0001AD:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
    mem_write16(cpu, cpu->ds, 0xB3, (uint16_t)(cpu->ax)); /* mov word ds:[0xB3], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA9)); /* cmp ax, word ds:[0xA9] */
    if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB)); /* cmp ax, word ds:[0xAB] */
    if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x98), 0x0); /* cmp word ds:[0x98], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_0001D3;  /* jne 0x01D3 */
    goto L_fn_06C43_0002FF;                  /* jmp 0x02FF */
L_fn_06C43_0001D3:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x2], di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06C43_0001F2;  /* jle 0x01F2 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_06C43_0001F2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06C43_000205;  /* jle 0x0205 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB3))); /* sub ax, word ds:[0xB3] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_06C43_000205:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->ax)); /* mov word ds:[0xB5], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB5))); /* add ax, word ds:[0xB5] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
    if (cc_le(cpu)) goto L_fn_06C43_000224;  /* jle 0x0224 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xB1))); /* sub ax, word ds:[0xB1] */
    mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->ax)); /* mov word ds:[0xB5], ax */
L_fn_06C43_000224:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_000250;   /* je 0x0250 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06C43_00026E;                  /* jmp 0x026E */
L_fn_06C43_000250:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06C43_00026E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x98), 0x0); /* cmp word ds:[0x98], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_00029C;   /* je 0x029C */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x2)); /* mov word ds:[0xAF], 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x98)); /* push word ds:[0x98] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x1)); /* mov word ds:[0xAF], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x1); /* cmp word ss:[bp+-0x4], 0x1 */
    if (cc_ne(cpu)) goto L_fn_06C43_00029C;  /* jne 0x029C */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
L_fn_06C43_00029C:;
    /* The save below is what the next restore puts back. The plaque
     * has to be in that rectangle, or the park shows through the button. */
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06C43_0002C6;   /* je 0x02C6 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB3)); /* push word ds:[0xB3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB1)); /* push word ds:[0xB1] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_06C43_0002E2;                  /* jmp 0x02E2 */
L_fn_06C43_0002C6:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB5)); /* push word ds:[0xB5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB3)); /* push word ds:[0xB3] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xB1)); /* push word ds:[0xB1] */
    { uint16_t _o=0xA250; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA250] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06C43_0002E2:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_072B0(cpu);                           /* call 0x066D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
    mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
    mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
    mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
L_fn_06C43_0002FF:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06C43_000310;   /* ja 0x0310 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06C43_000310:;
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax & 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF0 */
    flags_cmp16(cpu, cpu->ax, 0xF0);         /* cmp ax, 0xF0 */
    if (cc_e(cpu)) goto L_fn_06C43_000325;   /* je 0x0325 */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(0x0)); /* mov word ds:[0x7B8A], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06C43_000325:;
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C6F(cpu);                           /* call 07C3:003F */
    cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0693; cpu->ip = 0x032F; recomp_div0("div16"); } } /* div bx */
    mem_write16(cpu, cpu->ds, 0x7BA6, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BA6], ax */
    mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0x30)); /* mov word ds:[0x7BA0], 0x30 */
    mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x1)); /* mov word ds:[0x7BA4], 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x2)); /* mov word ds:[0x7BA2], 0x2 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06FB3(cpu);                           /* call 0x0370 */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B8A), 0x0); /* cmp word ds:[0x7B8A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06C43_00036F;  /* jne 0x036F */
    mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0xC0)); /* mov word ds:[0x7BA0], 0xC0 */
    mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x4)); /* mov word ds:[0x7BA4], 0x4 */
    mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x8)); /* mov word ds:[0x7BA2], 0x8 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06FB3(cpu);                           /* call 0x0370 */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
L_fn_06C43_00036F:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06F48(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06F48");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06F48_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06F48_00000B:;
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax & 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF0 */
    flags_cmp16(cpu, cpu->ax, 0xF0);         /* cmp ax, 0xF0 */
    if (cc_e(cpu)) goto L_fn_06F48_000020;   /* je 0x0020 */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(0x0)); /* mov word ds:[0x7B8A], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06F48_000020:;
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C6F(cpu);                           /* call 07C3:003F */
    cpu->bx = (uint16_t)(0xF);               /* mov bx, 0xF */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0693; cpu->ip = 0x002A; recomp_div0("div16"); } } /* div bx */
    mem_write16(cpu, cpu->ds, 0x7BA6, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BA6], ax */
    mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0x30)); /* mov word ds:[0x7BA0], 0x30 */
    mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x1)); /* mov word ds:[0x7BA4], 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x2)); /* mov word ds:[0x7BA2], 0x2 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06FB3(cpu);                           /* call 0x006B */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B8A), 0x0); /* cmp word ds:[0x7B8A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06F48_00006A;  /* jne 0x006A */
    mem_write16(cpu, cpu->ds, 0x7BA0, (uint16_t)(0xC0)); /* mov word ds:[0x7BA0], 0xC0 */
    mem_write16(cpu, cpu->ds, 0x7BA4, (uint16_t)(0x4)); /* mov word ds:[0x7BA4], 0x4 */
    mem_write16(cpu, cpu->ds, 0x7BA2, (uint16_t)(0x8)); /* mov word ds:[0x7BA2], 0x8 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06FB3(cpu);                           /* call 0x006B */
    mem_write16(cpu, cpu->ds, 0x7B8A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B8A], ax */
L_fn_06F48_00006A:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_06FB3(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06FB3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06FB3_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06FB3_000011:;
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_026F5(cpu);                           /* call 0000:26F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->ax = (uint16_t)(port_in16(cpu, cpu->dx)); /* in ax, dx */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BA4)); /* mov dx, word ds:[0x7BA4] */
    { uint16_t _r = cpu->dx | mem_read16(cpu, cpu->ds, 0x7BA2); flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, word ds:[0x7BA2] */
    flags_logic16(cpu, cpu->dx & cpu->ax);   /* test dx, ax */
    if (cc_e(cpu)) goto L_fn_06FB3_00003D;   /* je 0x003D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_00003D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BA4)); /* push word ds:[0x7BA4] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C38(cpu);                           /* call 07C3:0008 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x7B9E, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B9E], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_026F5(cpu);                           /* call 0000:26F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BA2)); /* push word ds:[0x7BA2] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C38(cpu);                           /* call 07C3:0008 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x7B9C, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B9C], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_026F5(cpu);                           /* call 0000:26F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B9E)); /* mov ax, word ds:[0x7B9E] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7B9A, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B9A], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B9E)); /* mov ax, word ds:[0x7B9E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7B9A))); /* add ax, word ds:[0x7B9A] */
    mem_write16(cpu, cpu->ds, 0x7B98, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B98], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B9C)); /* mov ax, word ds:[0x7B9C] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7B96, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B96], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B9C)); /* mov ax, word ds:[0x7B9C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7B96))); /* add ax, word ds:[0x7B96] */
    mem_write16(cpu, cpu->ds, 0x7B94, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B94], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BA6)); /* mov ax, word ds:[0x7BA6] */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0693; cpu->ip = 0x00A5; recomp_div0("div16"); } } /* div bx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7B9E)); /* cmp ax, word ds:[0x7B9E] */
    if (cc_ae(cpu)) goto L_fn_06FB3_0000DB;  /* jae 0x00DB */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BA6)); /* mov ax, word ds:[0x7BA6] */
    cpu->dx = (uint16_t)(0x5);               /* mov dx, 0x5 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7B9E)); /* cmp ax, word ds:[0x7B9E] */
    if (cc_be(cpu)) goto L_fn_06FB3_0000DB;  /* jbe 0x00DB */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BA6)); /* mov ax, word ds:[0x7BA6] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0693; cpu->ip = 0x00C0; recomp_div0("div16"); } } /* div bx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7B9C)); /* cmp ax, word ds:[0x7B9C] */
    if (cc_ae(cpu)) goto L_fn_06FB3_0000DB;  /* jae 0x00DB */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BA6)); /* mov ax, word ds:[0x7BA6] */
    cpu->dx = (uint16_t)(0x5);               /* mov dx, 0x5 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7B9C)); /* cmp ax, word ds:[0x7B9C] */
    if (cc_be(cpu)) goto L_fn_06FB3_0000DB;  /* jbe 0x00DB */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_06FB3_0000DD;                  /* jmp 0x00DD */
L_fn_06FB3_0000DB:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_06FB3_0000DD:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06FB3_0000EC;   /* ja 0x00EC */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06FB3_0000EC:;
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax ^ 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, 0xF0 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ds, 0x7BA0); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ds:[0x7BA0] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB), 0x0); /* cmp word ds:[0xBB], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06FB3_000110;  /* jne 0x0110 */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_e(cpu)) goto L_fn_06FB3_000110;   /* je 0x0110 */
    mem_write16(cpu, cpu->ds, 0xBB, (uint16_t)(0x1)); /* mov word ds:[0xBB], 0x1 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_000110:;
    mem_write16(cpu, cpu->ds, 0xBB, (uint16_t)(cpu->bx)); /* mov word ds:[0xBB], bx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06FB3_000122;   /* ja 0x0122 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06FB3_000122:;
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax ^ 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, 0xF0 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ds, 0x7BA0); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ds:[0x7BA0] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_e(cpu)) goto L_fn_06FB3_000187;   /* je 0x0187 */
    flags_logic16(cpu, cpu->bx & 0xA0);      /* test bx, 0xA0 */
    if (cc_e(cpu)) goto L_fn_06FB3_00015E;   /* je 0x015E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF), 0x0); /* cmp word ds:[0xBF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06FB3_000152;  /* jne 0x0152 */
    mem_write16(cpu, cpu->ds, 0xBF, (uint16_t)(0x1)); /* mov word ds:[0xBF], 0x1 */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x1)); /* mov word ds:[0x9AB1], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_000152:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBD], ax */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_00015E:;
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x0)); /* mov word ds:[0x9AB1], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBD), 0x0); /* cmp word ds:[0xBD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_06FB3_00017B;  /* jne 0x017B */
    mem_write16(cpu, cpu->ds, 0xBD, (uint16_t)(0x1)); /* mov word ds:[0xBD], 0x1 */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_00017B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF], ax */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB1], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_000187:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF], ax */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB1], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBD], ax */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06FB3_0001A7;   /* ja 0x01A7 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06FB3_0001A7:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BA4)); /* push word ds:[0x7BA4] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C38(cpu);                           /* call 07C3:0008 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x7B9A)); /* cmp si, word ds:[0x7B9A] */
    if (cc_ge(cpu)) goto L_fn_06FB3_0001C1;  /* jge 0x01C1 */
    cpu->ax = (uint16_t)(0x4B);              /* mov ax, 0x4B */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_0001C1:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x7B98)); /* cmp si, word ds:[0x7B98] */
    if (cc_le(cpu)) goto L_fn_06FB3_0001CD;  /* jle 0x01CD */
    cpu->ax = (uint16_t)(0x4D);              /* mov ax, 0x4D */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_0001CD:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA4)); /* mov al, byte ds:[0xA4] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_026F5(cpu);                           /* call 0000:26F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BA2)); /* push word ds:[0x7BA2] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C38(cpu);                           /* call 07C3:0008 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7B96)); /* cmp di, word ds:[0x7B96] */
    if (cc_ge(cpu)) goto L_fn_06FB3_0001F5;  /* jge 0x01F5 */
    cpu->ax = (uint16_t)(0x48);              /* mov ax, 0x48 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_0001F5:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7B94)); /* cmp di, word ds:[0x7B94] */
    if (cc_le(cpu)) goto L_fn_06FB3_000201;  /* jle 0x0201 */
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06FB3_000201:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_070CA(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_070CA");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_070CA_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_070CA_00000B:;
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax ^ 0xF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, 0xF0 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ds, 0x7BA0); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ds:[0x7BA0] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_e(cpu)) goto L_fn_070CA_000070;   /* je 0x0070 */
    flags_logic16(cpu, cpu->bx & 0xA0);      /* test bx, 0xA0 */
    if (cc_e(cpu)) goto L_fn_070CA_000047;   /* je 0x0047 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF), 0x0); /* cmp word ds:[0xBF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_070CA_00003B;  /* jne 0x003B */
    mem_write16(cpu, cpu->ds, 0xBF, (uint16_t)(0x1)); /* mov word ds:[0xBF], 0x1 */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x1)); /* mov word ds:[0x9AB1], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_070CA_00003B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBD], ax */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_070CA_000047:;
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x0)); /* mov word ds:[0x9AB1], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBD), 0x0); /* cmp word ds:[0xBD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_070CA_000064;  /* jne 0x0064 */
    mem_write16(cpu, cpu->ds, 0xBD, (uint16_t)(0x1)); /* mov word ds:[0xBD], 0x1 */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_070CA_000064:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF], ax */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB1], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_070CA_000070:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF], ax */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB1], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBD], ax */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0714D(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_0714D");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0714D_00000D;   /* ja 0x000D */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0714D_00000D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BA4)); /* push word ds:[0x7BA4] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C38(cpu);                           /* call 07C3:0008 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x7B9A)); /* cmp si, word ds:[0x7B9A] */
    if (cc_ge(cpu)) goto L_fn_0714D_000027;  /* jge 0x0027 */
    cpu->ax = (uint16_t)(0x4B);              /* mov ax, 0x4B */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0714D_000027:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x7B98)); /* cmp si, word ds:[0x7B98] */
    if (cc_le(cpu)) goto L_fn_0714D_000033;  /* jle 0x0033 */
    cpu->ax = (uint16_t)(0x4D);              /* mov ax, 0x4D */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0714D_000033:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA4)); /* mov al, byte ds:[0xA4] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_026F5(cpu);                           /* call 0000:26F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BA2)); /* push word ds:[0x7BA2] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C38(cpu);                           /* call 07C3:0008 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7B96)); /* cmp di, word ds:[0x7B96] */
    if (cc_ge(cpu)) goto L_fn_0714D_00005B;  /* jge 0x005B */
    cpu->ax = (uint16_t)(0x48);              /* mov ax, 0x48 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0714D_00005B:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7B94)); /* cmp di, word ds:[0x7B94] */
    if (cc_le(cpu)) goto L_fn_0714D_000067;  /* jle 0x0067 */
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0714D_000067:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_071BA(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_071BA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_071BA_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_071BA_00000E:;
    mem_write16(cpu, cpu->ds, 0x7BCE, (uint16_t)(0xFFFF)); /* mov word ds:[0x7BCE], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x7BC4, (uint16_t)(0x1)); /* mov word ds:[0x7BC4], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0761E(cpu);                           /* call 0x0464 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_071EF(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_071EF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_071EF_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_071EF_000011:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCE)); /* cmp ax, word ds:[0x7BCE] */
    if (cc_ne(cpu)) goto L_fn_071EF_000027;  /* jne 0x0027 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BD0)); /* mov al, byte ds:[0x7BD0] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp al, byte ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_071EF_000027;  /* jne 0x0027 */
    goto L_fn_071EF_0000BD;                  /* jmp 0x00BD */
L_fn_071EF_000027:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAF)); /* mov ax, word ds:[0xAF] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_071EF_000038;   /* je 0x0038 */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06A12(cpu);                           /* call 0xF823 */
L_fn_071EF_000038:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x7BCE, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BCE], ax */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ds, 0x7BC2, (uint8_t)(cpu->al)); /* mov byte ds:[0x7BC2], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCE)); /* mov ax, word ds:[0x7BCE] */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
    mem_write8(cpu, cpu->ds, 0x7BC3, (uint8_t)(cpu->al)); /* mov byte ds:[0x7BC3], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCE)); /* mov ax, word ds:[0x7BCE] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_071EF_000080;   /* je 0x0080 */
    flags_cmp16(cpu, cpu->ax, 0x9);          /* cmp ax, 0x9 */
    if (cc_e(cpu)) goto L_fn_071EF_00008E;   /* je 0x008E */
    goto L_fn_071EF_00009C;                  /* jmp 0x009C */
L_fn_071EF_000080:;
    mem_write16(cpu, cpu->ds, 0x7BBE, (uint16_t)(0x5)); /* mov word ds:[0x7BBE], 0x5 */
    mem_write16(cpu, cpu->ds, 0x7BC0, (uint16_t)(0x0)); /* mov word ds:[0x7BC0], 0x0 */
    goto L_fn_071EF_0000A8;                  /* jmp 0x00A8 */
L_fn_071EF_00008E:;
    mem_write16(cpu, cpu->ds, 0x7BBE, (uint16_t)(0x6)); /* mov word ds:[0x7BBE], 0x6 */
    mem_write16(cpu, cpu->ds, 0x7BC0, (uint16_t)(0x5)); /* mov word ds:[0x7BC0], 0x5 */
    goto L_fn_071EF_0000A8;                  /* jmp 0x00A8 */
L_fn_071EF_00009C:;
    mem_write16(cpu, cpu->ds, 0x7BBE, (uint16_t)(0x0)); /* mov word ds:[0x7BBE], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7BC0, (uint16_t)(0x0)); /* mov word ds:[0x7BC0], 0x0 */
L_fn_071EF_0000A8:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    mem_write8(cpu, cpu->ds, 0x7BD0, (uint8_t)(cpu->al)); /* mov byte ds:[0x7BD0], al */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_071EF_0000BD;   /* je 0x00BD */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06939(cpu);                           /* call 0xF74A */
L_fn_071EF_0000BD:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_072B0(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_072B0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_072B0_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_072B0_000012:;
    { extern void settings_paint_under_cursor(CPU *cpu);
      settings_paint_under_cursor(cpu); }
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
    if (cc_e(cpu)) goto L_fn_072B0_000038;   /* je 0x0038 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10E25(cpu);                           /* call 10AE:0345 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_072B0_00005A;                  /* jmp 0x005A */
L_fn_072B0_000038:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BD0)); /* mov al, byte ds:[0x7BD0] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BCE)); /* push word ds:[0x7BCE] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_072B0_00005A:;
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07312(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07312");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07312_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07312_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC1)); /* mov ax, word ds:[0xC1] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC3)); /* mov ax, word ds:[0xC3] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC5)); /* mov ax, word ds:[0xC5] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC7)); /* mov ax, word ds:[0xC7] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B8A), 0x0); /* cmp word ds:[0x7B8A], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_000097;   /* je 0x0097 */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_070CA(cpu);                           /* call 0xFDB8 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0x0); /* cmp byte ss:[bp+-0x1], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_00005A;   /* je 0x005A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5), 0x0); /* cmp word ds:[0xA5], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07312_00005A;  /* jne 0x005A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_000051;   /* je 0x0051 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0772B(cpu);                           /* call 0x0419 */
L_fn_07312_000051:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07312_00005A:;
    mem_write16(cpu, cpu->ds, 0xA5, (uint16_t)(0x0)); /* mov word ds:[0xA5], 0x0 */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0714D(cpu);                           /* call 0xFE3B */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0x0); /* cmp byte ss:[bp+-0x1], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_000097;   /* je 0x0097 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0xFF); /* cmp byte ss:[bp+-0x1], 0xFF */
    if (cc_ne(cpu)) goto L_fn_07312_000088;  /* jne 0x0088 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA7), 0x0); /* cmp word ds:[0xA7], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_000097;   /* je 0x0097 */
    mem_write16(cpu, cpu->ds, 0xA7, (uint16_t)(0x0)); /* mov word ds:[0xA7], 0x0 */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
L_fn_07312_000088:;
    mem_write16(cpu, cpu->ds, 0xA7, (uint16_t)(0x1)); /* mov word ds:[0xA7], 0x1 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07312_000097:;
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    { uint8_t _r = cpu->al & 0x80; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x80 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x2], al */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)) & 0x7F; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(_r)); } /* and byte ss:[bp+-0x1], 0x7F */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0x0); /* cmp byte ss:[bp+-0x1], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07312_0000B1;  /* jne 0x00B1 */
    goto L_fn_07312_000146;                  /* jmp 0x0146 */
L_fn_07312_0000B1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_0000BD;   /* je 0x00BD */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0772B(cpu);                           /* call 0x0419 */
L_fn_07312_0000BD:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_07312_0000CA;                  /* jmp 0x00CA */
L_fn_07312_0000C1:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0xA))); /* mov al, byte ss:[bp+si+-0xA] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* cmp al, byte ss:[bp+-0x1] */
    if (cc_e(cpu)) goto L_fn_07312_0000CF;   /* je 0x00CF */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_07312_0000CA:;
    flags_cmp16(cpu, cpu->si, 0x8);          /* cmp si, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_07312_0000C1;   /* jl 0x00C1 */
L_fn_07312_0000CF:;
    flags_cmp16(cpu, cpu->si, 0x8);          /* cmp si, 0x8 */
    if (cc_ge(cpu)) goto L_fn_07312_000107;  /* jge 0x0107 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA7), 0x0); /* cmp word ds:[0xA7], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07312_000107;  /* jne 0x0107 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp byte ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_0000F5;   /* je 0x00F5 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BAA)); /* cmp ax, word ds:[0x7BAA] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_07312_000097;  /* jne 0x0097 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
L_fn_07312_0000F5:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ds, 0x7BAA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BAA], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
L_fn_07312_000107:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp byte ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_07312_000129;   /* je 0x0129 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BA8), 0x0); /* cmp word ds:[0x7BA8], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_07312_000097;   /* je 0x0097 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0x39); /* cmp byte ss:[bp+-0x1], 0x39 */
    if (cc_e(cpu)) goto L_fn_07312_00011D;   /* je 0x011D */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
L_fn_07312_00011D:;
    mem_write16(cpu, cpu->ds, 0x7BA8, (uint16_t)(0x0)); /* mov word ds:[0x7BA8], 0x0 */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
L_fn_07312_000129:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 0x39); /* cmp byte ss:[bp+-0x1], 0x39 */
    if (cc_ne(cpu)) goto L_fn_07312_000135;  /* jne 0x0135 */
    mem_write16(cpu, cpu->ds, 0x7BA8, (uint16_t)(0x1)); /* mov word ds:[0x7BA8], 0x1 */
L_fn_07312_000135:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
    goto L_fn_07312_000146;                  /* jmp 0x0146 */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000097;                  /* jmp 0x0097 */
L_fn_07312_000146:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07312_00015A;   /* ja 0x015A */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
    goto L_fn_07312_00015A;                  /* jmp 0x015A */
L_fn_07312_00015A:;
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07312(cpu);                           /* call 0x0000 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_07312_00015A;  /* jne 0x015A */
L_fn_07312_000162:;
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_070CA(cpu);                           /* call 0xFDB8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_07312_000175;  /* jne 0x0175 */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07312(cpu);                           /* call 0x0000 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_07312_000162;   /* je 0x0162 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    RECOMP_TICK(cpu);
    goto L_fn_07312_000162;                  /* jmp 0x0162 */
L_fn_07312_000175:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07488(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07488");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07488_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07488_000011:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x3533)); /* mov word ss:[bp+-0x18], 0x3533 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A35(cpu);                           /* call 0000:2A35 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00003D;  /* jne 0x003D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00003D;  /* jne 0x003D */
    goto L_fn_07488_000115;                  /* jmp 0x0115 */
L_fn_07488_00003D:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x0)); /* mov word ss:[bp+-0x18], 0x0 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x0); /* cmp word ss:[bp+-0x18], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00005E;  /* jne 0x005E */
    goto L_fn_07488_00010B;                  /* jmp 0x010B */
L_fn_07488_00005E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x2)); /* mov word ss:[bp+-0x18], 0x2 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x7)); /* mov word ss:[bp+-0x18], 0x7 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x27F)); /* mov word ss:[bp+-0x12], 0x27F */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x8)); /* mov word ss:[bp+-0x18], 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0xC7)); /* mov word ss:[bp+-0x12], 0xC7 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4)); /* mov word ss:[bp+-0x18], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x140)); /* mov word ss:[bp+-0x14], 0x140 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x64)); /* mov word ss:[bp+-0x12], 0x64 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x1A)); /* mov word ss:[bp+-0x18], 0x1A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x19)); /* mov word ss:[bp+-0x16], 0x19 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x19)); /* mov word ss:[bp+-0x14], 0x19 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x32)); /* mov word ss:[bp+-0x12], 0x32 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_02A04(cpu);                           /* call 0000:2A04 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x1)); /* mov word ds:[0x7BAC], 0x1 */
    goto L_fn_07488_00011B;                  /* jmp 0x011B */
L_fn_07488_00010B:;
    mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x0)); /* mov word ds:[0x7BAC], 0x0 */
    goto L_fn_07488_00011B;                  /* jmp 0x011B */
    goto L_fn_07488_00011B;                  /* jmp 0x011B */
L_fn_07488_000115:;
    mem_write16(cpu, cpu->ds, 0x7BAC, (uint16_t)(0x0)); /* mov word ds:[0x7BAC], 0x0 */
L_fn_07488_00011B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BAC)); /* mov ax, word ds:[0x7BAC] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07488_00012D;   /* ja 0x012D */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07488_00012D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_e(cpu)) goto L_fn_07488_000149;   /* je 0x0149 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    mouse_int33(cpu);                        /* int 0x33 */
    mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(cpu->bx)); /* mov word ds:[0x9A], bx */
    mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)(cpu->cx)); /* mov word ds:[0x7BB0], cx */
    { int16_t _v = (int16_t)mem_read16(cpu, cpu->ds, 0x7BB0); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)((uint16_t)_r)); } } /* sar word ds:[0x7BB0], 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BAE, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BAE], dx */
L_fn_07488_000149:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07488_000155;   /* ja 0x0155 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07488_000155:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07488_00015F;  /* jne 0x015F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07488_00015F:;
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075AA(cpu);                           /* call 0x0122 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x1); /* test word ds:[0x9A], 0x1 */
    if (cc_e(cpu)) goto L_fn_07488_000175;   /* je 0x0175 */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07488_000175:;
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x0)); /* mov word ds:[0x9AAF], 0x0 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x2); /* test word ds:[0x9A], 0x2 */
    if (cc_e(cpu)) goto L_fn_07488_00018D;   /* je 0x018D */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x1)); /* mov word ds:[0x9AB1], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07488_00018D:;
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x0)); /* mov word ds:[0x9AB1], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_075AA(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_075AA");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_075AA_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_075AA_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_e(cpu)) goto L_fn_075AA_000027;   /* je 0x0027 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    mouse_int33(cpu);                        /* int 0x33 */
    mem_write16(cpu, cpu->ds, 0x9A, (uint16_t)(cpu->bx)); /* mov word ds:[0x9A], bx */
    mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)(cpu->cx)); /* mov word ds:[0x7BB0], cx */
    { int16_t _v = (int16_t)mem_read16(cpu, cpu->ds, 0x7BB0); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); mem_write16(cpu, cpu->ds, 0x7BB0, (uint16_t)((uint16_t)_r)); } } /* sar word ds:[0x7BB0], 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BAE, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BAE], dx */
L_fn_075AA_000027:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_075D2(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_075D2");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_075D2_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_075D2_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_075D2_000015;  /* jne 0x0015 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_075D2_000015:;
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075AA(cpu);                           /* call 0xFFD8 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x1); /* test word ds:[0x9A], 0x1 */
    if (cc_e(cpu)) goto L_fn_075D2_00002B;   /* je 0x002B */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x1)); /* mov word ds:[0x9AAF], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_075D2_00002B:;
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(0x0)); /* mov word ds:[0x9AAF], 0x0 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x9A) & 0x2); /* test word ds:[0x9A], 0x2 */
    if (cc_e(cpu)) goto L_fn_075D2_000043;   /* je 0x0043 */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x1)); /* mov word ds:[0x9AB1], 0x1 */
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_075D2_000043:;
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(0x0)); /* mov word ds:[0x9AB1], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0761E(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_0761E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0761E_000018;   /* ja 0x0018 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0761E_000018:;
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_e(cpu)) goto L_fn_0761E_000030;   /* je 0x0030 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov cx, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    mouse_int33(cpu);                        /* int 0x33 */
L_fn_0761E_000030:;
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->bx)); /* mov word ds:[0x7BBA], bx */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->si)); /* mov word ds:[0x7BBC], si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0765B(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_0765B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0765B_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0765B_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ds, 0x7BC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BC6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0x7BC8, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BC8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ds, 0x7BCA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BCA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ds, 0x7BCC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BCC], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07683(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07683");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1E)); /* sub sp, 0x1E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07683_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07683_000011:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x13D);             /* mov ax, 0x13D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x3C6D, (uint16_t)(cpu->dx)); /* mov word ds:[0x3C6D], dx */
    mem_write16(cpu, cpu->ds, 0x3C6B, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C6B], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x3C6D); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x3C6D] */
    if (cc_ne(cpu)) goto L_fn_07683_000037;  /* jne 0x0037 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07683_000037:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1E)); /* lea ax, word ss:[bp+-0x1E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05C2B(cpu);                           /* call 0000:5C2B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6D)); /* push word ds:[0x3C6D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6B)); /* push word ds:[0x3C6B] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x91D9);            /* mov ax, 0x91D9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6D)); /* push word ds:[0x3C6D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6B)); /* push word ds:[0x3C6B] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2A79F(cpu);                           /* call 28FF:17AF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov ax, word ds:[0x3C5A] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x91D9)); /* push word ds:[0x91D9] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B3C(cpu);                           /* call 0000:1B3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    mem_write16(cpu, cpu->ds, 0x94, (uint16_t)(0x0)); /* mov word ds:[0x94], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7BB6, (uint16_t)(0x0)); /* mov word ds:[0x7BB6], 0x0 */
    mem_write16(cpu, cpu->ds, 0x96, (uint16_t)(0x1)); /* mov word ds:[0x96], 0x1 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07683_0000B3;   /* ja 0x00B3 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07683_0000B3:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C6B)); /* mov ax, word ds:[0x3C6B] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x3C6D); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x3C6D] */
    if (cc_e(cpu)) goto L_fn_07683_0000D8;   /* je 0x00D8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6D)); /* push word ds:[0x3C6D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6B)); /* push word ds:[0x3C6B] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x3C6D, (uint16_t)(0x0)); /* mov word ds:[0x3C6D], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C6B, (uint16_t)(0x0)); /* mov word ds:[0x3C6B], 0x0 */
L_fn_07683_0000D8:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_07683_00010F;   /* je 0x010F */
    mem_write16(cpu, cpu->ds, 0x96, (uint16_t)(0x0)); /* mov word ds:[0x96], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9AAD);            /* mov ax, 0x9AAD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BB4)); /* push word ds:[0x7BB4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BB2)); /* push word ds:[0x7BB2] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_07683_00010F:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0772B(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_0772B");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0772B_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0772B_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C6B)); /* mov ax, word ds:[0x3C6B] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x3C6D); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x3C6D] */
    if (cc_e(cpu)) goto L_fn_0772B_000030;   /* je 0x0030 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6D)); /* push word ds:[0x3C6D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6B)); /* push word ds:[0x3C6B] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x3C6D, (uint16_t)(0x0)); /* mov word ds:[0x3C6D], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C6B, (uint16_t)(0x0)); /* mov word ds:[0x3C6B], 0x0 */
L_fn_0772B_000030:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_e(cpu)) goto L_fn_0772B_000067;   /* je 0x0067 */
    mem_write16(cpu, cpu->ds, 0x96, (uint16_t)(0x0)); /* mov word ds:[0x96], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9AAD);            /* mov ax, 0x9AAD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BB4)); /* push word ds:[0x7BB4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BB2)); /* push word ds:[0x7BB2] */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0772B_000067:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07793(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07793");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07793_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07793_000013:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x1], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07793_00004E;  /* jne 0x004E */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_075D2(cpu);                           /* call 0xFE3F */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BAC), 0x0); /* cmp word ds:[0x7BAC], 0x0 */
    if (cc_e(cpu)) goto L_fn_07793_00009A;   /* je 0x009A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BB0)); /* cmp ax, word ds:[0x7BB0] */
    if (cc_ne(cpu)) goto L_fn_07793_00003E;  /* jne 0x003E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BAE)); /* cmp ax, word ds:[0x7BAE] */
    if (cc_e(cpu)) goto L_fn_07793_00009A;   /* je 0x009A */
L_fn_07793_00003E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BB0)); /* mov ax, word ds:[0x7BB0] */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BAE)); /* mov ax, word ds:[0x7BAE] */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
    goto L_fn_07793_00009A;                  /* jmp 0x009A */
    goto L_fn_07793_00009A;                  /* jmp 0x009A */
L_fn_07793_00004E:;
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07BA2(cpu);                           /* call 07AC:00E2 */
    { uint16_t _r = cpu->ax & 0x7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_07793_000061;   /* je 0x0061 */
    flags_cmp16(cpu, cpu->di, 0x1D);         /* cmp di, 0x1D */
    if (cc_ne(cpu)) goto L_fn_07793_000068;  /* jne 0x0068 */
L_fn_07793_000061:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9A), 0x0); /* cmp word ds:[0x9A], 0x0 */
    if (cc_e(cpu)) goto L_fn_07793_000072;   /* je 0x0072 */
L_fn_07793_000068:;
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0772B(cpu);                           /* call 0xFF98 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07793_000072:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_07793_000079;  /* jne 0x0079 */
    goto L_fn_07793_000232;                  /* jmp 0x0232 */
L_fn_07793_000079:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(cpu->di)); /* mov word ds:[0x9AB3], di */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B4E7(cpu);                           /* call 0B29:0257 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB3], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07793_00009A:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_07793_0000A5;   /* je 0x00A5 */
    goto L_fn_07793_00015F;                  /* jmp 0x015F */
L_fn_07793_0000A5:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07793_0000B5;  /* jne 0x00B5 */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07312(cpu);                           /* call 0xFB7F */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    goto L_fn_07793_0000B9;                  /* jmp 0x00B9 */
L_fn_07793_0000B5:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0xFF)); /* mov byte ss:[bp+-0x1], 0xFF */
L_fn_07793_0000B9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0); /* cmp word ds:[0x429E], 0x0 */
    if (cc_e(cpu)) goto L_fn_07793_0000C3;   /* je 0x00C3 */
    goto L_fn_07793_000142;                  /* jmp 0x0142 */
L_fn_07793_0000C3:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, 0x4B);         /* cmp ax, 0x4B */
    if (cc_e(cpu)) goto L_fn_07793_00010A;   /* je 0x010A */
    if (cc_g(cpu)) goto L_fn_07793_0000DA;   /* jg 0x00DA */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_07793_0000E6;   /* je 0x00E6 */
    flags_cmp16(cpu, cpu->ax, 0x48);         /* cmp ax, 0x48 */
    if (cc_e(cpu)) goto L_fn_07793_00012E;   /* je 0x012E */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
L_fn_07793_0000DA:;
    flags_cmp16(cpu, cpu->ax, 0x4D);         /* cmp ax, 0x4D */
    if (cc_e(cpu)) goto L_fn_07793_0000F8;   /* je 0x00F8 */
    flags_cmp16(cpu, cpu->ax, 0x50);         /* cmp ax, 0x50 */
    if (cc_e(cpu)) goto L_fn_07793_00011C;   /* je 0x011C */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
L_fn_07793_0000E6:;
    mem_write16(cpu, cpu->ds, 0xC9, (uint16_t)(0x0)); /* mov word ds:[0xC9], 0x0 */
    mem_write16(cpu, cpu->ds, 0xCB, (uint16_t)(0x0)); /* mov word ds:[0xCB], 0x0 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x1], 0x0 */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
L_fn_07793_0000F8:;
    mem_write16(cpu, cpu->ds, 0xC9, (uint16_t)(0x10)); /* mov word ds:[0xC9], 0x10 */
    mem_write16(cpu, cpu->ds, 0xCB, (uint16_t)(0x0)); /* mov word ds:[0xCB], 0x0 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x1], 0x0 */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
L_fn_07793_00010A:;
    mem_write16(cpu, cpu->ds, 0xC9, (uint16_t)(0xFFF0)); /* mov word ds:[0xC9], 0xFFF0 */
    mem_write16(cpu, cpu->ds, 0xCB, (uint16_t)(0x0)); /* mov word ds:[0xCB], 0x0 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x1], 0x0 */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
L_fn_07793_00011C:;
    mem_write16(cpu, cpu->ds, 0xC9, (uint16_t)(0x0)); /* mov word ds:[0xC9], 0x0 */
    mem_write16(cpu, cpu->ds, 0xCB, (uint16_t)(0xA)); /* mov word ds:[0xCB], 0xA */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x1], 0x0 */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
L_fn_07793_00012E:;
    mem_write16(cpu, cpu->ds, 0xC9, (uint16_t)(0x0)); /* mov word ds:[0xC9], 0x0 */
    mem_write16(cpu, cpu->ds, 0xCB, (uint16_t)(0xFFF6)); /* mov word ds:[0xCB], 0xFFF6 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x1], 0x0 */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
    goto L_fn_07793_00014A;                  /* jmp 0x014A */
L_fn_07793_000142:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xCB, (uint16_t)(cpu->ax)); /* mov word ds:[0xCB], ax */
    mem_write16(cpu, cpu->ds, 0xC9, (uint16_t)(cpu->ax)); /* mov word ds:[0xC9], ax */
L_fn_07793_00014A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xC9)); /* mov ax, word ds:[0xC9] */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->ax))); /* add word ds:[0x7BBA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCB)); /* mov ax, word ds:[0xCB] */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC), cpu->ax))); /* add word ds:[0x7BBC], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB3], ax */
L_fn_07793_00015F:;
    cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C11(cpu);                           /* call 07AC:0151 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_07793_000175;   /* je 0x0175 */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x39)); /* mov word ds:[0x9AB3], 0x39 */
L_fn_07793_000175:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x39); /* cmp word ds:[0x9AB3], 0x39 */
    if (cc_ne(cpu)) goto L_fn_07793_000181;  /* jne 0x0181 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_07793_000183;                  /* jmp 0x0183 */
L_fn_07793_000181:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_07793_000183:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_07793_0001E2;  /* jne 0x01E2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xD1), 0x0); /* cmp word ds:[0xD1], 0x0 */
    if (cc_e(cpu)) goto L_fn_07793_000208;   /* je 0x0208 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB29(cpu);                           /* call 0B29:0899 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x9ABD)); /* cmp ax, word ds:[0x9ABD] */
    if (cc_ne(cpu)) goto L_fn_07793_000208;  /* jne 0x0208 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xCD))); /* sub dx, word ds:[0xCD] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xCF), 16)); /* sbb ax, word ds:[0xCF] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_g(cpu)) goto L_fn_07793_0001CA;   /* jg 0x01CA */
    if (cc_l(cpu)) goto L_fn_07793_0001C2;   /* jl 0x01C2 */
    flags_cmp16(cpu, cpu->dx, 0x9);          /* cmp dx, 0x9 */
    if (cc_ae(cpu)) goto L_fn_07793_0001CA;  /* jae 0x01CA */
L_fn_07793_0001C2:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x2)); /* mov word ds:[0x9ABB], 0x2 */
    goto L_fn_07793_0001D0;                  /* jmp 0x01D0 */
L_fn_07793_0001CA:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
L_fn_07793_0001D0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->ds, 0xCF, (uint16_t)(cpu->ax)); /* mov word ds:[0xCF], ax */
    mem_write16(cpu, cpu->ds, 0xCD, (uint16_t)(cpu->dx)); /* mov word ds:[0xCD], dx */
    goto L_fn_07793_000208;                  /* jmp 0x0208 */
    goto L_fn_07793_000208;                  /* jmp 0x0208 */
L_fn_07793_0001E2:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_07793_000208;   /* je 0x0208 */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->si)); /* mov word ds:[0x9AAF], si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xD1), 0x0); /* cmp word ds:[0xD1], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07793_000208;  /* jne 0x0208 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB29(cpu);                           /* call 0B29:0899 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(cpu->ax)); /* mov word ds:[0x9ABD], ax */
L_fn_07793_000208:;
    mem_write16(cpu, cpu->ds, 0xD1, (uint16_t)(cpu->si)); /* mov word ds:[0xD1], si */
    mem_write16(cpu, cpu->ds, 0x9AB9, (uint16_t)(0x0)); /* mov word ds:[0x9AB9], 0x0 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_079CB(cpu);                           /* call 0x0238 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
    push16(cpu, SEG_0693);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0761E(cpu);                           /* call 0xFE8B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    mem_write16(cpu, cpu->ds, 0x9AB5, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB5], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
    mem_write16(cpu, cpu->ds, 0x9AB7, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB7], ax */
L_fn_07793_000232:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07793_000245;   /* ja 0x0245 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07793_000245:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BC6)); /* mov ax, word ds:[0x7BC6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* add ax, word ds:[0x7BC0] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BC8)); /* mov ax, word ds:[0x7BC8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* add ax, word ds:[0x7BBE] */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCA)); /* mov ax, word ds:[0x7BCA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* add ax, word ds:[0x7BC0] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFB)); /* add ax, 0xFFFB */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov dx, word ds:[0x7BCC] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x7BBE))); /* add dx, word ds:[0x7BBE] */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->cx); /* cmp word ds:[0x7BBA], cx */
    if (cc_g(cpu)) goto L_fn_07793_000286;   /* jg 0x0286 */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->cx)); /* mov word ds:[0x7BBA], cx */
    mem_write16(cpu, cpu->ds, 0x9AB9, (uint16_t)(0x1)); /* mov word ds:[0x9AB9], 0x1 */
    goto L_fn_07793_000296;                  /* jmp 0x0296 */
L_fn_07793_000286:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di); /* cmp word ds:[0x7BBA], di */
    if (cc_l(cpu)) goto L_fn_07793_000296;   /* jl 0x0296 */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->di)); /* mov word ds:[0x7BBA], di */
    mem_write16(cpu, cpu->ds, 0x9AB9, (uint16_t)(0x1)); /* mov word ds:[0x9AB9], 0x1 */
L_fn_07793_000296:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC), cpu->bx); /* cmp word ds:[0x7BBC], bx */
    if (cc_g(cpu)) goto L_fn_07793_0002A3;   /* jg 0x02A3 */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->bx)); /* mov word ds:[0x7BBC], bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07793_0002A3:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC), cpu->si); /* cmp word ds:[0x7BBC], si */
    if (cc_l(cpu)) goto L_fn_07793_0002AD;   /* jl 0x02AD */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->si)); /* mov word ds:[0x7BBC], si */
L_fn_07793_0002AD:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07793_0002BB;   /* ja 0x02BB */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07793_0002BB:;
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C11(cpu);                           /* call 07AC:0151 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2A);              /* mov ax, 0x2A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07C11(cpu);                           /* call 07AC:0151 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    { uint16_t _r = cpu->dx | cpu->ax; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, ax */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07793_0002E5;   /* ja 0x02E5 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07793_0002E5:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB1], ax */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x9C, (uint16_t)(cpu->ax)); /* mov word ds:[0x9C], ax */
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(cpu->ax)); /* mov word ds:[0x9ABB], ax */
    mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(0xFFFF)); /* mov word ds:[0x9ABD], 0xFFFF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

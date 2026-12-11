#include "recomp_all.h"

void fn_033BB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_033BB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03488(cpu);                           /* call 0x00CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_033BB_000035;   /* je 0x0035 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)) & 0x2); /* test word ss:[bp+0xA], 0x2 */
    if (cc_e(cpu)) goto L_fn_033BB_000028;   /* je 0x0028 */
    flags_logic16(cpu, cpu->dx & 0x1);       /* test dx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_033BB_00002C;  /* jne 0x002C */
L_fn_033BB_000028:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_033BB_000035;                  /* jmp 0x0035 */
L_fn_033BB_00002C:;
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x5)); /* mov word ds:[0x7F], 0x5 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
L_fn_033BB_000035:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_033F2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_033F2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->bp);                    /* push bp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->ax)); /* sub ax, ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(0xA);               /* mov cx, 0xA */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    cpu->di = (uint16_t)(0x7523);            /* mov di, 0x7523 */
L_fn_033F2_000016:;
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov bl, byte es:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)) & 0x1); /* test byte ds:[bx+di], 0x1 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_033F2_000016;  /* jne 0x0016 */
    cpu->bp = (uint16_t)(0x0);               /* mov bp, 0x0 */
    flags_cmp8(cpu, cpu->bl, 0x2B);          /* cmp bl, 0x2B */
    if (cc_e(cpu)) goto L_fn_033F2_00002D;   /* je 0x002D */
    flags_cmp8(cpu, cpu->bl, 0x2D);          /* cmp bl, 0x2D */
    if (cc_ne(cpu)) goto L_fn_033F2_000031;  /* jne 0x0031 */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
L_fn_033F2_00002D:;
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov bl, byte es:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_033F2_000031:;
    flags_cmp8(cpu, cpu->bl, 0x39);          /* cmp bl, 0x39 */
    if (cc_a(cpu)) goto L_fn_033F2_000065;   /* ja 0x0065 */
    cpu->bl = (uint8_t)(flags_sub8(cpu, cpu->bl, 0x30)); /* sub bl, 0x30 */
    if (cc_b(cpu)) goto L_fn_033F2_000065;   /* jb 0x0065 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->dl = (uint8_t)(flags_adc(cpu, cpu->dl, cpu->dh, 8)); /* adc dl, dh */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_033F2_00002D;   /* je 0x002D */
    goto L_fn_033F2_000057;                  /* jmp 0x0057 */
L_fn_033F2_000045:;
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->cx = (uint16_t)(0xA);               /* mov cx, 0xA */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->di); cpu->di = (uint16_t)(_t); } /* xchg ax, di */
    { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg cx, dx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->di); cpu->di = (uint16_t)(_t); } /* xchg ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, cpu->cx, 16)); /* adc dx, cx */
L_fn_033F2_000057:;
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov bl, byte es:[si] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp8(cpu, cpu->bl, 0x39);          /* cmp bl, 0x39 */
    if (cc_a(cpu)) goto L_fn_033F2_000065;   /* ja 0x0065 */
    cpu->bl = (uint8_t)(flags_sub8(cpu, cpu->bl, 0x30)); /* sub bl, 0x30 */
    RECOMP_TICK(cpu);
    if (cc_ae(cpu)) goto L_fn_033F2_000045;  /* jae 0x0045 */
L_fn_033F2_000065:;
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
    if (cc_l(cpu)) goto L_fn_033F2_00006F;   /* jl 0x006F */
    cpu->dx = (uint16_t)(flags_sub16(cpu, 0, cpu->dx)); /* neg dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
L_fn_033F2_00006F:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03467(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03467");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_033F2(cpu);                           /* call 0xFF8B */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03478(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03478");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ah, byte ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03488(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03488");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x43);               /* mov ah, 0x43 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_03488_000017;   /* jb 0x0017 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    goto L_fn_03488_00001B;                  /* jmp 0x001B */
L_fn_03488_000017:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xE483 */
L_fn_03488_00001B:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_034A5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_034A5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp dx, word ds:[0x77C0] */
    if (cc_b(cpu)) goto L_fn_034A5_000015;   /* jb 0x0015 */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xE466 */
    goto L_fn_034A5_000026;                  /* jmp 0x0026 */
L_fn_034A5_000015:;
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(0x0)); /* mov word ds:[bx+0x77C2], 0x0 */
    push16(cpu, cpu->dx);                    /* push dx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_034CD(cpu);                           /* call 0x0028 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_034A5_000026:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_034CD(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_034CD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_034CD_000018;   /* jb 0x0018 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(0x0)); /* mov word ds:[bx+0x77C2], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_034CD_00001C;                  /* jmp 0x001C */
L_fn_034CD_000018:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xE43E */
L_fn_034CD_00001C:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_034EB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_034EB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(0x5);               /* mov di, 0x5 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7694)); /* mov word ss:[bp+-0x4], 0x7694 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp di, word ds:[0x77C0] */
    if (cc_ae(cpu)) goto L_fn_034EB_000045;  /* jae 0x0045 */
L_fn_034EB_00001B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp byte es:[bx+0x4], 0x0 */
    if (cc_l(cpu)) goto L_fn_034EB_00003A;   /* jl 0x003A */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03F37(cpu);                           /* call 0x0A4C */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_034EB_000039;   /* je 0x0039 */
    cpu->si = (uint16_t)(0xD8F1);            /* mov si, 0xD8F1 */
    goto L_fn_034EB_00003A;                  /* jmp 0x003A */
L_fn_034EB_000039:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_034EB_00003A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x14))); /* add word ss:[bp+-0x4], 0x14 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp di, word ds:[0x77C0] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_034EB_00001B;   /* jb 0x001B */
L_fn_034EB_000045:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_034EB_00004E;  /* jge 0x004E */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_034EB_000050;                  /* jmp 0x0050 */
L_fn_034EB_00004E:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
L_fn_034EB_000050:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03541(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03541");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_g(cpu)) goto L_fn_03541_00001C;   /* jg 0x001C */
    if (cc_l(cpu)) goto L_fn_03541_000012;   /* jl 0x0012 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_ae(cpu)) goto L_fn_03541_00001C;  /* jae 0x001C */
L_fn_03541_000012:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+0x8], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+0x6], 0x0 */
L_fn_03541_00001C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xE1FA */
    mem_write16(cpu, cpu->ds, 0xCE18, (uint16_t)(cpu->ax)); /* mov word ds:[0xCE18], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xE1EB */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xE1FA */
    mem_write16(cpu, cpu->ds, 0xCE1A, (uint16_t)(cpu->ax)); /* mov word ds:[0xCE1A], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xE1EB */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x88F8);            /* mov dx, 0x88F8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xE1EB */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ds, 0xCE22, (uint16_t)(cpu->ax)); /* mov word ds:[0xCE22], ax */
    mem_write16(cpu, cpu->ds, 0xCE22, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCE22), 0x46))); /* add word ds:[0xCE22], 0x46 */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->dx = (uint16_t)(0x5B5);             /* mov dx, 0x5B5 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x88F8);            /* mov dx, 0x88F8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xE1FA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
L_fn_03541_0000AB:;
    cpu->cx = (uint16_t)(0x2238);            /* mov cx, 0x2238 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0xCE22) & 0x3); /* test word ds:[0xCE22], 0x3 */
    if (cc_ne(cpu)) goto L_fn_03541_0000B9;  /* jne 0x00B9 */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 0x18)); /* add cx, 0x18 */
L_fn_03541_0000B9:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp dx, word ss:[bp+0x8] */
    if (cc_l(cpu)) goto L_fn_03541_0000C8;   /* jl 0x00C8 */
    if (cc_g(cpu)) goto L_fn_03541_0000E1;   /* jg 0x00E1 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
    if (cc_a(cpu)) goto L_fn_03541_0000E1;   /* ja 0x00E1 */
L_fn_03541_0000C8:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->bx = (uint16_t)(0x18);              /* mov bx, 0x18 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x00CE; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCE22, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCE22), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCE22] */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), cpu->ax))); /* sub word ss:[bp+0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->dx, 16))); /* sbb word ss:[bp+0x8], dx */
    RECOMP_TICK(cpu);
    goto L_fn_03541_0000AB;                  /* jmp 0x00AB */
L_fn_03541_0000E1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x0); /* cmp word ss:[bp+0xA], 0x0 */
    if (cc_e(cpu)) goto L_fn_03541_000131;   /* je 0x0131 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B4C), 0x0); /* cmp word ds:[0x7B4C], 0x0 */
    if (cc_e(cpu)) goto L_fn_03541_000131;   /* je 0x0131 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xE1FA */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xE1EB */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCE22)); /* mov ax, word ds:[0xCE22] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFBA)); /* add ax, 0xFFBA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06655(cpu);                           /* call 0x3114 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_03541_000131;   /* je 0x0131 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1))); /* add word ss:[bp+0x6], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0, 16))); /* adc word ss:[bp+0x8], 0x0 */
    mem_write16(cpu, cpu->ds, 0xCE28, (uint16_t)(0x1)); /* mov word ds:[0xCE28], 0x1 */
    goto L_fn_03541_000137;                  /* jmp 0x0137 */
L_fn_03541_000131:;
    mem_write16(cpu, cpu->ds, 0xCE28, (uint16_t)(0x0)); /* mov word ds:[0xCE28], 0x0 */
L_fn_03541_000137:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0173B(cpu);                           /* call 0xE1FA */
    mem_write16(cpu, cpu->ds, 0xCE1C, (uint16_t)(cpu->ax)); /* mov word ds:[0xCE1C], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0172C(cpu);                           /* call 0xE1EB */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    mem_write16(cpu, cpu->ds, 0xCE26, (uint16_t)(cpu->ax)); /* mov word ds:[0xCE26], ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x016F; recomp_div0("div16"); } } /* div bx */
    mem_write16(cpu, cpu->ds, 0xCE24, (uint16_t)(cpu->dx)); /* mov word ds:[0xCE24], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1))); /* add word ss:[bp+0x6], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0, 16))); /* adc word ss:[bp+0x8], 0x0 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0xCE22) & 0x3); /* test word ds:[0xCE22], 0x3 */
    if (cc_ne(cpu)) goto L_fn_03541_0001B7;  /* jne 0x01B7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_l(cpu)) goto L_fn_03541_00019D;   /* jl 0x019D */
    if (cc_g(cpu)) goto L_fn_03541_000193;   /* jg 0x0193 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3C); /* cmp word ss:[bp+0x6], 0x3C */
    if (cc_be(cpu)) goto L_fn_03541_00019D;  /* jbe 0x019D */
L_fn_03541_000193:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1))); /* sub word ss:[bp+0x6], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0, 16))); /* sbb word ss:[bp+0x8], 0x0 */
    goto L_fn_03541_0001B7;                  /* jmp 0x01B7 */
L_fn_03541_00019D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_03541_0001B7;  /* jne 0x01B7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3C); /* cmp word ss:[bp+0x6], 0x3C */
    if (cc_ne(cpu)) goto L_fn_03541_0001B7;  /* jne 0x01B7 */
    mem_write16(cpu, cpu->ds, 0xCE20, (uint16_t)(0x1)); /* mov word ds:[0xCE20], 0x1 */
    mem_write16(cpu, cpu->ds, 0xCE1E, (uint16_t)(0x1D)); /* mov word ds:[0xCE1E], 0x1D */
    goto L_fn_03541_0001EF;                  /* jmp 0x01EF */
L_fn_03541_0001B7:;
    mem_write16(cpu, cpu->ds, 0xCE20, (uint16_t)(0x0)); /* mov word ds:[0xCE20], 0x0 */
    goto L_fn_03541_0001D3;                  /* jmp 0x01D3 */
L_fn_03541_0001BF:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCE20)); /* mov bx, word ds:[0xCE20] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x793A))); /* mov al, byte ds:[bx+0x793A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), cpu->ax))); /* sub word ss:[bp+0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->dx, 16))); /* sbb word ss:[bp+0x8], dx */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCE20, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCE20), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCE20] */
L_fn_03541_0001D3:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCE20)); /* mov bx, word ds:[0xCE20] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x793A))); /* mov al, byte ds:[bx+0x793A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp dx, word ss:[bp+0x8] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_03541_0001BF;   /* jl 0x01BF */
    if (cc_ne(cpu)) goto L_fn_03541_0001E9;  /* jne 0x01E9 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_03541_0001BF;   /* jb 0x01BF */
L_fn_03541_0001E9:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xCE1E, (uint16_t)(cpu->ax)); /* mov word ds:[0xCE1E], ax */
L_fn_03541_0001EF:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0xCE18);            /* mov ax, 0xCE18 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03738(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03738");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x76C)); /* add ax, 0x76C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov bx, word es:[bx+0x8] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7998))); /* push word ds:[bx+0x7998] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7996))); /* push word ds:[bx+0x7996] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov bx, word es:[bx+0xC] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7960))); /* push word ds:[bx+0x7960] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x795E))); /* push word ds:[bx+0x795E] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7ADF);            /* mov ax, 0x7ADF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05BE8(cpu);                           /* call 0x24B0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x1A)); /* add sp, 0x1A */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0378B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0378B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03541(cpu);                           /* call 0xFDB6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_037A4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_037A4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06467(cpu);                           /* call 0x2CC3 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x7B48))); /* sub dx, word ds:[0x7B48] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7B4A), 16)); /* sbb ax, word ds:[0x7B4A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03541(cpu);                           /* call 0xFD9D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_037DA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_037DA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCDFE);            /* mov ax, 0xCDFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03738(cpu);                           /* call 0xFF5E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x3202), (uint8_t)(0xA)); /* mov byte ds:[si+-0x3202], 0xA */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x3202), (uint8_t)(0x0)); /* mov byte ds:[si+-0x3202], 0x0 */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0xCDFE);            /* mov ax, 0xCDFE */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03805(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03805");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_037A4(cpu);                           /* call 0xFF9F */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_037DA(cpu);                           /* call 0xFFD5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0381E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0381E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x46); /* cmp word ss:[bp+0x4], 0x46 */
    if (cc_l(cpu)) goto L_fn_0381E_000018;   /* jl 0x0018 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x8A); /* cmp word ss:[bp+0x4], 0x8A */
    if (cc_le(cpu)) goto L_fn_0381E_000021;  /* jle 0x0021 */
L_fn_0381E_000018:;
    cpu->dx = (uint16_t)(0xFFFF);            /* mov dx, 0xFFFF */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_0381E_00018A;                  /* jmp 0x018A */
L_fn_0381E_000021:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->bx = (uint16_t)(0x3C);              /* mov bx, 0x3C */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0028; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), cpu->ax))); /* add word ss:[bp+0xC], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0031; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xE], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x003A; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), cpu->ax))); /* add word ss:[bp+0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0043; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xC], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(0x18);              /* mov bx, 0x18 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x004F; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* add word ss:[bp+0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0058; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xA], dx */
    goto L_fn_0381E_000080;                  /* jmp 0x0080 */
L_fn_0381E_00005F:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)) & 0x3); /* test word ss:[bp+0x4], 0x3 */
    if (cc_ne(cpu)) goto L_fn_0381E_000077;  /* jne 0x0077 */
    flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
    if (cc_ne(cpu)) goto L_fn_0381E_000077;  /* jne 0x0077 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x1C); /* cmp word ss:[bp+0x8], 0x1C */
    if (cc_le(cpu)) goto L_fn_0381E_00009C;  /* jle 0x009C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x1D))); /* sub word ss:[bp+0x8], 0x1D */
    goto L_fn_0381E_00007F;                  /* jmp 0x007F */
L_fn_0381E_000077:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x793A))); /* mov al, byte ds:[di+0x793A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* sub word ss:[bp+0x8], ax */
L_fn_0381E_00007F:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_0381E_000080:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0086; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), cpu->ax))); /* add word ss:[bp+0x4], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x008E; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x793A))); /* mov al, byte ds:[di+0x793A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_0381E_00005F;  /* jle 0x005F */
L_fn_0381E_00009C:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x46))); /* sub word ss:[bp+0x4], 0x46 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x00AA; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x46)); /* add ax, 0x46 */
    flags_logic16(cpu, cpu->ax & 0x3);       /* test ax, 0x3 */
    if (cc_ne(cpu)) goto L_fn_0381E_0000BF;  /* jne 0x00BF */
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ge(cpu)) goto L_fn_0381E_0000BF;  /* jge 0x00BF */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
L_fn_0381E_0000BF:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x16D);             /* mov ax, 0x16D */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xE2CA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    { uint16_t _v = cpu->si; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x7946))); /* mov ax, word ds:[si+0x7946] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x2], bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x4], cx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov cx, word ss:[bp+-0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(0x1);               /* mov dx, 0x1 */
    cpu->ax = (uint16_t)(0x5180);            /* mov ax, 0x5180 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xE2CA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xE10);             /* mov ax, 0xE10 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xE2CA */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xE2CA */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x7B48))); /* add cx, word ds:[0x7B48] */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x7B4A), 16)); /* adc bx, word ds:[0x7B4A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x6], bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x8], cx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7B4C), 0x0); /* cmp word ds:[0x7B4C], 0x0 */
    if (cc_e(cpu)) goto L_fn_0381E_00016E;   /* je 0x016E */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06655(cpu);                           /* call 0x2E37 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0381E_00016E;   /* je 0x016E */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0xE10))); /* sub word ss:[bp+-0x8], 0xE10 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0, 16))); /* sbb word ss:[bp+-0x6], 0x0 */
L_fn_0381E_00016E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (cc_l(cpu)) goto L_fn_0381E_000184;   /* jl 0x0184 */
    if (cc_g(cpu)) goto L_fn_0381E_00017C;   /* jg 0x017C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
    if (cc_be(cpu)) goto L_fn_0381E_000184;  /* jbe 0x0184 */
L_fn_0381E_00017C:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    goto L_fn_0381E_00018A;                  /* jmp 0x018A */
L_fn_0381E_000184:;
    cpu->dx = (uint16_t)(0xFFFF);            /* mov dx, 0xFFFF */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
L_fn_0381E_00018A:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_039AE(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_039AE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0381E(cpu);                           /* call 0xFE70 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xFFFF); /* cmp word ss:[bp+-0x2], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_039AE_00003A;  /* jne 0x003A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_039AE_000056;   /* je 0x0056 */
L_fn_039AE_00003A:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_037A4(cpu);                           /* call 0xFDF6 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0xCE18);            /* mov ax, 0xCE18 */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->cx = (uint16_t)(0x12);              /* mov cx, 0x12 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01B20(cpu);                           /* call 0xE172 */
L_fn_039AE_000056:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03A0E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03A0E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x20)); /* sub sp, 0x20 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    goto L_fn_03A0E_00042C;                  /* jmp 0x042C */
L_fn_03A0E_000017:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x25); /* cmp byte es:[bx], 0x25 */
    if (cc_e(cpu)) goto L_fn_03A0E_000030;   /* je 0x0030 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
    goto L_fn_03A0E_000420;                  /* jmp 0x0420 */
L_fn_03A0E_000030:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7AFD);            /* mov ax, 0x7AFD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0x246B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xC] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->cx = (uint16_t)(0x16);              /* mov cx, 0x16 */
    cpu->bx = (uint16_t)(0x3E68);            /* mov bx, 0x3E68 */
L_fn_03A0E_000055:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_0000, cpu->bx)); /* mov ax, word cs:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_e(cpu)) goto L_fn_03A0E_000065;   /* je 0x0065 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_03A0E_000055; /* loop 0x0055 */
    goto L_fn_03A0E_0003DA;                  /* jmp 0x03DA */
L_fn_03A0E_000065:;
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x2C)); /* jmp word cs:[bx+0x2C] */
      switch (_t) {
        case 0x3DE0: goto L_fn_03A0E_0003D2;
        case 0x3A93: goto L_fn_03A0E_000085;
        case 0x3ABD: goto L_fn_03A0E_0000AF;
        case 0x3B04: goto L_fn_03A0E_0000F6;
        case 0x3B17: goto L_fn_03A0E_000109;
        case 0x3B7B: goto L_fn_03A0E_00016D;
        case 0x3BB0: goto L_fn_03A0E_0001A2;
        case 0x3BC5: goto L_fn_03A0E_0001B7;
        case 0x3C09: goto L_fn_03A0E_0001FB;
        case 0x3CF1: goto L_fn_03A0E_0002E3;
        case 0x3DB5: goto L_fn_03A0E_0003A7;
        case 0x3DCA: goto L_fn_03A0E_0003BC;
        case 0x3A77: goto L_fn_03A0E_000069;
        case 0x3AA8: goto L_fn_03A0E_00009A;
        case 0x3AD2: goto L_fn_03A0E_0000C4;
        case 0x3AE8: goto L_fn_03A0E_0000DA;
        case 0x3B38: goto L_fn_03A0E_00012A;
        case 0x3B67: goto L_fn_03A0E_000159;
        case 0x3B92: goto L_fn_03A0E_000184;
        case 0x3BFF: goto L_fn_03A0E_0001F1;
        case 0x3C44: goto L_fn_03A0E_000236;
        case 0x3D94: goto L_fn_03A0E_000386;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
L_fn_03A0E_000069:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov bx, word es:[bx+0xC] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7960))); /* mov ax, word ds:[bx+0x7960] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x795E))); /* mov dx, word ds:[bx+0x795E] */
L_fn_03A0E_00007C:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_03A0E_0003DA;                  /* jmp 0x03DA */
L_fn_03A0E_000085:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov bx, word es:[bx+0xC] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x797C))); /* mov ax, word ds:[bx+0x797C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x797A))); /* mov dx, word ds:[bx+0x797A] */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_00007C;                  /* jmp 0x007C */
L_fn_03A0E_00009A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov bx, word es:[bx+0x8] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7998))); /* mov ax, word ds:[bx+0x7998] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7996))); /* mov dx, word ds:[bx+0x7996] */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_00007C;                  /* jmp 0x007C */
L_fn_03A0E_0000AF:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov bx, word es:[bx+0x8] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x79C8))); /* mov ax, word ds:[bx+0x79C8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x79C6))); /* mov dx, word ds:[bx+0x79C6] */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_00007C;                  /* jmp 0x007C */
L_fn_03A0E_0000C4:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03738(cpu);                           /* call 0xFD2A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_03A0E_0003DA;                  /* jmp 0x03DA */
L_fn_03A0E_0000DA:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xA); /* cmp word es:[bx+0x6], 0xA */
    if (cc_ge(cpu)) goto L_fn_03A0E_0000EB;  /* jge 0x00EB */
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
L_fn_03A0E_0000EB:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03A0E_0000ED:;
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea dx, word ss:[bp+-0x20] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ss);                    /* push ss */
    goto L_fn_03A0E_0003B6;                  /* jmp 0x03B6 */
L_fn_03A0E_0000F6:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0xA); /* cmp word es:[bx+0x4], 0xA */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_03A0E_0000EB;  /* jge 0x00EB */
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_000109:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0114; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_03A0E_00011F;  /* jne 0x011F */
    cpu->si = (uint16_t)(0xC);               /* mov si, 0xC */
L_fn_03A0E_00011F:;
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_03A0E_0000EB;  /* jge 0x00EB */
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_00012A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov si, word es:[bx+0xE] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_ge(cpu)) goto L_fn_03A0E_00013D;  /* jge 0x013D */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03A0E_00013F;                  /* jmp 0x013F */
L_fn_03A0E_00013D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03A0E_00013F:;
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp16(cpu, cpu->si, 0x64);         /* cmp si, 0x64 */
    if (cc_ge(cpu)) goto L_fn_03A0E_00014A;  /* jge 0x014A */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03A0E_00014C;                  /* jmp 0x014C */
L_fn_03A0E_00014A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03A0E_00014C:;
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
L_fn_03A0E_000154:;
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->dx);                    /* push dx */
    goto L_fn_03A0E_0003B7;                  /* jmp 0x03B7 */
L_fn_03A0E_000159:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov si, word es:[bx+0x8] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_03A0E_0000EB;  /* jge 0x00EB */
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_00016D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 0xA); /* cmp word es:[bx+0x2], 0xA */
    if (cc_l(cpu)) goto L_fn_03A0E_00017E;   /* jl 0x017E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_00017E:;
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_000184:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x018F; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x79F8))); /* mov ax, word ds:[bx+0x79F8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x79F6))); /* mov dx, word ds:[bx+0x79F6] */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_00007C;                  /* jmp 0x007C */
L_fn_03A0E_0001A2:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xA); /* cmp word es:[bx], 0xA */
    if (cc_l(cpu)) goto L_fn_03A0E_0001B1;   /* jl 0x01B1 */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_0001B1:;
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_0001B7:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x01C6; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->dx)); /* sub si, dx */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_03A0E_0001D1;  /* jge 0x01D1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x7)); /* add si, 0x7 */
L_fn_03A0E_0001D1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x01DE; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_l(cpu)) goto L_fn_03A0E_0001EB;   /* jl 0x01EB */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_0001EB:;
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_0001F1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* push word es:[bx+0xC] */
    goto L_fn_03A0E_0003B2;                  /* jmp 0x03B2 */
L_fn_03A0E_0001FB:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x020A; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->dx)); /* sub si, dx */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_03A0E_000215;  /* jge 0x0215 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x7)); /* add si, 0x7 */
L_fn_03A0E_000215:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0223; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_l(cpu)) goto L_fn_03A0E_000230;   /* jl 0x0230 */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_000230:;
    goto L_fn_03A0E_00039E;                  /* jmp 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_000236:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov bx, word es:[bx+0xC] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7960))); /* push word ds:[bx+0x7960] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x795E))); /* push word ds:[bx+0x795E] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0x246B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B00);            /* mov ax, 0x7B00 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05DCD(cpu);                           /* call 0x23BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov bx, word es:[bx+0x8] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7998))); /* push word ds:[bx+0x7998] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7996))); /* push word ds:[bx+0x7996] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05DCD(cpu);                           /* call 0x23BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B02);            /* mov ax, 0x7B02 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05DCD(cpu);                           /* call 0x23BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x24D5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea dx, word ss:[bp+-0x20] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_019E9(cpu);                           /* call 0xDFDB */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B04);            /* mov ax, 0x7B04 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05DCD(cpu);                           /* call 0x23BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x76C)); /* add ax, 0x76C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x24D5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000ED;                  /* jmp 0x00ED */
L_fn_03A0E_0002E3:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0xA); /* cmp word es:[bx+0x4], 0xA */
    if (cc_ge(cpu)) goto L_fn_03A0E_0002F6;  /* jge 0x02F6 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03A0E_0002F8;                  /* jmp 0x02F8 */
L_fn_03A0E_0002F6:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03A0E_0002F8:;
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea dx, word ss:[bp+-0x20] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_019E9(cpu);                           /* call 0xDFDB */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B07);            /* mov ax, 0x7B07 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05DCD(cpu);                           /* call 0x23BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x24D5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea dx, word ss:[bp+-0x20] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 0x9); /* cmp word es:[bx+0x2], 0x9 */
    if (cc_le(cpu)) goto L_fn_03A0E_00033C;  /* jle 0x033C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03A0E_00033E;                  /* jmp 0x033E */
L_fn_03A0E_00033C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03A0E_00033E:;
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_019E9(cpu);                           /* call 0xDFDB */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7B0A);            /* mov ax, 0x7B0A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05DCD(cpu);                           /* call 0x23BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x24D5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea dx, word ss:[bp+-0x20] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x9); /* cmp word es:[bx], 0x9 */
    if (cc_le(cpu)) goto L_fn_03A0E_00037E;  /* jle 0x037E */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03A0E_000380;                  /* jmp 0x0380 */
L_fn_03A0E_00037E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03A0E_000380:;
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_000154;                  /* jmp 0x0154 */
L_fn_03A0E_000386:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0391; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    push16(cpu, cpu->dx);                    /* push dx */
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_l(cpu)) goto L_fn_03A0E_00039E;   /* jl 0x039E */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_00039E:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000ED;                  /* jmp 0x00ED */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0000EB;                  /* jmp 0x00EB */
L_fn_03A0E_0003A7:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x76C)); /* add ax, 0x76C */
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_03A0E_0003B2:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
L_fn_03A0E_0003B6:;
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_03A0E_0003B7:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_019E9(cpu);                           /* call 0xDFDB */
    goto L_fn_03A0E_0003DA;                  /* jmp 0x03DA */
L_fn_03A0E_0003BC:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov bx, word es:[bx+0x10] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B42))); /* mov ax, word ds:[bx+0x7B42] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7B40))); /* mov dx, word ds:[bx+0x7B40] */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_00007C;                  /* jmp 0x007C */
L_fn_03A0E_0003D2:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7B0D)); /* mov word ss:[bp+-0x4], 0x7B0D */
L_fn_03A0E_0003DA:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x24D5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->di)); /* sub dx, di */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_ae(cpu)) goto L_fn_03A0E_0003FF;  /* jae 0x03FF */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x24D5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_03A0E_000404;                  /* jmp 0x0404 */
L_fn_03A0E_0003FF:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
L_fn_03A0E_000404:;
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05F9D(cpu);                           /* call 0x258F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->si)); /* add di, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), cpu->si))); /* add word ss:[bp+0x6], si */
L_fn_03A0E_000420:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xC] */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea ax, word ss:[bp+-0x20] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
L_fn_03A0E_00042C:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp di, word ss:[bp+0xA] */
    if (cc_ae(cpu)) goto L_fn_03A0E_00043D;  /* jae 0x043D */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_03A0E_00043D;   /* je 0x043D */
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_000017;                  /* jmp 0x0017 */
L_fn_03A0E_00043D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_03A0E_000451;   /* je 0x0451 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_03A0E_000454;                  /* jmp 0x0454 */
L_fn_03A0E_000451:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
L_fn_03A0E_000454:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _r = cpu->ax & 0x4100; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x4100 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->al))); /* add byte ss:[bp+si], al */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->cl))); /* add byte ds:[bx+di], cl */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->dl))); /* add byte ss:[bp+di], dl */
    push16(cpu, cpu->bp);                    /* push bp */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->dl))); /* add byte ds:[bx], dl */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->bl))); /* add byte ds:[bx+di], bl */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->ah))); /* add byte ds:[bx+di], ah */
    /* data byte: 0x62 */                    /* db 0x62 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->ah))); /* add byte ss:[bp+di], ah */
    mem_write8(cpu, cpu->fs, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->fs, (uint16_t)(cpu->bp + cpu->si)), cpu->ch))); /* add byte fs:[bp+si], ch */
    mem_write16(cpu, cpu->es, cpu->di, port_in16(cpu, cpu->dx)); cpu->di += df(cpu) ? -2 : 2; /* insw */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->dh))); /* add byte ds:[bx+si], dh */
    if (cc_a(cpu)) goto L_fn_03A0E_000482;   /* ja 0x0482 */
L_fn_03A0E_000482:;
    if (cc_s(cpu)) goto L_fn_03A0E_000484;   /* js 0x0484 */
L_fn_03A0E_000484:;
    if (cc_ns(cpu)) goto L_fn_03A0E_000486;  /* jns 0x0486 */
L_fn_03A0E_000486:;
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_03A0E_0004C5; /* loopnz 0x04C5 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
    flags_cmp8(cpu, cpu->bh, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x43A))); /* cmp bh, byte ds:[di+0x43A] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->bx)); /* cmp dx, word ds:[bx] */
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x3B))); /* cmp di, word ss:[bp+di+0x3B] */
    cpu->al = (uint8_t)(0x3B);               /* mov al, 0x3B */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + cpu->di) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ss:[bp+di] */
    { uint16_t _r = mem_read16(cpu, cpu->ds, cpu->si) | cpu->di; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, cpu->si, (uint16_t)(_r)); } /* or word ds:[si], di */
    /* data byte: 0xF1 */                    /* db 0xF1 */
    flags_cmp8(cpu, cpu->al, 0xB5);          /* cmp al, 0xB5 */
    flags_cmp16(cpu, cpu->ax, 0x3DCA);       /* cmp ax, 0x3DCA */
    if (cc_a(cpu)) { recomp_dispatch(cpu, 0x3EE, 0x8); return; } /* tail-jcc 0x003EE8 */ /* ja 0x04DA */
    flags_logic8(cpu, cpu->al & 0x3A);       /* test al, 0x3A */
    { int8_t _v = (int8_t)mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)); uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 8) ? 7 : _c; int8_t _r = _v >> _s; int _cf = (_c >= 8) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift8(cpu, (uint8_t)_r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)((uint8_t)_r)); } } /* sar byte ss:[bp+si], cl */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    res_0076EF(cpu);                         /* call 0x3CE1 */
    flags_cmp16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3B))); /* cmp sp, word ds:[bx+0x3B] */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    flags_cmp16(cpu, cpu->di, cpu->di);      /* cmp di, di */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3C))); /* cmp ax, word ds:[si+0x3C] */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->sp); cpu->sp = (uint16_t)(_t); } /* xchg ax, sp */
    flags_cmp16(cpu, cpu->ax, 0x8B55);       /* cmp ax, 0x8B55 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp ax, word ds:[0x77C0] */
    if (cc_b(cpu)) goto L_fn_03A0E_0004C7;   /* jb 0x04C7 */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_03A0E_0004C5:;
    goto L_fn_03A0E_000522;                  /* jmp 0x0522 */
L_fn_03A0E_0004C7:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x200); /* test word ds:[bx+0x77C2], 0x200 */
    if (cc_e(cpu)) goto L_fn_03A0E_0004D9;   /* je 0x04D9 */
L_fn_03A0E_0004D4:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03A0E_000525;                  /* jmp 0x0525 */
L_fn_03A0E_0004D9:;
    cpu->ax = (uint16_t)(0x4400);            /* mov ax, 0x4400 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_03A0E_000521;   /* jb 0x0521 */
    flags_logic8(cpu, cpu->dl & 0x80);       /* test dl, 0x80 */
    if (cc_ne(cpu)) goto L_fn_03A0E_00051D;  /* jne 0x051D */
    cpu->ax = (uint16_t)(0x4201);            /* mov ax, 0x4201 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_03A0E_000521;   /* jb 0x0521 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4202);            /* mov ax, 0x4202 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    if (cc_b(cpu)) goto L_fn_03A0E_000521;   /* jb 0x0521 */
    cpu->ax = (uint16_t)(0x4200);            /* mov ax, 0x4200 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_03A0E_000521;   /* jb 0x0521 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    if (cc_b(cpu)) goto L_fn_03A0E_00051D;   /* jb 0x051D */
    if (cc_a(cpu)) goto L_fn_03A0E_00051B;   /* ja 0x051B */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    if (cc_b(cpu)) goto L_fn_03A0E_00051D;   /* jb 0x051D */
L_fn_03A0E_00051B:;
    RECOMP_TICK(cpu);
    goto L_fn_03A0E_0004D4;                  /* jmp 0x04D4 */
L_fn_03A0E_00051D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_03A0E_000525;                  /* jmp 0x0525 */
L_fn_03A0E_000521:;
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_03A0E_000522:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xDEFD */
L_fn_03A0E_000525:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03EC0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03EC0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp ax, word ds:[0x77C0] */
    if (cc_b(cpu)) goto L_fn_03EC0_000015;   /* jb 0x0015 */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    goto L_fn_03EC0_000070;                  /* jmp 0x0070 */
L_fn_03EC0_000015:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x200); /* test word ds:[bx+0x77C2], 0x200 */
    if (cc_e(cpu)) goto L_fn_03EC0_000027;   /* je 0x0027 */
L_fn_03EC0_000022:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03EC0_000073;                  /* jmp 0x0073 */
L_fn_03EC0_000027:;
    cpu->ax = (uint16_t)(0x4400);            /* mov ax, 0x4400 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_03EC0_00006F;   /* jb 0x006F */
    flags_logic8(cpu, cpu->dl & 0x80);       /* test dl, 0x80 */
    if (cc_ne(cpu)) goto L_fn_03EC0_00006B;  /* jne 0x006B */
    cpu->ax = (uint16_t)(0x4201);            /* mov ax, 0x4201 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_03EC0_00006F;   /* jb 0x006F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4202);            /* mov ax, 0x4202 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    if (cc_b(cpu)) goto L_fn_03EC0_00006F;   /* jb 0x006F */
    cpu->ax = (uint16_t)(0x4200);            /* mov ax, 0x4200 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_03EC0_00006F;   /* jb 0x006F */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    if (cc_b(cpu)) goto L_fn_03EC0_00006B;   /* jb 0x006B */
    if (cc_a(cpu)) goto L_fn_03EC0_000069;   /* ja 0x0069 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    if (cc_b(cpu)) goto L_fn_03EC0_00006B;   /* jb 0x006B */
L_fn_03EC0_000069:;
    RECOMP_TICK(cpu);
    goto L_fn_03EC0_000022;                  /* jmp 0x0022 */
L_fn_03EC0_00006B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_03EC0_000073;                  /* jmp 0x0073 */
L_fn_03EC0_00006F:;
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_03EC0_000070:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xDA4B */
L_fn_03EC0_000073:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03F37(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03F37");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_03F37_000012;  /* jne 0x0012 */
    goto L_fn_03F37_0000B3;                  /* jmp 0x00B3 */
L_fn_03F37_000012:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
    if (cc_e(cpu)) goto L_fn_03F37_000021;   /* je 0x0021 */
    goto L_fn_03F37_0000B3;                  /* jmp 0x00B3 */
L_fn_03F37_000021:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_03F37_00005A;   /* je 0x005A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_ge(cpu)) goto L_fn_03F37_000040;  /* jge 0x0040 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0x00B8 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_03F37_0000B3;  /* jne 0x00B3 */
L_fn_03F37_000040:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x4); /* test word es:[bx+0x2], 0x4 */
    if (cc_e(cpu)) goto L_fn_03F37_00005A;   /* je 0x005A */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_03F37_00005A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp byte es:[bx+0x4], 0x0 */
    if (cc_l(cpu)) goto L_fn_03F37_000072;   /* jl 0x0072 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_034A5(cpu);                           /* call 0xF56E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_03F37_000072:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x0)); /* mov word es:[bx+0x6], 0x0 */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint8_t)(0xFF)); /* mov byte es:[bx+0x4], 0xFF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
    if (cc_e(cpu)) goto L_fn_03F37_0000B3;   /* je 0x00B3 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A32(cpu);                           /* call 0xDAFB */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01D8D(cpu);                           /* call 0xDE56 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
L_fn_03F37_0000B3:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_03FEF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03FEF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_03FEF_000014;  /* jne 0x0014 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_041F9(cpu);                           /* call 0x020A */
    goto L_fn_03FEF_0000C8;                  /* jmp 0x00C8 */
L_fn_03FEF_000014:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
    if (cc_e(cpu)) goto L_fn_03FEF_000026;   /* je 0x0026 */
L_fn_03FEF_000020:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_03FEF_0000CA;                  /* jmp 0x00CA */
L_fn_03FEF_000026:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_l(cpu)) goto L_fn_03FEF_000080;   /* jl 0x0080 */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x8); /* test word es:[bx+0x2], 0x8 */
    if (cc_ne(cpu)) goto L_fn_03FEF_00004F;  /* jne 0x004F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_e(cpu)) goto L_fn_03FEF_000049;   /* je 0x0049 */
    goto L_fn_03FEF_0000C8;                  /* jmp 0x00C8 */
L_fn_03FEF_000049:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), cpu->dx); /* cmp word es:[bx+0xC], dx */
    if (cc_ne(cpu)) goto L_fn_03FEF_0000C8;  /* jne 0x00C8 */
L_fn_03FEF_00004F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_03FEF_0000C8;  /* jne 0x00C8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), cpu->dx); /* cmp word es:[bx+0xC], dx */
    if (cc_ne(cpu)) goto L_fn_03FEF_0000C8;  /* jne 0x00C8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov dx, word es:[bx+0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xC], dx */
    goto L_fn_03FEF_0000C8;                  /* jmp 0x00C8 */
    goto L_fn_03FEF_0000C8;                  /* jmp 0x00C8 */
L_fn_03FEF_000080:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si))); /* sub word es:[bx], si */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov dx, word es:[bx+0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xC], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06734(cpu);                           /* call 0x2745 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_e(cpu)) goto L_fn_03FEF_0000C8;   /* je 0x00C8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x200); /* test word es:[bx+0x2], 0x200 */
    if (cc_ne(cpu)) goto L_fn_03FEF_0000C8;  /* jne 0x00C8 */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x10; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x10 */
    RECOMP_TICK(cpu);
    goto L_fn_03FEF_000020;                  /* jmp 0x0020 */
L_fn_03FEF_0000C8:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03FEF_0000CA:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_040BC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_040BC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_040BC_000024;                  /* jmp 0x0024 */
L_fn_040BC_00001B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->cl)); /* mov byte es:[bx], cl */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_040BC_000024:;
    flags_cmp16(cpu, cpu->cx, 0xA);          /* cmp cx, 0xA */
    if (cc_e(cpu)) goto L_fn_040BC_00005D;   /* je 0x005D */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    if (cc_le(cpu)) goto L_fn_040BC_00005D;  /* jle 0x005D */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    if (cc_l(cpu)) goto L_fn_040BC_000049;   /* jl 0x0049 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    goto L_fn_040BC_000056;                  /* jmp 0x0056 */
L_fn_040BC_000049:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04BA0(cpu);                           /* call 0x0AE4 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_040BC_000056:;
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_040BC_00001B;  /* jne 0x001B */
L_fn_040BC_00005D:;
    flags_cmp16(cpu, cpu->cx, 0xFFFF);       /* cmp cx, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_040BC_000078;  /* jne 0x0078 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_040BC_000078;  /* jne 0x0078 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp dx, word ss:[bp+0x6] */
    if (cc_ne(cpu)) goto L_fn_040BC_000078;  /* jne 0x0078 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_040BC_000096;                  /* jmp 0x0096 */
L_fn_040BC_000078:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x10); /* test word es:[bx+0x2], 0x10 */
    if (cc_e(cpu)) goto L_fn_040BC_000090;   /* je 0x0090 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_040BC_000096;                  /* jmp 0x0096 */
L_fn_040BC_000090:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
L_fn_040BC_000096:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04158(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04158");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ah = (uint8_t)(0x2F);               /* mov ah, 0x2F */
    dos_int21(cpu);                          /* int 0x21 */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ah = (uint8_t)(0x1A);               /* mov ah, 0x1A */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0xA] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ah = (uint8_t)(0x4E);               /* mov ah, 0x4E */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
    cpu->ah = (uint8_t)(0x1A);               /* mov ah, 0x1A */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    dos_int21(cpu);                          /* int 0x21 */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_04158_00002D;   /* jb 0x002D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04158_000031;                  /* jmp 0x0031 */
L_fn_04158_00002D:;
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xD7B3 */
L_fn_04158_000031:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0418B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0418B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ah = (uint8_t)(0x2F);               /* mov ah, 0x2F */
    dos_int21(cpu);                          /* int 0x21 */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ah = (uint8_t)(0x1A);               /* mov ah, 0x1A */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ah = (uint8_t)(0x4F);               /* mov ah, 0x4F */
    dos_int21(cpu);                          /* int 0x21 */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
    cpu->ah = (uint8_t)(0x1A);               /* mov ah, 0x1A */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    dos_int21(cpu);                          /* int 0x21 */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_0418B_000027;   /* jb 0x0027 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0418B_00002B;                  /* jmp 0x002B */
L_fn_0418B_000027:;
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xD780 */
L_fn_0418B_00002B:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_041B8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_041B8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    cpu->ax = (uint16_t)(0x4201);            /* mov ax, 0x4201 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_041B8_000038;   /* jb 0x0038 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4202);            /* mov ax, 0x4202 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    if (cc_b(cpu)) goto L_fn_041B8_000038;   /* jb 0x0038 */
    cpu->ax = (uint16_t)(0x4200);            /* mov ax, 0x4200 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_041B8_000038;   /* jb 0x0038 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    goto L_fn_041B8_00003D;                  /* jmp 0x003D */
L_fn_041B8_000038:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xD753 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
L_fn_041B8_00003D:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_041F9(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_041F9");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77C0)); /* mov si, word ds:[0x77C0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7630)); /* mov word ss:[bp+-0x4], 0x7630 */
    goto L_fn_041F9_000033;                  /* jmp 0x0033 */
L_fn_041F9_000018:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x3); /* test word es:[bx+0x2], 0x3 */
    if (cc_e(cpu)) goto L_fn_041F9_00002F;   /* je 0x002F */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xFDF6 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_041F9_00002F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x14))); /* add word ss:[bp+-0x4], 0x14 */
L_fn_041F9_000033:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_041F9_000018;  /* jne 0x0018 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0423B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0423B");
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
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04EBF(cpu);                           /* call 0x0C84 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04266(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04266");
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
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05988(cpu);                           /* call 0x1722 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04291(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04291");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xC] */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov cl, byte es:[bx] */
    cpu->al = (uint8_t)(cpu->cl);            /* mov al, cl */
    flags_cmp8(cpu, cpu->al, 0x72);          /* cmp al, 0x72 */
    if (cc_ne(cpu)) goto L_fn_04291_00001E;  /* jne 0x001E */
    cpu->dx = (uint16_t)(0x1);               /* mov dx, 0x1 */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_04291_00003C;                  /* jmp 0x003C */
L_fn_04291_00001E:;
    flags_cmp8(cpu, cpu->cl, 0x77);          /* cmp cl, 0x77 */
    if (cc_ne(cpu)) goto L_fn_04291_000028;  /* jne 0x0028 */
    cpu->dx = (uint16_t)(0x302);             /* mov dx, 0x302 */
    goto L_fn_04291_000030;                  /* jmp 0x0030 */
L_fn_04291_000028:;
    flags_cmp8(cpu, cpu->cl, 0x61);          /* cmp cl, 0x61 */
    if (cc_ne(cpu)) goto L_fn_04291_000038;  /* jne 0x0038 */
    cpu->dx = (uint16_t)(0x902);             /* mov dx, 0x902 */
L_fn_04291_000030:;
    cpu->di = (uint16_t)(0x80);              /* mov di, 0x80 */
    cpu->si = (uint16_t)(0x2);               /* mov si, 0x2 */
    goto L_fn_04291_00003C;                  /* jmp 0x003C */
L_fn_04291_000038:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04291_0000B6;                  /* jmp 0x00B6 */
L_fn_04291_00003C:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov cl, byte es:[bx] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xC] */
    flags_cmp8(cpu, cpu->cl, 0x2B);          /* cmp cl, 0x2B */
    if (cc_e(cpu)) goto L_fn_04291_00005D;   /* je 0x005D */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x2B); /* cmp byte es:[bx], 0x2B */
    if (cc_ne(cpu)) goto L_fn_04291_000074;  /* jne 0x0074 */
    flags_cmp8(cpu, cpu->cl, 0x74);          /* cmp cl, 0x74 */
    if (cc_e(cpu)) goto L_fn_04291_00005D;   /* je 0x005D */
    flags_cmp8(cpu, cpu->cl, 0x62);          /* cmp cl, 0x62 */
    if (cc_ne(cpu)) goto L_fn_04291_000074;  /* jne 0x0074 */
L_fn_04291_00005D:;
    flags_cmp8(cpu, cpu->cl, 0x2B);          /* cmp cl, 0x2B */
    if (cc_ne(cpu)) goto L_fn_04291_000068;  /* jne 0x0068 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xC] */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov cl, byte es:[bx] */
L_fn_04291_000068:;
    { uint16_t _r = cpu->dx & 0xFFFC; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xFFFC */
    { uint16_t _r = cpu->dx | 0x4; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, 0x4 */
    cpu->di = (uint16_t)(0x180);             /* mov di, 0x180 */
    cpu->si = (uint16_t)(0x3);               /* mov si, 0x3 */
L_fn_04291_000074:;
    flags_cmp8(cpu, cpu->cl, 0x74);          /* cmp cl, 0x74 */
    if (cc_ne(cpu)) goto L_fn_04291_00007F;  /* jne 0x007F */
    { uint16_t _r = cpu->dx | 0x4000; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, 0x4000 */
    goto L_fn_04291_00009C;                  /* jmp 0x009C */
L_fn_04291_00007F:;
    flags_cmp8(cpu, cpu->cl, 0x62);          /* cmp cl, 0x62 */
    if (cc_ne(cpu)) goto L_fn_04291_00008A;  /* jne 0x008A */
    { uint16_t _r = cpu->dx | 0x8000; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, 0x8000 */
    goto L_fn_04291_000099;                  /* jmp 0x0099 */
L_fn_04291_00008A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77EA)); /* mov ax, word ds:[0x77EA] */
    { uint16_t _r = cpu->ax & 0xC000; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xC000 */
    { uint16_t _r = cpu->dx | cpu->ax; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, ax */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    flags_logic16(cpu, cpu->ax & 0x8000);    /* test ax, 0x8000 */
    if (cc_e(cpu)) goto L_fn_04291_00009C;   /* je 0x009C */
L_fn_04291_000099:;
    { uint16_t _r = cpu->si | 0x40; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, 0x40 */
L_fn_04291_00009C:;
    mem_write16(cpu, cpu->ds, 0x762A, (uint16_t)(0x0)); /* mov word ds:[0x762A], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7628, (uint16_t)(0x68C4)); /* mov word ds:[0x7628], 0x68C4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
L_fn_04291_0000B6:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xE; return;                  /* ret 0xC */
}

void fn_0434D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0434D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2)); /* lea ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04291(cpu);                           /* call 0xFF44 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0434D_00004E;   /* je 0x004E */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp byte es:[bx+0x4], 0x0 */
    if (cc_ge(cpu)) goto L_fn_0434D_000062;  /* jge 0x0062 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_050BF(cpu);                           /* call 0x0D72 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x4], al */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ge(cpu)) goto L_fn_0434D_000062;  /* jge 0x0062 */
L_fn_0434D_00004E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint8_t)(0xFF)); /* mov byte es:[bx+0x4], 0xFF */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
L_fn_0434D_00005C:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0434D_0000CB;                  /* jmp 0x00CB */
L_fn_0434D_000062:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01956(cpu);                           /* call 0xD609 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0434D_00007E;   /* je 0x007E */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x200; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x200 */
L_fn_0434D_00007E:;
    cpu->ax = (uint16_t)(0x200);             /* mov ax, 0x200 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x200); /* test word es:[bx+0x2], 0x200 */
    if (cc_e(cpu)) goto L_fn_0434D_000092;   /* je 0x0092 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_0434D_000094;                  /* jmp 0x0094 */
L_fn_0434D_000092:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_0434D_000094:;
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_057B2(cpu);                           /* call 0x1465 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0434D_0000BC;   /* je 0x00BC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03F37(cpu);                           /* call 0xFBEA */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    RECOMP_TICK(cpu);
    goto L_fn_0434D_00005C;                  /* jmp 0x005C */
L_fn_0434D_0000BC:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(0x0)); /* mov word es:[bx+0x10], 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov dx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
L_fn_0434D_0000CB:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x10; return;                 /* ret 0xE */
}

void fn_0441E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0441E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7630)); /* mov word ss:[bp+-0x4], 0x7630 */
L_fn_0441E_00000E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp byte es:[bx+0x4], 0x0 */
    if (cc_l(cpu)) goto L_fn_0441E_000030;   /* jl 0x0030 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x14))); /* add word ss:[bp+-0x4], 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77C0)); /* mov ax, word ds:[0x77C0] */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7630)); /* add ax, 0x7630 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_0441E_00000E;   /* jb 0x000E */
L_fn_0441E_000030:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x0); /* cmp byte es:[bx+0x4], 0x0 */
    if (cc_l(cpu)) goto L_fn_0441E_000040;   /* jl 0x0040 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0441E_000046;                  /* jmp 0x0046 */
L_fn_0441E_000040:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
L_fn_0441E_000046:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_04468(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04468");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0441E(cpu);                           /* call 0xFFB6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_04468_000019;  /* jne 0x0019 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04468_000031;                  /* jmp 0x0031 */
L_fn_04468_000019:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0434D(cpu);                           /* call 0xFEE5 */
L_fn_04468_000031:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0449D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0449D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    goto L_fn_0449D_0000E2;                  /* jmp 0x00E2 */
L_fn_0449D_000008:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_be(cpu)) goto L_fn_0449D_00001C;  /* jbe 0x001C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    goto L_fn_0449D_000023;                  /* jmp 0x0023 */
L_fn_0449D_00001C:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
L_fn_0449D_000023:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x40); /* test word es:[bx+0x2], 0x40 */
    if (cc_e(cpu)) goto L_fn_0449D_00009F;   /* je 0x009F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_0449D_00009F;   /* je 0x009F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ae(cpu)) goto L_fn_0449D_00009F;  /* jae 0x009F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0449D_00009F;  /* jne 0x009F */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+0x8] */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_0449D_00005B;                  /* jmp 0x005B */
L_fn_0449D_00004D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* add di, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* sub word ss:[bp+0x8], ax */
L_fn_0449D_00005B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_0449D_00004D;  /* jbe 0x004D */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01B73(cpu);                           /* call 0xD6D6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), cpu->dx))); /* add word ss:[bp+0xA], dx */
    flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
    if (cc_e(cpu)) goto L_fn_0449D_0000E2;   /* je 0x00E2 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* add word ss:[bp+0x8], ax */
L_fn_0449D_00008C:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x20; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x20 */
    goto L_fn_0449D_0000EB;                  /* jmp 0x00EB */
L_fn_0449D_000096:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xA] */
L_fn_0449D_00009F:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0449D_0000DD;   /* je 0x00DD */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    if (cc_e(cpu)) goto L_fn_0449D_0000DD;   /* je 0x00DD */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    if (cc_l(cpu)) goto L_fn_0449D_0000C9;   /* jl 0x00C9 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    goto L_fn_0449D_0000D6;                  /* jmp 0x00D6 */
L_fn_0449D_0000C9:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04BA0(cpu);                           /* call 0x0703 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_0449D_0000D6:;
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0449D_000096;  /* jne 0x0096 */
L_fn_0449D_0000DD:;
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0449D_00008C;   /* je 0x008C */
L_fn_0449D_0000E2:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_0449D_0000EB;   /* je 0x00EB */
    RECOMP_TICK(cpu);
    goto L_fn_0449D_000008;                  /* jmp 0x0008 */
L_fn_0449D_0000EB:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
}

void fn_04591(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04591");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_04591_000013;  /* jne 0x0013 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04591_000088;                  /* jmp 0x0088 */
L_fn_04591_000013:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xD557 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_a(cpu)) goto L_fn_04591_00004F;   /* ja 0x004F */
    if (cc_b(cpu)) goto L_fn_04591_000030;   /* jb 0x0030 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ae(cpu)) goto L_fn_04591_00004F;  /* jae 0x004F */
L_fn_04591_000030:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0449D(cpu);                           /* call 0xFF0C */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->di; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x004B; recomp_div0("div16"); } } /* div di */
    goto L_fn_04591_000088;                  /* jmp 0x0088 */
L_fn_04591_00004F:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov si, word ss:[bp+0xC] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    goto L_fn_04591_000068;                  /* jmp 0x0068 */
L_fn_04591_000055:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01883(cpu);                           /* call 0xD2F2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
L_fn_04591_000068:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_04591_000083;   /* je 0x0083 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0449D(cpu);                           /* call 0xFF0C */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_04591_000055;   /* je 0x0055 */
L_fn_04591_000083:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
L_fn_04591_000088:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0461F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0461F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_ge(cpu)) goto L_fn_0461F_00001C;  /* jge 0x001C */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov cx, word es:[bx+0x6] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->es, cpu->bx))); /* add cx, word es:[bx] */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    cpu->si = (uint16_t)(cpu->cx);           /* mov si, cx */
    goto L_fn_0461F_00002B;                  /* jmp 0x002B */
L_fn_0461F_00001C:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_0461F_00002B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x40); /* test word es:[bx+0x2], 0x40 */
    if (cc_ne(cpu)) goto L_fn_0461F_000079;  /* jne 0x0079 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov dx, word es:[bx+0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_ge(cpu)) goto L_fn_0461F_000072;  /* jge 0x0072 */
    goto L_fn_0461F_00005C;                  /* jmp 0x005C */
L_fn_0461F_00004F:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xA); /* cmp byte es:[bx], 0xA */
    if (cc_ne(cpu)) goto L_fn_0461F_00005C;  /* jne 0x005C */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0461F_00005C:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0461F_00004F;  /* jne 0x004F */
    goto L_fn_0461F_000079;                  /* jmp 0x0079 */
L_fn_0461F_000065:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xA); /* cmp byte es:[bx], 0xA */
    if (cc_ne(cpu)) goto L_fn_0461F_000072;  /* jne 0x0072 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0461F_000072:;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0461F_000065;  /* jne 0x0065 */
L_fn_0461F_000079:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x6; return;                  /* ret 0x4 */
}

void fn_046A1(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_046A1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov si, word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xF94E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_046A1_00001D;   /* je 0x001D */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_046A1_00007D;                  /* jmp 0x007D */
L_fn_046A1_00001D:;
    flags_cmp16(cpu, cpu->si, 0x1);          /* cmp si, 0x1 */
    if (cc_ne(cpu)) goto L_fn_046A1_000039;  /* jne 0x0039 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_le(cpu)) goto L_fn_046A1_000039;  /* jle 0x0039 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0461F(cpu);                           /* call 0xFF7E */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), cpu->ax))); /* sub word ss:[bp+0xA], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), cpu->dx, 16))); /* sbb word ss:[bp+0xC], dx */
L_fn_046A1_000039:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0xFE5F; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* and word es:[bx+0x2], 0xFE5F */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov dx, word es:[bx+0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xC], dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xD368 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_046A1_00007B;  /* jne 0x007B */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_046A1_00007B;  /* jne 0x007B */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_046A1_00007D;                  /* jmp 0x007D */
L_fn_046A1_00007B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_046A1_00007D:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04721(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04721");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xD2E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_04721_000034;  /* jne 0x0034 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_04721_000034;  /* jne 0x0034 */
    goto L_fn_04721_0000D6;                  /* jmp 0x00D6 */
L_fn_04721_000034:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_l(cpu)) goto L_fn_04721_000040;   /* jl 0x0040 */
    goto L_fn_04721_0000C6;                  /* jmp 0x00C6 */
L_fn_04721_000040:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2)) & 0x800); /* test word ds:[bx+0x77C2], 0x800 */
    if (cc_e(cpu)) goto L_fn_04721_0000B4;   /* je 0x00B4 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xD2E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_04721_00007C;  /* jne 0x007C */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_04721_0000DC;   /* je 0x00DC */
L_fn_04721_00007C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01A09(cpu);                           /* call 0xD2E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_04721_0000A8;  /* jne 0x00A8 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_04721_0000A8;  /* jne 0x00A8 */
    cpu->dx = (uint16_t)(0xFFFF);            /* mov dx, 0xFFFF */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_04721_0000DC;                  /* jmp 0x00DC */
L_fn_04721_0000A8:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
L_fn_04721_0000B4:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0461F(cpu);                           /* call 0xFEFE */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    goto L_fn_04721_0000D6;                  /* jmp 0x00D6 */
L_fn_04721_0000C6:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0461F(cpu);                           /* call 0xFEFE */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* sub word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* sbb word ss:[bp+-0x2], dx */
L_fn_04721_0000D6:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
L_fn_04721_0000DC:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04801(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04801");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    flags_cmp16(cpu, cpu->ax, 0x5C);         /* cmp ax, 0x5C */
    if (cc_e(cpu)) goto L_fn_04801_000010;   /* je 0x0010 */
    flags_cmp16(cpu, cpu->ax, 0x2F);         /* cmp ax, 0x2F */
    if (cc_ne(cpu)) goto L_fn_04801_000015;  /* jne 0x0015 */
L_fn_04801_000010:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_04801_000017;                  /* jmp 0x0017 */
L_fn_04801_000015:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_04801_000017:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x4; return;                  /* ret 0x2 */
}

void fn_0481C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0481C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x12)); /* sub sp, 0x12 */
    cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EFE1(cpu);                           /* call 2EE1:01D1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_0481C_000021;  /* jne 0x0021 */
L_fn_0481C_00001A:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0481C_00023F;                  /* jmp 0x023F */
L_fn_0481C_000021:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523)) & 0xC); /* test byte ds:[bx+0x7523], 0xC */
    if (cc_e(cpu)) goto L_fn_0481C_000061;   /* je 0x0061 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov bx, word ss:[bp+-0xC] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)), 0x3A); /* cmp byte es:[bx+0x1], 0x3A */
    if (cc_ne(cpu)) goto L_fn_0481C_000061;  /* jne 0x0061 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01D61(cpu);                           /* call 0xD545 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFC0)); /* add ax, 0xFFC0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x2))); /* add word ss:[bp+-0xC], 0x2 */
    goto L_fn_0481C_000077;                  /* jmp 0x0077 */
L_fn_0481C_000061:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_014AE(cpu);                           /* call 0xCC92 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x41)); /* add ax, 0x41 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
L_fn_0481C_000077:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04801(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0481C_0000E3;  /* jne 0x00E3 */
    cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04D40(cpu);                           /* call 0x0524 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_0481C_0000AF;  /* jne 0x00AF */
L_fn_0481C_00009F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    RECOMP_TICK(cpu);
    goto L_fn_0481C_00001A;                  /* jmp 0x001A */
L_fn_0481C_0000AF:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x16C7 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov es, word ss:[bp+-0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1))); /* mov al, byte es:[bx+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04801(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0481C_000105;  /* jne 0x0105 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x5C)); /* mov byte es:[bx], 0x5C */
    goto L_fn_0481C_000102;                  /* jmp 0x0102 */
L_fn_0481C_0000E3:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov al, byte ss:[bp+-0x10] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x3A)); /* mov byte es:[bx], 0x3A */
L_fn_0481C_000102:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
L_fn_0481C_000105:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0x165D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
L_fn_0481C_00012B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0481C_000147;   /* je 0x0147 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04801(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0481C_000147;  /* jne 0x0147 */
    goto L_fn_0481C_0001D8;                  /* jmp 0x01D8 */
L_fn_0481C_000147:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x2E); /* cmp byte es:[bx+-0x1], 0x2E */
    if (cc_ne(cpu)) goto L_fn_0481C_000164;  /* jne 0x0164 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2))); /* mov al, byte es:[bx+-0x2] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04801(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0481C_000164;   /* je 0x0164 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x2))); /* sub word ss:[bp+-0x8], 0x2 */
    goto L_fn_0481C_0001A5;                  /* jmp 0x01A5 */
L_fn_0481C_000164:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x2E); /* cmp byte es:[bx+-0x1], 0x2E */
    if (cc_ne(cpu)) goto L_fn_0481C_0001A5;  /* jne 0x01A5 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2)), 0x2E); /* cmp byte es:[bx+-0x2], 0x2E */
    if (cc_ne(cpu)) goto L_fn_0481C_0001A5;  /* jne 0x01A5 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x3))); /* mov al, byte es:[bx+-0x3] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04801(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0481C_0001A5;   /* je 0x01A5 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x3))); /* sub word ss:[bp+-0x8], 0x3 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x3A); /* cmp byte es:[bx+-0x1], 0x3A */
    if (cc_ne(cpu)) goto L_fn_0481C_000193;  /* jne 0x0193 */
    RECOMP_TICK(cpu);
    goto L_fn_0481C_00009F;                  /* jmp 0x009F */
L_fn_0481C_000193:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04801(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0481C_000193;   /* je 0x0193 */
L_fn_0481C_0001A5:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0481C_0001D8;  /* jne 0x01D8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1))); /* mov al, byte es:[bx+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04801(cpu);                           /* call 0xFFE5 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0481C_0001BE;   /* je 0x01BE */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x8] */
L_fn_0481C_0001BE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x3A); /* cmp byte es:[bx+-0x1], 0x3A */
    if (cc_ne(cpu)) goto L_fn_0481C_0001CF;  /* jne 0x01CF */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x5C)); /* mov byte es:[bx], 0x5C */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
L_fn_0481C_0001CF:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    goto L_fn_0481C_0001E7;                  /* jmp 0x01E7 */
L_fn_0481C_0001D8:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov al, byte ss:[bp+-0xE] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
    RECOMP_TICK(cpu);
    goto L_fn_0481C_00012B;                  /* jmp 0x012B */
L_fn_0481C_0001E7:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x16C7 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_e(cpu)) goto L_fn_0481C_000230;   /* je 0x0230 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* cmp dx, word ss:[bp+0xE] */
    if (cc_be(cpu)) goto L_fn_0481C_000207;  /* jbe 0x0207 */
    RECOMP_TICK(cpu);
    goto L_fn_0481C_00009F;                  /* jmp 0x009F */
L_fn_0481C_000207:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0x165D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    goto L_fn_0481C_00023F;                  /* jmp 0x023F */
L_fn_0481C_000230:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F831(cpu);                           /* call 2EE1:0A21 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
L_fn_0481C_00023F:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04A5F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04A5F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_04A5F_000082;   /* je 0x0082 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xD089 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_a(cpu)) goto L_fn_04A5F_000044;   /* ja 0x0044 */
    if (cc_b(cpu)) goto L_fn_04A5F_00002C;   /* jb 0x002C */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ae(cpu)) goto L_fn_04A5F_000044;  /* jae 0x0044 */
L_fn_04A5F_00002C:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0545D(cpu);                           /* call 0x09FE */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->di; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0040; recomp_div0("div16"); } } /* div di */
    goto L_fn_04A5F_000085;                  /* jmp 0x0085 */
L_fn_04A5F_000044:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp si, word ss:[bp+0xC] */
    if (cc_ae(cpu)) goto L_fn_04A5F_000082;  /* jae 0x0082 */
L_fn_04A5F_00004B:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0545D(cpu);                           /* call 0x09FE */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_04A5F_000065;  /* jne 0x0065 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_e(cpu)) goto L_fn_04A5F_000069;   /* je 0x0069 */
L_fn_04A5F_000065:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    goto L_fn_04A5F_000085;                  /* jmp 0x0085 */
L_fn_04A5F_000069:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01883(cpu);                           /* call 0xCE24 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp si, word ss:[bp+0xC] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_04A5F_00004B;   /* jb 0x004B */
L_fn_04A5F_000082:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
L_fn_04A5F_000085:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04AEA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04AEA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0x14);              /* mov si, 0x14 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x7630)); /* mov word ss:[bp+-0x4], 0x7630 */
    goto L_fn_04AEA_000032;                  /* jmp 0x0032 */
L_fn_04AEA_000014:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    { uint16_t _r = cpu->ax & 0x300; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x300 */
    flags_cmp16(cpu, cpu->ax, 0x300);        /* cmp ax, 0x300 */
    if (cc_ne(cpu)) goto L_fn_04AEA_00002E;  /* jne 0x002E */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03FEF(cpu);                           /* call 0xF505 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_04AEA_00002E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x14))); /* add word ss:[bp+-0x4], 0x14 */
L_fn_04AEA_000032:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_04AEA_000014;  /* jne 0x0014 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_04B28(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04B28");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x200); /* test word es:[bx+0x2], 0x200 */
    if (cc_e(cpu)) goto L_fn_04B28_000011;   /* je 0x0011 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04AEA(cpu);                           /* call 0xFFC2 */
L_fn_04B28_000011:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov dx, word es:[bx+0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xE], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xC], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_056B8(cpu);                           /* call 0x0B90 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_le(cpu)) goto L_fn_04B28_00004B;  /* jle 0x004B */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0xFFDF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* and word es:[bx+0x2], 0xFFDF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04B28_000074;                  /* jmp 0x0074 */
L_fn_04B28_00004B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_ne(cpu)) goto L_fn_04B28_000064;  /* jne 0x0064 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    { uint16_t _r = cpu->ax & 0xFE7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFE7F */
    { uint16_t _r = cpu->ax | 0x20; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x20 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    goto L_fn_04B28_000071;                  /* jmp 0x0071 */
L_fn_04B28_000064:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x10; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x10 */
L_fn_04B28_000071:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
L_fn_04B28_000074:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x6; return;                  /* ret 0x4 */
}

void fn_04BA0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04BA0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04BB8(cpu);                           /* call 0x0018 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, cpu->ax);                    /* push ax */
    fn_04BB8(cpu); return;                   /* fallthrough 0x004BB8 */
}

void fn_04BB8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04BB8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_04BB8_000012;  /* jne 0x0012 */
L_fn_04BB8_00000C:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_04BB8_0000EB;                  /* jmp 0x00EB */
L_fn_04BB8_000012:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_le(cpu)) goto L_fn_04BB8_000035;  /* jle 0x0035 */
L_fn_04BB8_00001B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    goto L_fn_04BB8_0000E9;                  /* jmp 0x00E9 */
L_fn_04BB8_000035:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
    if (cc_l(cpu)) goto L_fn_04BB8_0000AD;   /* jl 0x00AD */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x110); /* test word es:[bx+0x2], 0x110 */
    if (cc_ne(cpu)) goto L_fn_04BB8_0000AD;  /* jne 0x00AD */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x1); /* test word es:[bx+0x2], 0x1 */
    if (cc_e(cpu)) goto L_fn_04BB8_0000AD;   /* je 0x00AD */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x80; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x80 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x0); /* cmp word es:[bx+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_04BB8_00006D;   /* je 0x006D */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04B28(cpu);                           /* call 0xFF70 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_04BB8_00001B;   /* je 0x001B */
    RECOMP_TICK(cpu);
    goto L_fn_04BB8_00000C;                  /* jmp 0x000C */
    RECOMP_TICK(cpu);
    goto L_fn_04BB8_00001B;                  /* jmp 0x001B */
L_fn_04BB8_00006D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x200); /* test word es:[bx+0x2], 0x200 */
    if (cc_e(cpu)) goto L_fn_04BB8_00007B;   /* je 0x007B */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04AEA(cpu);                           /* call 0xFF32 */
L_fn_04BB8_00007B:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCE2A);            /* mov ax, 0xCE2A */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_056B8(cpu);                           /* call 0x0B00 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_04BB8_0000CC;  /* jne 0x00CC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03EC0(cpu);                           /* call 0xF308 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_04BB8_0000B8;   /* je 0x00B8 */
L_fn_04BB8_0000AD:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) | 0x10; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* or word es:[bx+0x2], 0x10 */
    RECOMP_TICK(cpu);
    goto L_fn_04BB8_00000C;                  /* jmp 0x000C */
L_fn_04BB8_0000B8:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    { uint16_t _r = cpu->ax & 0xFE7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFE7F */
    { uint16_t _r = cpu->ax | 0x20; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x20 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    RECOMP_TICK(cpu);
    goto L_fn_04BB8_00000C;                  /* jmp 0x000C */
L_fn_04BB8_0000CC:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xCE2A), 0xD); /* cmp byte ds:[0xCE2A], 0xD */
    if (cc_ne(cpu)) goto L_fn_04BB8_0000DE;  /* jne 0x00DE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_logic16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0x40); /* test word es:[bx+0x2], 0x40 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_04BB8_00006D;   /* je 0x006D */
L_fn_04BB8_0000DE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    { uint16_t _r = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)) & 0xFFDF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(_r)); } /* and word es:[bx+0x2], 0xFFDF */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCE2A)); /* mov al, byte ds:[0xCE2A] */
L_fn_04BB8_0000E9:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
L_fn_04BB8_0000EB:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7630);            /* mov ax, 0x7630 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04BB8(cpu);                           /* call 0x0000 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04CB2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04CB2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x44)); /* sub sp, 0x44 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01699(cpu);                           /* call 0xC9E7 */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x41)); /* add al, 0x41 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x44], al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x43), (uint8_t)(0x3A)); /* mov byte ss:[bp+-0x43], 0x3A */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42), (uint8_t)(0x5C)); /* mov byte ss:[bp+-0x42], 0x5C */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x41)); /* lea ax, word ss:[bp+-0x41] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01656(cpu);                           /* call 0xC9A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_04CB2_000037;  /* jne 0x0037 */
L_fn_04CB2_000031:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04CB2_000089;                  /* jmp 0x0089 */
L_fn_04CB2_000037:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea ax, word ss:[bp+-0x44] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x1231 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_b(cpu)) goto L_fn_04CB2_00004F;   /* jb 0x004F */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x22)); /* mov word ds:[0x7F], 0x22 */
    RECOMP_TICK(cpu);
    goto L_fn_04CB2_000031;                  /* jmp 0x0031 */
L_fn_04CB2_00004F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_04CB2_000070;  /* jne 0x0070 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EFE1(cpu);                           /* call 2EE1:01D1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_04CB2_000070;  /* jne 0x0070 */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x8)); /* mov word ds:[0x7F], 0x8 */
    RECOMP_TICK(cpu);
    goto L_fn_04CB2_000031;                  /* jmp 0x0031 */
L_fn_04CB2_000070:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea ax, word ss:[bp+-0x44] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0x11C7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
L_fn_04CB2_000089:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04D40(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04D40");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x48)); /* sub sp, 0x48 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_04D40_00001F;  /* jne 0x001F */
    cpu->ah = (uint8_t)(0x19);               /* mov ah, 0x19 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_04D40_00001F:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x40)); /* add al, 0x40 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x48], al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x47), (uint8_t)(0x3A)); /* mov byte ss:[bp+-0x47], 0x3A */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint8_t)(0x5C)); /* mov byte ss:[bp+-0x46], 0x5C */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->ss);           /* mov ax, ss */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->si = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea si, word ss:[bp+-0x45] */
    cpu->ah = (uint8_t)(0x47);               /* mov ah, 0x47 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dl, byte ss:[bp+-0x2] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_ae(cpu)) goto L_fn_04D40_000047;  /* jae 0x0047 */
L_fn_04D40_000041:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04D40_000099;                  /* jmp 0x0099 */
L_fn_04D40_000047:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48)); /* lea ax, word ss:[bp+-0x48] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x11A3 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_b(cpu)) goto L_fn_04D40_00005F;   /* jb 0x005F */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x22)); /* mov word ds:[0x7F], 0x22 */
    RECOMP_TICK(cpu);
    goto L_fn_04D40_000041;                  /* jmp 0x0041 */
L_fn_04D40_00005F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xA] */
    if (cc_ne(cpu)) goto L_fn_04D40_000080;  /* jne 0x0080 */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EFE1(cpu);                           /* call 2EE1:01D1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x8], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_04D40_000080;  /* jne 0x0080 */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x8)); /* mov word ds:[0x7F], 0x8 */
    RECOMP_TICK(cpu);
    goto L_fn_04D40_000041;                  /* jmp 0x0041 */
L_fn_04D40_000080:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48)); /* lea ax, word ss:[bp+-0x48] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05E79(cpu);                           /* call 0x1139 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
L_fn_04D40_000099:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04DDF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04DDF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { uint16_t _r = cpu->ax | cpu->di; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, di */
    if (cc_e(cpu)) goto L_fn_04DDF_000031;   /* je 0x0031 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov ah, byte es:[di] */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    if (cc_e(cpu)) goto L_fn_04DDF_000031;   /* je 0x0031 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7922); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7922 + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ds:[0x7922] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->es)); /* mov word ss:[bp+-0x2], es */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    { uint16_t _r = cpu->bx | cpu->di; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x4], di */
    if (cc_ne(cpu)) goto L_fn_04DDF_00003E;  /* jne 0x003E */
L_fn_04DDF_000031:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_04DDF_00006A;                  /* jmp 0x006A */
L_fn_04DDF_000037:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x4))); /* add word ss:[bp+-0x4], 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+-0x4] */
L_fn_04DDF_00003E:;
    { uint16_t _o = mem_read16(cpu, cpu->es, cpu->di); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word es:[di] */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    { uint16_t _r = cpu->bx | cpu->di; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, di */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_04DDF_000031;   /* je 0x0031 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_04DDF_000031;   /* je 0x0031 */
    flags_cmp8(cpu, cpu->ah, cpu->al);       /* cmp ah, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_04DDF_000037;  /* jne 0x0037 */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + cpu->di)), 0x3D); /* cmp byte es:[bx+di], 0x3D */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_04DDF_000037;  /* jne 0x0037 */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg bx, cx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_04DDF_000037;  /* jne 0x0037 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
L_fn_04DDF_00006A:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04E4F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E4F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
    flags_cmp16(cpu, cpu->cx, 0xA);          /* cmp cx, 0xA */
    if (cc_ne(cpu)) goto L_fn_04E4F_000013;  /* jne 0x0013 */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    goto L_fn_04E4F_000017;                  /* jmp 0x0017 */
L_fn_04E4F_000013:;
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
L_fn_04E4F_000017:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x61);               /* mov al, 0x61 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01967(cpu);                           /* call 0xCB18 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04E7A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E7A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x61);               /* mov al, 0x61 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01967(cpu);                           /* call 0xCAED */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04E97(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04E97");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
    if (cc_ne(cpu)) goto L_fn_04E97_00001D;  /* jne 0x001D */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_04E97_00001F;                  /* jmp 0x001F */
L_fn_04E97_00001D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_04E97_00001F:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x61);               /* mov al, 0x61 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01967(cpu);                           /* call 0xCAD0 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04EBF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04EBF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_e(cpu)) goto L_fn_04EBF_00002A;   /* je 0x002A */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_04EBF_00002A;   /* je 0x002A */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x3A)); /* mov byte es:[bx], 0x3A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
L_fn_04EBF_00002A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x10] */
    if (cc_e(cpu)) goto L_fn_04EBF_00006B;   /* je 0x006B */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_04EBF_00006B;   /* je 0x006B */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0231F(cpu);                           /* call 0xD460 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x5C); /* cmp byte es:[bx+-0x1], 0x5C */
    if (cc_e(cpu)) goto L_fn_04EBF_00006B;   /* je 0x006B */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x2F); /* cmp byte es:[bx+-0x1], 0x2F */
    if (cc_e(cpu)) goto L_fn_04EBF_00006B;   /* je 0x006B */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x5C)); /* mov byte es:[bx], 0x5C */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
L_fn_04EBF_00006B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x14] */
    if (cc_e(cpu)) goto L_fn_04EBF_00008D;   /* je 0x008D */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* push word ss:[bp+0x14] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0231F(cpu);                           /* call 0xD460 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
L_fn_04EBF_00008D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x18] */
    if (cc_e(cpu)) goto L_fn_04EBF_0000C8;   /* je 0x00C8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x16] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_04EBF_0000C8;   /* je 0x00C8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x2E); /* cmp byte es:[bx], 0x2E */
    if (cc_e(cpu)) goto L_fn_04EBF_0000AE;   /* je 0x00AE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x2E)); /* mov byte es:[bx], 0x2E */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
L_fn_04EBF_0000AE:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* push word ss:[bp+0x18] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* push word ss:[bp+0x16] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0231F(cpu);                           /* call 0xD460 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
L_fn_04EBF_0000C8:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04F90(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04F90");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    if (cpu->cx == 0) goto L_fn_04F90_000021; /* jcxz 0x0021 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1))); /* mov al, byte ds:[si+-0x1] */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di - 0x1))); /* mov cl, byte es:[di+-0x1] */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
L_fn_04F90_000021:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04FB8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04FB8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    if (cc_ae(cpu)) goto L_fn_04FB8_000018;  /* jae 0x0018 */
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
L_fn_04FB8_000018:;
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_04FDC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04FDC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    flags_logic16(cpu, cpu->di & 0x1);       /* test di, 0x1 */
    if (cc_e(cpu)) goto L_fn_04FDC_00001A;   /* je 0x001A */
    if (cpu->cx == 0) goto L_fn_04FDC_000021; /* jcxz 0x0021 */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_04FDC_00001A:;
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    if (cc_ae(cpu)) goto L_fn_04FDC_000021;  /* jae 0x0021 */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
L_fn_04FDC_000021:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05000(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05000");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04FDC(cpu);                           /* call 0xFFDC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0501F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0501F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AFF(cpu);                           /* call 0xCAE0 */
    if (cc_ae(cpu)) goto L_fn_0501F_00001D;  /* jae 0x001D */
    cpu->flags |= FLAG_DF;                   /* std */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_0501F_000020;                  /* jmp 0x0020 */
L_fn_0501F_00001D:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_0501F_000020:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0501F_000033;   /* je 0x0033 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->cx)); /* add si, cx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->cx)); /* add di, cx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_0501F_000033:;
    flags_logic16(cpu, cpu->di & 0x1);       /* test di, 0x1 */
    if (cc_e(cpu)) goto L_fn_0501F_00003D;   /* je 0x003D */
    if (cpu->cx == 0) goto L_fn_0501F_00004C; /* jcxz 0x004C */
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_0501F_00003D:;
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->ax)); /* sub si, ax */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    if (cc_ae(cpu)) goto L_fn_0501F_00004C;  /* jae 0x004C */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
L_fn_0501F_00004C:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05071(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05071");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0501F(cpu);                           /* call 0xFFAE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_05092(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05092");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov cx, word ss:[bp+0x4] */
    cpu->ah = (uint8_t)(0x3C);               /* mov ah, 0x3C */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_05092_000013;   /* jb 0x0013 */
    goto L_fn_05092_000017;                  /* jmp 0x0017 */
L_fn_05092_000013:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xC879 */
L_fn_05092_000017:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x8; return;                  /* ret 0x6 */
}

void fn_050AD(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_050AD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->cx)); /* sub cx, cx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->dx)); /* sub dx, dx */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x4; return;                  /* ret 0x2 */
}

void fn_050BF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_050BF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    flags_logic16(cpu, cpu->si & 0xC000);    /* test si, 0xC000 */
    if (cc_ne(cpu)) goto L_fn_050BF_00001C;  /* jne 0x001C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77EA)); /* mov ax, word ds:[0x77EA] */
    { uint16_t _r = cpu->ax & 0xC000; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xC000 */
    { uint16_t _r = cpu->si | cpu->ax; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, ax */
L_fn_050BF_00001C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03488(cpu);                           /* call 0xE3C9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_logic16(cpu, cpu->si & 0x100);     /* test si, 0x100 */
    if (cc_ne(cpu)) goto L_fn_050BF_000039;  /* jne 0x0039 */
    goto L_fn_050BF_0000B9;                  /* jmp 0x00B9 */
L_fn_050BF_000039:;
    { uint16_t _r = cpu->di & mem_read16(cpu, cpu->ds, 0x77EC); flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, word ds:[0x77EC] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    flags_logic16(cpu, cpu->ax & 0x180);     /* test ax, 0x180 */
    if (cc_ne(cpu)) goto L_fn_050BF_00004B;  /* jne 0x004B */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xC84C */
L_fn_050BF_00004B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xFFFF); /* cmp word ss:[bp+-0x2], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_050BF_000074;  /* jne 0x0074 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x77EE), 0x2); /* cmp word ds:[0x77EE], 0x2 */
    if (cc_e(cpu)) goto L_fn_050BF_000062;   /* je 0x0062 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x77EE)); /* push word ds:[0x77EE] */
L_fn_050BF_00005C:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xC84C */
    goto L_fn_050BF_000169;                  /* jmp 0x0169 */
L_fn_050BF_000062:;
    flags_logic16(cpu, cpu->di & 0x80);      /* test di, 0x80 */
    if (cc_e(cpu)) goto L_fn_050BF_00006C;   /* je 0x006C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_050BF_00006F;                  /* jmp 0x006F */
L_fn_050BF_00006C:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_050BF_00006F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    goto L_fn_050BF_000080;                  /* jmp 0x0080 */
L_fn_050BF_000074:;
    flags_logic16(cpu, cpu->si & 0x400);     /* test si, 0x400 */
    if (cc_e(cpu)) goto L_fn_050BF_0000B9;   /* je 0x00B9 */
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    push16(cpu, cpu->ax);                    /* push ax */
    RECOMP_TICK(cpu);
    goto L_fn_050BF_00005C;                  /* jmp 0x005C */
L_fn_050BF_000080:;
    flags_logic16(cpu, cpu->si & 0xF0);      /* test si, 0xF0 */
    if (cc_e(cpu)) goto L_fn_050BF_0000A4;   /* je 0x00A4 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05092(cpu);                           /* call 0xFFD3 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ge(cpu)) goto L_fn_050BF_00009B;  /* jge 0x009B */
    goto L_fn_050BF_000167;                  /* jmp 0x0167 */
L_fn_050BF_00009B:;
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_034CD(cpu);                           /* call 0xE40E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    goto L_fn_050BF_0000B9;                  /* jmp 0x00B9 */
L_fn_050BF_0000A4:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05092(cpu);                           /* call 0xFFD3 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ge(cpu)) goto L_fn_050BF_000134;  /* jge 0x0134 */
    goto L_fn_050BF_000167;                  /* jmp 0x0167 */
L_fn_050BF_0000B9:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0522E(cpu);                           /* call 0x016F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_l(cpu)) goto L_fn_050BF_000134;   /* jl 0x0134 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02B5C(cpu);                           /* call 0xDA9D */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_logic16(cpu, cpu->ax & 0x80);      /* test ax, 0x80 */
    if (cc_e(cpu)) goto L_fn_050BF_000104;   /* je 0x0104 */
    { uint16_t _r = cpu->si | 0x2000; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, 0x2000 */
    flags_logic16(cpu, cpu->si & 0x8000);    /* test si, 0x8000 */
    if (cc_e(cpu)) goto L_fn_050BF_00010E;   /* je 0x010E */
    { uint16_t _r = cpu->ax & 0xFF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFF */
    { uint16_t _r = cpu->ax | 0x20; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x20 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02B5C(cpu);                           /* call 0xDA9D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_050BF_00010E;                  /* jmp 0x010E */
L_fn_050BF_000104:;
    flags_logic16(cpu, cpu->si & 0x200);     /* test si, 0x200 */
    if (cc_e(cpu)) goto L_fn_050BF_00010E;   /* je 0x010E */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_050AD(cpu);                           /* call 0xFFEE */
L_fn_050BF_00010E:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x1); /* test word ss:[bp+-0x2], 0x1 */
    if (cc_e(cpu)) goto L_fn_050BF_000134;   /* je 0x0134 */
    flags_logic16(cpu, cpu->si & 0x100);     /* test si, 0x100 */
    if (cc_e(cpu)) goto L_fn_050BF_000134;   /* je 0x0134 */
    flags_logic16(cpu, cpu->si & 0xF0);      /* test si, 0xF0 */
    if (cc_e(cpu)) goto L_fn_050BF_000134;   /* je 0x0134 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03488(cpu);                           /* call 0xE3C9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_050BF_000134:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_l(cpu)) goto L_fn_050BF_000167;   /* jl 0x0167 */
    flags_logic16(cpu, cpu->si & 0x300);     /* test si, 0x300 */
    if (cc_e(cpu)) goto L_fn_050BF_000143;   /* je 0x0143 */
    cpu->ax = (uint16_t)(0x1000);            /* mov ax, 0x1000 */
    goto L_fn_050BF_000145;                  /* jmp 0x0145 */
L_fn_050BF_000143:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_050BF_000145:;
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _r = cpu->dx & 0xF8FF; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xF8FF */
    { uint16_t _r = cpu->dx | cpu->ax; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x1); /* test word ss:[bp+-0x2], 0x1 */
    if (cc_e(cpu)) goto L_fn_050BF_000159;   /* je 0x0159 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_050BF_00015C;                  /* jmp 0x015C */
L_fn_050BF_000159:;
    cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
L_fn_050BF_00015C:;
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    { uint16_t _r = cpu->dx | cpu->ax; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x77C2], dx */
L_fn_050BF_000167:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
L_fn_050BF_000169:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0522E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0522E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    flags_logic16(cpu, cpu->cx & 0x2);       /* test cx, 0x2 */
    if (cc_ne(cpu)) goto L_fn_0522E_00001B;  /* jne 0x001B */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    flags_logic16(cpu, cpu->cx & 0x4);       /* test cx, 0x4 */
    if (cc_ne(cpu)) goto L_fn_0522E_00001B;  /* jne 0x001B */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
L_fn_0522E_00001B:;
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    cpu->cl = (uint8_t)(0xF0);               /* mov cl, 0xF0 */
    { uint8_t _r = cpu->cl & mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* and cl, byte ss:[bp+0xA] */
    { uint8_t _r = cpu->al | cpu->cl; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, cl */
    cpu->ah = (uint8_t)(0x3D);               /* mov ah, 0x3D */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_0522E_000047;   /* jb 0x0047 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax & 0xB8FF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xB8FF */
    { uint16_t _r = cpu->ax | 0x8000; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x8000 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x77C2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    goto L_fn_0522E_00004B;                  /* jmp 0x004B */
L_fn_0522E_000047:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xC6DD */
L_fn_0522E_00004B:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

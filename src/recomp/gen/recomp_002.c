#include "recomp_all.h"

void fn_01C0F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01C0F");
    cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp cx, word ds:[0x77C0] */
    if (cc_ae(cpu)) goto L_fn_01C0F_000041;  /* jae 0x0041 */
L_fn_01C0F_000009:;
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x77C2), (uint16_t)(0x0)); /* mov word ds:[bx+0x77C2], 0x0 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7634), (uint8_t)(0xFF)); /* mov byte ds:[bx+0x7634], 0xFF */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7630)); /* add ax, 0x7630 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7642), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x7642], ax */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x77C0)); /* cmp cx, word ds:[0x77C0] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_01C0F_000009;   /* jb 0x0009 */
L_fn_01C0F_000041:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7634)); /* mov al, byte ds:[0x7634] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01956(cpu);                           /* call 0xFD47 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_01C0F_000056;  /* jne 0x0056 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x7632) & 0xFDFF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7632, (uint16_t)(_r)); } /* and word ds:[0x7632], 0xFDFF */
L_fn_01C0F_000056:;
    cpu->ax = (uint16_t)(0x200);             /* mov ax, 0x200 */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x7632) & 0x200); /* test word ds:[0x7632], 0x200 */
    if (cc_e(cpu)) goto L_fn_01C0F_000067;   /* je 0x0067 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_01C0F_000069;                  /* jmp 0x0069 */
L_fn_01C0F_000067:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_01C0F_000069:;
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7630);            /* mov ax, 0x7630 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_057B2(cpu);                           /* call 0x3BA3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7648)); /* mov al, byte ds:[0x7648] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01956(cpu);                           /* call 0xFD47 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_01C0F_000092;  /* jne 0x0092 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x7646) & 0xFDFF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7646, (uint16_t)(_r)); } /* and word ds:[0x7646], 0xFDFF */
L_fn_01C0F_000092:;
    cpu->ax = (uint16_t)(0x200);             /* mov ax, 0x200 */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0x7646) & 0x200); /* test word ds:[0x7646], 0x200 */
    if (cc_e(cpu)) goto L_fn_01C0F_0000A3;   /* je 0x00A3 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    goto L_fn_01C0F_0000A5;                  /* jmp 0x00A5 */
L_fn_01C0F_0000A3:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_01C0F_0000A5:;
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7644);            /* mov ax, 0x7644 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_057B2(cpu);                           /* call 0x3BA3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01CC9(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01CC9");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06263(cpu);                           /* call 0x459A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01BC2(cpu);                           /* call 0xFEF9 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01BD7(cpu);                           /* call 0xFF0E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_01D09(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01D09");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01673(cpu);                           /* call 0xF96A */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01686(cpu);                           /* call 0xF97D */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_06139(cpu);                           /* call 0x4430 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_e(cpu)) goto L_fn_01D09_00004E;   /* je 0x004E */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
L_fn_01D09_00004E:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_01D61(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01D61");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_01D61_000010;  /* jne 0x0010 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_01D61_00002A;                  /* jmp 0x002A */
L_fn_01D61_000010:;
    cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7523)) & 0x8); /* test byte ds:[bx+0x7523], 0x8 */
    if (cc_e(cpu)) goto L_fn_01D61_000026;   /* je 0x0026 */
    cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFE0)); /* add ax, 0xFFE0 */
    goto L_fn_01D61_00002A;                  /* jmp 0x002A */
L_fn_01D61_000026:;
    cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
L_fn_01D61_00002A:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_01D8D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01D8D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ah = (uint8_t)(0x41);               /* mov ah, 0x41 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_01D8D_000012;   /* jb 0x0012 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_01D8D_000016;                  /* jmp 0x0016 */
L_fn_01D8D_000012:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xFB7E */
L_fn_01D8D_000016:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->al = (uint8_t)(cpu->dh);            /* mov al, dh */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DAC(cpu);                           /* call 0x001F */
    cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
    bcd_aam(cpu, 16);                        /* aam 0x10 */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DB5(cpu);                           /* call 0x0028 */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x90)); /* add al, 0x90 */
    bcd_daa(cpu);                            /* daa */
    cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0x40, 8)); /* adc al, 0x40 */
    bcd_daa(cpu);                            /* daa */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01DA5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DA5");
    cpu->al = (uint8_t)(cpu->dh);            /* mov al, dh */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DAC(cpu);                           /* call 0x0007 */
    cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
    fn_01DAC(cpu); return;                   /* fallthrough 0x001DAC */
}

void fn_01DAC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DAC");
    bcd_aam(cpu, 16);                        /* aam 0x10 */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DB5(cpu);                           /* call 0x0009 */
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    fn_01DB5(cpu); return;                   /* fallthrough 0x001DB5 */
}

void fn_01DB5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DB5");
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x90)); /* add al, 0x90 */
    bcd_daa(cpu);                            /* daa */
    cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0x40, 8)); /* adc al, 0x40 */
    bcd_daa(cpu);                            /* daa */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01DBD(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DBD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x96)); /* sub sp, 0x96 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x0)); /* mov word ss:[bp+-0x12], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x50)); /* mov word ss:[bp+-0x14], 0x50 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x0)); /* mov word ss:[bp+-0x16], 0x0 */
    goto L_fn_01DBD_000064;                  /* jmp 0x0064 */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->sp += 2; return;                    /* ret */
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(cpu->al)); /* mov byte ss:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x14] */
    if (cc_ne(cpu)) goto L_fn_01DBD_000063;  /* jne 0x0063 */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* call word ss:[bp+0xE] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_01DBD_000053;  /* jne 0x0053 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
L_fn_01DBD_000053:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x50)); /* mov word ss:[bp+-0x14], 0x50 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), cpu->di))); /* add word ss:[bp+-0x12], di */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea di, word ss:[bp+-0x96] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
L_fn_01DBD_000063:;
    cpu->sp += 2; return;                    /* ret */
L_fn_01DBD_000064:;
    push16(cpu, cpu->es);                    /* push es */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea di, word ss:[bp+-0x96] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x4], di */
L_fn_01DBD_00006D:;
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
L_fn_01DBD_000070:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
L_fn_01DBD_000073:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_01DBD_00008B;   /* je 0x008B */
    flags_cmp8(cpu, cpu->al, 0x25);          /* cmp al, 0x25 */
    if (cc_e(cpu)) goto L_fn_01DBD_00008E;   /* je 0x008E */
L_fn_01DBD_00007D:;
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(cpu->al)); /* mov byte ss:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x14] */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_01DBD_000073;   /* jg 0x0073 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DED(cpu);                           /* call 0x0030 */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_000073;                  /* jmp 0x0073 */
L_fn_01DBD_00008B:;
    goto L_fn_01DBD_000473;                  /* jmp 0x0473 */
L_fn_01DBD_00008E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x10], si */
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x25);          /* cmp al, 0x25 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_01DBD_00007D;   /* je 0x007D */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x4], di */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0xE], cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x20)); /* mov word ss:[bp+-0x2], 0x20 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(cpu->cl)); /* mov byte ss:[bp+-0xB], cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x8], 0xFFFF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0xA], 0xFFFF */
    goto L_fn_01DBD_0000B5;                  /* jmp 0x00B5 */
L_fn_01DBD_0000B3:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
L_fn_01DBD_0000B5:;
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bl = (uint8_t)(flags_sub8(cpu, cpu->bl, 0x20)); /* sub bl, 0x20 */
    flags_cmp8(cpu, cpu->bl, 0x60);          /* cmp bl, 0x60 */
    if (cc_ae(cpu)) goto L_fn_01DBD_0000D6;  /* jae 0x00D6 */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x785F))); /* mov bl, byte ds:[bx+0x785F] */
    flags_cmp16(cpu, cpu->bx, 0x17);         /* cmp bx, 0x17 */
    if (cc_be(cpu)) goto L_fn_01DBD_0000CF;  /* jbe 0x00CF */
    goto L_fn_01DBD_00045F;                  /* jmp 0x045F */
L_fn_01DBD_0000CF:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x2250)); /* jmp word cs:[bx+0x2250] */
      switch (_t) {
        case 0x1EAC: goto L_fn_01DBD_0000EF;
        case 0x1E96: goto L_fn_01DBD_0000D9;
        case 0x1EE1: goto L_fn_01DBD_000124;
        case 0x1EA1: goto L_fn_01DBD_0000E4;
        case 0x1F0F: goto L_fn_01DBD_000152;
        case 0x1F1C: goto L_fn_01DBD_00015F;
        case 0x1F5A: goto L_fn_01DBD_00019D;
        case 0x1F61: goto L_fn_01DBD_0001A4;
        case 0x1F66: goto L_fn_01DBD_0001A9;
        case 0x1ECA: goto L_fn_01DBD_00010D;
        case 0x1F8F: goto L_fn_01DBD_0001D2;
        case 0x1F6D: goto L_fn_01DBD_0001B0;
        case 0x1F71: goto L_fn_01DBD_0001B4;
        case 0x1F75: goto L_fn_01DBD_0001B8;
        case 0x1FEF: goto L_fn_01DBD_000232;
        case 0x209C: goto L_fn_01DBD_0002DF;
        case 0x203F: goto L_fn_01DBD_000282;
        case 0x205F: goto L_fn_01DBD_0002A2;
        case 0x21E0: goto L_fn_01DBD_000423;
        case 0x221C: goto L_fn_01DBD_00045F;
        case 0x1EBC: goto L_fn_01DBD_0000FF;
        case 0x1EC2: goto L_fn_01DBD_000105;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
L_fn_01DBD_0000D6:;
    goto L_fn_01DBD_00045F;                  /* jmp 0x045F */
L_fn_01DBD_0000D9:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_01DBD_0000D6;   /* ja 0x00D6 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_0000E4:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_01DBD_0000D6;   /* ja 0x00D6 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x2; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x2 */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_0000EF:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_01DBD_0000D6;   /* ja 0x00D6 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB)), 0x2B); /* cmp byte ss:[bp+-0xB], 0x2B */
    if (cc_e(cpu)) goto L_fn_01DBD_0000FD;   /* je 0x00FD */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0xB], dl */
L_fn_01DBD_0000FD:;
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_0000FF:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0xFFDF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* and word ss:[bp+-0x2], 0xFFDF */
    goto L_fn_01DBD_000109;                  /* jmp 0x0109 */
L_fn_01DBD_000105:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x20; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x20 */
L_fn_01DBD_000109:;
    cpu->ch = (uint8_t)(0x5);                /* mov ch, 0x5 */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_00010D:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    if (cc_a(cpu)) goto L_fn_01DBD_00015F;   /* ja 0x015F */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x2); /* test word ss:[bp+-0x2], 0x2 */
    if (cc_ne(cpu)) goto L_fn_01DBD_000142;  /* jne 0x0142 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x8; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x8 */
    cpu->ch = (uint8_t)(0x1);                /* mov ch, 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_000121:;
    goto L_fn_01DBD_00045F;                  /* jmp 0x045F */
L_fn_01DBD_000124:;
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    flags_cmp8(cpu, cpu->ch, 0x2);           /* cmp ch, 0x2 */
    if (cc_ae(cpu)) goto L_fn_01DBD_000145;  /* jae 0x0145 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ns(cpu)) goto L_fn_01DBD_00013D;  /* jns 0x013D */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x2; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x2 */
L_fn_01DBD_00013D:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ch = (uint8_t)(0x3);                /* mov ch, 0x3 */
L_fn_01DBD_000142:;
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_000145:;
    flags_cmp8(cpu, cpu->ch, 0x4);           /* cmp ch, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01DBD_000121;  /* jne 0x0121 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    { int _cf = cf(cpu); cpu->ch = (uint8_t)(flags_add8(cpu, cpu->ch, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ch */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_000152:;
    flags_cmp8(cpu, cpu->ch, 0x4);           /* cmp ch, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_ae(cpu)) goto L_fn_01DBD_000121;  /* jae 0x0121 */
    cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_00015F:;
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x30)); /* sub al, 0x30 */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp8(cpu, cpu->ch, 0x2);           /* cmp ch, 0x2 */
    if (cc_a(cpu)) goto L_fn_01DBD_000181;   /* ja 0x0181 */
    cpu->ch = (uint8_t)(0x2);                /* mov ch, 0x2 */
    { uint16_t _t = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); cpu->ax = (uint16_t)(_t); } /* xchg word ss:[bp+-0x8], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_01DBD_000142;   /* jl 0x0142 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_000181:;
    flags_cmp8(cpu, cpu->ch, 0x4);           /* cmp ch, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01DBD_000121;  /* jne 0x0121 */
    { uint16_t _t = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); cpu->ax = (uint16_t)(_t); } /* xchg word ss:[bp+-0xA], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_01DBD_000142;   /* je 0x0142 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), cpu->ax))); /* add word ss:[bp+-0xA], ax */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_0000B3;                  /* jmp 0x00B3 */
L_fn_01DBD_00019D:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x10; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x10 */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_000109;                  /* jmp 0x0109 */
L_fn_01DBD_0001A4:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x100; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x100 */
L_fn_01DBD_0001A9:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0xFFEF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* and word ss:[bp+-0x2], 0xFFEF */
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_000109;                  /* jmp 0x0109 */
L_fn_01DBD_0001B0:;
    cpu->bh = (uint8_t)(0x8);                /* mov bh, 0x8 */
    goto L_fn_01DBD_0001BE;                  /* jmp 0x01BE */
L_fn_01DBD_0001B4:;
    cpu->bh = (uint8_t)(0xA);                /* mov bh, 0xA */
    goto L_fn_01DBD_0001C2;                  /* jmp 0x01C2 */
L_fn_01DBD_0001B8:;
    cpu->bh = (uint8_t)(0x10);               /* mov bh, 0x10 */
    cpu->bl = (uint8_t)(0xE9);               /* mov bl, 0xE9 */
    cpu->bl = (uint8_t)(flags_add8(cpu, cpu->bl, cpu->dl)); /* add bl, dl */
L_fn_01DBD_0001BE:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(0x0)); /* mov byte ss:[bp+-0xB], 0x0 */
L_fn_01DBD_0001C2:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x6], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    goto L_fn_01DBD_0001E2;                  /* jmp 0x01E2 */
L_fn_01DBD_0001D2:;
    cpu->bh = (uint8_t)(0xA);                /* mov bh, 0xA */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x6], 0x1 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
L_fn_01DBD_0001E2:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x10); /* test word ss:[bp+-0x2], 0x10 */
    if (cc_e(cpu)) goto L_fn_01DBD_0001F3;   /* je 0x01F3 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov dx, word ss:[di] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_01DBD_0001F3:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+0x4], di */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea di, word ss:[bp+-0x45] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_01DBD_00020F;  /* jne 0x020F */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_01DBD_00020F;  /* jne 0x020F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_01DBD_000213;  /* jne 0x0213 */
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(0x0)); /* mov byte ss:[di], 0x0 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    goto L_fn_01DBD_000223;                  /* jmp 0x0223 */
L_fn_01DBD_00020F:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x4; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x4 */
L_fn_01DBD_000213:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(cpu->bh);            /* mov al, bh */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01967(cpu);                           /* call 0xFBAA */
L_fn_01DBD_000223:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ge(cpu)) goto L_fn_01DBD_00022F;  /* jge 0x022F */
    goto L_fn_01DBD_000323;                  /* jmp 0x0323 */
L_fn_01DBD_00022F:;
    goto L_fn_01DBD_000331;                  /* jmp 0x0331 */
L_fn_01DBD_000232:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x46)); /* lea di, word ss:[bp+-0x46] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+0x4], bx */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x20); /* test word ss:[bp+-0x2], 0x20 */
    if (cc_e(cpu)) goto L_fn_01DBD_00025D;   /* je 0x025D */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+0x4], bx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DA5(cpu);                           /* call 0xFFE8 */
    cpu->al = (uint8_t)(0x3A);               /* mov al, 0x3A */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
L_fn_01DBD_00025D:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DA5(cpu);                           /* call 0xFFE8 */
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(0x0)); /* mov byte ss:[di], 0x0 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x6], 0x0 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0xFFFB; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* and word ss:[bp+-0x2], 0xFFFB */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x46)); /* lea cx, word ss:[bp+-0x46] */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->cx)); /* sub di, cx */
    { uint16_t _t = cpu->di; cpu->di = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg di, cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_g(cpu)) goto L_fn_01DBD_00027F;   /* jg 0x027F */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
L_fn_01DBD_00027F:;
    goto L_fn_01DBD_000323;                  /* jmp 0x0323 */
L_fn_01DBD_000282:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea di, word ss:[bp+-0x45] */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    mem_write16(cpu, cpu->ss, cpu->di, (uint16_t)(cpu->ax)); /* mov word ss:[di], ax */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_01DBD_000366;                  /* jmp 0x0366 */
L_fn_01DBD_0002A2:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x20); /* test word ss:[bp+-0x2], 0x20 */
    if (cc_ne(cpu)) goto L_fn_01DBD_0002BF;  /* jne 0x02BF */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    goto L_fn_01DBD_0002CA;                  /* jmp 0x02CA */
L_fn_01DBD_0002BF:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, cpu->di); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->di + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x4))); /* add word ss:[bp+0x4], 0x4 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { uint16_t _r = cpu->ax | cpu->di; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, di */
L_fn_01DBD_0002CA:;
    if (cc_ne(cpu)) goto L_fn_01DBD_0002D1;  /* jne 0x02D1 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(0x7858);            /* mov di, 0x7858 */
L_fn_01DBD_0002D1:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DD7(cpu);                           /* call 0x001A */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* cmp cx, word ss:[bp+-0xA] */
    if (cc_be(cpu)) goto L_fn_01DBD_0002DC;  /* jbe 0x02DC */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
L_fn_01DBD_0002DC:;
    goto L_fn_01DBD_000366;                  /* jmp 0x0366 */
L_fn_01DBD_0002DF:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_ge(cpu)) goto L_fn_01DBD_0002F2;  /* jge 0x02F2 */
    cpu->cx = (uint16_t)(0x6);               /* mov cx, 0x6 */
L_fn_01DBD_0002F2:;
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->bx = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea bx, word ss:[bp+-0x45] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    flags_logic16(cpu, cpu->ax & 0x100);     /* test ax, 0x100 */
    if (cc_e(cpu)) goto L_fn_01DBD_000313;   /* je 0x0313 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0xA))); /* add word ss:[bp+0x4], 0xA */
    goto L_fn_01DBD_00031A;                  /* jmp 0x031A */
L_fn_01DBD_000313:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x8))); /* add word ss:[bp+0x4], 0x8 */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
L_fn_01DBD_00031A:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C4B(cpu);                           /* call 0x0E8E */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea di, word ss:[bp+-0x45] */
L_fn_01DBD_000323:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x8); /* test word ss:[bp+-0x2], 0x8 */
    if (cc_e(cpu)) goto L_fn_01DBD_000342;   /* je 0x0342 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_le(cpu)) goto L_fn_01DBD_000342;  /* jle 0x0342 */
L_fn_01DBD_000331:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DD7(cpu);                           /* call 0x001A */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), 0x2D); /* cmp byte es:[di], 0x2D */
    if (cc_ne(cpu)) goto L_fn_01DBD_00033B;  /* jne 0x033B */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_01DBD_00033B:;
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->cx)); /* sub dx, cx */
    if (cc_le(cpu)) goto L_fn_01DBD_000342;  /* jle 0x0342 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
L_fn_01DBD_000342:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), 0x2D); /* cmp byte es:[di], 0x2D */
    if (cc_e(cpu)) goto L_fn_01DBD_000353;   /* je 0x0353 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB))); /* mov al, byte ss:[bp+-0xB] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_01DBD_000363;   /* je 0x0363 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_01DBD_000353:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_le(cpu)) goto L_fn_01DBD_000363;  /* jle 0x0363 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_ge(cpu)) goto L_fn_01DBD_000363;  /* jge 0x0363 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0xE] */
L_fn_01DBD_000363:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DD7(cpu);                           /* call 0x001A */
L_fn_01DBD_000366:;
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_ne(cpu)) goto L_fn_01DBD_00038C;  /* jne 0x038C */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov ah, byte ss:[bp+-0x5] */
    flags_cmp8(cpu, cpu->ah, 0x6F);          /* cmp ah, 0x6F */
    if (cc_ne(cpu)) goto L_fn_01DBD_00038E;  /* jne 0x038E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_g(cpu)) goto L_fn_01DBD_00038C;   /* jg 0x038C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x1)); /* mov word ss:[bp+-0xE], 0x1 */
L_fn_01DBD_00038C:;
    goto L_fn_01DBD_0003A9;                  /* jmp 0x03A9 */
L_fn_01DBD_00038E:;
    flags_cmp8(cpu, cpu->ah, 0x78);          /* cmp ah, 0x78 */
    if (cc_e(cpu)) goto L_fn_01DBD_000398;   /* je 0x0398 */
    flags_cmp8(cpu, cpu->ah, 0x58);          /* cmp ah, 0x58 */
    if (cc_ne(cpu)) goto L_fn_01DBD_0003A9;  /* jne 0x03A9 */
L_fn_01DBD_000398:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x40; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x40 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x2))); /* sub word ss:[bp+-0xE], 0x2 */
    if (cc_ge(cpu)) goto L_fn_01DBD_0003A9;  /* jge 0x03A9 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
L_fn_01DBD_0003A9:;
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add cx, word ss:[bp+-0xE] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x2); /* test word ss:[bp+-0x2], 0x2 */
    if (cc_ne(cpu)) goto L_fn_01DBD_0003BF;  /* jne 0x03BF */
    goto L_fn_01DBD_0003BB;                  /* jmp 0x03BB */
L_fn_01DBD_0003B5:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0x0027 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
L_fn_01DBD_0003BB:;
    flags_cmp16(cpu, cpu->bx, cpu->cx);      /* cmp bx, cx */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_01DBD_0003B5;   /* jg 0x03B5 */
L_fn_01DBD_0003BF:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x40); /* test word ss:[bp+-0x2], 0x40 */
    if (cc_e(cpu)) goto L_fn_01DBD_0003D1;   /* je 0x03D1 */
    cpu->al = (uint8_t)(0x30);               /* mov al, 0x30 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0x0027 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0x0027 */
L_fn_01DBD_0003D1:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov dx, word ss:[bp+-0xE] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_le(cpu)) goto L_fn_01DBD_0003FF;  /* jle 0x03FF */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->dx)); /* sub cx, dx */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->dx)); /* sub bx, dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    flags_cmp8(cpu, cpu->al, 0x2D);          /* cmp al, 0x2D */
    if (cc_e(cpu)) goto L_fn_01DBD_0003EB;   /* je 0x03EB */
    flags_cmp8(cpu, cpu->al, 0x20);          /* cmp al, 0x20 */
    if (cc_e(cpu)) goto L_fn_01DBD_0003EB;   /* je 0x03EB */
    flags_cmp8(cpu, cpu->al, 0x2B);          /* cmp al, 0x2B */
    if (cc_ne(cpu)) goto L_fn_01DBD_0003F2;  /* jne 0x03F2 */
L_fn_01DBD_0003EB:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0x0027 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
L_fn_01DBD_0003F2:;
    { uint16_t _t = cpu->dx; cpu->dx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg dx, cx */
    if (cpu->cx == 0) goto L_fn_01DBD_0003FD; /* jcxz 0x03FD */
L_fn_01DBD_0003F6:;
    cpu->al = (uint8_t)(0x30);               /* mov al, 0x30 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0x0027 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01DBD_0003F6; /* loop 0x03F6 */
L_fn_01DBD_0003FD:;
    { uint16_t _t = cpu->dx; cpu->dx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg dx, cx */
L_fn_01DBD_0003FF:;
    if (cpu->cx == 0) goto L_fn_01DBD_000413; /* jcxz 0x0413 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->cx)); /* sub bx, cx */
L_fn_01DBD_000403:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(cpu->al)); /* mov byte ss:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x14] */
    if (cc_g(cpu)) goto L_fn_01DBD_000411;   /* jg 0x0411 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DED(cpu);                           /* call 0x0030 */
L_fn_01DBD_000411:;
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01DBD_000403; /* loop 0x0403 */
L_fn_01DBD_000413:;
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_le(cpu)) goto L_fn_01DBD_000420;  /* jle 0x0420 */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_01DBD_000419:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0x0027 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01DBD_000419; /* loop 0x0419 */
L_fn_01DBD_000420:;
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_000070;                  /* jmp 0x0070 */
L_fn_01DBD_000423:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x20); /* test word ss:[bp+-0x2], 0x20 */
    if (cc_ne(cpu)) goto L_fn_01DBD_00043B;  /* jne 0x043B */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    goto L_fn_01DBD_000442;                  /* jmp 0x0442 */
L_fn_01DBD_00043B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, cpu->di); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->di + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x4))); /* add word ss:[bp+0x4], 0x4 */
L_fn_01DBD_000442:;
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)))); /* sub al, byte ss:[bp+-0x14] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)))); /* add ax, word ss:[bp+-0x12] */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->ax)); /* mov word es:[di], ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x10); /* test word ss:[bp+-0x2], 0x10 */
    if (cc_e(cpu)) goto L_fn_01DBD_00045C;   /* je 0x045C */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
L_fn_01DBD_00045C:;
    RECOMP_TICK(cpu);
    goto L_fn_01DBD_00006D;                  /* jmp 0x006D */
L_fn_01DBD_00045F:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov si, word ss:[bp+-0x10] */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov es, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(0x25);               /* mov al, 0x25 */
L_fn_01DBD_00046A:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0x0027 */
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01DBD_00046A;  /* jne 0x046A */
L_fn_01DBD_000473:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x50); /* cmp byte ss:[bp+-0x14], 0x50 */
    if (cc_ge(cpu)) goto L_fn_01DBD_00047C;  /* jge 0x047C */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DED(cpu);                           /* call 0x0030 */
L_fn_01DBD_00047C:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
    if (cc_e(cpu)) goto L_fn_01DBD_000488;   /* je 0x0488 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_01DBD_00048B;                  /* jmp 0x048B */
L_fn_01DBD_000488:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
L_fn_01DBD_00048B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xE; return;                  /* ret 0xC */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->cx--; if (cpu->cx != 0 && zf(cpu)) goto L_fn_01DBD_0004B7; /* loopz 0x04B7 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xF1E)); /* mov ax, word ds:[0xF1E] */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x1F, 8)); /* sbb al, 0x1F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->ds = (uint16_t)(pop32(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); cpu->sp += 0x8F1E; if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf 0x8F1E */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    mem_write16(cpu, cpu->es, cpu->di, port_in16(cpu, cpu->dx)); cpu->di += df(cpu) ? -2 : 2; /* insw */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_no(cpu)) { recomp_dispatch(cpu, 0x228, 0x9); return; } /* tail-jcc 0x002289 */ /* jno 0x04CC */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x228, 0xB); return; } /* tail-jcc 0x00228B */ /* jne 0x04CE */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->bx) & cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(_r)); } /* and byte ds:[bx], bh */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x20)) & cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x20), (uint8_t)(_r)); } /* and byte ds:[bx+0x20], bl */
L_fn_01DBD_0004B7:;
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) { recomp_dispatch(cpu, 0x229, 0x7); return; } /* loopnz tail 0x002297 */ /* loopnz 0x04DA */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x22, 8)); /* sbb al, 0x22 */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x22, 8)); /* sbb al, 0x22 */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x22, 8)); /* sbb al, 0x22 */
    cpu->sp = (uint16_t)(0xC21E);            /* mov sp, 0xC21E */
    push16(cpu, cpu->ds);                    /* push ds */
    fn_02280(cpu); return;                   /* fallthrough 0x002280 */
}

void fn_01DD7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DD7");
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->sp += 2; return;                    /* ret */
}

void fn_01DE4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DE4");
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(cpu->al)); /* mov byte ss:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x14] */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x1E2, 0x0); return; } /* tail-jcc 0x001E20 */ /* jne 0x003C */
    fn_01DED(cpu); return;                   /* fallthrough 0x001DED */
}

void fn_01DED(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DED");
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea ax, word ss:[bp+-0x96] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* call word ss:[bp+0xE] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_01DED_000023;  /* jne 0x0023 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
L_fn_01DED_000023:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x50)); /* mov word ss:[bp+-0x14], 0x50 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), cpu->di))); /* add word ss:[bp+-0x12], di */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea di, word ss:[bp+-0x96] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, cpu->es);                    /* push es */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x96)); /* lea di, word ss:[bp+-0x96] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x4], di */
L_fn_01DED_00003D:;
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
L_fn_01DED_000040:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
L_fn_01DED_000043:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_01DED_00005B;   /* je 0x005B */
    flags_cmp8(cpu, cpu->al, 0x25);          /* cmp al, 0x25 */
    if (cc_e(cpu)) goto L_fn_01DED_00005E;   /* je 0x005E */
L_fn_01DED_00004D:;
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(cpu->al)); /* mov byte ss:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x14] */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_01DED_000043;   /* jg 0x0043 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DED(cpu);                           /* call 0x0000 */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000043;                  /* jmp 0x0043 */
L_fn_01DED_00005B:;
    goto L_fn_01DED_000443;                  /* jmp 0x0443 */
L_fn_01DED_00005E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x10], si */
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x25);          /* cmp al, 0x25 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_01DED_00004D;   /* je 0x004D */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x4], di */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0xE], cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x20)); /* mov word ss:[bp+-0x2], 0x20 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(cpu->cl)); /* mov byte ss:[bp+-0xB], cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x8], 0xFFFF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0xA], 0xFFFF */
    goto L_fn_01DED_000085;                  /* jmp 0x0085 */
L_fn_01DED_000083:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
L_fn_01DED_000085:;
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bl = (uint8_t)(flags_sub8(cpu, cpu->bl, 0x20)); /* sub bl, 0x20 */
    flags_cmp8(cpu, cpu->bl, 0x60);          /* cmp bl, 0x60 */
    if (cc_ae(cpu)) goto L_fn_01DED_0000A6;  /* jae 0x00A6 */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x785F))); /* mov bl, byte ds:[bx+0x785F] */
    flags_cmp16(cpu, cpu->bx, 0x17);         /* cmp bx, 0x17 */
    if (cc_be(cpu)) goto L_fn_01DED_00009F;  /* jbe 0x009F */
    goto L_fn_01DED_00042F;                  /* jmp 0x042F */
L_fn_01DED_00009F:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x2250)); /* jmp word cs:[bx+0x2250] */
      switch (_t) {
        case 0x1EAC: goto L_fn_01DED_0000BF;
        case 0x1E96: goto L_fn_01DED_0000A9;
        case 0x1EE1: goto L_fn_01DED_0000F4;
        case 0x1EA1: goto L_fn_01DED_0000B4;
        case 0x1F0F: goto L_fn_01DED_000122;
        case 0x1F1C: goto L_fn_01DED_00012F;
        case 0x1F5A: goto L_fn_01DED_00016D;
        case 0x1F61: goto L_fn_01DED_000174;
        case 0x1F66: goto L_fn_01DED_000179;
        case 0x1ECA: goto L_fn_01DED_0000DD;
        case 0x1F8F: goto L_fn_01DED_0001A2;
        case 0x1F6D: goto L_fn_01DED_000180;
        case 0x1F71: goto L_fn_01DED_000184;
        case 0x1F75: goto L_fn_01DED_000188;
        case 0x1FEF: goto L_fn_01DED_000202;
        case 0x209C: goto L_fn_01DED_0002AF;
        case 0x203F: goto L_fn_01DED_000252;
        case 0x205F: goto L_fn_01DED_000272;
        case 0x21E0: goto L_fn_01DED_0003F3;
        case 0x221C: goto L_fn_01DED_00042F;
        case 0x1EBC: goto L_fn_01DED_0000CF;
        case 0x1EC2: goto L_fn_01DED_0000D5;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
L_fn_01DED_0000A6:;
    goto L_fn_01DED_00042F;                  /* jmp 0x042F */
L_fn_01DED_0000A9:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_01DED_0000A6;   /* ja 0x00A6 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_0000B4:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_01DED_0000A6;   /* ja 0x00A6 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x2; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x2 */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_0000BF:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_01DED_0000A6;   /* ja 0x00A6 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB)), 0x2B); /* cmp byte ss:[bp+-0xB], 0x2B */
    if (cc_e(cpu)) goto L_fn_01DED_0000CD;   /* je 0x00CD */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0xB], dl */
L_fn_01DED_0000CD:;
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_0000CF:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0xFFDF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* and word ss:[bp+-0x2], 0xFFDF */
    goto L_fn_01DED_0000D9;                  /* jmp 0x00D9 */
L_fn_01DED_0000D5:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x20; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x20 */
L_fn_01DED_0000D9:;
    cpu->ch = (uint8_t)(0x5);                /* mov ch, 0x5 */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_0000DD:;
    flags_cmp8(cpu, cpu->ch, 0x0);           /* cmp ch, 0x0 */
    if (cc_a(cpu)) goto L_fn_01DED_00012F;   /* ja 0x012F */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x2); /* test word ss:[bp+-0x2], 0x2 */
    if (cc_ne(cpu)) goto L_fn_01DED_000112;  /* jne 0x0112 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x8; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x8 */
    cpu->ch = (uint8_t)(0x1);                /* mov ch, 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_0000F1:;
    goto L_fn_01DED_00042F;                  /* jmp 0x042F */
L_fn_01DED_0000F4:;
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    flags_cmp8(cpu, cpu->ch, 0x2);           /* cmp ch, 0x2 */
    if (cc_ae(cpu)) goto L_fn_01DED_000115;  /* jae 0x0115 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ns(cpu)) goto L_fn_01DED_00010D;  /* jns 0x010D */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x2; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x2 */
L_fn_01DED_00010D:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ch = (uint8_t)(0x3);                /* mov ch, 0x3 */
L_fn_01DED_000112:;
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_000115:;
    flags_cmp8(cpu, cpu->ch, 0x4);           /* cmp ch, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01DED_0000F1;  /* jne 0x00F1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    { int _cf = cf(cpu); cpu->ch = (uint8_t)(flags_add8(cpu, cpu->ch, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ch */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_000122:;
    flags_cmp8(cpu, cpu->ch, 0x4);           /* cmp ch, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_ae(cpu)) goto L_fn_01DED_0000F1;  /* jae 0x00F1 */
    cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_00012F:;
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x30)); /* sub al, 0x30 */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp8(cpu, cpu->ch, 0x2);           /* cmp ch, 0x2 */
    if (cc_a(cpu)) goto L_fn_01DED_000151;   /* ja 0x0151 */
    cpu->ch = (uint8_t)(0x2);                /* mov ch, 0x2 */
    { uint16_t _t = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); cpu->ax = (uint16_t)(_t); } /* xchg word ss:[bp+-0x8], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_01DED_000112;   /* jl 0x0112 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_000151:;
    flags_cmp8(cpu, cpu->ch, 0x4);           /* cmp ch, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01DED_0000F1;  /* jne 0x00F1 */
    { uint16_t _t = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); cpu->ax = (uint16_t)(_t); } /* xchg word ss:[bp+-0xA], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_01DED_000112;   /* je 0x0112 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), cpu->ax))); /* add word ss:[bp+-0xA], ax */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000083;                  /* jmp 0x0083 */
L_fn_01DED_00016D:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x10; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x10 */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_0000D9;                  /* jmp 0x00D9 */
L_fn_01DED_000174:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x100; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x100 */
L_fn_01DED_000179:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0xFFEF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* and word ss:[bp+-0x2], 0xFFEF */
    RECOMP_TICK(cpu);
    goto L_fn_01DED_0000D9;                  /* jmp 0x00D9 */
L_fn_01DED_000180:;
    cpu->bh = (uint8_t)(0x8);                /* mov bh, 0x8 */
    goto L_fn_01DED_00018E;                  /* jmp 0x018E */
L_fn_01DED_000184:;
    cpu->bh = (uint8_t)(0xA);                /* mov bh, 0xA */
    goto L_fn_01DED_000192;                  /* jmp 0x0192 */
L_fn_01DED_000188:;
    cpu->bh = (uint8_t)(0x10);               /* mov bh, 0x10 */
    cpu->bl = (uint8_t)(0xE9);               /* mov bl, 0xE9 */
    cpu->bl = (uint8_t)(flags_add8(cpu, cpu->bl, cpu->dl)); /* add bl, dl */
L_fn_01DED_00018E:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(0x0)); /* mov byte ss:[bp+-0xB], 0x0 */
L_fn_01DED_000192:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x6], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    goto L_fn_01DED_0001B2;                  /* jmp 0x01B2 */
L_fn_01DED_0001A2:;
    cpu->bh = (uint8_t)(0xA);                /* mov bh, 0xA */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x6], 0x1 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
L_fn_01DED_0001B2:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x10); /* test word ss:[bp+-0x2], 0x10 */
    if (cc_e(cpu)) goto L_fn_01DED_0001C3;   /* je 0x01C3 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov dx, word ss:[di] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_01DED_0001C3:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+0x4], di */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea di, word ss:[bp+-0x45] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_01DED_0001DF;  /* jne 0x01DF */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_01DED_0001DF;  /* jne 0x01DF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_01DED_0001E3;  /* jne 0x01E3 */
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(0x0)); /* mov byte ss:[di], 0x0 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    goto L_fn_01DED_0001F3;                  /* jmp 0x01F3 */
L_fn_01DED_0001DF:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x4; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x4 */
L_fn_01DED_0001E3:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(cpu->bh);            /* mov al, bh */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01967(cpu);                           /* call 0xFB7A */
L_fn_01DED_0001F3:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ge(cpu)) goto L_fn_01DED_0001FF;  /* jge 0x01FF */
    goto L_fn_01DED_0002F3;                  /* jmp 0x02F3 */
L_fn_01DED_0001FF:;
    goto L_fn_01DED_000301;                  /* jmp 0x0301 */
L_fn_01DED_000202:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x46)); /* lea di, word ss:[bp+-0x46] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov bx, word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+0x4], bx */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x20); /* test word ss:[bp+-0x2], 0x20 */
    if (cc_e(cpu)) goto L_fn_01DED_00022D;   /* je 0x022D */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+0x4], bx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DA5(cpu);                           /* call 0xFFB8 */
    cpu->al = (uint8_t)(0x3A);               /* mov al, 0x3A */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
L_fn_01DED_00022D:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DA5(cpu);                           /* call 0xFFB8 */
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(0x0)); /* mov byte ss:[di], 0x0 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x6], 0x0 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0xFFFB; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* and word ss:[bp+-0x2], 0xFFFB */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x46)); /* lea cx, word ss:[bp+-0x46] */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->cx)); /* sub di, cx */
    { uint16_t _t = cpu->di; cpu->di = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg di, cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_g(cpu)) goto L_fn_01DED_00024F;   /* jg 0x024F */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
L_fn_01DED_00024F:;
    goto L_fn_01DED_0002F3;                  /* jmp 0x02F3 */
L_fn_01DED_000252:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov ax, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea di, word ss:[bp+-0x45] */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    mem_write16(cpu, cpu->ss, cpu->di, (uint16_t)(cpu->ax)); /* mov word ss:[di], ax */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    goto L_fn_01DED_000336;                  /* jmp 0x0336 */
L_fn_01DED_000272:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x20); /* test word ss:[bp+-0x2], 0x20 */
    if (cc_ne(cpu)) goto L_fn_01DED_00028F;  /* jne 0x028F */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    goto L_fn_01DED_00029A;                  /* jmp 0x029A */
L_fn_01DED_00028F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, cpu->di); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->di + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x4))); /* add word ss:[bp+0x4], 0x4 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { uint16_t _r = cpu->ax | cpu->di; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, di */
L_fn_01DED_00029A:;
    if (cc_ne(cpu)) goto L_fn_01DED_0002A1;  /* jne 0x02A1 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(0x7858);            /* mov di, 0x7858 */
L_fn_01DED_0002A1:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DD7(cpu);                           /* call 0xFFEA */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* cmp cx, word ss:[bp+-0xA] */
    if (cc_be(cpu)) goto L_fn_01DED_0002AC;  /* jbe 0x02AC */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
L_fn_01DED_0002AC:;
    goto L_fn_01DED_000336;                  /* jmp 0x0336 */
L_fn_01DED_0002AF:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x5], dl */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_ge(cpu)) goto L_fn_01DED_0002C2;  /* jge 0x02C2 */
    cpu->cx = (uint16_t)(0x6);               /* mov cx, 0x6 */
L_fn_01DED_0002C2:;
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->bx = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea bx, word ss:[bp+-0x45] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    flags_logic16(cpu, cpu->ax & 0x100);     /* test ax, 0x100 */
    if (cc_e(cpu)) goto L_fn_01DED_0002E3;   /* je 0x02E3 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0xA))); /* add word ss:[bp+0x4], 0xA */
    goto L_fn_01DED_0002EA;                  /* jmp 0x02EA */
L_fn_01DED_0002E3:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x8))); /* add word ss:[bp+0x4], 0x8 */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
L_fn_01DED_0002EA:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C4B(cpu);                           /* call 0x0E5E */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x45)); /* lea di, word ss:[bp+-0x45] */
L_fn_01DED_0002F3:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x8); /* test word ss:[bp+-0x2], 0x8 */
    if (cc_e(cpu)) goto L_fn_01DED_000312;   /* je 0x0312 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_le(cpu)) goto L_fn_01DED_000312;  /* jle 0x0312 */
L_fn_01DED_000301:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DD7(cpu);                           /* call 0xFFEA */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), 0x2D); /* cmp byte es:[di], 0x2D */
    if (cc_ne(cpu)) goto L_fn_01DED_00030B;  /* jne 0x030B */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_01DED_00030B:;
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->cx)); /* sub dx, cx */
    if (cc_le(cpu)) goto L_fn_01DED_000312;  /* jle 0x0312 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
L_fn_01DED_000312:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), 0x2D); /* cmp byte es:[di], 0x2D */
    if (cc_e(cpu)) goto L_fn_01DED_000323;   /* je 0x0323 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB))); /* mov al, byte ss:[bp+-0xB] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_01DED_000333;   /* je 0x0333 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_01DED_000323:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_le(cpu)) goto L_fn_01DED_000333;  /* jle 0x0333 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_ge(cpu)) goto L_fn_01DED_000333;  /* jge 0x0333 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0xE] */
L_fn_01DED_000333:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DD7(cpu);                           /* call 0xFFEA */
L_fn_01DED_000336:;
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_ne(cpu)) goto L_fn_01DED_00035C;  /* jne 0x035C */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov ah, byte ss:[bp+-0x5] */
    flags_cmp8(cpu, cpu->ah, 0x6F);          /* cmp ah, 0x6F */
    if (cc_ne(cpu)) goto L_fn_01DED_00035E;  /* jne 0x035E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_g(cpu)) goto L_fn_01DED_00035C;   /* jg 0x035C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x1)); /* mov word ss:[bp+-0xE], 0x1 */
L_fn_01DED_00035C:;
    goto L_fn_01DED_000379;                  /* jmp 0x0379 */
L_fn_01DED_00035E:;
    flags_cmp8(cpu, cpu->ah, 0x78);          /* cmp ah, 0x78 */
    if (cc_e(cpu)) goto L_fn_01DED_000368;   /* je 0x0368 */
    flags_cmp8(cpu, cpu->ah, 0x58);          /* cmp ah, 0x58 */
    if (cc_ne(cpu)) goto L_fn_01DED_000379;  /* jne 0x0379 */
L_fn_01DED_000368:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) | 0x40; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* or word ss:[bp+-0x2], 0x40 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x2))); /* sub word ss:[bp+-0xE], 0x2 */
    if (cc_ge(cpu)) goto L_fn_01DED_000379;  /* jge 0x0379 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
L_fn_01DED_000379:;
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add cx, word ss:[bp+-0xE] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x2); /* test word ss:[bp+-0x2], 0x2 */
    if (cc_ne(cpu)) goto L_fn_01DED_00038F;  /* jne 0x038F */
    goto L_fn_01DED_00038B;                  /* jmp 0x038B */
L_fn_01DED_000385:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0xFFF7 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
L_fn_01DED_00038B:;
    flags_cmp16(cpu, cpu->bx, cpu->cx);      /* cmp bx, cx */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_01DED_000385;   /* jg 0x0385 */
L_fn_01DED_00038F:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x40); /* test word ss:[bp+-0x2], 0x40 */
    if (cc_e(cpu)) goto L_fn_01DED_0003A1;   /* je 0x03A1 */
    cpu->al = (uint8_t)(0x30);               /* mov al, 0x30 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0xFFF7 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0xFFF7 */
L_fn_01DED_0003A1:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov dx, word ss:[bp+-0xE] */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_le(cpu)) goto L_fn_01DED_0003CF;  /* jle 0x03CF */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->dx)); /* sub cx, dx */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->dx)); /* sub bx, dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    flags_cmp8(cpu, cpu->al, 0x2D);          /* cmp al, 0x2D */
    if (cc_e(cpu)) goto L_fn_01DED_0003BB;   /* je 0x03BB */
    flags_cmp8(cpu, cpu->al, 0x20);          /* cmp al, 0x20 */
    if (cc_e(cpu)) goto L_fn_01DED_0003BB;   /* je 0x03BB */
    flags_cmp8(cpu, cpu->al, 0x2B);          /* cmp al, 0x2B */
    if (cc_ne(cpu)) goto L_fn_01DED_0003C2;  /* jne 0x03C2 */
L_fn_01DED_0003BB:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0xFFF7 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
L_fn_01DED_0003C2:;
    { uint16_t _t = cpu->dx; cpu->dx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg dx, cx */
    if (cpu->cx == 0) goto L_fn_01DED_0003CD; /* jcxz 0x03CD */
L_fn_01DED_0003C6:;
    cpu->al = (uint8_t)(0x30);               /* mov al, 0x30 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0xFFF7 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01DED_0003C6; /* loop 0x03C6 */
L_fn_01DED_0003CD:;
    { uint16_t _t = cpu->dx; cpu->dx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg dx, cx */
L_fn_01DED_0003CF:;
    if (cpu->cx == 0) goto L_fn_01DED_0003E3; /* jcxz 0x03E3 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->cx)); /* sub bx, cx */
L_fn_01DED_0003D3:;
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    mem_write8(cpu, cpu->ss, cpu->di, (uint8_t)(cpu->al)); /* mov byte ss:[di], al */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x14] */
    if (cc_g(cpu)) goto L_fn_01DED_0003E1;   /* jg 0x03E1 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DED(cpu);                           /* call 0x0000 */
L_fn_01DED_0003E1:;
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01DED_0003D3; /* loop 0x03D3 */
L_fn_01DED_0003E3:;
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_le(cpu)) goto L_fn_01DED_0003F0;  /* jle 0x03F0 */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
L_fn_01DED_0003E9:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0xFFF7 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_01DED_0003E9; /* loop 0x03E9 */
L_fn_01DED_0003F0:;
    RECOMP_TICK(cpu);
    goto L_fn_01DED_000040;                  /* jmp 0x0040 */
L_fn_01DED_0003F3:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+0x6], si */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x20); /* test word ss:[bp+-0x2], 0x20 */
    if (cc_ne(cpu)) goto L_fn_01DED_00040B;  /* jne 0x040B */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->di)); /* mov di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x2))); /* add word ss:[bp+0x4], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    goto L_fn_01DED_000412;                  /* jmp 0x0412 */
L_fn_01DED_00040B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, cpu->di); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->di + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[di] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x4))); /* add word ss:[bp+0x4], 0x4 */
L_fn_01DED_000412:;
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)))); /* sub al, byte ss:[bp+-0x14] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)))); /* add ax, word ss:[bp+-0x12] */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->ax)); /* mov word es:[di], ax */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0x10); /* test word ss:[bp+-0x2], 0x10 */
    if (cc_e(cpu)) goto L_fn_01DED_00042C;   /* je 0x042C */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
L_fn_01DED_00042C:;
    RECOMP_TICK(cpu);
    goto L_fn_01DED_00003D;                  /* jmp 0x003D */
L_fn_01DED_00042F:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov si, word ss:[bp+-0x10] */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov es, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(0x25);               /* mov al, 0x25 */
L_fn_01DED_00043A:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DE4(cpu);                           /* call 0xFFF7 */
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_01DED_00043A;  /* jne 0x043A */
L_fn_01DED_000443:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x50); /* cmp byte ss:[bp+-0x14], 0x50 */
    if (cc_ge(cpu)) goto L_fn_01DED_00044C;  /* jge 0x044C */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DED(cpu);                           /* call 0x0000 */
L_fn_01DED_00044C:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
    if (cc_e(cpu)) goto L_fn_01DED_000458;   /* je 0x0458 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_01DED_00045B;                  /* jmp 0x045B */
L_fn_01DED_000458:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
L_fn_01DED_00045B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xE; return;                  /* ret 0xC */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->cx--; if (cpu->cx != 0 && zf(cpu)) goto L_fn_01DED_000487; /* loopz 0x0487 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xF1E)); /* mov ax, word ds:[0xF1E] */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x1F, 8)); /* sbb al, 0x1F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->ds = (uint16_t)(pop32(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); cpu->sp += 0x8F1E; if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf 0x8F1E */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    mem_write16(cpu, cpu->es, cpu->di, port_in16(cpu, cpu->dx)); cpu->di += df(cpu) ? -2 : 2; /* insw */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_no(cpu)) { recomp_dispatch(cpu, 0x228, 0x9); return; } /* tail-jcc 0x002289 */ /* jno 0x049C */
    if (cc_ne(cpu)) { recomp_dispatch(cpu, 0x228, 0xB); return; } /* tail-jcc 0x00228B */ /* jne 0x049E */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    { uint8_t _r = mem_read8(cpu, cpu->ds, cpu->bx) & cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(_r)); } /* and byte ds:[bx], bh */
    { uint8_t _r = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x20)) & cpu->bl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x20), (uint8_t)(_r)); } /* and byte ds:[bx+0x20], bl */
L_fn_01DED_000487:;
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) { recomp_dispatch(cpu, 0x229, 0x7); return; } /* loopnz tail 0x002297 */ /* loopnz 0x04AA */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x22, 8)); /* sbb al, 0x22 */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x22, 8)); /* sbb al, 0x22 */
    cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, 0x22, 8)); /* sbb al, 0x22 */
    cpu->sp = (uint16_t)(0xC21E);            /* mov sp, 0xC21E */
    push16(cpu, cpu->ds);                    /* push ds */
    fn_02280(cpu); return;                   /* fallthrough 0x002280 */
}

void fn_02280(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02280");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CA)); /* mov al, byte ds:[0x78CA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov dx, word ss:[bp+0x4] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x78CD)); /* mov ax, word ds:[0x78CD] */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x78CF)); /* mov dx, word ds:[0x78CF] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x6; return;                  /* ret 0x4 */
}

void fn_022A5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_022A5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CC)); /* mov al, byte ds:[0x78CC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov cx, word ss:[bp+0x4] */
    if (cpu->cx == 0) goto L_fn_022A5_000070; /* jcxz 0x0070 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    if (cc_ae(cpu)) goto L_fn_022A5_00002B;  /* jae 0x002B */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->flags |= FLAG_DF;                   /* std */
L_fn_022A5_00002B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_ne(cpu)) goto L_fn_022A5_000035;  /* jne 0x0035 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    goto L_fn_022A5_000070;                  /* jmp 0x0070 */
L_fn_022A5_000035:;
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    if (cc_e(cpu)) goto L_fn_022A5_000051;   /* je 0x0051 */
L_fn_022A5_000040:;
    cpu->flags &= ~FLAG_IF;                  /* cli */
L_fn_022A5_000041:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_022A5_000041;   /* jb 0x0041 */
L_fn_022A5_000046:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_ae(cpu)) goto L_fn_022A5_000046;  /* jae 0x0046 */
    mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    cpu->flags |= FLAG_IF;                   /* sti */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_022A5_000040; /* loop 0x0040 */
    goto L_fn_022A5_000070;                  /* jmp 0x0070 */
L_fn_022A5_000051:;
    cpu->flags &= ~FLAG_IF;                  /* cli */
L_fn_022A5_000052:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_022A5_000052;   /* jb 0x0052 */
L_fn_022A5_000057:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_ae(cpu)) goto L_fn_022A5_000057;  /* jae 0x0057 */
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -2 : 2; /* lodsw */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
L_fn_022A5_000060:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_022A5_000060;   /* jb 0x0060 */
L_fn_022A5_000065:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = (uint8_t)cpu->al; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 8; uint8_t _r = (_c ? (uint8_t)((_v >> _c) | (_v << (8 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (8 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (8 - 1)) ^ (_r >> (8 - 2))) & 1) ? FLAG_OF : 0); cpu->al = (uint8_t)(_r); } } /* ror al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_ae(cpu)) goto L_fn_022A5_000065;  /* jae 0x0065 */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->flags |= FLAG_IF;                   /* sti */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_022A5_000051; /* loop 0x0051 */
L_fn_022A5_000070:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
}

void fn_0231F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0231F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x3BC4 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04FB8(cpu);                           /* call 0x2C99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02353(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02353");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ah, byte ss:[bp+0x6] */
    bios_int16(cpu);                         /* int 0x16 */
    if (cc_e(cpu)) goto L_fn_02353_00001B;   /* je 0x001B */
    flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)) & 0x1); /* test byte ss:[bp+0x6], 0x1 */
    if (cc_ne(cpu)) goto L_fn_02353_000023;  /* jne 0x0023 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_02353_000023;  /* jne 0x0023 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_02353_000023;                  /* jmp 0x0023 */
L_fn_02353_00001B:;
    flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)) & 0x1); /* test byte ss:[bp+0x6], 0x1 */
    if (cc_e(cpu)) goto L_fn_02353_000023;   /* je 0x0023 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_02353_000023:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov al, byte ds:[0x78C2] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C3)); /* mov al, byte ds:[0x78C3] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C4)); /* mov al, byte ds:[0x78C4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C5)); /* mov al, byte ds:[0x78C5] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02E38(cpu);                           /* call 0x0AE5 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov dl, byte ds:[0x78C2] */
    cpu->dh = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C3)); /* mov dh, byte ds:[0x78C3] */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x01DD */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02756(cpu);                           /* call 0x0403 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02378(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02378");
    cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov al, byte ds:[0x78C2] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C3)); /* mov al, byte ds:[0x78C3] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C4)); /* mov al, byte ds:[0x78C4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C5)); /* mov al, byte ds:[0x78C5] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02E38(cpu);                           /* call 0x0AC0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov dl, byte ds:[0x78C2] */
    cpu->dh = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C3)); /* mov dh, byte ds:[0x78C3] */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x01B8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_023A1(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_023A1");
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02756(cpu);                           /* call 0x03B5 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_023A7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_023A7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x5], 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338F(cpu);                           /* call 0x0FE8 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338F(cpu);                           /* call 0x0FE8 */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_023A7_000101;                  /* jmp 0x0101 */
L_fn_023A7_000025:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x5], al */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x7)); /* sub ax, 0x7 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
    if (cc_a(cpu)) goto L_fn_023A7_00006B;   /* ja 0x006B */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_0000, (uint16_t)(cpu->bx + 0x24CB)); /* jmp word cs:[bx+0x24CB] */
      switch (_t) {
        case 0x23EB: goto L_fn_023A7_000044;
        case 0x23F4: goto L_fn_023A7_00004D;
        case 0x2412: goto L_fn_023A7_00006B;
        case 0x240D: goto L_fn_023A7_000066;
        case 0x2403: goto L_fn_023A7_00005C;
        default: recomp_dispatch(cpu, SEG_0000, _t); return;
      } }
L_fn_023A7_000044:;
    cpu->ah = (uint8_t)(0xE);                /* mov ah, 0xE */
    cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x0189 */
    goto L_fn_023A7_0000C3;                  /* jmp 0x00C3 */
L_fn_023A7_00004D:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov al, byte ds:[0x78C2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_ge(cpu)) goto L_fn_023A7_0000C3;  /* jge 0x00C3 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x2] */
    goto L_fn_023A7_0000C3;                  /* jmp 0x00C3 */
L_fn_023A7_00005C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov al, byte ds:[0x78C2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    goto L_fn_023A7_0000C3;                  /* jmp 0x00C3 */
L_fn_023A7_000066:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    goto L_fn_023A7_0000C3;                  /* jmp 0x00C3 */
L_fn_023A7_00006B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CB)); /* mov al, byte ds:[0x78CB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_023A7_0000A2;  /* jne 0x00A2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x78D1), 0x0); /* cmp word ds:[0x78D1], 0x0 */
    if (cc_e(cpu)) goto L_fn_023A7_0000A2;   /* je 0x00A2 */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C6)); /* mov ah, byte ds:[0x78C6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02280(cpu);                           /* call 0xFED9 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_022A5(cpu);                           /* call 0xFEFE */
    goto L_fn_023A7_0000C0;                  /* jmp 0x00C0 */
L_fn_023A7_0000A2:;
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dl, byte ss:[bp+-0x2] */
    cpu->dh = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dh, byte ss:[bp+-0x4] */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x0189 */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C6)); /* mov bl, byte ds:[0x78C6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    cpu->ah = (uint8_t)(0x9);                /* mov ah, 0x9 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x0189 */
L_fn_023A7_0000C0:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
L_fn_023A7_0000C3:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C4)); /* mov al, byte ds:[0x78C4] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_ge(cpu)) goto L_fn_023A7_0000DB;  /* jge 0x00DB */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov al, byte ds:[0x78C2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x78C0)); /* mov ax, word ds:[0x78C0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
L_fn_023A7_0000DB:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C5)); /* mov al, byte ds:[0x78C5] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    if (cc_ge(cpu)) goto L_fn_023A7_000101;  /* jge 0x0101 */
    cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov al, byte ds:[0x78C2] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C3)); /* mov al, byte ds:[0x78C3] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C4)); /* mov al, byte ds:[0x78C4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C5)); /* mov al, byte ds:[0x78C5] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02E38(cpu);                           /* call 0x0A91 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x4] */
L_fn_023A7_000101:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_023A7_00010B;   /* je 0x010B */
    RECOMP_TICK(cpu);
    goto L_fn_023A7_000025;                  /* jmp 0x0025 */
L_fn_023A7_00010B:;
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dl, byte ss:[bp+-0x2] */
    cpu->dh = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dh, byte ss:[bp+-0x4] */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x0189 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
    goto L_fn_023A7_000149;                  /* jmp 0x0149 */
    cpu->halted = 1; return;                 /* hlt */
    { uint16_t _r = cpu->dx & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)); flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, word ss:[bp+si] */
    { uint8_t _r = cpu->al & 0xD; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xD */
    { uint8_t _r = cpu->al & 0x12; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x12 */
    { uint8_t _r = cpu->al & 0x12; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x12 */
    { uint8_t _r = cpu->al & 0x3; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3 */
    { uint8_t _r = cpu->al & 0x55; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x55 */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x23A7);            /* mov ax, 0x23A7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xA)); /* lea ax, word ss:[bp+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
L_fn_023A7_000149:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01DBD(cpu);                           /* call 0xFA16 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_024F5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_024F5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    goto L_fn_024F5_00001D;                  /* jmp 0x001D */
L_fn_024F5_000005:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x8] */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->bx)); /* cmp al, byte es:[bx] */
    if (cc_e(cpu)) goto L_fn_024F5_00001D;   /* je 0x001D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_024F5_000029;                  /* jmp 0x0029 */
L_fn_024F5_00001D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_024F5_000005;  /* jne 0x0005 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_024F5_000029:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xA; return;                  /* ret 0x8 */
    cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
    cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x003B */
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xF0)); /* add al, 0xF0 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, cpu->bp);                    /* push bp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
    cpu->ds = (uint16_t)(cpu->cx);           /* mov ds, cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_e(cpu)) goto L_fn_024F5_000052;   /* je 0x0052 */
    flags_cmp8(cpu, cpu->ah, 0xF);           /* cmp ah, 0xF */
    if (cc_e(cpu)) goto L_fn_024F5_0000A7;   /* je 0x00A7 */
L_fn_024F5_00004E:;
    bios_int10(cpu);                         /* int 0x10 */
    goto L_fn_024F5_0000C3;                  /* jmp 0x00C3 */
L_fn_024F5_000052:;
    flags_cmp8(cpu, cpu->al, 0x2);           /* cmp al, 0x2 */
    if (cc_e(cpu)) goto L_fn_024F5_00005A;   /* je 0x005A */
    flags_cmp8(cpu, cpu->al, 0x3);           /* cmp al, 0x3 */
    if (cc_ne(cpu)) goto L_fn_024F5_000073;  /* jne 0x0073 */
L_fn_024F5_00005A:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1A00);            /* mov ax, 0x1A00 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
    if (cc_e(cpu)) goto L_fn_024F5_000069;   /* je 0x0069 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x87) & 0xFE; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x87, (uint8_t)(_r)); } /* and byte ds:[0x87], 0xFE */
L_fn_024F5_000069:;
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    cpu->cx = (uint16_t)(0x607);             /* mov cx, 0x607 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    RECOMP_TICK(cpu);
    goto L_fn_024F5_00004E;                  /* jmp 0x004E */
L_fn_024F5_000073:;
    flags_cmp8(cpu, cpu->al, 0x40);          /* cmp al, 0x40 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_024F5_00004E;  /* jne 0x004E */
    cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
    cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->bl, 0x10);          /* cmp bl, 0x10 */
    if (cc_e(cpu)) goto L_fn_024F5_0000C3;   /* je 0x00C3 */
    cpu->ax = (uint16_t)(0x1112);            /* mov ax, 0x1112 */
    { uint8_t _r = cpu->bl ^ cpu->bl; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* xor bl, bl */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(0x1200);            /* mov ax, 0x1200 */
    cpu->bl = (uint8_t)(0x20);               /* mov bl, 0x20 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(0x1A00);            /* mov ax, 0x1A00 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
    if (cc_e(cpu)) goto L_fn_024F5_0000C3;   /* je 0x00C3 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x87) | 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x87, (uint8_t)(_r)); } /* or byte ds:[0x87], 0x1 */
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    cpu->cx = (uint16_t)(0x600);             /* mov cx, 0x600 */
    bios_int10(cpu);                         /* int 0x10 */
    goto L_fn_024F5_0000C3;                  /* jmp 0x00C3 */
L_fn_024F5_0000A7:;
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x2);           /* cmp al, 0x2 */
    if (cc_e(cpu)) goto L_fn_024F5_0000B1;   /* je 0x00B1 */
    flags_cmp8(cpu, cpu->al, 0x3);           /* cmp al, 0x3 */
    if (cc_ne(cpu)) goto L_fn_024F5_0000C3;  /* jne 0x00C3 */
L_fn_024F5_0000B1:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02522(cpu);                           /* call 0x002D */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    if (cc_e(cpu)) goto L_fn_024F5_0000C3;   /* je 0x00C3 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x84), 0x18); /* cmp byte ds:[0x84], 0x18 */
    if (cc_e(cpu)) goto L_fn_024F5_0000C3;   /* je 0x00C3 */
    cpu->al = (uint8_t)(0x40);               /* mov al, 0x40 */
L_fn_024F5_0000C3:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x003B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_025D8(cpu);                           /* call 0x00E3 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ah = (uint8_t)(0x8);                /* mov ah, 0x8 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x003B */
    { uint8_t _r = cpu->ah & 0x7F; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* and ah, 0x7F */
    mem_write8(cpu, cpu->ds, 0x78C7, (uint8_t)(cpu->ah)); /* mov byte ds:[0x78C7], ah */
    mem_write8(cpu, cpu->ds, 0x78C6, (uint8_t)(cpu->ah)); /* mov byte ds:[0x78C6], ah */
    cpu->sp += 2; return;                    /* ret */
}

void fn_02522(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02522");
    cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
    cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x000E */
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xF0)); /* add al, 0xF0 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->sp += 2; return;                    /* ret */
}

void fn_02530(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02530");
    push16(cpu, cpu->bp);                    /* push bp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
    cpu->ds = (uint16_t)(cpu->cx);           /* mov ds, cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_e(cpu)) goto L_fn_02530_000017;   /* je 0x0017 */
    flags_cmp8(cpu, cpu->ah, 0xF);           /* cmp ah, 0xF */
    if (cc_e(cpu)) goto L_fn_02530_00006C;   /* je 0x006C */
L_fn_02530_000013:;
    bios_int10(cpu);                         /* int 0x10 */
    goto L_fn_02530_000088;                  /* jmp 0x0088 */
L_fn_02530_000017:;
    flags_cmp8(cpu, cpu->al, 0x2);           /* cmp al, 0x2 */
    if (cc_e(cpu)) goto L_fn_02530_00001F;   /* je 0x001F */
    flags_cmp8(cpu, cpu->al, 0x3);           /* cmp al, 0x3 */
    if (cc_ne(cpu)) goto L_fn_02530_000038;  /* jne 0x0038 */
L_fn_02530_00001F:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1A00);            /* mov ax, 0x1A00 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
    if (cc_e(cpu)) goto L_fn_02530_00002E;   /* je 0x002E */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x87) & 0xFE; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x87, (uint8_t)(_r)); } /* and byte ds:[0x87], 0xFE */
L_fn_02530_00002E:;
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    cpu->cx = (uint16_t)(0x607);             /* mov cx, 0x607 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    RECOMP_TICK(cpu);
    goto L_fn_02530_000013;                  /* jmp 0x0013 */
L_fn_02530_000038:;
    flags_cmp8(cpu, cpu->al, 0x40);          /* cmp al, 0x40 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_02530_000013;  /* jne 0x0013 */
    cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
    cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->bl, 0x10);          /* cmp bl, 0x10 */
    if (cc_e(cpu)) goto L_fn_02530_000088;   /* je 0x0088 */
    cpu->ax = (uint16_t)(0x1112);            /* mov ax, 0x1112 */
    { uint8_t _r = cpu->bl ^ cpu->bl; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* xor bl, bl */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(0x1200);            /* mov ax, 0x1200 */
    cpu->bl = (uint8_t)(0x20);               /* mov bl, 0x20 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(0x1A00);            /* mov ax, 0x1A00 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
    if (cc_e(cpu)) goto L_fn_02530_000088;   /* je 0x0088 */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0x87) | 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0x87, (uint8_t)(_r)); } /* or byte ds:[0x87], 0x1 */
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    cpu->cx = (uint16_t)(0x600);             /* mov cx, 0x600 */
    bios_int10(cpu);                         /* int 0x10 */
    goto L_fn_02530_000088;                  /* jmp 0x0088 */
L_fn_02530_00006C:;
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x2);           /* cmp al, 0x2 */
    if (cc_e(cpu)) goto L_fn_02530_000076;   /* je 0x0076 */
    flags_cmp8(cpu, cpu->al, 0x3);           /* cmp al, 0x3 */
    if (cc_ne(cpu)) goto L_fn_02530_000088;  /* jne 0x0088 */
L_fn_02530_000076:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02522(cpu);                           /* call 0xFFF2 */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    if (cc_e(cpu)) goto L_fn_02530_000088;   /* je 0x0088 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x84), 0x18); /* cmp byte ds:[0x84], 0x18 */
    if (cc_e(cpu)) goto L_fn_02530_000088;   /* je 0x0088 */
    cpu->al = (uint8_t)(0x40);               /* mov al, 0x40 */
L_fn_02530_000088:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
}

void fn_025BB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_025BB");
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xFF75 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_025D8(cpu);                           /* call 0x001D */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ah = (uint8_t)(0x8);                /* mov ah, 0x8 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xFF75 */
    { uint8_t _r = cpu->ah & 0x7F; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* and ah, 0x7F */
    mem_write8(cpu, cpu->ds, 0x78C7, (uint8_t)(cpu->ah)); /* mov byte ds:[0x78C7], ah */
    mem_write8(cpu, cpu->ds, 0x78C6, (uint8_t)(cpu->ah)); /* mov byte ds:[0x78C6], ah */
    cpu->sp += 2; return;                    /* ret */
}

void fn_025D8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_025D8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
    mem_write8(cpu, cpu->ds, 0x78C8, (uint8_t)(cpu->al)); /* mov byte ds:[0x78C8], al */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xFF58 */
    mem_write8(cpu, cpu->ds, 0x78CA, (uint8_t)(cpu->ah)); /* mov byte ds:[0x78CA], ah */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, 0x78C8)); /* cmp al, byte ds:[0x78C8] */
    if (cc_e(cpu)) goto L_fn_025D8_00002C;   /* je 0x002C */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C8)); /* mov al, byte ds:[0x78C8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xFF58 */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xFF58 */
    mem_write8(cpu, cpu->ds, 0x78C8, (uint8_t)(cpu->al)); /* mov byte ds:[0x78C8], al */
    mem_write8(cpu, cpu->ds, 0x78CA, (uint8_t)(cpu->ah)); /* mov byte ds:[0x78CA], ah */
L_fn_025D8_00002C:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x78C8), 0x3); /* cmp byte ds:[0x78C8], 0x3 */
    if (cc_be(cpu)) goto L_fn_025D8_000046;  /* jbe 0x0046 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x78C8), 0x40); /* cmp byte ds:[0x78C8], 0x40 */
    if (cc_ae(cpu)) goto L_fn_025D8_000046;  /* jae 0x0046 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x78C8), 0x7); /* cmp byte ds:[0x78C8], 0x7 */
    if (cc_e(cpu)) goto L_fn_025D8_000046;   /* je 0x0046 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_025D8_000048;                  /* jmp 0x0048 */
L_fn_025D8_000046:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_025D8_000048:;
    mem_write8(cpu, cpu->ds, 0x78CB, (uint8_t)(cpu->al)); /* mov byte ds:[0x78CB], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x78C8), 0x40); /* cmp byte ds:[0x78C8], 0x40 */
    if (cc_e(cpu)) goto L_fn_025D8_000056;   /* je 0x0056 */
    cpu->al = (uint8_t)(0x19);               /* mov al, 0x19 */
    goto L_fn_025D8_000061;                  /* jmp 0x0061 */
L_fn_025D8_000056:;
    cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, 0x84)); /* mov al, byte es:[0x84] */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
L_fn_025D8_000061:;
    mem_write8(cpu, cpu->ds, 0x78C9, (uint8_t)(cpu->al)); /* mov byte ds:[0x78C9], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x78C8), 0x7); /* cmp byte ds:[0x78C8], 0x7 */
    if (cc_e(cpu)) goto L_fn_025D8_00008B;   /* je 0x008B */
    cpu->ax = (uint16_t)(0xF000);            /* mov ax, 0xF000 */
    cpu->dx = (uint16_t)(0xFFEA);            /* mov dx, 0xFFEA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x78D3);            /* mov ax, 0x78D3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_024F5(cpu);                           /* call 0xFF1D */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_025D8_00008B;  /* jne 0x008B */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02522(cpu);                           /* call 0xFF4A */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_025D8_00008B;  /* jne 0x008B */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_025D8_00008D;                  /* jmp 0x008D */
L_fn_025D8_00008B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_025D8_00008D:;
    mem_write8(cpu, cpu->ds, 0x78CC, (uint8_t)(cpu->al)); /* mov byte ds:[0x78CC], al */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x78C8), 0x7); /* cmp byte ds:[0x78C8], 0x7 */
    if (cc_ne(cpu)) goto L_fn_025D8_00009C;  /* jne 0x009C */
    cpu->ax = (uint16_t)(0xB000);            /* mov ax, 0xB000 */
    goto L_fn_025D8_00009F;                  /* jmp 0x009F */
L_fn_025D8_00009C:;
    cpu->ax = (uint16_t)(0xB800);            /* mov ax, 0xB800 */
L_fn_025D8_00009F:;
    mem_write16(cpu, cpu->ds, 0x78CF, (uint16_t)(cpu->ax)); /* mov word ds:[0x78CF], ax */
    mem_write16(cpu, cpu->ds, 0x78CD, (uint16_t)(0x0)); /* mov word ds:[0x78CD], 0x0 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    mem_write8(cpu, cpu->ds, 0x78C3, (uint8_t)(cpu->al)); /* mov byte ds:[0x78C3], al */
    mem_write8(cpu, cpu->ds, 0x78C2, (uint8_t)(cpu->al)); /* mov byte ds:[0x78C2], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CA)); /* mov al, byte ds:[0x78CA] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xFF)); /* add al, 0xFF */
    mem_write8(cpu, cpu->ds, 0x78C4, (uint8_t)(cpu->al)); /* mov byte ds:[0x78C4], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C9)); /* mov al, byte ds:[0x78C9] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xFF)); /* add al, 0xFF */
    mem_write8(cpu, cpu->ds, 0x78C5, (uint8_t)(cpu->al)); /* mov byte ds:[0x78C5], al */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
    cpu->dx = (uint16_t)(0x78DA);            /* mov dx, 0x78DA */
    goto L_fn_025D8_0000CA;                  /* jmp 0x00CA */
    cpu->dx = (uint16_t)(0x78DF);            /* mov dx, 0x78DF */
L_fn_025D8_0000CA:;
    cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->cx = (uint16_t)(0x27);              /* mov cx, 0x27 */
    cpu->dx = (uint16_t)(0x78E4);            /* mov dx, 0x78E4 */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    dos_int21(cpu);                          /* int 0x21 */
    recomp_dispatch(cpu, 0x27, 0xA); return; /* tail-jmp 0x00027A */ /* jmp 0xDCA2 */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    port_out8(cpu, 0x43, cpu->al);           /* out 0x43, al */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026B9(cpu);                           /* call 0x00E1 */
    cpu->al = (uint8_t)(port_in8(cpu, 0x40)); /* in al, 0x40 */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026B9(cpu);                           /* call 0x00E1 */
    cpu->al = (uint8_t)(port_in8(cpu, 0x40)); /* in al, 0x40 */
    cpu->bh = (uint8_t)(cpu->al);            /* mov bh, al */
    cpu->bx = (uint16_t)(~cpu->bx);          /* not bx */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_025D8_0000FF:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026BA(cpu);                           /* call 0x00E2 */
    flags_logic16(cpu, cpu->ax & 0x1);       /* test ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_025D8_000115;  /* jne 0x0115 */
    mem_write16(cpu, cpu->ds, 0x790E, (uint16_t)(0x0)); /* mov word ds:[0x790E], 0x0 */
    mem_write16(cpu, cpu->ds, 0x790C, (uint16_t)(0x4A9)); /* mov word ds:[0x790C], 0x4A9 */
    goto L_fn_025D8_00011B;                  /* jmp 0x011B */
L_fn_025D8_000115:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, cpu->si, 0x64);         /* cmp si, 0x64 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_025D8_0000FF;   /* jl 0x00FF */
L_fn_025D8_00011B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_026B9(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_026B9");
    cpu->sp += 2; return;                    /* ret */
}

void fn_026BA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_026BA");
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    port_out8(cpu, 0x43, cpu->al);           /* out 0x43, al */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026B9(cpu);                           /* call 0xFFFF */
    cpu->al = (uint8_t)(port_in8(cpu, 0x40)); /* in al, 0x40 */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026B9(cpu);                           /* call 0xFFFF */
    cpu->al = (uint8_t)(port_in8(cpu, 0x40)); /* in al, 0x40 */
    cpu->bh = (uint8_t)(cpu->al);            /* mov bh, al */
    cpu->bx = (uint16_t)(~cpu->bx);          /* not bx */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->sp += 2; return;                    /* ret */
}

void fn_026D4(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_026D4");
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_026D4_000003:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026BA(cpu);                           /* call 0xFFE6 */
    flags_logic16(cpu, cpu->ax & 0x1);       /* test ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_026D4_000019;  /* jne 0x0019 */
    mem_write16(cpu, cpu->ds, 0x790E, (uint16_t)(0x0)); /* mov word ds:[0x790E], 0x0 */
    mem_write16(cpu, cpu->ds, 0x790C, (uint16_t)(0x4A9)); /* mov word ds:[0x790C], 0x4A9 */
    goto L_fn_026D4_00001F;                  /* jmp 0x001F */
L_fn_026D4_000019:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    flags_cmp16(cpu, cpu->si, 0x64);         /* cmp si, 0x64 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_026D4_000003;   /* jl 0x0003 */
L_fn_026D4_00001F:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_026F5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_026F5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026BA(cpu);                           /* call 0xFFC5 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x790E)); /* mov dx, word ds:[0x790E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x790C)); /* mov ax, word ds:[0x790C] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01AE8(cpu);                           /* call 0xF3F3 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x2], bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x4], cx */
    goto L_fn_026F5_000049;                  /* jmp 0x0049 */
L_fn_026F5_00002D:;
    flags_cmp16(cpu, cpu->bx, cpu->si);      /* cmp bx, si */
    if (cc_ae(cpu)) goto L_fn_026F5_000047;  /* jae 0x0047 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x1); /* cmp word ss:[bp+-0x2], 0x1 */
    if (cc_a(cpu)) goto L_fn_026F5_00003F;   /* ja 0x003F */
    if (cc_b(cpu)) goto L_fn_026F5_00005C;   /* jb 0x005C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
    if (cc_b(cpu)) goto L_fn_026F5_00005C;   /* jb 0x005C */
L_fn_026F5_00003F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0))); /* sub word ss:[bp+-0x4], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x1, 16))); /* sbb word ss:[bp+-0x2], 0x1 */
L_fn_026F5_000047:;
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
L_fn_026F5_000049:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_026BA(cpu);                           /* call 0xFFC5 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_026F5_00002D;   /* jb 0x002D */
    if (cc_ne(cpu)) goto L_fn_026F5_00005C;  /* jne 0x005C */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_026F5_00002D;   /* jb 0x002D */
L_fn_026F5_00005C:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02756(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02756");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91)); /* mov dx, word ds:[0x91] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F)); /* mov ax, word ds:[0x8F] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8D)); /* mov cx, word ds:[0x8D] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8B)); /* mov bx, word ds:[0x8B] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_018E3(cpu);                           /* call 0xF18D */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_b(cpu)) goto L_fn_02756_00003E;   /* jb 0x003E */
    if (cc_a(cpu)) goto L_fn_02756_000036;   /* ja 0x0036 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x10); /* cmp word ss:[bp+-0x4], 0x10 */
    if (cc_be(cpu)) goto L_fn_02756_00003E;  /* jbe 0x003E */
L_fn_02756_000036:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x10))); /* sub word ss:[bp+-0x4], 0x10 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0, 16))); /* sbb word ss:[bp+-0x2], 0x0 */
L_fn_02756_00003E:;
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)) & 0xFFF0; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(_r)); } /* and word ss:[bp+-0x4], 0xFFF0 */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)) & 0xFFFF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } /* and word ss:[bp+-0x2], 0xFFFF */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_02756_000061;   /* je 0x0061 */
    mem_write8(cpu, cpu->ds, 0x7910, (uint8_t)(0x0)); /* mov byte ds:[0x7910], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7911)); /* mov al, byte ds:[0x7911] */
    goto L_fn_02756_000066;                  /* jmp 0x0066 */
L_fn_02756_000061:;
    cpu->ax = (uint16_t)(0x700);             /* mov ax, 0x700 */
    dos_int21(cpu);                          /* int 0x21 */
L_fn_02756_000066:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_02756_00007C;   /* je 0x007C */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_027A6(cpu);                           /* call 0x0050 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_02756_000089;                  /* jmp 0x0089 */
L_fn_02756_00007C:;
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_027A6(cpu);                           /* call 0x0050 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C34(cpu);                           /* call 0x04DE */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_02756_000089:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, cpu->ax);                    /* push ax */
    fn_027E6(cpu); return;                   /* fallthrough 0x0027E6 */
}

void fn_027A6(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_027A6");
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_027A6_000011;   /* je 0x0011 */
    mem_write8(cpu, cpu->ds, 0x7910, (uint8_t)(0x0)); /* mov byte ds:[0x7910], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7911)); /* mov al, byte ds:[0x7911] */
    goto L_fn_027A6_000016;                  /* jmp 0x0016 */
L_fn_027A6_000011:;
    cpu->ax = (uint16_t)(0x700);             /* mov ax, 0x700 */
    dos_int21(cpu);                          /* int 0x21 */
L_fn_027A6_000016:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_027A6_00002C;   /* je 0x002C */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_027A6(cpu);                           /* call 0x0000 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_027A6_000039;                  /* jmp 0x0039 */
L_fn_027A6_00002C:;
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_027A6(cpu);                           /* call 0x0000 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C34(cpu);                           /* call 0x048E */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_027A6_000039:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, cpu->ax);                    /* push ax */
    fn_027E6(cpu); return;                   /* fallthrough 0x0027E6 */
}

void fn_027E6(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_027E6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_027E6_00000F;   /* je 0x000F */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_027E6_00001C;                  /* jmp 0x001C */
L_fn_027E6_00000F:;
    mem_write8(cpu, cpu->ds, 0x7910, (uint8_t)(0x1)); /* mov byte ds:[0x7910], 0x1 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->ds, 0x7911, (uint8_t)(cpu->al)); /* mov byte ds:[0x7911], al */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
L_fn_027E6_00001C:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02804(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02804");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02DC1(cpu);                           /* call 0x05BD */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_02804_000021;  /* jne 0x0021 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_02804_000050;                  /* jmp 0x0050 */
L_fn_02804_000021:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    goto L_fn_02804_000048;                  /* jmp 0x0048 */
L_fn_02804_00002C:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02280(cpu);                           /* call 0xFA7C */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02D85(cpu);                           /* call 0x0581 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), cpu->ax))); /* add word ss:[bp+0xE], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_02804_000048:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp si, word ss:[bp+0xC] */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_02804_00002C;  /* jle 0x002C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_02804_000050:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0285A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0285A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02DC1(cpu);                           /* call 0x0567 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0285A_000021;  /* jne 0x0021 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_0285A_000050;                  /* jmp 0x0050 */
L_fn_0285A_000021:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    goto L_fn_0285A_000048;                  /* jmp 0x0048 */
L_fn_0285A_00002C:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02280(cpu);                           /* call 0xFA26 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02D85(cpu);                           /* call 0x052B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), cpu->ax))); /* add word ss:[bp+0xE], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0285A_000048:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp si, word ss:[bp+0xC] */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_0285A_00002C;  /* jle 0x002C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_0285A_000050:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_028B0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_028B0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02932(cpu);                           /* call 0x0082 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_028C2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_028C2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0298A(cpu);                           /* call 0x00C8 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_028D0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_028D0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_029A5(cpu);                           /* call 0x00D5 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(0x3020);            /* mov bp, 0x3020 */
    cpu->ds = (uint16_t)(cpu->bp);           /* mov ds, bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    mem_write16(cpu, cpu->ds, 0xCDFC, (uint16_t)(cpu->sp)); /* mov word ds:[0xCDFC], sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCDF2), 0x0); /* cmp word ds:[0xCDF2], 0x0 */
    if (cc_e(cpu)) goto L_fn_028D0_00003E;   /* je 0x003E */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bp)); /* push word ss:[bp] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2))); /* push word ss:[bp+0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    { uint16_t _o=0xCDF4; uint16_t _s=cpu->ds; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xCDF4] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_028D0_000058;                  /* jmp 0x0058 */
L_fn_028D0_00003E:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* push word ss:[bp+0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bp)); /* push word ss:[bp] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2))); /* mov ax, word ss:[bp+0x2] */
    { uint16_t _r = cpu->ax & 0xFF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xCDF8; uint16_t _s=cpu->ds; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xCDF8] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x10], ax */
L_fn_028D0_000058:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    /* iret - return from interrupt */       /* iret */
    return;
}

void fn_02932(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02932");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xCDFA, (uint16_t)(cpu->ax)); /* mov word ds:[0xCDFA], ax */
    mem_write16(cpu, cpu->ds, 0xCDF8, (uint16_t)(cpu->dx)); /* mov word ds:[0xCDF8], dx */
    mem_write16(cpu, cpu->ds, 0xCDF2, (uint16_t)(0x0)); /* mov word ds:[0xCDF2], 0x0 */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x28DE);            /* mov ax, 0x28DE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0171B(cpu);                           /* call 0xEDE9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0295E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0295E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xCDF6, (uint16_t)(cpu->ax)); /* mov word ds:[0xCDF6], ax */
    mem_write16(cpu, cpu->ds, 0xCDF4, (uint16_t)(cpu->dx)); /* mov word ds:[0xCDF4], dx */
    mem_write16(cpu, cpu->ds, 0xCDF2, (uint16_t)(0x1)); /* mov word ds:[0xCDF2], 0x1 */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x28DE);            /* mov ax, 0x28DE */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0171B(cpu);                           /* call 0xEDBD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0298A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0298A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->sp = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCDFC)); /* mov sp, word ds:[0xCDFC] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { int _cf = cf(cpu); cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc sp */
    { int _cf = cf(cpu); cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc sp */
    /* iret - return from interrupt */       /* iret */
    return;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_029A5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_029A5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x54);              /* mov ax, 0x54 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03478(cpu);                           /* call 0x0AD3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCDFC)); /* mov ax, word ds:[0xCDFC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x18)); /* add ax, 0x18 */
    cpu->sp = (uint16_t)(cpu->ax);           /* mov sp, ax */
    cpu->bp = (uint16_t)(cpu->ax);           /* mov bp, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    flags_cmp8(cpu, cpu->ah, 0x38);          /* cmp ah, 0x38 */
    if (cc_ae(cpu)) goto L_fn_029A5_00004C;  /* jae 0x004C */
    flags_cmp8(cpu, cpu->ah, 0xF);           /* cmp ah, 0xF */
    if (cc_b(cpu)) goto L_fn_029A5_000032;   /* jb 0x0032 */
    flags_cmp8(cpu, cpu->ah, 0x13);          /* cmp ah, 0x13 */
    if (cc_be(cpu)) goto L_fn_029A5_000046;  /* jbe 0x0046 */
L_fn_029A5_000032:;
    flags_cmp8(cpu, cpu->ah, 0x16);          /* cmp ah, 0x16 */
    if (cc_e(cpu)) goto L_fn_029A5_000046;   /* je 0x0046 */
    flags_cmp8(cpu, cpu->ah, 0x17);          /* cmp ah, 0x17 */
    if (cc_e(cpu)) goto L_fn_029A5_000046;   /* je 0x0046 */
    flags_cmp8(cpu, cpu->ah, 0x23);          /* cmp ah, 0x23 */
    if (cc_e(cpu)) goto L_fn_029A5_000046;   /* je 0x0046 */
    flags_cmp8(cpu, cpu->ah, 0x29);          /* cmp ah, 0x29 */
    if (cc_ne(cpu)) goto L_fn_029A5_000052;  /* jne 0x0052 */
L_fn_029A5_000046:;
    cpu->al = (uint8_t)(0xFF);               /* mov al, 0xFF */
    goto L_fn_029A5_000052;                  /* jmp 0x0052 */
    goto L_fn_029A5_000052;                  /* jmp 0x0052 */
L_fn_029A5_00004C:;
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)) | 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16), (uint8_t)(_r)); } /* or byte ss:[bp+0x16], 0x1 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
L_fn_029A5_000052:;
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    /* iret - return from interrupt */       /* iret */
    return;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02ACE(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02ACE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01BA2(cpu);                           /* call 0xF0D4 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02AFC(cpu);                           /* call 0x002E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02AFC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02AFC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->si)); /* push word ds:[si] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x6))); /* push word ds:[si+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov ax, word ds:[si] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2))); /* mov bx, word ds:[si+0x2] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x4))); /* mov cx, word ds:[si+0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x6))); /* mov dx, word ds:[si+0x6] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA))); /* mov di, word ds:[si+0xA] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8))); /* mov si, word ds:[si+0x8] */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->bp);                    /* push bp */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xE] */
    mem_write16(cpu, cpu->ds, cpu->si, (uint16_t)(pop16(cpu))); /* pop word ds:[si] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x6), (uint16_t)(pop16(cpu))); /* pop word ds:[si+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x8), (uint16_t)(pop16(cpu))); /* pop word ds:[si+0x8] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xE), (uint16_t)(pop16(cpu))); /* pop word ds:[si+0xE] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(pop16(cpu))); /* pop word ds:[si+0xC] */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC)) & 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(_r)); } /* and word ds:[si+0xC], 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA), (uint16_t)(cpu->di)); /* mov word ds:[si+0xA], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x6), (uint16_t)(cpu->dx)); /* mov word ds:[si+0x6], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x4), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x4], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2), (uint16_t)(cpu->bx)); /* mov word ds:[si+0x2], bx */
    mem_write16(cpu, cpu->ds, cpu->si, (uint16_t)(cpu->ax)); /* mov word ds:[si], ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_e(cpu)) goto L_fn_02AFC_00005C;   /* je 0x005C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xEE0F */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
L_fn_02AFC_00005C:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02B5C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02B5C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x44);               /* mov ah, 0x44 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    if (cc_b(cpu)) goto L_fn_02B5C_000023;   /* jb 0x0023 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_02B5C_000021;  /* jne 0x0021 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    goto L_fn_02B5C_000027;                  /* jmp 0x0027 */
L_fn_02B5C_000021:;
    goto L_fn_02B5C_000027;                  /* jmp 0x0027 */
L_fn_02B5C_000023:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xEDAF */
L_fn_02B5C_000027:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_02B5C_000035;   /* je 0x0035 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_02B5C_00003A;                  /* jmp 0x003A */
L_fn_02B5C_000035:;
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
L_fn_02B5C_00003A:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02B85(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02B85");
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_02B85_00000C;   /* je 0x000C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_02B85_000011;                  /* jmp 0x0011 */
L_fn_02B85_00000C:;
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
L_fn_02B85_000011:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02B97(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02B97");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02DC1(cpu);                           /* call 0x022A */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_02B97_000040;   /* je 0x0040 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* sub ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov dx, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov dx, word ss:[bp+0x10] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02DC1(cpu);                           /* call 0x022A */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_02B97_000044;  /* jne 0x0044 */
L_fn_02B97_000040:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_02B97_000097;                  /* jmp 0x0097 */
L_fn_02B97_000044:;
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x2], di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* cmp si, word ss:[bp+0x10] */
    if (cc_ge(cpu)) goto L_fn_02B97_00005D;  /* jge 0x005D */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x2], si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x4], 0xFFFF */
L_fn_02B97_00005D:;
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    goto L_fn_02B97_00008A;                  /* jmp 0x008A */
L_fn_02B97_000061:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov dx, word ss:[bp+0x10] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02280(cpu);                           /* call 0xF6E9 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02280(cpu);                           /* call 0xF6E9 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* sub ax, word ss:[bp+0x6] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02D85(cpu);                           /* call 0x01EE */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add di, word ss:[bp+-0x4] */
L_fn_02B97_00008A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_02B97_000061;  /* jne 0x0061 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_02B97_000097:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_02C34(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02C34");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0x6)); /* lea ax, word ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_023A7(cpu);                           /* call 0xF773 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x7B5A)); return; /* jmp word ds:[0x7B5A] */
}

void fn_02C4B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02C4B");
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x7B5A)); return; /* jmp word ds:[0x7B5A] */
}

void fn_02C4F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02C4F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CA)); /* mov al, byte ds:[0x78CA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x0018; recomp_div0("div16"); } } /* div bx */
    cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CA)); /* mov dl, byte ds:[0x78CA] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dl = (uint8_t)(cpu->cl);            /* mov dl, cl */
    cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->dl)); /* mov byte ss:[bp+-0x1], dl */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x6; return;                  /* ret 0x4 */
}

void fn_02C87(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02C87");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp dx, word es:[bx] */
    if (cc_e(cpu)) goto L_fn_02C87_00001E;   /* je 0x001E */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xF8A9 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x4] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
L_fn_02C87_00001E:;
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dl */
    flags_cmp8(cpu, cpu->dl, mem_read8(cpu, cpu->ds, 0x78CA)); /* cmp dl, byte ds:[0x78CA] */
    if (cc_b(cpu)) goto L_fn_02C87_00002A;   /* jb 0x002A */
    { int _cf = cf(cpu); cpu->dh = (uint8_t)(flags_add8(cpu, cpu->dh, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dh */
    cpu->dl = (uint8_t)(0x0);                /* mov dl, 0x0 */
L_fn_02C87_00002A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xA; return;                  /* ret 0x8 */
}

void fn_02CBB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02CBB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov di, word ss:[bp+0x4] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338F(cpu);                           /* call 0x06D4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x78CF)); /* cmp ax, word ds:[0x78CF] */
    if (cc_ne(cpu)) goto L_fn_02CBB_000022;  /* jne 0x0022 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_02CBB_000024;                  /* jmp 0x0024 */
L_fn_02CBB_000022:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_02CBB_000024:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_02CBB_000037;   /* je 0x0037 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C4F(cpu);                           /* call 0xFF94 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_02CBB_000037:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x78CF)); /* cmp ax, word ds:[0x78CF] */
    if (cc_ne(cpu)) goto L_fn_02CBB_000045;  /* jne 0x0045 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_02CBB_000047;                  /* jmp 0x0047 */
L_fn_02CBB_000045:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_02CBB_000047:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_02CBB_0000B1;   /* je 0x00B1 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C4F(cpu);                           /* call 0xFF94 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_02CBB_0000B1;                  /* jmp 0x00B1 */
L_fn_02CBB_00005C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x0); /* cmp word ss:[bp+-0xC], 0x0 */
    if (cc_e(cpu)) goto L_fn_02CBB_00007A;   /* je 0x007A */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C87(cpu);                           /* call 0xFFCC */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    cpu->ah = (uint8_t)(0x8);                /* mov ah, 0x8 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xF875 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_02CBB_000084;                  /* jmp 0x0084 */
L_fn_02CBB_00007A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov si, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x2))); /* add word ss:[bp+0x6], 0x2 */
L_fn_02CBB_000084:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_e(cpu)) goto L_fn_02CBB_0000A7;   /* je 0x00A7 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2)); /* lea ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02C87(cpu);                           /* call 0xFFCC */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    cpu->ah = (uint8_t)(0x9);                /* mov ah, 0x9 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xF875 */
    goto L_fn_02CBB_0000B1;                  /* jmp 0x00B1 */
L_fn_02CBB_0000A7:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->si)); /* mov word es:[bx], si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x2))); /* add word ss:[bp+0xA], 0x2 */
L_fn_02CBB_0000B1:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_02CBB_00005C;  /* jne 0x005C */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xF875 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
}

void fn_02D85(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02D85");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov dx, word ss:[bp+0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CB)); /* mov al, byte ds:[0x78CB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_02D85_000028;  /* jne 0x0028 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x78D1), 0x0); /* cmp word ds:[0x78D1], 0x0 */
    if (cc_e(cpu)) goto L_fn_02D85_000028;   /* je 0x0028 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_022A5(cpu);                           /* call 0xF520 */
    goto L_fn_02D85_000038;                  /* jmp 0x0038 */
L_fn_02D85_000028:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02CBB(cpu);                           /* call 0xFF36 */
L_fn_02D85_000038:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xC; return;                  /* ret 0xA */
}

void fn_02DC1(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02DC1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CA)); /* mov al, byte ds:[0x78CA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C9)); /* mov al, byte ds:[0x78C9] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    flags_cmp16(cpu, cpu->bx, cpu->cx);      /* cmp bx, cx */
    if (cc_a(cpu)) goto L_fn_02DC1_00004D;   /* ja 0x004D */
    flags_cmp16(cpu, cpu->di, cpu->cx);      /* cmp di, cx */
    if (cc_a(cpu)) goto L_fn_02DC1_00004D;   /* ja 0x004D */
    flags_cmp16(cpu, cpu->bx, cpu->di);      /* cmp bx, di */
    if (cc_g(cpu)) goto L_fn_02DC1_00004D;   /* jg 0x004D */
    flags_cmp16(cpu, cpu->si, cpu->dx);      /* cmp si, dx */
    if (cc_a(cpu)) goto L_fn_02DC1_00004D;   /* ja 0x004D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), cpu->dx); /* cmp word ss:[bp+0x4], dx */
    if (cc_a(cpu)) goto L_fn_02DC1_00004D;   /* ja 0x004D */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* cmp si, word ss:[bp+0x4] */
    if (cc_g(cpu)) goto L_fn_02DC1_00004D;   /* jg 0x004D */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_le(cpu)) goto L_fn_02DC1_00004D;  /* jle 0x004D */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_le(cpu)) goto L_fn_02DC1_00004D;  /* jle 0x004D */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_le(cpu)) goto L_fn_02DC1_00004D;  /* jle 0x004D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x0); /* cmp word ss:[bp+0x4], 0x0 */
    if (cc_le(cpu)) goto L_fn_02DC1_00004D;  /* jle 0x004D */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_02DC1_00004F;                  /* jmp 0x004F */
L_fn_02DC1_00004D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_02DC1_00004F:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xA; return;                  /* ret 0x8 */
}

void fn_02E16(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02E16");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->ch = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C6)); /* mov ch, byte ds:[0x78C6] */
    cpu->cl = (uint8_t)(0x20);               /* mov cl, 0x20 */
    goto L_fn_02E16_000019;                  /* jmp 0x0019 */
L_fn_02E16_00000E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->cx)); /* mov word es:[bx], cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x2))); /* add word ss:[bp+0x8], 0x2 */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
L_fn_02E16_000019:;
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* cmp dx, word ss:[bp+0x4] */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_02E16_00000E;  /* jle 0x000E */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xA; return;                  /* ret 0x8 */
}

void fn_02E38(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02E38");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA0)); /* sub sp, 0xA0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78CB)); /* mov al, byte ds:[0x78CB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_02E38_000013;   /* je 0x0013 */
    goto L_fn_02E38_00014D;                  /* jmp 0x014D */
L_fn_02E38_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x78D1), 0x0); /* cmp word ds:[0x78D1], 0x0 */
    if (cc_ne(cpu)) goto L_fn_02E38_00001D;  /* jne 0x001D */
    goto L_fn_02E38_00014D;                  /* jmp 0x014D */
L_fn_02E38_00001D:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)), 0x1); /* cmp byte ss:[bp+0x4], 0x1 */
    if (cc_e(cpu)) goto L_fn_02E38_000026;   /* je 0x0026 */
    goto L_fn_02E38_00014D;                  /* jmp 0x014D */
L_fn_02E38_000026:;
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ss:[bp+0xC] */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ss:[bp+0xA] */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ss:[bp+0x8] */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ss:[bp+0x6] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x6); /* cmp byte ss:[bp+0xE], 0x6 */
    if (cc_e(cpu)) goto L_fn_02E38_00003B;   /* je 0x003B */
    goto L_fn_02E38_0000CC;                  /* jmp 0x00CC */
L_fn_02E38_00003B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02B97(cpu);                           /* call 0xFD5F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02804(cpu);                           /* call 0xF9CC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02E16(cpu);                           /* call 0xFFDE */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
L_fn_02E38_0000B8:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0285A(cpu);                           /* call 0xFA22 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_02E38_000166;                  /* jmp 0x0166 */
L_fn_02E38_0000CC:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02B97(cpu);                           /* call 0xFD5F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02804(cpu);                           /* call 0xF9CC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02E16(cpu);                           /* call 0xFFDE */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    RECOMP_TICK(cpu);
    goto L_fn_02E38_0000B8;                  /* jmp 0x00B8 */
L_fn_02E38_00014D:;
    cpu->bh = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C6)); /* mov bh, byte ds:[0x78C6] */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ah, byte ss:[bp+0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
    cpu->ch = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ch, byte ss:[bp+0xA] */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cl, byte ss:[bp+0xC] */
    cpu->dh = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dh, byte ss:[bp+0x6] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dl, byte ss:[bp+0x8] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xF6F8 */
L_fn_02E38_000166:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0xE; return;                  /* ret 0xC */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write16(cpu, cpu->ds, 0x7918, (uint16_t)(pop16(cpu))); /* pop word ds:[0x7918] */
    mem_write16(cpu, cpu->ds, 0x791A, (uint16_t)(pop16(cpu))); /* pop word ds:[0x791A] */
    mem_write16(cpu, cpu->ds, 0x791C, (uint16_t)(pop16(cpu))); /* pop word ds:[0x791C] */
    mem_write16(cpu, SEG_0000, 0x2FA4, (uint16_t)(cpu->ds)); /* mov word cs:[0x2FA4], ds */
    mem_write16(cpu, cpu->ds, 0x791E, (uint16_t)(cpu->si)); /* mov word ds:[0x791E], si */
    mem_write16(cpu, cpu->ds, 0x7920, (uint16_t)(cpu->di)); /* mov word ds:[0x7920], di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B)); /* mov es, word ds:[0x7B] */
    cpu->si = (uint16_t)(0x80);              /* mov si, 0x80 */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->bp = (uint16_t)(cpu->es);           /* mov bp, es */
    { uint16_t _t = cpu->si; cpu->si = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg si, dx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x75)); /* mov si, word ds:[0x75] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
    if (cc_b(cpu)) goto L_fn_02E38_0001BA;   /* jb 0x01BA */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77)); /* mov es, word ds:[0x77] */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    cpu->cl = (uint8_t)(0x7F);               /* mov cl, 0x7F */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    if (cpu->cx == 0) goto L_fn_02E38_000229; /* jcxz 0x0229 */
    { uint8_t _r = cpu->cl ^ 0x7F; flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* xor cl, 0x7F */
L_fn_02E38_0001BA:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _r = cpu->ax & 0xFFFE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFFE */
    cpu->di = (uint16_t)(cpu->sp);           /* mov di, sp */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
    if (cc_b(cpu)) goto L_fn_02E38_000229;   /* jb 0x0229 */
    cpu->sp = (uint16_t)(cpu->di);           /* mov sp, di */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->cx);                    /* push cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->ds = (uint16_t)(cpu->bp);           /* mov ds, bp */
    { uint16_t _t = cpu->dx; cpu->dx = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg dx, si */
    { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
L_fn_02E38_0001E1:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03039(cpu);                           /* call 0x0201 */
    if (cc_a(cpu)) goto L_fn_02E38_0001F1;   /* ja 0x01F1 */
L_fn_02E38_0001E6:;
    if (cc_b(cpu)) goto L_fn_02E38_00022E;   /* jb 0x022E */
    flags_cmp8(cpu, cpu->al, 0xD);           /* cmp al, 0xD */
    if (cc_e(cpu)) goto L_fn_02E38_0001FD;   /* je 0x01FD */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03039(cpu);                           /* call 0x0201 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_02E38_0001E6;   /* ja 0x01E6 */
L_fn_02E38_0001F1:;
    flags_cmp8(cpu, cpu->al, 0x20);          /* cmp al, 0x20 */
    if (cc_e(cpu)) goto L_fn_02E38_0001FD;   /* je 0x01FD */
    flags_cmp8(cpu, cpu->al, 0xD);           /* cmp al, 0xD */
    if (cc_e(cpu)) goto L_fn_02E38_0001FD;   /* je 0x01FD */
    flags_cmp8(cpu, cpu->al, 0x9);           /* cmp al, 0x9 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_02E38_0001E1;  /* jne 0x01E1 */
L_fn_02E38_0001FD:;
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    RECOMP_TICK(cpu);
    goto L_fn_02E38_0001E1;                  /* jmp 0x01E1 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_02E38_00020C;   /* je 0x020C */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_02E38_00020C;  /* jne 0x020C */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
L_fn_02E38_00020C:;
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->flags |= FLAG_CF;                   /* stc */
    if (cpu->cx == 0) goto L_fn_02E38_000228; /* jcxz 0x0228 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x22)); /* sub al, 0x22 */
    if (cc_e(cpu)) goto L_fn_02E38_000228;   /* je 0x0228 */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x22)); /* add al, 0x22 */
    flags_cmp8(cpu, cpu->al, 0x5C);          /* cmp al, 0x5C */
    if (cc_ne(cpu)) goto L_fn_02E38_000226;  /* jne 0x0226 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), 0x22); /* cmp byte ds:[si], 0x22 */
    if (cc_ne(cpu)) goto L_fn_02E38_000226;  /* jne 0x0226 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_02E38_000226:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
L_fn_02E38_000228:;
    cpu->sp += 2; return;                    /* ret */
L_fn_02E38_000229:;
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    recomp_dispatch(cpu, 0x27, 0xA); return; /* tail-jmp 0x00027A */ /* jmp 0xD442 */
L_fn_02E38_00022E:;
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->dx)); /* add cx, dx */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x2FA4)); /* mov ds, word cs:[0x2FA4] */
    mem_write16(cpu, cpu->ds, 0x7912, (uint16_t)(cpu->bx)); /* mov word ds:[0x7912], bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->bx)); /* add bx, bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->bx)); /* add bx, bx */
    cpu->si = (uint16_t)(cpu->sp);           /* mov si, sp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->bx)); /* sub bp, bx */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_02E38_000229;   /* jb 0x0229 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    mem_write16(cpu, cpu->ds, 0x7914, (uint16_t)(cpu->bp)); /* mov word ds:[0x7914], bp */
    mem_write16(cpu, cpu->ds, 0x7916, (uint16_t)(cpu->ss)); /* mov word ds:[0x7916], ss */
L_fn_02E38_000251:;
    if (cpu->cx == 0) goto L_fn_02E38_000264; /* jcxz 0x0264 */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(cpu->si)); /* mov word ss:[bp], si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+0x2], ss */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 0x4)); /* add bp, 0x4 */
L_fn_02E38_00025C:;
    cpu->al = mem_read8(cpu, cpu->ss, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_02E38_00025C; /* loopnz 0x025C */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_02E38_000251;   /* je 0x0251 */
L_fn_02E38_000264:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(cpu->ax)); /* mov word ss:[bp], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x2], ax */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x2FA4)); /* mov ds, word cs:[0x2FA4] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x791E)); /* mov si, word ds:[0x791E] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7920)); /* mov di, word ds:[0x7920] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x791C)); /* push word ds:[0x791C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x791A)); /* push word ds:[0x791A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7912)); /* mov ax, word ds:[0x7912] */
    mem_write16(cpu, cpu->ds, 0x6B, (uint16_t)(cpu->ax)); /* mov word ds:[0x6B], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7916)); /* mov ax, word ds:[0x7916] */
    mem_write16(cpu, cpu->ds, 0x6F, (uint16_t)(cpu->ax)); /* mov word ds:[0x6F], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7914)); /* mov ax, word ds:[0x7914] */
    mem_write16(cpu, cpu->ds, 0x6D, (uint16_t)(cpu->ax)); /* mov word ds:[0x6D], ax */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x7918)); return; /* jmp word ds:[0x7918] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77)); /* mov es, word ds:[0x77] */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x79)); /* push word ds:[0x79] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EFE1(cpu);                           /* call 2EE1:01D1 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->ds, 0x7922, (uint16_t)(cpu->ax)); /* mov word ds:[0x7922], ax */
    mem_write16(cpu, cpu->ds, 0x7924, (uint16_t)(cpu->dx)); /* mov word ds:[0x7924], dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_02E38_0002C0;  /* jne 0x02C0 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    recomp_dispatch(cpu, 0x27, 0xA); return; /* tail-jmp 0x00027A */ /* jmp 0xD442 */
L_fn_02E38_0002C0:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), 0x0); /* cmp byte es:[di], 0x0 */
    if (cc_e(cpu)) goto L_fn_02E38_0002DA;   /* je 0x02DA */
L_fn_02E38_0002CB:;
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->di)); /* mov word ds:[bx], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->es)); /* mov word ds:[bx+0x2], es */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x4)); /* add bx, 0x4 */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), cpu->al); /* cmp byte es:[di], al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_02E38_0002CB;  /* jne 0x02CB */
L_fn_02E38_0002DA:;
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ds:[bx], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x2], ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7924)); /* mov ax, word ds:[0x7924] */
    mem_write16(cpu, cpu->ds, 0x73, (uint16_t)(cpu->ax)); /* mov word ds:[0x73], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7922)); /* mov ax, word ds:[0x7922] */
    mem_write16(cpu, cpu->ds, 0x71, (uint16_t)(cpu->ax)); /* mov word ds:[0x71], ax */
    cpu->sp += 2; return;                    /* ret */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_0312B(cpu); return;                   /* fallthrough 0x00312B */
}

void fn_03039(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03039");
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_03039_00000B;   /* je 0x000B */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_03039_00000B;  /* jne 0x000B */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
L_fn_03039_00000B:;
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->flags |= FLAG_CF;                   /* stc */
    if (cpu->cx == 0) goto L_fn_03039_000027; /* jcxz 0x0027 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x22)); /* sub al, 0x22 */
    if (cc_e(cpu)) goto L_fn_03039_000027;   /* je 0x0027 */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x22)); /* add al, 0x22 */
    flags_cmp8(cpu, cpu->al, 0x5C);          /* cmp al, 0x5C */
    if (cc_ne(cpu)) goto L_fn_03039_000025;  /* jne 0x0025 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), 0x22); /* cmp byte ds:[si], 0x22 */
    if (cc_ne(cpu)) goto L_fn_03039_000025;  /* jne 0x0025 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_03039_000025:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
L_fn_03039_000027:;
    cpu->sp += 2; return;                    /* ret */
L_fn_03039_000028:;
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    recomp_dispatch(cpu, 0x27, 0xA); return; /* tail-jmp 0x00027A */ /* jmp 0xD241 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->dx)); /* add cx, dx */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x2FA4)); /* mov ds, word cs:[0x2FA4] */
    mem_write16(cpu, cpu->ds, 0x7912, (uint16_t)(cpu->bx)); /* mov word ds:[0x7912], bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->bx)); /* add bx, bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->bx)); /* add bx, bx */
    cpu->si = (uint16_t)(cpu->sp);           /* mov si, sp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->bx)); /* sub bp, bx */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_03039_000028;   /* jb 0x0028 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    mem_write16(cpu, cpu->ds, 0x7914, (uint16_t)(cpu->bp)); /* mov word ds:[0x7914], bp */
    mem_write16(cpu, cpu->ds, 0x7916, (uint16_t)(cpu->ss)); /* mov word ds:[0x7916], ss */
L_fn_03039_000050:;
    if (cpu->cx == 0) goto L_fn_03039_000063; /* jcxz 0x0063 */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(cpu->si)); /* mov word ss:[bp], si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+0x2], ss */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 0x4)); /* add bp, 0x4 */
L_fn_03039_00005B:;
    cpu->al = mem_read8(cpu, cpu->ss, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_03039_00005B; /* loopnz 0x005B */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_03039_000050;   /* je 0x0050 */
L_fn_03039_000063:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(cpu->ax)); /* mov word ss:[bp], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x2], ax */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x2FA4)); /* mov ds, word cs:[0x2FA4] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x791E)); /* mov si, word ds:[0x791E] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7920)); /* mov di, word ds:[0x7920] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x791C)); /* push word ds:[0x791C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x791A)); /* push word ds:[0x791A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7912)); /* mov ax, word ds:[0x7912] */
    mem_write16(cpu, cpu->ds, 0x6B, (uint16_t)(cpu->ax)); /* mov word ds:[0x6B], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7916)); /* mov ax, word ds:[0x7916] */
    mem_write16(cpu, cpu->ds, 0x6F, (uint16_t)(cpu->ax)); /* mov word ds:[0x6F], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7914)); /* mov ax, word ds:[0x7914] */
    mem_write16(cpu, cpu->ds, 0x6D, (uint16_t)(cpu->ax)); /* mov word ds:[0x6D], ax */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x7918)); return; /* jmp word ds:[0x7918] */
}

void fn_030CF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_030CF");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77)); /* mov es, word ds:[0x77] */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x79)); /* push word ds:[0x79] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EFE1(cpu);                           /* call 2EE1:01D1 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->ds, 0x7922, (uint16_t)(cpu->ax)); /* mov word ds:[0x7922], ax */
    mem_write16(cpu, cpu->ds, 0x7924, (uint16_t)(cpu->dx)); /* mov word ds:[0x7924], dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_030CF_000029;  /* jne 0x0029 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    recomp_dispatch(cpu, 0x27, 0xA); return; /* tail-jmp 0x00027A */ /* jmp 0xD1AB */
L_fn_030CF_000029:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), 0x0); /* cmp byte es:[di], 0x0 */
    if (cc_e(cpu)) goto L_fn_030CF_000043;   /* je 0x0043 */
L_fn_030CF_000034:;
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->di)); /* mov word ds:[bx], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->es)); /* mov word ds:[bx+0x2], es */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x4)); /* add bx, 0x4 */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), cpu->al); /* cmp byte es:[di], al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_030CF_000034;  /* jne 0x0034 */
L_fn_030CF_000043:;
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ds:[bx], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x2], ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7924)); /* mov ax, word ds:[0x7924] */
    mem_write16(cpu, cpu->ds, 0x73, (uint16_t)(cpu->ax)); /* mov word ds:[0x73], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7922)); /* mov ax, word ds:[0x7922] */
    mem_write16(cpu, cpu->ds, 0x71, (uint16_t)(cpu->ax)); /* mov word ds:[0x71], ax */
    cpu->sp += 2; return;                    /* ret */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_0312B(cpu); return;                   /* fallthrough 0x00312B */
}

void fn_0312B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0312B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2E)); /* sub sp, 0x2E */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov dx, word ss:[bp+0xE] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0xC], si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
    cpu->ax = (uint16_t)(0x2901);            /* mov ax, 0x2901 */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x2E)); /* lea di, word ss:[bp+-0x2E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x8], di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->es)); /* mov word ss:[bp+-0x6], es */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    dos_int21(cpu);                          /* int 0x21 */
L_fn_0312B_000034:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov al, byte ds:[si] */
    flags_cmp8(cpu, cpu->al, 0x20);          /* cmp al, 0x20 */
    if (cc_e(cpu)) goto L_fn_0312B_000045;   /* je 0x0045 */
    flags_cmp8(cpu, cpu->al, 0x9);           /* cmp al, 0x9 */
    if (cc_e(cpu)) goto L_fn_0312B_000045;   /* je 0x0045 */
    flags_cmp8(cpu, cpu->al, 0xD);           /* cmp al, 0xD */
    if (cc_e(cpu)) goto L_fn_0312B_000045;   /* je 0x0045 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    RECOMP_TICK(cpu);
    goto L_fn_0312B_000034;                  /* jmp 0x0034 */
L_fn_0312B_000045:;
    cpu->ax = (uint16_t)(0x2901);            /* mov ax, 0x2901 */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x1E)); /* lea di, word ss:[bp+-0x1E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x4], di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->es)); /* mov word ss:[bp+-0x2], es */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B)); /* mov es, word ds:[0x7B] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x4) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x4] */
    cpu->di = (uint16_t)(0x80);              /* mov di, 0x80 */
    cpu->cx = (uint16_t)(0x7F);              /* mov cx, 0x7F */
    cpu->flags &= ~FLAG_DF;                  /* cld */
L_fn_0312B_000064:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_logic8(cpu, cpu->al & cpu->al);    /* test al, al */
    if (cc_e(cpu)) goto L_fn_0312B_00006E;   /* je 0x006E */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0312B_000064; /* loop 0x0064 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
L_fn_0312B_00006E:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->bp);                    /* push bp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->bx = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea bx, word ss:[bp+-0xE] */
    cpu->ds = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B)); /* mov ds, word ds:[0x7B] */
    cpu->dx = (uint16_t)(0x80);              /* mov dx, 0x80 */
    cpu->ax = (uint16_t)(0x4B00);            /* mov ax, 0x4B00 */
    push16(cpu, mem_read16(cpu, cpu->ss, 0x2E)); /* push word ss:[0x2E] */
    push16(cpu, mem_read16(cpu, cpu->ss, 0x30)); /* push word ss:[0x30] */
    mem_write16(cpu, SEG_0000, 0x3129, (uint16_t)(cpu->ss)); /* mov word cs:[0x3129], ss */
    mem_write16(cpu, SEG_0000, 0x3127, (uint16_t)(cpu->sp)); /* mov word cs:[0x3127], sp */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->ss = (uint16_t)(mem_read16(cpu, SEG_0000, 0x3129)); /* mov ss, word cs:[0x3129] */
    cpu->sp = (uint16_t)(mem_read16(cpu, SEG_0000, 0x3127)); /* mov sp, word cs:[0x3127] */
    cpu->flags |= FLAG_IF;                   /* sti */
    mem_write16(cpu, cpu->ss, 0x30, (uint16_t)(pop16(cpu))); /* pop word ss:[0x30] */
    mem_write16(cpu, cpu->ss, 0x2E, (uint16_t)(pop16(cpu))); /* pop word ss:[0x2E] */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    if (cc_ae(cpu)) goto L_fn_0312B_0000B6;  /* jae 0x00B6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0190B(cpu);                           /* call 0xE7E0 */
    goto L_fn_0312B_0000BA;                  /* jmp 0x00BA */
L_fn_0312B_0000B6:;
    cpu->ah = (uint8_t)(0x4D);               /* mov ah, 0x4D */
    dos_int21(cpu);                          /* int 0x21 */
L_fn_0312B_0000BA:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, cpu->bx);                    /* push bx */
    if (cc_e(cpu)) { recomp_dispatch(cpu, 0x325, 0x1); return; } /* tail-jcc 0x003251 */ /* je 0x0126 */
    /* data byte: 0x63 */                    /* db 0x63 */
    { long long _r = (long long)(int16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))) * (int16_t)(0x6F); cpu->sp = (uint16_t)((uint16_t)_r); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((_r != (int16_t)_r) ? (FLAG_CF|FLAG_OF) : 0); } /* imul sp, 0x6F */
    if (cc_be(cpu)) { recomp_dispatch(cpu, 0x325, 0xB); return; } /* tail-jcc 0x00325B */ /* jbe 0x0130 */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0x325, 0xE); return; } /* tail-jcc 0x00325E */ /* jb 0x0133 */
    mem_write8(cpu, cpu->es, cpu->di, port_in8(cpu, cpu->dx)); cpu->di += df(cpu) ? -1 : 1; /* insb */
    port_out16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; /* outsw */
    if (cc_a(cpu)) { recomp_dispatch(cpu, 0x321, 0xD); return; } /* tail-jcc 0x00321D */ /* ja 0x00F2 */
    { uint16_t _r = cpu->ax | 0x240A; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0x240A */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(SEG_0000);          /* mov ax, cs */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->dx = (uint16_t)(0x31ED);            /* mov dx, 0x31ED */
    cpu->ah = (uint8_t)(0x9);                /* mov ah, 0x9 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
    fn_01613(cpu); return; /* tail-jmp 0x001613 */ /* jmp 0xE4E8 */
}

void fn_031FF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_031FF");
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(SEG_0000);          /* mov ax, cs */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->dx = (uint16_t)(0x31ED);            /* mov dx, 0x31ED */
    cpu->ah = (uint8_t)(0x9);                /* mov ah, 0x9 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
    fn_01613(cpu); return; /* tail-jmp 0x001613 */ /* jmp 0xE414 */
}

void fn_03211(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03211");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x14)); /* sub sp, 0x14 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_03211_00002F;  /* jne 0x002F */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7926);            /* mov ax, 0x7926 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04DDF(cpu);                           /* call 0x1BCE */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_03211_000029;  /* jne 0x0029 */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x2)); /* mov word ds:[0x7F], 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_03211_00017A;                  /* jmp 0x017A */
L_fn_03211_000029:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_03211_00017A;                  /* jmp 0x017A */
L_fn_03211_00002F:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x792E);            /* mov ax, 0x792E */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_04DDF(cpu);                           /* call 0x1BCE */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_03211_00004E;  /* jne 0x004E */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x2)); /* mov word ds:[0x7F], 0x2 */
    goto L_fn_03211_00012F;                  /* jmp 0x012F */
L_fn_03211_00004E:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_05EE3(cpu);                           /* call 0x2CD2 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x80); /* cmp word ss:[bp+-0x6], 0x80 */
    if (cc_le(cpu)) goto L_fn_03211_000071;  /* jle 0x0071 */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x14)); /* mov word ds:[0x7F], 0x14 */
    goto L_fn_03211_00012F;                  /* jmp 0x012F */
L_fn_03211_000071:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EFE1(cpu);                           /* call 2EE1:01D1 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_03211_00008D;  /* jne 0x008D */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x8)); /* mov word ds:[0x7F], 0x8 */
    goto L_fn_03211_00012F;                  /* jmp 0x012F */
L_fn_03211_00008D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x5); /* cmp word ss:[bp+-0x6], 0x5 */
    if (cc_ne(cpu)) goto L_fn_03211_0000A1;  /* jne 0x00A1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1), (uint8_t)(0xD)); /* mov byte es:[bx+0x1], 0xD */
    goto L_fn_03211_0000FC;                  /* jmp 0x00FC */
L_fn_03211_0000A1:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xFE)); /* add al, 0xFE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_016F5(cpu);                           /* call 0xE4E4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7936);            /* mov ax, 0x7936 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0231F(cpu);                           /* call 0xF10E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0231F(cpu);                           /* call 0xF10E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0xD)); /* mov byte es:[bx], 0xD */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* sub word ss:[bp+-0x4], ax */
L_fn_03211_0000FC:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7924)); /* push word ds:[0x7924] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7922)); /* push word ds:[0x7922] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0130F(cpu);                           /* call 0xE0FE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_03211_000134;  /* jne 0x0134 */
    mem_write16(cpu, cpu->ds, 0x7F, (uint16_t)(0x8)); /* mov word ds:[0x7F], 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
L_fn_03211_00012F:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_03211_00017A;                  /* jmp 0x017A */
L_fn_03211_000134:;
    { uint16_t _o=0x7624; uint16_t _s=cpu->ds; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7624] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0312B(cpu);                           /* call 0xFF1A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0xFFFF); /* cmp word ss:[bp+-0x14], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_03211_000178;  /* jne 0x0178 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_03211_00017A;                  /* jmp 0x017A */
L_fn_03211_000178:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_03211_00017A:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ah = (uint8_t)(0x3);                /* mov ah, 0x3 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xF31F */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338F(cpu);                           /* call 0x017E */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov dl, byte ds:[0x78C2] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338F(cpu);                           /* call 0x017E */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C3)); /* mov dl, byte ds:[0x78C3] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0338F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0338F");
    cpu->ah = (uint8_t)(0x3);                /* mov ah, 0x3 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0xF1A1 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338F(cpu);                           /* call 0x0000 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C2)); /* mov dl, byte ds:[0x78C2] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0338F(cpu);                           /* call 0x0000 */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x78C3)); /* mov dl, byte ds:[0x78C3] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

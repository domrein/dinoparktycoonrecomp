#include "recomp_all.h"

void fn_00000(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00000");
    cpu->dx = (uint16_t)(0x3020);            /* mov dx, 0x3020 */
    mem_write16(cpu, SEG_0000, 0x291, (uint16_t)(cpu->dx)); /* mov word cs:[0x291], dx */
    cpu->ah = (uint8_t)(0x30);               /* mov ah, 0x30 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2)); /* mov bp, word ds:[0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2C)); /* mov bx, word ds:[0x2C] */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    mem_write16(cpu, cpu->ds, 0x7D, (uint16_t)(cpu->ax)); /* mov word ds:[0x7D], ax */
    mem_write16(cpu, cpu->ds, 0x7B, (uint16_t)(cpu->es)); /* mov word ds:[0x7B], es */
    mem_write16(cpu, cpu->ds, 0x77, (uint16_t)(cpu->bx)); /* mov word ds:[0x77], bx */
    mem_write16(cpu, cpu->ds, 0x91, (uint16_t)(cpu->bp)); /* mov word ds:[0x91], bp */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0017D(cpu);                           /* call 0x017D */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77)); /* mov ax, word ds:[0x77] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->cx = (uint16_t)(0x7FFF);            /* mov cx, 0x7FFF */
    cpu->flags &= ~FLAG_DF;                  /* cld */
L_fn_00000_000037:;
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    if (cpu->cx == 0) goto L_fn_00000_00007E; /* jcxz 0x007E */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->di), cpu->al); /* cmp byte es:[di], al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00000_000037;  /* jne 0x0037 */
    { uint8_t _r = cpu->ch | 0x80; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* or ch, 0x80 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, 0, cpu->cx)); /* neg cx */
    mem_write16(cpu, cpu->ds, 0x75, (uint16_t)(cpu->cx)); /* mov word ds:[0x75], cx */
    cpu->cx = (uint16_t)(0x2);               /* mov cx, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x10)); /* add bx, 0x10 */
    { uint16_t _r = cpu->bx & 0xFFF0; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xFFF0 */
    mem_write16(cpu, cpu->ds, 0x79, (uint16_t)(cpu->bx)); /* mov word ds:[0x79], bx */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->dx)); /* sub bp, dx */
    cpu->di = (uint16_t)(0x3020);            /* mov di, 0x3020 */
    cpu->es = (uint16_t)(cpu->di);           /* mov es, di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, 0x3DE4)); /* mov di, word es:[0x3DE4] */
    flags_cmp16(cpu, cpu->di, 0x200);        /* cmp di, 0x200 */
    if (cc_ae(cpu)) goto L_fn_00000_000075;  /* jae 0x0075 */
    cpu->di = (uint16_t)(0x200);             /* mov di, 0x200 */
    mem_write16(cpu, cpu->es, 0x3DE4, (uint16_t)(cpu->di)); /* mov word es:[0x3DE4], di */
L_fn_00000_000075:;
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, cl */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp16(cpu, cpu->bp, cpu->di);      /* cmp bp, di */
    if (cc_ae(cpu)) goto L_fn_00000_000081;  /* jae 0x0081 */
L_fn_00000_00007E:;
    goto L_fn_00000_00027A;                  /* jmp 0x027A */
L_fn_00000_000081:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ds, 0x89, (uint16_t)(cpu->bx)); /* mov word ds:[0x89], bx */
    mem_write16(cpu, cpu->ds, 0x8D, (uint16_t)(cpu->bx)); /* mov word ds:[0x8D], bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B)); /* mov ax, word ds:[0x7B] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x4A);               /* mov ah, 0x4A */
    push16(cpu, cpu->di);                    /* push di */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, cl */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->ss = (uint16_t)(cpu->dx);           /* mov ss, dx */
    cpu->sp = (uint16_t)(cpu->di);           /* mov sp, di */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, 0x3DE4, (uint16_t)(cpu->di)); /* mov word es:[0x3DE4], di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->es = (uint16_t)(mem_read16(cpu, SEG_0000, 0x291)); /* mov es, word cs:[0x291] */
    cpu->di = (uint16_t)(0x7B86);            /* mov di, 0x7B86 */
    cpu->cx = (uint16_t)(0xCE3A);            /* mov cx, 0xCE3A */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->di)); /* sub cx, di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x77C0), 0x14); /* cmp word ds:[0x77C0], 0x14 */
    if (cc_be(cpu)) goto L_fn_00000_00010C;  /* jbe 0x010C */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
    if (cc_b(cpu)) goto L_fn_00000_00010C;   /* jb 0x010C */
    if (cc_a(cpu)) goto L_fn_00000_0000D5;   /* ja 0x00D5 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7E), 0x1E); /* cmp byte ds:[0x7E], 0x1E */
    if (cc_b(cpu)) goto L_fn_00000_00010C;   /* jb 0x010C */
L_fn_00000_0000D5:;
    cpu->ax = (uint16_t)(0x5801);            /* mov ax, 0x5801 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00000_000109;   /* jb 0x0109 */
    cpu->ah = (uint8_t)(0x67);               /* mov ah, 0x67 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77C0)); /* mov bx, word ds:[0x77C0] */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00000_000109;   /* jb 0x0109 */
    cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
    cpu->bx = (uint16_t)(0x1);               /* mov bx, 0x1 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00000_000109;   /* jb 0x0109 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ds, 0x91, (uint16_t)(cpu->ax)); /* mov word ds:[0x91], ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x49);               /* mov ah, 0x49 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00000_000109;   /* jb 0x0109 */
    cpu->ax = (uint16_t)(0x5801);            /* mov ax, 0x5801 */
    cpu->bx = (uint16_t)(0x0);               /* mov bx, 0x0 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_ae(cpu)) goto L_fn_00000_00010C;  /* jae 0x010C */
L_fn_00000_000109:;
    goto L_fn_00000_00027A;                  /* jmp 0x027A */
L_fn_00000_00010C:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    int_handler(cpu, 0x1A);                  /* int 0x1A */
    mem_write16(cpu, cpu->ds, 0x81, (uint16_t)(cpu->dx)); /* mov word ds:[0x81], dx */
    mem_write16(cpu, cpu->ds, 0x83, (uint16_t)(cpu->cx)); /* mov word ds:[0x83], cx */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_00000_000128;   /* je 0x0128 */
    cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->bx = (uint16_t)(0x70);              /* mov bx, 0x70 */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x1)); /* mov byte es:[bx], 0x1 */
L_fn_00000_000128:;
    { uint16_t _r = cpu->bp ^ cpu->bp; flags_logic16(cpu, _r); cpu->bp = (uint16_t)(_r); } /* xor bp, bp */
    cpu->es = (uint16_t)(mem_read16(cpu, SEG_0000, 0x291)); /* mov es, word cs:[0x291] */
    cpu->si = (uint16_t)(0x7B62);            /* mov si, 0x7B62 */
    cpu->di = (uint16_t)(0x7B86);            /* mov di, 0x7B86 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_001ED(cpu);                           /* call 0x01ED */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x73)); /* push word ds:[0x73] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x71)); /* push word ds:[0x71] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6F)); /* push word ds:[0x6F] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6D)); /* push word ds:[0x6D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6B)); /* push word ds:[0x6B] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C6A6(cpu);                           /* call 0C6A:0006 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01604(cpu);                           /* call 0x1604 */
    cpu->es = (uint16_t)(mem_read16(cpu, SEG_0000, 0x291)); /* mov es, word cs:[0x291] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(0x7B86);            /* mov si, 0x7B86 */
    cpu->di = (uint16_t)(0x7B86);            /* mov di, 0x7B86 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00231(cpu);                           /* call 0x0231 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(0x4C);               /* mov ah, 0x4C */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->cx = (uint16_t)(0xE);               /* mov cx, 0xE */
    cpu->dx = (uint16_t)(0x2F);              /* mov dx, 0x2F */
    goto L_fn_00000_000280;                  /* jmp 0x0280 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3500);            /* mov ax, 0x3500 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5B, (uint16_t)(cpu->bx)); /* mov word ds:[0x5B], bx */
    mem_write16(cpu, cpu->ds, 0x5D, (uint16_t)(cpu->es)); /* mov word ds:[0x5D], es */
    cpu->ax = (uint16_t)(0x3504);            /* mov ax, 0x3504 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5F, (uint16_t)(cpu->bx)); /* mov word ds:[0x5F], bx */
    mem_write16(cpu, cpu->ds, 0x61, (uint16_t)(cpu->es)); /* mov word ds:[0x61], es */
    cpu->ax = (uint16_t)(0x3505);            /* mov ax, 0x3505 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x63, (uint16_t)(cpu->bx)); /* mov word ds:[0x63], bx */
    mem_write16(cpu, cpu->ds, 0x65, (uint16_t)(cpu->es)); /* mov word ds:[0x65], es */
    cpu->ax = (uint16_t)(0x3506);            /* mov ax, 0x3506 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x67, (uint16_t)(cpu->bx)); /* mov word ds:[0x67], bx */
    mem_write16(cpu, cpu->ds, 0x69, (uint16_t)(cpu->es)); /* mov word ds:[0x69], es */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    cpu->dx = (uint16_t)(SEG_0000);          /* mov dx, cs */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->dx = (uint16_t)(0x174);             /* mov dx, 0x174 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5B); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5B + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5B] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2504);            /* mov ax, 0x2504 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5F); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5F + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5F] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2505);            /* mov ax, 0x2505 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x63); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x63 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x63] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2506);            /* mov ax, 0x2506 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x67); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x67 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x67] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00000_0001ED:;
    cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
L_fn_00000_0001F4:;
    flags_cmp16(cpu, cpu->bx, cpu->di);      /* cmp bx, di */
    if (cc_e(cpu)) goto L_fn_00000_000211;   /* je 0x0211 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xFF); /* cmp byte es:[bx], 0xFF */
    if (cc_e(cpu)) goto L_fn_00000_00020C;   /* je 0x020C */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov cl, byte es:[bx+0x1] */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
    flags_cmp16(cpu, cpu->cx, cpu->ax);      /* cmp cx, ax */
    if (cc_ae(cpu)) goto L_fn_00000_00020C;  /* jae 0x020C */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
L_fn_00000_00020C:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x6)); /* add bx, 0x6 */
    RECOMP_TICK(cpu);
    goto L_fn_00000_0001F4;                  /* jmp 0x01F4 */
L_fn_00000_000211:;
    flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
    if (cc_e(cpu)) goto L_fn_00000_000230;   /* je 0x0230 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0xFF)); /* mov byte es:[bx], 0xFF */
    push16(cpu, cpu->es);                    /* push es */
    if (cc_e(cpu)) goto L_fn_00000_000229;   /* je 0x0229 */
    { uint16_t _o=(uint16_t)(cpu->bx + 0x2); uint16_t _s=cpu->es; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_00000_0001ED;                  /* jmp 0x01ED */
L_fn_00000_000229:;
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* call word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_00000_0001ED;                  /* jmp 0x01ED */
L_fn_00000_000230:;
    cpu->sp += 2; return;                    /* ret */
L_fn_00000_000231:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
L_fn_00000_000237:;
    flags_cmp16(cpu, cpu->bx, cpu->di);      /* cmp bx, di */
    if (cc_e(cpu)) goto L_fn_00000_000252;   /* je 0x0252 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xFF); /* cmp byte es:[bx], 0xFF */
    if (cc_e(cpu)) goto L_fn_00000_00024D;   /* je 0x024D */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)), cpu->ah); /* cmp byte es:[bx+0x1], ah */
    if (cc_b(cpu)) goto L_fn_00000_00024D;   /* jb 0x024D */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov ah, byte es:[bx+0x1] */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
L_fn_00000_00024D:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x6)); /* add bx, 0x6 */
    RECOMP_TICK(cpu);
    goto L_fn_00000_000237;                  /* jmp 0x0237 */
L_fn_00000_000252:;
    flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
    if (cc_e(cpu)) goto L_fn_00000_000271;   /* je 0x0271 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0xFF)); /* mov byte es:[bx], 0xFF */
    push16(cpu, cpu->es);                    /* push es */
    if (cc_e(cpu)) goto L_fn_00000_00026A;   /* je 0x026A */
    { uint16_t _o=(uint16_t)(cpu->bx + 0x2); uint16_t _s=cpu->es; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_00000_000231;                  /* jmp 0x0231 */
L_fn_00000_00026A:;
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* call word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_00000_000231;                  /* jmp 0x0231 */
L_fn_00000_000271:;
    cpu->sp += 2; return;                    /* ret */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->sp += 2; return;                    /* ret */
L_fn_00000_00027A:;
    cpu->cx = (uint16_t)(0x1E);              /* mov cx, 0x1E */
    cpu->dx = (uint16_t)(0x3D);              /* mov dx, 0x3D */
L_fn_00000_000280:;
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x291)); /* mov ds, word cs:[0x291] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00272(cpu);                           /* call 0x0272 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01613(cpu);                           /* call 0x1613 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xC0)); /* add al, 0xC0 */
    fn_00295(cpu); return;                   /* fallthrough 0x000295 */
}

void fn_00157(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00157");
    cpu->es = (uint16_t)(mem_read16(cpu, SEG_0000, 0x291)); /* mov es, word cs:[0x291] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(0x7B86);            /* mov si, 0x7B86 */
    cpu->di = (uint16_t)(0x7B86);            /* mov di, 0x7B86 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00231(cpu);                           /* call 0x00DA */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0016A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0016A");
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0016B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0016B");
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(0x4C);               /* mov ah, 0x4C */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->cx = (uint16_t)(0xE);               /* mov cx, 0xE */
    cpu->dx = (uint16_t)(0x2F);              /* mov dx, 0x2F */
    recomp_dispatch(cpu, 0x28, 0x0); return; /* tail-jmp 0x000280 */ /* jmp 0x0115 */
}

void fn_0017D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0017D");
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3500);            /* mov ax, 0x3500 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5B, (uint16_t)(cpu->bx)); /* mov word ds:[0x5B], bx */
    mem_write16(cpu, cpu->ds, 0x5D, (uint16_t)(cpu->es)); /* mov word ds:[0x5D], es */
    cpu->ax = (uint16_t)(0x3504);            /* mov ax, 0x3504 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x5F, (uint16_t)(cpu->bx)); /* mov word ds:[0x5F], bx */
    mem_write16(cpu, cpu->ds, 0x61, (uint16_t)(cpu->es)); /* mov word ds:[0x61], es */
    cpu->ax = (uint16_t)(0x3505);            /* mov ax, 0x3505 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x63, (uint16_t)(cpu->bx)); /* mov word ds:[0x63], bx */
    mem_write16(cpu, cpu->ds, 0x65, (uint16_t)(cpu->es)); /* mov word ds:[0x65], es */
    cpu->ax = (uint16_t)(0x3506);            /* mov ax, 0x3506 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x67, (uint16_t)(cpu->bx)); /* mov word ds:[0x67], bx */
    mem_write16(cpu, cpu->ds, 0x69, (uint16_t)(cpu->es)); /* mov word ds:[0x69], es */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    cpu->dx = (uint16_t)(SEG_0000);          /* mov dx, cs */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->dx = (uint16_t)(0x174);             /* mov dx, 0x174 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
}

void fn_001C0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_001C0");
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2500);            /* mov ax, 0x2500 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5B); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5B + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5B] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2504);            /* mov ax, 0x2504 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5F); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5F + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x5F] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2505);            /* mov ax, 0x2505 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x63); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x63 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x63] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x2506);            /* mov ax, 0x2506 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x67); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x67 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x67] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_001ED(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_001ED");
L_fn_001ED_000000:;
    cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
L_fn_001ED_000007:;
    flags_cmp16(cpu, cpu->bx, cpu->di);      /* cmp bx, di */
    if (cc_e(cpu)) goto L_fn_001ED_000024;   /* je 0x0024 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xFF); /* cmp byte es:[bx], 0xFF */
    if (cc_e(cpu)) goto L_fn_001ED_00001F;   /* je 0x001F */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov cl, byte es:[bx+0x1] */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
    flags_cmp16(cpu, cpu->cx, cpu->ax);      /* cmp cx, ax */
    if (cc_ae(cpu)) goto L_fn_001ED_00001F;  /* jae 0x001F */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
L_fn_001ED_00001F:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x6)); /* add bx, 0x6 */
    RECOMP_TICK(cpu);
    goto L_fn_001ED_000007;                  /* jmp 0x0007 */
L_fn_001ED_000024:;
    flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
    if (cc_e(cpu)) goto L_fn_001ED_000043;   /* je 0x0043 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0xFF)); /* mov byte es:[bx], 0xFF */
    push16(cpu, cpu->es);                    /* push es */
    if (cc_e(cpu)) goto L_fn_001ED_00003C;   /* je 0x003C */
    { uint16_t _o=(uint16_t)(cpu->bx + 0x2); uint16_t _s=cpu->es; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_001ED_000000;                  /* jmp 0x0000 */
L_fn_001ED_00003C:;
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* call word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_001ED_000000;                  /* jmp 0x0000 */
L_fn_001ED_000043:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_00231(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00231");
L_fn_00231_000000:;
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
L_fn_00231_000006:;
    flags_cmp16(cpu, cpu->bx, cpu->di);      /* cmp bx, di */
    if (cc_e(cpu)) goto L_fn_00231_000021;   /* je 0x0021 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xFF); /* cmp byte es:[bx], 0xFF */
    if (cc_e(cpu)) goto L_fn_00231_00001C;   /* je 0x001C */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1)), cpu->ah); /* cmp byte es:[bx+0x1], ah */
    if (cc_b(cpu)) goto L_fn_00231_00001C;   /* jb 0x001C */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1))); /* mov ah, byte es:[bx+0x1] */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
L_fn_00231_00001C:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x6)); /* add bx, 0x6 */
    RECOMP_TICK(cpu);
    goto L_fn_00231_000006;                  /* jmp 0x0006 */
L_fn_00231_000021:;
    flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
    if (cc_e(cpu)) goto L_fn_00231_000040;   /* je 0x0040 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0xFF)); /* mov byte es:[bx], 0xFF */
    push16(cpu, cpu->es);                    /* push es */
    if (cc_e(cpu)) goto L_fn_00231_000039;   /* je 0x0039 */
    { uint16_t _o=(uint16_t)(cpu->bx + 0x2); uint16_t _s=cpu->es; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_00231_000000;                  /* jmp 0x0000 */
L_fn_00231_000039:;
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_0000, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* call word es:[bx+0x2] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    goto L_fn_00231_000000;                  /* jmp 0x0000 */
L_fn_00231_000040:;
    cpu->sp += 2; return;                    /* ret */
}

void fn_00272(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00272");
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->sp += 2; return;                    /* ret */
    cpu->cx = (uint16_t)(0x1E);              /* mov cx, 0x1E */
    cpu->dx = (uint16_t)(0x3D);              /* mov dx, 0x3D */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x291)); /* mov ds, word cs:[0x291] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00272(cpu);                           /* call 0x0000 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_01613(cpu);                           /* call 0x13A1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xC0)); /* add al, 0xC0 */
    fn_00295(cpu); return;                   /* fallthrough 0x000295 */
}

void fn_00295(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00295");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_003B5(cpu);                           /* call 0x0120 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_00295_00001A;   /* je 0x001A */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(0x688);             /* mov ax, 0x688 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_00295_00001A:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x689);             /* mov ax, 0x689 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_002B5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_002B5");
    cpu->ax = (uint16_t)(0x689);             /* mov ax, 0x689 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_002BB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_002BB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x68A);             /* mov ax, 0x68A */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_002CE(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_002CE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x68B);             /* mov ax, 0x68B */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_002E1(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_002E1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x694);             /* mov ax, 0x694 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x68C);             /* mov ax, 0x68C */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_002FA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_002FA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(0x68C);             /* mov ax, 0x68C */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ds = (uint16_t)(cpu->bx);           /* mov ds, bx */
    cpu->si = (uint16_t)(cpu->cx);           /* mov si, cx */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
L_fn_002FA_000017:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_002FA_000017;  /* jne 0x0017 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x68D);             /* mov ax, 0x68D */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00328(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00328");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(0x68E);             /* mov ax, 0x68E */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x68F);             /* mov ax, 0x68F */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0033A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0033A");
    cpu->ax = (uint16_t)(0x68F);             /* mov ax, 0x68F */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00340(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00340");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x690);             /* mov ax, 0x690 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x691);             /* mov ax, 0x691 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00340_00001B:;
    cpu->ax = (uint16_t)(0x689);             /* mov ax, 0x689 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00340_00001B;  /* jne 0x001B */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00365(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00365");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x695);             /* mov ax, 0x695 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x696);             /* mov ax, 0x696 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0037E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0037E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x697);             /* mov ax, 0x697 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0038D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0038D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x698);             /* mov ax, 0x698 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x699);             /* mov ax, 0x699 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_003A2(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_003A2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x69A);             /* mov ax, 0x69A */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_003B5(cpu);                           /* call 0x0013 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0x198);             /* mov si, 0x198 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, cpu->si); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[si] */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_003A2_000065;   /* je 0x0065 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 0x6)); /* sub si, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, cpu->si), 0x494D); /* cmp word ds:[si], 0x494D */
    if (cc_ne(cpu)) goto L_fn_003A2_00004C;  /* jne 0x004C */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2)), 0x4944); /* cmp word ds:[si+0x2], 0x4944 */
    if (cc_ne(cpu)) goto L_fn_003A2_00004C;  /* jne 0x004C */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(0x701);             /* mov ax, 0x701 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_003A2_00005F;  /* jne 0x005F */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    if (cc_e(cpu)) goto L_fn_003A2_000065;   /* je 0x0065 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_003A2_00004C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, cpu->si), 0x454B); /* cmp word ds:[si], 0x454B */
    if (cc_ne(cpu)) goto L_fn_003A2_000065;  /* jne 0x0065 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2)), 0x4E52); /* cmp word ds:[si+0x2], 0x4E52 */
    if (cc_ne(cpu)) goto L_fn_003A2_000065;  /* jne 0x0065 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_003A2_00005F:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_003A2_000062:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
L_fn_003A2_000065:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    RECOMP_TICK(cpu);
    goto L_fn_003A2_000062;                  /* jmp 0x0062 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->al))); /* add byte ss:[bp+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)))); /* add ax, word ss:[bp+si] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_00419(cpu); return;                   /* fallthrough 0x000419 */
}

void fn_003B5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_003B5");
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0x198);             /* mov si, 0x198 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, cpu->si); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[si] */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_003B5_000052;   /* je 0x0052 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 0x6)); /* sub si, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, cpu->si), 0x494D); /* cmp word ds:[si], 0x494D */
    if (cc_ne(cpu)) goto L_fn_003B5_000039;  /* jne 0x0039 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2)), 0x4944); /* cmp word ds:[si+0x2], 0x4944 */
    if (cc_ne(cpu)) goto L_fn_003B5_000039;  /* jne 0x0039 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(0x701);             /* mov ax, 0x701 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_003B5_00004C;  /* jne 0x004C */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    if (cc_e(cpu)) goto L_fn_003B5_000052;   /* je 0x0052 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_003B5_000039:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, cpu->si), 0x454B); /* cmp word ds:[si], 0x454B */
    if (cc_ne(cpu)) goto L_fn_003B5_000052;  /* jne 0x0052 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2)), 0x4E52); /* cmp word ds:[si+0x2], 0x4E52 */
    if (cc_ne(cpu)) goto L_fn_003B5_000052;  /* jne 0x0052 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_003B5_00004C:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_003B5_00004F:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
L_fn_003B5_000052:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    RECOMP_TICK(cpu);
    goto L_fn_003B5_00004F;                  /* jmp 0x004F */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->al))); /* add byte ss:[bp+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)))); /* add ax, word ss:[bp+si] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_00419(cpu); return;                   /* fallthrough 0x000419 */
}

void fn_004C9(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_004C9");
    flags_cmp16(cpu, mem_read16(cpu, SEG_0000, 0x40F), 0x0); /* cmp word cs:[0x40F], 0x0 */
    if (cc_e(cpu)) goto L_fn_004C9_000029;   /* je 0x0029 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _o=0x415; uint16_t _s=SEG_0000; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word cs:[0x415] */
    push16(cpu, mem_read16(cpu, SEG_0000, 0x40D)); /* push word cs:[0x40D] */
    push16(cpu, mem_read16(cpu, SEG_0000, 0x40B)); /* push word cs:[0x40B] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08671(cpu);                           /* call 0862:0051 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, SEG_0000, 0x40F, (uint16_t)(0x0)); /* mov word cs:[0x40F], 0x0 */
L_fn_004C9_000029:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_004F3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_004F3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x702);             /* mov ax, 0x702 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00502(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00502");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x703);             /* mov ax, 0x703 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00514(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00514");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x704);             /* mov ax, 0x704 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x705);             /* mov ax, 0x705 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00530(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00530");
    cpu->ax = (uint16_t)(0x705);             /* mov ax, 0x705 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00536(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00536");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x706);             /* mov ax, 0x706 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0054C(cpu);                           /* call 0x0016 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0x198);             /* mov si, 0x198 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, cpu->si); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[si] */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_00536_000044;   /* je 0x0044 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 0x6)); /* sub si, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, cpu->si), 0x494D); /* cmp word ds:[si], 0x494D */
    if (cc_ne(cpu)) goto L_fn_00536_000044;  /* jne 0x0044 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2)), 0x4944); /* cmp word ds:[si+0x2], 0x4944 */
    if (cc_ne(cpu)) goto L_fn_00536_000044;  /* jne 0x0044 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_00536_000041:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
L_fn_00536_000044:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    RECOMP_TICK(cpu);
    goto L_fn_00536_000041;                  /* jmp 0x0041 */
    cpu->ax = (uint16_t)(0x701);             /* mov ax, 0x701 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x707);             /* mov ax, 0x707 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x708);             /* mov ax, 0x708 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x709);             /* mov ax, 0x709 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70A);             /* mov ax, 0x70A */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70B);             /* mov ax, 0x70B */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70C);             /* mov ax, 0x70C */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70E);             /* mov ax, 0x70E */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0054C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0054C");
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(0x198);             /* mov si, 0x198 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, cpu->si); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ds:[si] */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_0054C_00002E;   /* je 0x002E */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 0x6)); /* sub si, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, cpu->si), 0x494D); /* cmp word ds:[si], 0x494D */
    if (cc_ne(cpu)) goto L_fn_0054C_00002E;  /* jne 0x002E */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x2)), 0x4944); /* cmp word ds:[si+0x2], 0x4944 */
    if (cc_ne(cpu)) goto L_fn_0054C_00002E;  /* jne 0x002E */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_0054C_00002B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp += 2; return;                    /* ret */
L_fn_0054C_00002E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    RECOMP_TICK(cpu);
    goto L_fn_0054C_00002B;                  /* jmp 0x002B */
    cpu->ax = (uint16_t)(0x701);             /* mov ax, 0x701 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x707);             /* mov ax, 0x707 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x708);             /* mov ax, 0x708 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x709);             /* mov ax, 0x709 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70A);             /* mov ax, 0x70A */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0059C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0059C");
    cpu->ax = (uint16_t)(0x70B);             /* mov ax, 0x70B */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70C);             /* mov ax, 0x70C */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70E);             /* mov ax, 0x70E */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_005AE(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_005AE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x70F);             /* mov ax, 0x70F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_005C0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_005C0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x70D);             /* mov ax, 0x70D */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->al))); /* add byte ss:[bp+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)))); /* add ax, word ss:[bp+si] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_005E0(cpu); return;                   /* fallthrough 0x0005E0 */
}

void fn_00690(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00690");
    flags_cmp16(cpu, mem_read16(cpu, SEG_0000, 0x5D6), 0x0); /* cmp word cs:[0x5D6], 0x0 */
    if (cc_e(cpu)) goto L_fn_00690_000029;   /* je 0x0029 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _o=0x5DC; uint16_t _s=SEG_0000; push16(cpu,SEG_0000); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word cs:[0x5DC] */
    push16(cpu, mem_read16(cpu, SEG_0000, 0x5D4)); /* push word cs:[0x5D4] */
    push16(cpu, mem_read16(cpu, SEG_0000, 0x5D2)); /* push word cs:[0x5D2] */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08671(cpu);                           /* call 0862:0051 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, SEG_0000, 0x5D6, (uint16_t)(0x0)); /* mov word cs:[0x5D6], 0x0 */
L_fn_00690_000029:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_006BA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_006BA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(0x710);             /* mov ax, 0x710 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_006DB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_006DB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_006DB_000023;  /* jne 0x0023 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->ah = (uint8_t)(0x3C);               /* mov ah, 0x3C */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_006DB_00006D;   /* jb 0x006D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    if (cc_ae(cpu)) goto L_fn_006DB_00002E;  /* jae 0x002E */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_006DB_000023:;
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->ah = (uint8_t)(0x3D);               /* mov ah, 0x3D */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_006DB_00006D;   /* jb 0x006D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_006DB_00002E:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_006DB_00006D;   /* jb 0x006D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ss:[bp+0xA] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_006DB_000052;  /* jne 0x0052 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->cx = (uint16_t)(cpu->ds);           /* mov cx, ds */
    if (cpu->cx == 0) goto L_fn_006DB_000057; /* jcxz 0x0057 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_006DB_000052:;
    mem_write16(cpu, cpu->ds, cpu->di, (uint16_t)(cpu->ax)); /* mov word ds:[di], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
L_fn_006DB_000057:;
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_006DB_00006D;   /* jb 0x006D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_006DB_00006D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0074F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0074F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_0074F_000014;   /* jb 0x0014 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0074F_000014:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00767(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00767");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00779(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00779");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00779_000019;   /* jb 0x0019 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00779_000019:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00798(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00798");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
L_fn_00798_00000C:;
    cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0x0); /* cmp word ss:[bp+0xC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_00798_000023;  /* jne 0x0023 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp cx, word ss:[bp+0xA] */
    if (cc_be(cpu)) goto L_fn_00798_000023;  /* jbe 0x0023 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
L_fn_00798_000023:;
    cpu->ah = (uint8_t)(0x3F);               /* mov ah, 0x3F */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00798_000063;   /* jb 0x0063 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, cpu->cx, cpu->ax);      /* cmp cx, ax */
    if (cc_ne(cpu)) goto L_fn_00798_000063;  /* jne 0x0063 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), cpu->cx))); /* sub word ss:[bp+0xA], cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0x0, 16))); /* sbb word ss:[bp+0xC], 0x0 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x0); /* cmp word ss:[bp+0xA], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00798_00000C;  /* jne 0x000C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0x0); /* cmp word ss:[bp+0xC], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00798_00000C;  /* jne 0x000C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00798_000063:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00802(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00802");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
L_fn_00802_00000C:;
    cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0x0); /* cmp word ss:[bp+0xC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_00802_000023;  /* jne 0x0023 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp cx, word ss:[bp+0xA] */
    if (cc_be(cpu)) goto L_fn_00802_000023;  /* jbe 0x0023 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
L_fn_00802_000023:;
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00802_000063;   /* jb 0x0063 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp16(cpu, cpu->cx, cpu->ax);      /* cmp cx, ax */
    if (cc_ne(cpu)) goto L_fn_00802_000063;  /* jne 0x0063 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), cpu->cx))); /* sub word ss:[bp+0xA], cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0x0, 16))); /* sbb word ss:[bp+0xC], 0x0 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x0); /* cmp word ss:[bp+0xA], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00802_00000C;  /* jne 0x000C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)), 0x0); /* cmp word ss:[bp+0xC], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00802_00000C;  /* jne 0x000C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00802_000063:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0086C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0086C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->si = (uint16_t)(cpu->ds);           /* mov si, ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->ah = (uint8_t)(0x3D);               /* mov ah, 0x3D */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_0086C_00008E;   /* jb 0x008E */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_0086C_00008A;   /* jb 0x008A */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ss:[bp+0xA] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_0086C_000036;   /* je 0x0036 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    mem_write16(cpu, cpu->ds, cpu->di, (uint16_t)(cpu->ax)); /* mov word ds:[di], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
L_fn_0086C_000036:;
    cpu->ds = (uint16_t)(cpu->si);           /* mov ds, si */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0862D(cpu);                           /* call 0862:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0086C_000054;  /* jne 0x0054 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_0086C_00008A;   /* je 0x008A */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_0086C_000054:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(cpu->si);           /* mov ds, si */
    cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
L_fn_0086C_000069:;
    cpu->ah = (uint8_t)(0x3F);               /* mov ah, 0x3F */
    dos_int21(cpu);                          /* int 0x21 */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    if (cc_ne(cpu)) goto L_fn_0086C_00007D;  /* jne 0x007D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x800)); /* add ax, 0x800 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    RECOMP_TICK(cpu);
    goto L_fn_0086C_000069;                  /* jmp 0x0069 */
L_fn_0086C_00007D:;
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0086C_00008A:;
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
L_fn_0086C_00008E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00903(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00903");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->si = (uint16_t)(cpu->ds);           /* mov si, ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->ah = (uint8_t)(0x3D);               /* mov ah, 0x3D */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_ae(cpu)) goto L_fn_00903_000016;  /* jae 0x0016 */
    goto L_fn_00903_0000B0;                  /* jmp 0x00B0 */
L_fn_00903_000016:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_ae(cpu)) goto L_fn_00903_000027;  /* jae 0x0027 */
    goto L_fn_00903_0000AC;                  /* jmp 0x00AC */
L_fn_00903_000027:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ss:[bp+0xA] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_00903_000036;   /* je 0x0036 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    mem_write16(cpu, cpu->ds, cpu->di, (uint16_t)(cpu->ax)); /* mov word ds:[di], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word ds:[di+0x2], dx */
L_fn_00903_000036:;
    cpu->ds = (uint16_t)(cpu->si);           /* mov ds, si */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0862D(cpu);                           /* call 0862:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_00903_00005A;  /* jne 0x005A */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_00903_0000AC;   /* je 0x00AC */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_00903_00005A:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->ah = (uint8_t)(0x42);               /* mov ah, 0x42 */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(cpu->si);           /* mov ds, si */
    cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xF)); /* add dx, 0xF */
    { uint16_t _r = cpu->dx & 0xFFF0; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xFFF0 */
L_fn_00903_000075:;
    cpu->ah = (uint8_t)(0x3F);               /* mov ah, 0x3F */
    dos_int21(cpu);                          /* int 0x21 */
    flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
    if (cc_ne(cpu)) goto L_fn_00903_000089;  /* jne 0x0089 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x800)); /* add ax, 0x800 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    RECOMP_TICK(cpu);
    goto L_fn_00903_000075;                  /* jmp 0x0075 */
L_fn_00903_000089:;
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF)); /* add ax, 0xF */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->ds = _s; } /* lds bx, word ss:[bp+0xE] */
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ds:[bx], ax */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00903_0000AC:;
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
L_fn_00903_0000B0:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    bios_int16(cpu);                         /* int 0x16 */
    if (cc_ne(cpu)) goto L_fn_00903_0000C5;  /* jne 0x00C5 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00903_0000C5:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ah = (uint8_t)(0x7);                /* mov ah, 0x7 */
    dos_int21(cpu);                          /* int 0x21 */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_00903_0000DF;  /* jne 0x00DF */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ah = (uint8_t)(0x7);                /* mov ah, 0x7 */
    dos_int21(cpu);                          /* int 0x21 */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x100)); /* add ax, 0x100 */
L_fn_00903_0000DF:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_009E3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_009E3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
L_fn_009E3_00000D:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_009E3_00000D;  /* jne 0x000D */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_009FC(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_009FC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
L_fn_009FC_000015:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_009FC_000015;  /* jne 0x0015 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00A1D(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00A1D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { int16_t _v = (int16_t)cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->dx = (uint16_t)((uint16_t)_r); } } /* sar dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_00A1D_00002C;  /* jne 0x002C */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_ae(cpu)) goto L_fn_00A1D_00002E;  /* jae 0x002E */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_00A1D_00002C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_00A1D_00002E:;
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00A51(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00A51");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    cpu->ah = (uint8_t)(0x49);               /* mov ah, 0x49 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_ae(cpu)) goto L_fn_00A51_000015;  /* jae 0x0015 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
L_fn_00A51_000015:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00A69(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00A69");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->bl = (uint8_t)(0xF);                /* mov bl, 0xF */
L_fn_00A69_00000A:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_00A69_000025;   /* je 0x0025 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp8(cpu, cpu->al, 0xA);           /* cmp al, 0xA */
    if (cc_ne(cpu)) goto L_fn_00A69_00001F;  /* jne 0x001F */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ah = (uint8_t)(0xE);                /* mov ah, 0xE */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->al = (uint8_t)(0xD);                /* mov al, 0xD */
L_fn_00A69_00001F:;
    cpu->ah = (uint8_t)(0xE);                /* mov ah, 0xE */
    bios_int10(cpu);                         /* int 0x10 */
    RECOMP_TICK(cpu);
    goto L_fn_00A69_00000A;                  /* jmp 0x000A */
L_fn_00A69_000025:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x20)); /* mov ax, word ds:[0x20] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x22)); /* mov dx, word ds:[0x22] */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00AA0(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00AA0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0x20, (uint16_t)(cpu->ax)); /* mov word ds:[0x20], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ds, 0x22, (uint16_t)(cpu->ax)); /* mov word ds:[0x22], ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->al = (uint8_t)(0x36);               /* mov al, 0x36 */
    port_out8(cpu, 0x43, cpu->al);           /* out 0x43, al */
    goto L_fn_00AA0_00001E;                  /* jmp 0x001E */
L_fn_00AA0_00001E:;
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    port_out8(cpu, 0x40, cpu->al);           /* out 0x40, al */
    goto L_fn_00AA0_000024;                  /* jmp 0x0024 */
L_fn_00AA0_000024:;
    cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
    port_out8(cpu, 0x40, cpu->al);           /* out 0x40, al */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00ACE(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00ACE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    cpu->ah = (uint8_t)(0x41);               /* mov ah, 0x41 */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_ae(cpu)) goto L_fn_00ACE_000014;  /* jae 0x0014 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_00ACE_000017;                  /* jmp 0x0017 */
L_fn_00ACE_000014:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_00ACE_000017:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00AEA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00AEA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00B04(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00B04");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
L_fn_00B04_00001C:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x61);          /* cmp al, 0x61 */
    if (cc_l(cpu)) goto L_fn_00B04_00002D;   /* jl 0x002D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    flags_cmp8(cpu, cpu->al, 0x7A);          /* cmp al, 0x7A */
    if (cc_g(cpu)) goto L_fn_00B04_00002D;   /* jg 0x002D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x20)); /* sub al, 0x20 */
L_fn_00B04_00002D:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_00B04_00001C; /* loop 0x001C */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00B3C(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00B3C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x1))); /* mov al, byte ds:[si+-0x1] */
    cpu->bl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di - 0x1))); /* mov bl, byte es:[di+-0x1] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bx)); /* sub ax, bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00B6A(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00B6A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ss:[bp+0x6] */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->ah = (uint8_t)(0x3D);               /* mov ah, 0x3D */
    dos_int21(cpu);                          /* int 0x21 */
    if (cc_b(cpu)) goto L_fn_00B6A_000020;   /* jb 0x0020 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_00B6A_00001B:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_00B6A_000020:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    RECOMP_TICK(cpu);
    goto L_fn_00B6A_00001B;                  /* jmp 0x001B */
}

void fn_00B8E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00B8E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x0); /* cmp word ss:[bp+0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_00B8E_00002C;  /* jne 0x002C */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_00B8E_00001B;  /* jne 0x001B */
    goto L_fn_00B8E_0000B9;                  /* jmp 0x00B9 */
L_fn_00B8E_00001B:;
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(flags_sub16(cpu, 0, cpu->cx)); /* neg cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->cx)); /* mov word ss:[bp+0xA], cx */
L_fn_00B8E_00002C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ns(cpu)) goto L_fn_00B8E_000036;  /* jns 0x0036 */
    goto L_fn_00B8E_0000B9;                  /* jmp 0x00B9 */
L_fn_00B8E_000036:;
    flags_cmp16(cpu, cpu->ax, 0x19);         /* cmp ax, 0x19 */
    if (cc_g(cpu)) goto L_fn_00B8E_0000B9;   /* jg 0x00B9 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x4F);         /* cmp ax, 0x4F */
    if (cc_g(cpu)) goto L_fn_00B8E_0000B9;   /* jg 0x00B9 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ns(cpu)) goto L_fn_00B8E_00006D;  /* jns 0x006D */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_00B8E_00005B;   /* je 0x005B */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
L_fn_00B8E_00005B:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), cpu->ax))); /* sub word ss:[bp+0xA], ax */
    if (cc_s(cpu)) goto L_fn_00B8E_0000B9;   /* js 0x00B9 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    if (cc_e(cpu)) goto L_fn_00B8E_0000B9;   /* je 0x00B9 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+0x6], 0x0 */
L_fn_00B8E_00006D:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, 0x4F);         /* cmp ax, 0x4F */
    if (cc_le(cpu)) goto L_fn_00B8E_000084;  /* jle 0x0084 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x4F)); /* sub ax, 0x4F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), cpu->ax))); /* sub word ss:[bp+0xA], ax */
    if (cc_s(cpu)) goto L_fn_00B8E_0000B9;   /* js 0x00B9 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_00B8E_000084:;
    cpu->ax = (uint16_t)(0xB800);            /* mov ax, 0xB800 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    { uint32_t _r = (uint32_t)cpu->ax * mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul word ss:[bp+0x8] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_00B8E_0000B5;   /* je 0x00B5 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_00B8E_0000A7:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_e(cpu)) goto L_fn_00B8E_0000B5;   /* je 0x00B5 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_00B8E_0000A7; /* loop 0x00A7 */
    goto L_fn_00B8E_0000B9;                  /* jmp 0x00B9 */
    /* nop */                                /* nop */
L_fn_00B8E_0000B5:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
L_fn_00B8E_0000B9:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00C4F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00C4F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(0xA0);              /* mov ax, 0xA0 */
    { uint32_t _r = (uint32_t)cpu->ax * mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul word ss:[bp+0x8] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(0xB800);            /* mov ax, 0xB800 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_00C4F_000023:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_00C4F_000023; /* loop 0x0023 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00C7E(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00C7E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->dh = (uint8_t)(cpu->al);            /* mov dh, al */
    cpu->ah = (uint8_t)(0x2);                /* mov ah, 0x2 */
    cpu->bh = (uint8_t)(0x0);                /* mov bh, 0x0 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00C93(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00C93");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00CAB(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00CAB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->ah = (uint8_t)(0x19);               /* mov ah, 0x19 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x41)); /* add al, 0x41 */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->al = (uint8_t)(0x3A);               /* mov al, 0x3A */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->al = (uint8_t)(0x5C);               /* mov al, 0x5C */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { uint8_t _r = cpu->dl ^ cpu->dl; flags_logic8(cpu, _r); cpu->dl = (uint8_t)(_r); } /* xor dl, dl */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->ah = (uint8_t)(0x47);               /* mov ah, 0x47 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_00CE3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00CE3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->ax = (uint16_t)(SEG_0000);          /* mov ax, cs */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x10)); /* sub ax, 0x10 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2C)); /* mov es, word ds:[0x2C] */
    cpu->ds = (uint16_t)(mem_read16(cpu, cpu->ds, 0x2C)); /* mov ds, word ds:[0x2C] */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    cpu->ax = (uint16_t)(0x100);             /* mov ax, 0x100 */
L_fn_00CE3_00001F:;
    flags_cmp16(cpu, cpu->di, 0x400);        /* cmp di, 0x400 */
    if (cc_ge(cpu)) goto L_fn_00CE3_000061;  /* jge 0x0061 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00CE3_00001F;  /* jne 0x001F */
    { uint8_t _t = cpu->ah; cpu->ah = (uint8_t)(cpu->al); cpu->al = (uint8_t)(_t); } /* xchg ah, al */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
    { uint8_t _t = cpu->ah; cpu->ah = (uint8_t)(cpu->al); cpu->al = (uint8_t)(_t); } /* xchg ah, al */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_00CE3_00001F;  /* jne 0x001F */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
    if (cc_ne(cpu)) goto L_fn_00CE3_000061;  /* jne 0x0061 */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->ax = (uint16_t)(SEG_0000);          /* mov ax, cs */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(0x43);              /* mov cx, 0x43 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->flags |= FLAG_DF;                   /* std */
    cpu->al = (uint8_t)(0x5C);               /* mov al, 0x5C */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->flags &= ~FLAG_DF;                  /* cld */
    if (cc_e(cpu)) goto L_fn_00CE3_00006F;   /* je 0x006F */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    /* nop */                                /* nop */
L_fn_00CE3_000061:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ss:[bp+0x6] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_00CAB(cpu);                           /* call 0xFFC8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_00CE3_000076;                  /* jmp 0x0076 */
L_fn_00CE3_00006F:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
L_fn_00CE3_000076:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

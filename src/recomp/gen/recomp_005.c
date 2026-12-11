#include "recomp_all.h"

void fn_079CB(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_079CB");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_079CB_00000D;   /* ja 0x000D */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_079CB_00000D:;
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
    if (cc_g(cpu)) goto L_fn_079CB_00004E;   /* jg 0x004E */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->cx)); /* mov word ds:[0x7BBA], cx */
    mem_write16(cpu, cpu->ds, 0x9AB9, (uint16_t)(0x1)); /* mov word ds:[0x9AB9], 0x1 */
    goto L_fn_079CB_00005E;                  /* jmp 0x005E */
L_fn_079CB_00004E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di); /* cmp word ds:[0x7BBA], di */
    if (cc_l(cpu)) goto L_fn_079CB_00005E;   /* jl 0x005E */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->di)); /* mov word ds:[0x7BBA], di */
    mem_write16(cpu, cpu->ds, 0x9AB9, (uint16_t)(0x1)); /* mov word ds:[0x9AB9], 0x1 */
L_fn_079CB_00005E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC), cpu->bx); /* cmp word ds:[0x7BBC], bx */
    if (cc_g(cpu)) goto L_fn_079CB_00006B;   /* jg 0x006B */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->bx)); /* mov word ds:[0x7BBC], bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_079CB_00006B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC), cpu->si); /* cmp word ds:[0x7BBC], si */
    if (cc_l(cpu)) goto L_fn_079CB_000075;   /* jl 0x0075 */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->si)); /* mov word ds:[0x7BBC], si */
L_fn_079CB_000075:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07A43(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07A43");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07A43_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07A43_00000B:;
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
}

void fn_07A6D(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07A6D");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07A6D_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07A6D_00000B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x9AB1, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB1], ax */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x9C, (uint16_t)(cpu->ax)); /* mov word ds:[0x9C], ax */
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(cpu->ax)); /* mov word ds:[0x9ABB], ax */
    mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(0xFFFF)); /* mov word ds:[0x9ABD], 0xFFFF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07A8F(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_07A8F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07A8F_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07A8F_000012:;
    flags_cmp16(cpu, cpu->si, 0x35);         /* cmp si, 0x35 */
    if (cc_g(cpu)) goto L_fn_07A8F_00001B;   /* jg 0x001B */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_07A8F_000020;  /* jne 0x0020 */
L_fn_07A8F_00001B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07A8F_000020:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_07A8F_00002F;   /* je 0x002F */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x107))); /* mov al, byte ds:[si+0x107] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_07A8F_00002F:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0xD2))); /* mov al, byte ds:[si+0xD2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* add byte ds:[di+-0x75], dl */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(cpu->ax)); /* mov word ds:[0x146], ax */
    mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->ax)); /* mov word ds:[0x144], ax */
    cpu->ah = (uint8_t)(0x35);               /* mov ah, 0x35 */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x140, (uint16_t)(cpu->bx)); /* mov word ds:[0x140], bx */
    mem_write16(cpu, cpu->ds, 0x142, (uint16_t)(cpu->es)); /* mov word ds:[0x142], es */
    push16(cpu, SEG_0693);                   /* push cs */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(0x3E);              /* mov dx, 0x3E */
    cpu->ah = (uint8_t)(0x25);               /* mov ah, 0x25 */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->al = (uint8_t)(port_in8(cpu, 0x60)); /* in al, 0x60 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint8_t _r = cpu->bh ^ cpu->bh; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* xor bh, bh */
    flags_logic8(cpu, cpu->bl & 0x80);       /* test bl, 0x80 */
    if (cc_e(cpu)) goto L_fn_07A8F_000092;   /* je 0x0092 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint8_t _r = cpu->bl & 0x7F; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0x7F */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158), (uint8_t)(0x0)); /* mov byte ds:[bx+0x158], 0x0 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    goto L_fn_07A8F_00009E;                  /* jmp 0x009E */
    /* nop */                                /* nop */
L_fn_07A8F_000092:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158)), 0x0); /* cmp byte ds:[bx+0x158], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07A8F_0000B4;  /* jne 0x00B4 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158), (uint8_t)(0x1)); /* mov byte ds:[bx+0x158], 0x1 */
L_fn_07A8F_00009E:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x144)); /* mov si, word ds:[0x144] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x148), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x148], bl */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x146)); /* cmp si, word ds:[0x146] */
    if (cc_e(cpu)) goto L_fn_07A8F_0000B4;   /* je 0x00B4 */
    mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->si)); /* mov word ds:[0x144], si */
L_fn_07A8F_0000B4:;
    flags_cmp8(cpu, cpu->bl, 0xC6);          /* cmp bl, 0xC6 */
    if (cc_ne(cpu)) goto L_fn_07A8F_0000BB;  /* jne 0x00BB */
    cpu->bl = (uint8_t)(0x1D);               /* mov bl, 0x1D */
L_fn_07A8F_0000BB:;
    { uint8_t _r = cpu->bl & 0x7F; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0x7F */
    flags_cmp8(cpu, cpu->bl, 0x45);          /* cmp bl, 0x45 */
    if (cc_e(cpu)) goto L_fn_07A8F_0000D2;   /* je 0x00D2 */
    flags_cmp8(cpu, cpu->bl, 0x1F);          /* cmp bl, 0x1F */
    if (cc_e(cpu)) goto L_fn_07A8F_0000D2;   /* je 0x00D2 */
    flags_cmp8(cpu, cpu->bl, 0x2E);          /* cmp bl, 0x2E */
    if (cc_e(cpu)) goto L_fn_07A8F_0000D2;   /* je 0x00D2 */
    flags_cmp8(cpu, cpu->bl, 0x46);          /* cmp bl, 0x46 */
    if (cc_ne(cpu)) goto L_fn_07A8F_0000E3;  /* jne 0x00E3 */
L_fn_07A8F_0000D2:;
    cpu->bx = (uint16_t)(0x1D);              /* mov bx, 0x1D */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158)), 0x0); /* cmp byte ds:[bx+0x158], 0x0 */
    if (cc_e(cpu)) goto L_fn_07A8F_0000E3;   /* je 0x00E3 */
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    port_out8(cpu, 0x20, cpu->al);           /* out 0x20, al */
    goto L_fn_07A8F_0000E8;                  /* jmp 0x00E8 */
    /* nop */                                /* nop */
L_fn_07A8F_0000E3:;
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    { uint16_t _o=0x140; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x140] */
L_fn_07A8F_0000E8:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->flags |= FLAG_IF;                   /* sti */
    /* iret - return from interrupt */       /* iret */
    return;
}

void fn_07AC8(CPU *cpu)
{
    cpu->cs = SEG_07AC;
    RECOMP_ENTER("fn_07AC8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(cpu->ax)); /* mov word ds:[0x146], ax */
    mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->ax)); /* mov word ds:[0x144], ax */
    cpu->ah = (uint8_t)(0x35);               /* mov ah, 0x35 */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x140, (uint16_t)(cpu->bx)); /* mov word ds:[0x140], bx */
    mem_write16(cpu, cpu->ds, 0x142, (uint16_t)(cpu->es)); /* mov word ds:[0x142], es */
    push16(cpu, SEG_07AC);                   /* push cs */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(0x3E);              /* mov dx, 0x3E */
    cpu->ah = (uint8_t)(0x25);               /* mov ah, 0x25 */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->al = (uint8_t)(port_in8(cpu, 0x60)); /* in al, 0x60 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint8_t _r = cpu->bh ^ cpu->bh; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* xor bh, bh */
    flags_logic8(cpu, cpu->bl & 0x80);       /* test bl, 0x80 */
    if (cc_e(cpu)) goto L_fn_07AC8_000059;   /* je 0x0059 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint8_t _r = cpu->bl & 0x7F; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0x7F */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158), (uint8_t)(0x0)); /* mov byte ds:[bx+0x158], 0x0 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    goto L_fn_07AC8_000065;                  /* jmp 0x0065 */
    /* nop */                                /* nop */
L_fn_07AC8_000059:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158)), 0x0); /* cmp byte ds:[bx+0x158], 0x0 */
    if (cc_ne(cpu)) goto L_fn_07AC8_00007B;  /* jne 0x007B */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158), (uint8_t)(0x1)); /* mov byte ds:[bx+0x158], 0x1 */
L_fn_07AC8_000065:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x144)); /* mov si, word ds:[0x144] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x148), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x148], bl */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x146)); /* cmp si, word ds:[0x146] */
    if (cc_e(cpu)) goto L_fn_07AC8_00007B;   /* je 0x007B */
    mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->si)); /* mov word ds:[0x144], si */
L_fn_07AC8_00007B:;
    flags_cmp8(cpu, cpu->bl, 0xC6);          /* cmp bl, 0xC6 */
    if (cc_ne(cpu)) goto L_fn_07AC8_000082;  /* jne 0x0082 */
    cpu->bl = (uint8_t)(0x1D);               /* mov bl, 0x1D */
L_fn_07AC8_000082:;
    { uint8_t _r = cpu->bl & 0x7F; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0x7F */
    flags_cmp8(cpu, cpu->bl, 0x45);          /* cmp bl, 0x45 */
    if (cc_e(cpu)) goto L_fn_07AC8_000099;   /* je 0x0099 */
    flags_cmp8(cpu, cpu->bl, 0x1F);          /* cmp bl, 0x1F */
    if (cc_e(cpu)) goto L_fn_07AC8_000099;   /* je 0x0099 */
    flags_cmp8(cpu, cpu->bl, 0x2E);          /* cmp bl, 0x2E */
    if (cc_e(cpu)) goto L_fn_07AC8_000099;   /* je 0x0099 */
    flags_cmp8(cpu, cpu->bl, 0x46);          /* cmp bl, 0x46 */
    if (cc_ne(cpu)) goto L_fn_07AC8_0000AA;  /* jne 0x00AA */
L_fn_07AC8_000099:;
    cpu->bx = (uint16_t)(0x1D);              /* mov bx, 0x1D */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158)), 0x0); /* cmp byte ds:[bx+0x158], 0x0 */
    if (cc_e(cpu)) goto L_fn_07AC8_0000AA;   /* je 0x00AA */
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    port_out8(cpu, 0x20, cpu->al);           /* out 0x20, al */
    goto L_fn_07AC8_0000AF;                  /* jmp 0x00AF */
    /* nop */                                /* nop */
L_fn_07AC8_0000AA:;
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    { uint16_t _o=0x140; uint16_t _s=cpu->ds; push16(cpu,SEG_07AC); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x140] */
L_fn_07AC8_0000AF:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->flags |= FLAG_IF;                   /* sti */
    /* iret - return from interrupt */       /* iret */
    return;
}

void fn_07B7F(CPU *cpu)
{
    cpu->cs = SEG_07AC;
    RECOMP_ENTER("fn_07B7F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x140)); /* mov dx, word ds:[0x140] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x142)); /* mov ax, word ds:[0x142] */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ah = (uint8_t)(0x25);               /* mov ah, 0x25 */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07BA2(CPU *cpu)
{
    cpu->cs = SEG_07AC;
    RECOMP_ENTER("fn_07BA2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
L_fn_07BA2_00000E:;
    cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
    bios_int16(cpu);                         /* int 0x16 */
    if (cc_e(cpu)) goto L_fn_07BA2_00001A;   /* je 0x001A */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    bios_int16(cpu);                         /* int 0x16 */
    RECOMP_TICK(cpu);
    goto L_fn_07BA2_00000E;                  /* jmp 0x000E */
L_fn_07BA2_00001A:;
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x146)); /* mov bx, word ds:[0x146] */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x144)); /* cmp bx, word ds:[0x144] */
    if (cc_ne(cpu)) goto L_fn_07BA2_00002F;  /* jne 0x002F */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    goto L_fn_07BA2_000065;                  /* jmp 0x0065 */
    /* nop */                                /* nop */
L_fn_07BA2_00002F:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x148))); /* mov al, byte ds:[bx+0x148] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x146), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x146] */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x146) & 0xF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(_r)); } /* and word ds:[0x146], 0xF */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint8_t _r = cpu->al & 0x7F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x7F */
    { uint8_t _r = cpu->ah & 0x80; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* and ah, 0x80 */
    flags_cmp8(cpu, cpu->al, 0x29);          /* cmp al, 0x29 */
    if (cc_ne(cpu)) goto L_fn_07BA2_00004D;  /* jne 0x004D */
    cpu->al = (uint8_t)(0x48);               /* mov al, 0x48 */
    goto L_fn_07BA2_000065;                  /* jmp 0x0065 */
    /* nop */                                /* nop */
L_fn_07BA2_00004D:;
    flags_cmp8(cpu, cpu->al, 0x2B);          /* cmp al, 0x2B */
    if (cc_ne(cpu)) goto L_fn_07BA2_000056;  /* jne 0x0056 */
    cpu->al = (uint8_t)(0x4B);               /* mov al, 0x4B */
    goto L_fn_07BA2_000065;                  /* jmp 0x0065 */
    /* nop */                                /* nop */
L_fn_07BA2_000056:;
    flags_cmp8(cpu, cpu->al, 0x4E);          /* cmp al, 0x4E */
    if (cc_ne(cpu)) goto L_fn_07BA2_00005F;  /* jne 0x005F */
    cpu->al = (uint8_t)(0x4D);               /* mov al, 0x4D */
    goto L_fn_07BA2_000065;                  /* jmp 0x0065 */
    /* nop */                                /* nop */
L_fn_07BA2_00005F:;
    flags_cmp8(cpu, cpu->al, 0x4A);          /* cmp al, 0x4A */
    if (cc_ne(cpu)) goto L_fn_07BA2_000065;  /* jne 0x0065 */
    cpu->al = (uint8_t)(0x50);               /* mov al, 0x50 */
L_fn_07BA2_000065:;
    { uint8_t _r = cpu->al | cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, ah */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07C11(CPU *cpu)
{
    cpu->cs = SEG_07AC;
    RECOMP_ENTER("fn_07C11");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x158))); /* mov al, byte ds:[bx+0x158] */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->ax)); /* mov word ds:[0x144], ax */
    mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(cpu->ax)); /* mov word ds:[0x146], ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* add byte ds:[di+-0x75], dl */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ah, byte ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->cx = (uint16_t)(0x0);               /* mov cx, 0x0 */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
L_fn_07C11_000040:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, ah */
    if (cc_e(cpu)) goto L_fn_07C11_000053;   /* je 0x0053 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_07C11_000040; /* loop 0x0040 */
L_fn_07C11_000053:;
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07C26(CPU *cpu)
{
    cpu->cs = SEG_07AC;
    RECOMP_ENTER("fn_07C26");
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->ax)); /* mov word ds:[0x144], ax */
    mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(cpu->ax)); /* mov word ds:[0x146], ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07C38(CPU *cpu)
{
    cpu->cs = SEG_07C3;
    RECOMP_ENTER("fn_07C38");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ah, byte ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0x201);             /* mov dx, 0x201 */
    cpu->cx = (uint16_t)(0x0);               /* mov cx, 0x0 */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
L_fn_07C38_000019:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1)); /* add bx, 0x1 */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & cpu->ah; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, ah */
    if (cc_e(cpu)) goto L_fn_07C38_00002C;   /* je 0x002C */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_07C38_000019; /* loop 0x0019 */
L_fn_07C38_00002C:;
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07C6F(CPU *cpu)
{
    cpu->cs = SEG_07C3;
    RECOMP_ENTER("fn_07C6F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->bp ^ cpu->bp; flags_logic16(cpu, _r); cpu->bp = (uint16_t)(_r); } /* xor bp, bp */
    cpu->si = (uint16_t)(0x46C);             /* mov si, 0x46C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov bx, word ds:[si] */
L_fn_07C6F_00001B:;
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, cpu->si)); /* cmp bx, word ds:[si] */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_07C6F_00001B;   /* je 0x001B */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov bx, word ds:[si] */
L_fn_07C6F_000021:;
    cpu->cx = (uint16_t)(0x14);              /* mov cx, 0x14 */
L_fn_07C6F_000024:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1)); /* add ax, 0x1 */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_07C6F_000024; /* loop 0x0024 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x1)); /* add di, 0x1 */
    cpu->bp = (uint16_t)(flags_adc(cpu, cpu->bp, 0x0, 16)); /* adc bp, 0x0 */
    flags_cmp16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, cpu->si)); /* cmp bx, word ds:[si] */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_07C6F_000021;   /* je 0x0021 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(cpu->bp);           /* mov dx, bp */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07CAC(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07CAC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(0x3508);            /* mov ax, 0x3508 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0x25E, (uint16_t)(cpu->ax)); /* mov word ds:[0x25E], ax */
    mem_write16(cpu, cpu->ds, 0x25C, (uint16_t)(cpu->bx)); /* mov word ds:[0x25C], bx */
    cpu->dx = (uint16_t)(0x5C);              /* mov dx, 0x5C */
    cpu->ax = (uint16_t)(SEG_07CA);          /* mov ax, cs */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x2508);            /* mov ax, 0x2508 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07CDA(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07CDA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25C)); /* mov dx, word ds:[0x25C] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25E)); /* mov ax, word ds:[0x25E] */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(0x2508);            /* mov ax, 0x2508 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x260)); /* mov ax, word ds:[0x260] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9248)); /* add ax, 0x9248 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x260, (uint16_t)(cpu->ax)); /* mov word ds:[0x260], ax */
    cpu->sp += 2; return;                    /* ret */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07CDA_0000AB;   /* ja 0x00AB */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
    goto L_fn_07CDA_0000AB;                  /* jmp 0x00AB */
    goto L_fn_07CDA_0000AB;                  /* jmp 0x00AB */
L_fn_07CDA_00005F:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7BE0); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7BE0 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7BE0] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    if (cc_l(cpu)) goto L_fn_07CDA_00007D;   /* jl 0x007D */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    goto L_fn_07CDA_00008D;                  /* jmp 0x008D */
L_fn_07CDA_00007D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04BA0(cpu);                           /* call 0000:4BA0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_07CDA_00008D:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ge(cpu)) goto L_fn_07CDA_000095;  /* jge 0x0095 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
L_fn_07CDA_000095:;
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    cpu->cl = (uint8_t)(flags_sub8(cpu, cpu->cl, mem_read8(cpu, cpu->ds, 0x7BE8))); /* sub cl, byte ds:[0x7BE8] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x7BE9) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(_r)); } /* or word ds:[0x7BE9], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BE8)); /* mov al, byte ds:[0x7BE8] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x8)); /* add al, 0x8 */
    mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(cpu->al)); /* mov byte ds:[0x7BE8], al */
L_fn_07CDA_0000AB:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7BE8), 0x8); /* cmp byte ds:[0x7BE8], 0x8 */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_07CDA_00005F;  /* jbe 0x005F */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BE9)); /* mov di, word ds:[0x7BE9] */
    { uint16_t _v = mem_read16(cpu, cpu->ds, 0x7BE9); uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(_r)); } } /* shl word ds:[0x7BE9], 0x1 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x7BE8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x7BE8] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ge(cpu)) goto L_fn_07CDA_0000C7;  /* jge 0x00C7 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_07CDA_0000C9;                  /* jmp 0x00C9 */
L_fn_07CDA_0000C7:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_07CDA_0000C9:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07CDA_0000D7;   /* ja 0x00D7 */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07CDA_0000D7:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    goto L_fn_07CDA_0000FB;                  /* jmp 0x00FB */
L_fn_07CDA_0000DB:;
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(0x1)); /* mov word ds:[bx+-0x77D5], 0x1 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x273)); /* add ax, 0x273 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x7BEB], ax */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7A49), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x7A49], dx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
L_fn_07CDA_0000FB:;
    flags_cmp16(cpu, cpu->dx, 0x13A);        /* cmp dx, 0x13A */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_07CDA_0000DB;   /* jl 0x00DB */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->cx = (uint16_t)(0x13A);             /* mov cx, 0x13A */
    goto L_fn_07CDA_00013E;                  /* jmp 0x013E */
L_fn_07CDA_000108:;
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D3)))); /* add ax, word ds:[bx+-0x77D3] */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x77D5], ax */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x7BEB], dx */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2D), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x7F2D], ax */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2F), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x7F2F], ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
L_fn_07CDA_00013E:;
    flags_cmp16(cpu, cpu->cx, 0x272);        /* cmp cx, 0x272 */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_07CDA_000108;  /* jle 0x0108 */
    mem_write16(cpu, cpu->ds, 0x8D11, (uint16_t)(0xFFFF)); /* mov word ds:[0x8D11], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x85B5, (uint16_t)(0x0)); /* mov word ds:[0x85B5], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* INT 8, installed by fn_07CAC as 07CA:005C. The lifter folded it into
 * fn_07CDA because it has no Borland prologue, and that function returns at
 * its own retf, so the tick at DGROUP:0258 never advanced. */
void fn_07CFC(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07CFC");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x258, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x258), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x258] */
    if (cc_ne(cpu)) goto L_fn_07CFC_000011;  /* jne */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x25A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x25A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x25A] */
L_fn_07CFC_000011:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07D18(cpu);                           /* call fn_07D18 */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    { uint16_t _o=0x25C; uint16_t _s=cpu->ds; push16(cpu,SEG_07CA); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x25C] */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    /* iret - return from interrupt */       /* iret */
    return;
}

void fn_07D18(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07D18");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x260)); /* mov ax, word ds:[0x260] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9248)); /* add ax, 0x9248 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x260, (uint16_t)(cpu->ax)); /* mov word ds:[0x260], ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_07D28(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07D28");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07D28_00005D;   /* ja 0x005D */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
    goto L_fn_07D28_00005D;                  /* jmp 0x005D */
    goto L_fn_07D28_00005D;                  /* jmp 0x005D */
L_fn_07D28_000011:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7BE0); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7BE0 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7BE0] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    if (cc_l(cpu)) goto L_fn_07D28_00002F;   /* jl 0x002F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    goto L_fn_07D28_00003F;                  /* jmp 0x003F */
L_fn_07D28_00002F:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04BA0(cpu);                           /* call 0000:4BA0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_07D28_00003F:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ge(cpu)) goto L_fn_07D28_000047;  /* jge 0x0047 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
L_fn_07D28_000047:;
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    cpu->cl = (uint8_t)(flags_sub8(cpu, cpu->cl, mem_read8(cpu, cpu->ds, 0x7BE8))); /* sub cl, byte ds:[0x7BE8] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x7BE9) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(_r)); } /* or word ds:[0x7BE9], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BE8)); /* mov al, byte ds:[0x7BE8] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x8)); /* add al, 0x8 */
    mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(cpu->al)); /* mov byte ds:[0x7BE8], al */
L_fn_07D28_00005D:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7BE8), 0x8); /* cmp byte ds:[0x7BE8], 0x8 */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_07D28_000011;  /* jbe 0x0011 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BE9)); /* mov di, word ds:[0x7BE9] */
    { uint16_t _v = mem_read16(cpu, cpu->ds, 0x7BE9); uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(_r)); } } /* shl word ds:[0x7BE9], 0x1 */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x7BE8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x7BE8] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ge(cpu)) goto L_fn_07D28_000079;  /* jge 0x0079 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_07D28_00007B;                  /* jmp 0x007B */
L_fn_07D28_000079:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_07D28_00007B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07DA6(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07DA6");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07DA6_00000B;   /* ja 0x000B */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07DA6_00000B:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    goto L_fn_07DA6_00002F;                  /* jmp 0x002F */
L_fn_07DA6_00000F:;
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(0x1)); /* mov word ds:[bx+-0x77D5], 0x1 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x273)); /* add ax, 0x273 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x7BEB], ax */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7A49), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x7A49], dx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
L_fn_07DA6_00002F:;
    flags_cmp16(cpu, cpu->dx, 0x13A);        /* cmp dx, 0x13A */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_07DA6_00000F;   /* jl 0x000F */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->cx = (uint16_t)(0x13A);             /* mov cx, 0x13A */
    goto L_fn_07DA6_000072;                  /* jmp 0x0072 */
L_fn_07DA6_00003C:;
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D3)))); /* add ax, word ds:[bx+-0x77D3] */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x77D5], ax */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x7BEB], dx */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2D), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x7F2D], ax */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2F), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x7F2F], ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
L_fn_07DA6_000072:;
    flags_cmp16(cpu, cpu->cx, 0x272);        /* cmp cx, 0x272 */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_07DA6_00003C;  /* jle 0x003C */
    mem_write16(cpu, cpu->ds, 0x8D11, (uint16_t)(0xFFFF)); /* mov word ds:[0x8D11], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x85B5, (uint16_t)(0x0)); /* mov word ds:[0x85B5], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07E2B(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07E2B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07E2B_000013;   /* ja 0x0013 */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07E2B_000013:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_07E2B_000051;                  /* jmp 0x0051 */
L_fn_07E2B_00001C:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB)), 0x273); /* cmp word ds:[bx+0x7BEB], 0x273 */
    if (cc_l(cpu)) goto L_fn_07E2B_000050;   /* jl 0x0050 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x77D5], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB))); /* mov ax, word ds:[bx+0x7BEB] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x7BEB], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
L_fn_07E2B_000050:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_07E2B_000051:;
    flags_cmp16(cpu, cpu->di, 0x273);        /* cmp di, 0x273 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_07E2B_00001C;   /* jl 0x001C */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x13A)); /* mov word ss:[bp+-0x2], 0x13A */
    goto L_fn_07E2B_0000F4;                  /* jmp 0x00F4 */
L_fn_07E2B_000061:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5)))); /* add ax, word ds:[bx+-0x77D5] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x77D5], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_07E2B_00008B;                  /* jmp 0x008B */
L_fn_07E2B_00008A:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
L_fn_07E2B_00008B:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_07E2B_00008A;   /* ja 0x008A */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x882B)); /* add ax, 0x882B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x882D)); /* add ax, 0x882D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05071(cpu);                           /* call 0000:5071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x77D5], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7BEB)); /* add ax, 0x7BEB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7BED)); /* add ax, 0x7BED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05071(cpu);                           /* call 0000:5071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->di)); /* mov word ds:[bx+0x7BEB], di */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x2)); /* add di, 0x2 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
L_fn_07E2B_0000F4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x273); /* cmp word ss:[bp+-0x2], 0x273 */
    if (cc_ge(cpu)) goto L_fn_07E2B_0000FE;  /* jge 0x00FE */
    RECOMP_TICK(cpu);
    goto L_fn_07E2B_000061;                  /* jmp 0x0061 */
L_fn_07E2B_0000FE:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_07E2B_00012E;                  /* jmp 0x012E */
L_fn_07E2B_000102:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB))); /* mov ax, word ds:[bx+0x7BEB] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->ax, 0x273);        /* cmp ax, 0x273 */
    if (cc_l(cpu)) goto L_fn_07E2B_00011B;   /* jl 0x011B */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2F), (uint16_t)(cpu->di)); /* mov word ds:[bx+-0x7F2F], di */
    goto L_fn_07E2B_00012D;                  /* jmp 0x012D */
L_fn_07E2B_00011B:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2D), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x7F2D], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2F), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x7F2F], ax */
L_fn_07E2B_00012D:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_07E2B_00012E:;
    flags_cmp16(cpu, cpu->di, 0x273);        /* cmp di, 0x273 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_07E2B_000102;   /* jl 0x0102 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_07F65(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07F65");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_07F65_000016;   /* ja 0x0016 */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_07F65_000016:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x8D0F), 0x8000); /* cmp word ds:[0x8D0F], 0x8000 */
    if (cc_ne(cpu)) goto L_fn_07F65_000022;  /* jne 0x0022 */
    push16(cpu, SEG_07CA);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07E2B(cpu);                           /* call 0xFEC6 */
L_fn_07F65_000022:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7A49))); /* mov di, word ds:[bx+-0x7A49] */
L_fn_07F65_00002A:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x77D5] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_b(cpu)) goto L_fn_07F65_00004E;   /* jb 0x004E */
    goto L_fn_07F65_0000D8;                  /* jmp 0x00D8 */
L_fn_07F65_00004E:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_07F65_00004E;   /* jb 0x004E */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5))); /* mov ax, word ds:[bx+-0x77D5] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x77D5], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x77D5), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x77D5], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB))); /* mov ax, word ds:[bx+0x7BEB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2F), (uint16_t)(cpu->si)); /* mov word ds:[bx+-0x7F2F], si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x273); /* cmp word ss:[bp+-0x2], 0x273 */
    if (cc_ge(cpu)) goto L_fn_07F65_00009C;  /* jge 0x009C */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2D), (uint16_t)(cpu->si)); /* mov word ds:[bx+-0x7F2D], si */
L_fn_07F65_00009C:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB))); /* mov ax, word ds:[bx+0x7BEB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x7BEB], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2F), (uint16_t)(cpu->di)); /* mov word ds:[bx+-0x7F2F], di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x273); /* cmp word ss:[bp+-0x4], 0x273 */
    if (cc_ge(cpu)) goto L_fn_07F65_0000CB;  /* jge 0x00CB */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2D), (uint16_t)(cpu->di)); /* mov word ds:[bx+-0x7F2D], di */
L_fn_07F65_0000CB:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x7BEB], ax */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
L_fn_07F65_0000D8:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x7F2F))); /* mov ax, word ds:[bx+-0x7F2F] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_07F65_0000E9;   /* je 0x00E9 */
    RECOMP_TICK(cpu);
    goto L_fn_07F65_00002A;                  /* jmp 0x002A */
L_fn_07F65_0000E9:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08054(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_08054");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08054_000063;   /* ja 0x0063 */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
    goto L_fn_08054_000063;                  /* jmp 0x0063 */
    goto L_fn_08054_000063;                  /* jmp 0x0063 */
L_fn_08054_000017:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x7BE0); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x7BE0 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x7BE0] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
    if (cc_l(cpu)) goto L_fn_08054_000035;   /* jl 0x0035 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov si, word es:[bx+0xC] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0xC] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->si)); /* mov al, byte es:[si] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    goto L_fn_08054_000045;                  /* jmp 0x0045 */
L_fn_08054_000035:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04BA0(cpu);                           /* call 0000:4BA0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08054_000045:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ae(cpu)) goto L_fn_08054_00004D;  /* jae 0x004D */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
L_fn_08054_00004D:;
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    cpu->cl = (uint8_t)(flags_sub8(cpu, cpu->cl, mem_read8(cpu, cpu->ds, 0x7BE8))); /* sub cl, byte ds:[0x7BE8] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x7BE9) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(_r)); } /* or word ds:[0x7BE9], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BE8)); /* mov al, byte ds:[0x7BE8] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x8)); /* add al, 0x8 */
    mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(cpu->al)); /* mov byte ds:[0x7BE8], al */
L_fn_08054_000063:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7BE8), 0x8); /* cmp byte ds:[0x7BE8], 0x8 */
    RECOMP_TICK(cpu);
    if (cc_be(cpu)) goto L_fn_08054_000017;  /* jbe 0x0017 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BE9)); /* mov di, word ds:[0x7BE9] */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    { uint16_t _v = mem_read16(cpu, cpu->ds, 0x7BE9); uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(_r)); } } /* shl word ds:[0x7BE9], cl */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BE8)); /* mov al, byte ds:[0x7BE8] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xF8)); /* add al, 0xF8 */
    mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(cpu->al)); /* mov byte ds:[0x7BE8], al */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, cl */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x262))); /* mov al, byte ds:[di+0x262] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x362))); /* mov al, byte ds:[di+0x362] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x2))); /* sub word ss:[bp+-0x2], 0x2 */
    goto L_fn_08054_0000A6;                  /* jmp 0x00A6 */
L_fn_08054_00009A:;
    push16(cpu, SEG_07CA);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07D28(cpu);                           /* call 0xFCD4 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
L_fn_08054_0000A6:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x2] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_08054_00009A;  /* jne 0x009A */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0x3F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08116(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_08116");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x14)); /* sub sp, 0x14 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08116_000013;   /* ja 0x0013 */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08116_000013:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xF), (uint8_t)(0x0)); /* mov byte ss:[bp+-0xF], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7BE6, (uint16_t)(0x0)); /* mov word ds:[0x7BE6], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7BE4, (uint16_t)(0x0)); /* mov word ds:[0x7BE4], 0x0 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x468);             /* mov ax, 0x468 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x7BE2, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BE2], dx */
    mem_write16(cpu, cpu->ds, 0x7BE0, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BE0], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)), 0xFFFF); /* cmp word ss:[bp+0x12], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08116_000097;   /* je 0x0097 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19801(cpu);                           /* call 195E:0221 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19801(cpu);                           /* call 195E:0221 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_08116_000097:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7BE4);            /* mov ax, 0x7BE4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BE4), 0x0); /* cmp word ds:[0x7BE4], 0x0 */
    if (cc_ne(cpu)) goto L_fn_08116_000119;  /* jne 0x0119 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BE6)); /* mov ax, word ds:[0x7BE6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BE4)); /* mov dx, word ds:[0x7BE4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197E0(cpu);                           /* call 195E:0200 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov dx, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01886(cpu);                           /* call 0000:1886 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08116_000119:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_ne(cpu)) goto L_fn_08116_000154;  /* jne 0x0154 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x1388);            /* mov dx, 0x1388 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xC], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xF), (uint8_t)(0x1)); /* mov byte ss:[bp+-0xF], 0x1 */
L_fn_08116_000154:;
    mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(0x0)); /* mov word ds:[0x7BE9], 0x0 */
    mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(0x0)); /* mov byte ds:[0x7BE8], 0x0 */
    push16(cpu, SEG_07CA);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07DA6(cpu);                           /* call 0xFC90 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    goto L_fn_08116_000177;                  /* jmp 0x0177 */
L_fn_08116_00016A:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add bx, word ss:[bp+-0x2] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x20)); /* mov byte es:[bx], 0x20 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
L_fn_08116_000177:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xFC4); /* cmp word ss:[bp+-0x2], 0xFC4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_08116_00016A;   /* jl 0x016A */
    cpu->si = (uint16_t)(0xFC4);             /* mov si, 0xFC4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
    goto L_fn_08116_000260;                  /* jmp 0x0260 */
L_fn_08116_00018E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x80CF)); /* mov ax, word ds:[0x80CF] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    goto L_fn_08116_0001A9;                  /* jmp 0x01A9 */
L_fn_08116_000196:;
    push16(cpu, SEG_07CA);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07D28(cpu);                           /* call 0xFC12 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->ax))); /* add word ss:[bp+-0x6], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB))); /* mov ax, word ds:[bx+0x7BEB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
L_fn_08116_0001A9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x273); /* cmp word ss:[bp+-0x6], 0x273 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_08116_000196;   /* jl 0x0196 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x273))); /* sub word ss:[bp+-0x6], 0x273 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, SEG_07CA);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07F65(cpu);                           /* call 0xFE4F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x100); /* cmp word ss:[bp+-0x6], 0x100 */
    if (cc_ge(cpu)) goto L_fn_08116_0001F8;  /* jge 0x01F8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x1);               /* mov bx, 0x1 */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xE)); /* lea ax, word ss:[bp+0xE] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_017FE(cpu);                           /* call 0000:17FE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { uint16_t _r = cpu->si & 0xFFF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xFFF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x1))); /* add word ss:[bp+-0xA], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0, 16))); /* adc word ss:[bp+-0x8], 0x0 */
    goto L_fn_08116_000260;                  /* jmp 0x0260 */
L_fn_08116_0001F8:;
    push16(cpu, SEG_07CA);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08054(cpu);                           /* call 0xFF3E */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    { uint16_t _r = cpu->dx & 0xFFF; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xFFF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF03)); /* add ax, 0xFF03 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_08116_00025B;                  /* jmp 0x025B */
L_fn_08116_000215:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    { uint16_t _r = cpu->ax & 0xFFF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x1);               /* mov bx, 0x1 */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xE)); /* lea ax, word ss:[bp+0xE] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_017FE(cpu);                           /* call 0000:17FE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { uint16_t _r = cpu->si & 0xFFF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xFFF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x1))); /* add word ss:[bp+-0xA], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0, 16))); /* adc word ss:[bp+-0x8], 0x0 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_08116_00025B:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp di, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_08116_000215;   /* jl 0x0215 */
L_fn_08116_000260:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BE6)); /* cmp ax, word ds:[0x7BE6] */
    if (cc_ae(cpu)) goto L_fn_08116_00026F;  /* jae 0x026F */
    RECOMP_TICK(cpu);
    goto L_fn_08116_00018E;                  /* jmp 0x018E */
L_fn_08116_00026F:;
    if (cc_ne(cpu)) goto L_fn_08116_00027A;  /* jne 0x027A */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x7BE4)); /* cmp dx, word ds:[0x7BE4] */
    if (cc_ae(cpu)) goto L_fn_08116_00027A;  /* jae 0x027A */
    RECOMP_TICK(cpu);
    goto L_fn_08116_00018E;                  /* jmp 0x018E */
L_fn_08116_00027A:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE2)); /* push word ds:[0x7BE2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BE0)); /* push word ds:[0x7BE0] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xF)), 0x0); /* cmp byte ss:[bp+-0xF], 0x0 */
    if (cc_e(cpu)) goto L_fn_08116_00029E;   /* je 0x029E */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, SEG_07CA); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08116_00029E:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_083BA(CPU *cpu)
{
    cpu->cs = SEG_07D2;
    RECOMP_ENTER("fn_083BA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_083BA_000013;   /* ja 0x0013 */
    push16(cpu, SEG_07D2); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_083BA_000013:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x466)); /* mov al, byte ds:[0x466] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_083BA_00001F;   /* je 0x001F */
    goto L_fn_083BA_0000E0;                  /* jmp 0x00E0 */
L_fn_083BA_00001F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0x7BE2, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BE2], ax */
    mem_write16(cpu, cpu->ds, 0x7BE0, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BE0], dx */
    mem_write16(cpu, cpu->ds, 0x7BE6, (uint16_t)(0x0)); /* mov word ds:[0x7BE6], 0x0 */
    mem_write16(cpu, cpu->ds, 0x7BE4, (uint16_t)(0x0)); /* mov word ds:[0x7BE4], 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7BE4);            /* mov ax, 0x7BE4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07D2); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BE6)); /* mov ax, word ds:[0x7BE6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BE4)); /* mov dx, word ds:[0x7BE4] */
    mem_write16(cpu, cpu->ds, 0x7BDA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BDA], ax */
    mem_write16(cpu, cpu->ds, 0x7BD8, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BD8], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_ne(cpu)) goto L_fn_083BA_0000A4;  /* jne 0x00A4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BDA)); /* push word ds:[0x7BDA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BD8)); /* push word ds:[0x7BD8] */
    push16(cpu, SEG_07D2); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x7BDE, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BDE], dx */
    mem_write16(cpu, cpu->ds, 0x7BDC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BDC], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_07D2); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xC], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
    mem_write16(cpu, cpu->ds, 0x7BD6, (uint16_t)(cpu->dx)); /* mov word ds:[0x7BD6], dx */
    mem_write16(cpu, cpu->ds, 0x7BD4, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BD4], ax */
    mem_write8(cpu, cpu->ds, 0x467, (uint8_t)(0x1)); /* mov byte ds:[0x467], 0x1 */
    goto L_fn_083BA_0000A9;                  /* jmp 0x00A9 */
L_fn_083BA_0000A4:;
    mem_write8(cpu, cpu->ds, 0x467, (uint8_t)(0x0)); /* mov byte ds:[0x467], 0x0 */
L_fn_083BA_0000A9:;
    mem_write16(cpu, cpu->ds, 0x7BE9, (uint16_t)(0x0)); /* mov word ds:[0x7BE9], 0x0 */
    mem_write8(cpu, cpu->ds, 0x7BE8, (uint8_t)(0x0)); /* mov byte ds:[0x7BE8], 0x0 */
    push16(cpu, SEG_07D2);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07DA6(cpu);                           /* call 0xF9EC */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_083BA_0000C6;                  /* jmp 0x00C6 */
L_fn_083BA_0000BC:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x20)); /* mov byte es:[bx], 0x20 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_083BA_0000C6:;
    flags_cmp16(cpu, cpu->di, 0xFC4);        /* cmp di, 0xFC4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_083BA_0000BC;   /* jl 0x00BC */
    mem_write16(cpu, cpu->ds, 0x7BD2, (uint16_t)(0xFC4)); /* mov word ds:[0x7BD2], 0xFC4 */
    mem_write16(cpu, cpu->ds, 0x464, (uint16_t)(0x0)); /* mov word ds:[0x464], 0x0 */
    mem_write16(cpu, cpu->ds, 0x462, (uint16_t)(0x0)); /* mov word ds:[0x462], 0x0 */
    goto L_fn_083BA_000104;                  /* jmp 0x0104 */
L_fn_083BA_0000E0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
    if (cc_ne(cpu)) goto L_fn_083BA_0000F5;  /* jne 0x00F5 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BD6)); /* mov ax, word ds:[0x7BD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BD4)); /* mov dx, word ds:[0x7BD4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xA], dx */
L_fn_083BA_0000F5:;
    cpu->ax = (uint16_t)(0xEA60);            /* mov ax, 0xEA60 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)))); /* sub ax, word ss:[bp+0x12] */
    mem_write16(cpu, cpu->ds, 0x7BD8, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7BD8), cpu->ax))); /* add word ds:[0x7BD8], ax */
    mem_write16(cpu, cpu->ds, 0x7BDA, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x7BDA), 0x0, 16))); /* adc word ds:[0x7BDA], 0x0 */
L_fn_083BA_000104:;
    mem_write8(cpu, cpu->ds, 0x466, (uint8_t)(0x0)); /* mov byte ds:[0x466], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x464)); /* mov ax, word ds:[0x464] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x462)); /* mov dx, word ds:[0x462] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    goto L_fn_083BA_000219;                  /* jmp 0x0219 */
L_fn_083BA_000119:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x80CF)); /* mov ax, word ds:[0x80CF] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_083BA_000134;                  /* jmp 0x0134 */
L_fn_083BA_000121:;
    push16(cpu, SEG_07D2);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07D28(cpu);                           /* call 0xF96E */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x7BEB))); /* mov ax, word ds:[bx+0x7BEB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
L_fn_083BA_000134:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x273); /* cmp word ss:[bp+-0x4], 0x273 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_083BA_000121;   /* jl 0x0121 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x273))); /* sub word ss:[bp+-0x4], 0x273 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_07D2);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_07F65(cpu);                           /* call 0xFBAB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x100); /* cmp word ss:[bp+-0x4], 0x100 */
    if (cc_ge(cpu)) goto L_fn_083BA_00018C;  /* jge 0x018C */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x1);               /* mov bx, 0x1 */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xE)); /* lea ax, word ss:[bp+0xE] */
    push16(cpu, SEG_07D2); push16(cpu, 0xFFFF); /* far call return addr */
    fn_017FE(cpu);                           /* call 0000:17FE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x7BD2))); /* add bx, word ds:[0x7BD2] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x7BD2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7BD2), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x7BD2] */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x7BD2) & 0xFFF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BD2, (uint16_t)(_r)); } /* and word ds:[0x7BD2], 0xFFF */
    mem_write16(cpu, cpu->ds, 0x462, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x462), 0x1))); /* add word ds:[0x462], 0x1 */
    mem_write16(cpu, cpu->ds, 0x464, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x464), 0x0, 16))); /* adc word ds:[0x464], 0x0 */
    goto L_fn_083BA_0001FD;                  /* jmp 0x01FD */
L_fn_083BA_00018C:;
    push16(cpu, SEG_07D2);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08054(cpu);                           /* call 0xFC9A */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BD2)); /* mov dx, word ds:[0x7BD2] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    { uint16_t _r = cpu->dx & 0xFFF; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xFFF */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF03)); /* add ax, 0xFF03 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_083BA_0001F8;                  /* jmp 0x01F8 */
L_fn_083BA_0001AA:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    { uint16_t _r = cpu->ax & 0xFFF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x1);               /* mov bx, 0x1 */
    cpu->dx = (uint16_t)(cpu->ss);           /* mov dx, ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xE)); /* lea ax, word ss:[bp+0xE] */
    push16(cpu, SEG_07D2); push16(cpu, 0xFFFF); /* far call return addr */
    fn_017FE(cpu);                           /* call 0000:17FE */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x7BD2))); /* add bx, word ds:[0x7BD2] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x7BD2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7BD2), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x7BD2] */
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x7BD2) & 0xFFF; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x7BD2, (uint16_t)(_r)); } /* and word ds:[0x7BD2], 0xFFF */
    mem_write16(cpu, cpu->ds, 0x462, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x462), 0x1))); /* add word ds:[0x462], 0x1 */
    mem_write16(cpu, cpu->ds, 0x464, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x464), 0x0, 16))); /* adc word ds:[0x464], 0x0 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_083BA_0001F8:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp si, word ss:[bp+-0x2] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_083BA_0001AA;   /* jl 0x01AA */
L_fn_083BA_0001FD:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x464)); /* mov ax, word ds:[0x464] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x462)); /* mov dx, word ds:[0x462] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BDA)); /* cmp ax, word ds:[0x7BDA] */
    if (cc_b(cpu)) goto L_fn_083BA_000219;   /* jb 0x0219 */
    if (cc_ne(cpu)) goto L_fn_083BA_000212;  /* jne 0x0212 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x7BD8)); /* cmp dx, word ds:[0x7BD8] */
    if (cc_b(cpu)) goto L_fn_083BA_000219;   /* jb 0x0219 */
L_fn_083BA_000212:;
    mem_write8(cpu, cpu->ds, 0x466, (uint8_t)(0x1)); /* mov byte ds:[0x466], 0x1 */
    goto L_fn_083BA_000234;                  /* jmp 0x0234 */
L_fn_083BA_000219:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x464)); /* mov ax, word ds:[0x464] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x462)); /* mov dx, word ds:[0x462] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BE6)); /* cmp ax, word ds:[0x7BE6] */
    if (cc_ae(cpu)) goto L_fn_083BA_000229;  /* jae 0x0229 */
    RECOMP_TICK(cpu);
    goto L_fn_083BA_000119;                  /* jmp 0x0119 */
L_fn_083BA_000229:;
    if (cc_ne(cpu)) goto L_fn_083BA_000234;  /* jne 0x0234 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x7BE4)); /* cmp dx, word ds:[0x7BE4] */
    if (cc_ae(cpu)) goto L_fn_083BA_000234;  /* jae 0x0234 */
    RECOMP_TICK(cpu);
    goto L_fn_083BA_000119;                  /* jmp 0x0119 */
L_fn_083BA_000234:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x467), 0x0); /* cmp byte ds:[0x467], 0x0 */
    if (cc_e(cpu)) goto L_fn_083BA_000254;   /* je 0x0254 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x466)); /* mov al, byte ds:[0x466] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_083BA_000254;  /* jne 0x0254 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BDE)); /* push word ds:[0x7BDE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BDC)); /* push word ds:[0x7BDC] */
    push16(cpu, SEG_07D2); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_083BA_000254:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x464)); /* mov dx, word ds:[0x464] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x462)); /* mov ax, word ds:[0x462] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* sub ax, word ss:[bp+-0x8] */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 16)); /* sbb dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, cpu->bx, 16)); /* adc dx, bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0862D(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_0862D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0862D_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0862D_000011:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x8D16, (uint16_t)(cpu->dx)); /* mov word ds:[0x8D16], dx */
    mem_write16(cpu, cpu->ds, 0x8D14, (uint16_t)(cpu->ax)); /* mov word ds:[0x8D14], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08671(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08671");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08671_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08671_00000E:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F30B(cpu);                           /* call 2EE1:04FB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08671_000029;   /* ja 0x0029 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08671_000029:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x1B58);            /* mov dx, 0x1B58 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x478, (uint16_t)(cpu->dx)); /* mov word ds:[0x478], dx */
    mem_write16(cpu, cpu->ds, 0x476, (uint16_t)(cpu->ax)); /* mov word ds:[0x476], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x8D1A, (uint16_t)(cpu->dx)); /* mov word ds:[0x8D1A], dx */
    mem_write16(cpu, cpu->ds, 0x8D18, (uint16_t)(cpu->ax)); /* mov word ds:[0x8D18], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08671_000066;   /* ja 0x0066 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08671_000066:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_08671_00008B;   /* je 0x008B */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08A72(cpu);                           /* call 0x0401 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x476)); /* mov ax, word ds:[0x476] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x478); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x478] */
    if (cc_e(cpu)) goto L_fn_08671_00008B;   /* je 0x008B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x478)); /* push word ds:[0x478] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x476)); /* push word ds:[0x476] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08671_00008B:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0868F(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_0868F");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0868F_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0868F_00000B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x1B58);            /* mov dx, 0x1B58 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x478, (uint16_t)(cpu->dx)); /* mov word ds:[0x478], dx */
    mem_write16(cpu, cpu->ds, 0x476, (uint16_t)(cpu->ax)); /* mov word ds:[0x476], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x8D1A, (uint16_t)(cpu->dx)); /* mov word ds:[0x8D1A], dx */
    mem_write16(cpu, cpu->ds, 0x8D18, (uint16_t)(cpu->ax)); /* mov word ds:[0x8D18], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_086CC(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_086CC");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_086CC_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_086CC_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_086CC_000030;   /* je 0x0030 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08A72(cpu);                           /* call 0x03A6 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x476)); /* mov ax, word ds:[0x476] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x478); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x478] */
    if (cc_e(cpu)) goto L_fn_086CC_000030;   /* je 0x0030 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x478)); /* push word ds:[0x478] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x476)); /* push word ds:[0x476] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_086CC_000030:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_086FD(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_086FD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8A)); /* sub sp, 0x8A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_086FD_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_086FD_000012:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DED)); /* mov al, byte ds:[0x3DED] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_086FD_00001E;  /* jne 0x001E */
    goto L_fn_086FD_0000F4;                  /* jmp 0x00F4 */
L_fn_086FD_00001E:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x485);             /* mov ax, 0x485 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_086FD_000062;  /* jne 0x0062 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x488);             /* mov ax, 0x488 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_086FD_000062:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_041B8(cpu);                           /* call 0000:41B8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x8D1A)); /* push word ds:[0x8D1A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x8D18)); /* push word ds:[0x8D18] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x8D1A)); /* push word ds:[0x8D1A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x8D18)); /* push word ds:[0x8D18] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00514(cpu);                           /* call 0000:0514 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_ne(cpu)) goto L_fn_086FD_0000EA;  /* jne 0x00EA */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4A7);             /* mov ax, 0x4A7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_086FD_0000EA:;
    mem_write8(cpu, cpu->ds, 0x3DE9, (uint8_t)(0xFF)); /* mov byte ds:[0x3DE9], 0xFF */
    mem_write8(cpu, cpu->ds, 0x47A, (uint8_t)(0x1)); /* mov byte ds:[0x47A], 0x1 */
L_fn_086FD_0000F4:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_087F5(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_087F5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_087F5_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_087F5_00000E:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEA), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
    if (cc_e(cpu)) goto L_fn_087F5_000023;   /* je 0x0023 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_005AE(cpu);                           /* call 0000:05AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_087F5_000023:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0881A(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_0881A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x106)); /* sub sp, 0x106 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0881A_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0881A_000013:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
    if (cc_e(cpu)) goto L_fn_0881A_000076;   /* je 0x0076 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E7C);            /* mov ax, 0x8E7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00419(cpu);                           /* call 0000:0419 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_0881A_000070;  /* jne 0x0070 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4D5);             /* mov ax, 0x4D5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    mem_write8(cpu, cpu->ds, 0x3DEB, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEB], al */
    mem_write8(cpu, cpu->ds, 0x3DEC, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DEC], al */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0881A_000070:;
    mem_write16(cpu, cpu->ds, 0x46E, (uint16_t)(0x1)); /* mov word ds:[0x46E], 0x1 */
L_fn_0881A_000076:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0881A_000080;  /* jne 0x0080 */
    goto L_fn_0881A_0001D9;                  /* jmp 0x01D9 */
L_fn_0881A_000080:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8E68);            /* mov ax, 0x8E68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2)); /* lea ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00903(cpu);                           /* call 0000:0903 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0x8E66, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E66], dx */
    mem_write16(cpu, cpu->ds, 0x8E64, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E64], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x8E66); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x8E66] */
    if (cc_ne(cpu)) goto L_fn_0881A_0000E0;  /* jne 0x00E0 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4F8);             /* mov ax, 0x4F8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0881A_0000E0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x50E);             /* mov ax, 0x50E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0086C(cpu);                           /* call 0000:086C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x8E62, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E62], dx */
    mem_write16(cpu, cpu->ds, 0x8E60, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E60], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x8E62); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x8E62] */
    if (cc_ne(cpu)) goto L_fn_0881A_000146;  /* jne 0x0146 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4F8);             /* mov ax, 0x4F8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0881A_000146:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x518);             /* mov ax, 0x518 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_005E0(cpu);                           /* call 0000:05E0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0881A_000192;  /* jne 0x0192 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x523);             /* mov ax, 0x523 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0881A_000192:;
    mem_write16(cpu, cpu->ds, 0x46C, (uint16_t)(0x1)); /* mov word ds:[0x46C], 0x1 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x8E62)); /* push word ds:[0x8E62] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x8E60)); /* push word ds:[0x8E60] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_006BA(cpu);                           /* call 0000:06BA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_0881A_0001D5;   /* je 0x01D5 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x538);             /* mov ax, 0x538 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x106)); /* lea ax, word ss:[bp+-0x106] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0881A_0001D5:;
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0868F(cpu);                           /* call 0xFE75 */
L_fn_0881A_0001D9:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_089F8(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_089F8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_089F8_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_089F8_00000E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEA)); /* mov al, byte ds:[0x3DEA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_089F8_000078;   /* je 0x0078 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_089F8_000078;   /* je 0x0078 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DE9)); /* mov al, byte ds:[0x3DE9] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
    if (cc_ne(cpu)) goto L_fn_089F8_000042;  /* jne 0x0042 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x47A), 0x3); /* cmp byte ds:[0x47A], 0x3 */
    if (cc_ne(cpu)) goto L_fn_089F8_00003B;  /* jne 0x003B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0059C(cpu);                           /* call 0000:059C */
    mem_write8(cpu, cpu->ds, 0x47A, (uint8_t)(0x2)); /* mov byte ds:[0x47A], 0x2 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_089F8_00003B:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x47A), 0x2); /* cmp byte ds:[0x47A], 0x2 */
    if (cc_e(cpu)) goto L_fn_089F8_000078;   /* je 0x0078 */
L_fn_089F8_000042:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0xFF); /* cmp word ss:[bp+0x6], 0xFF */
    if (cc_ne(cpu)) goto L_fn_089F8_000051;  /* jne 0x0051 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DE9)); /* mov al, byte ds:[0x3DE9] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
L_fn_089F8_000051:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0xFF); /* cmp word ss:[bp+0x6], 0xFF */
    if (cc_e(cpu)) goto L_fn_089F8_000078;   /* je 0x0078 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->ds, 0x3DE9, (uint8_t)(cpu->al)); /* mov byte ds:[0x3DE9], al */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08C17(cpu);                           /* call 0x021F */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00530(cpu);                           /* call 0000:0530 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_004F3(cpu);                           /* call 0000:04F3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write8(cpu, cpu->ds, 0x47A, (uint8_t)(0x2)); /* mov byte ds:[0x47A], 0x2 */
L_fn_089F8_000078:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_089F8_000085;   /* ja 0x0085 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_089F8_000085:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_e(cpu)) goto L_fn_089F8_00009D;   /* je 0x009D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_089F8_00009D;   /* je 0x009D */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00530(cpu);                           /* call 0000:0530 */
    mem_write8(cpu, cpu->ds, 0x47A, (uint8_t)(0x3)); /* mov byte ds:[0x47A], 0x3 */
L_fn_089F8_00009D:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_089F8_0000A9;   /* ja 0x00A9 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_089F8_0000A9:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEA), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
    if (cc_e(cpu)) goto L_fn_089F8_0000BF;   /* je 0x00BF */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08C17(cpu);                           /* call 0x021F */
    mem_write8(cpu, cpu->ds, 0x47A, (uint8_t)(0x3)); /* mov byte ds:[0x47A], 0x3 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00530(cpu);                           /* call 0000:0530 */
L_fn_089F8_0000BF:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08A72(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08A72");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08A72_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08A72_00000B:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_e(cpu)) goto L_fn_08A72_000023;   /* je 0x0023 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_08A72_000023;   /* je 0x0023 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00530(cpu);                           /* call 0000:0530 */
    mem_write8(cpu, cpu->ds, 0x47A, (uint8_t)(0x3)); /* mov byte ds:[0x47A], 0x3 */
L_fn_08A72_000023:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08A72_00002F;   /* ja 0x002F */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08A72_00002F:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEA), 0x0); /* cmp byte ds:[0x3DEA], 0x0 */
    if (cc_e(cpu)) goto L_fn_08A72_000045;   /* je 0x0045 */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08C17(cpu);                           /* call 0x01A5 */
    mem_write8(cpu, cpu->ds, 0x47A, (uint8_t)(0x3)); /* mov byte ds:[0x47A], 0x3 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00530(cpu);                           /* call 0000:0530 */
L_fn_08A72_000045:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08AB8(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08AB8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08AB8_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08AB8_000012:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08D7A(cpu);                           /* call 0x02C2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_08AB8_00008D;   /* je 0x008D */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08AB8_00008D;   /* je 0x008D */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08C17(cpu);                           /* call 0x015F */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8D1C)); /* add ax, 0x8D1C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* mov ax, word ds:[bx+-0x72D6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* mov dx, word ds:[bx+-0x72D8] */
    mem_write16(cpu, cpu->ds, 0x47D, (uint16_t)(cpu->ax)); /* mov word ds:[0x47D], ax */
    mem_write16(cpu, cpu->ds, 0x47B, (uint16_t)(cpu->dx)); /* mov word ds:[0x47B], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2], dx */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ds)); /* mov word es:[bx+0x8], ds */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x472)); /* mov word es:[bx+0x6], 0x472 */
    mem_write16(cpu, cpu->ds, 0x472, (uint16_t)(0x1)); /* mov word ds:[0x472], 0x1 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_002CE(cpu);                           /* call 0000:02CE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x47F, (uint16_t)(0xFFFF)); /* mov word ds:[0x47F], 0xFFFF */
L_fn_08AB8_00008D:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08AB8_00009D;   /* ja 0x009D */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08AB8_00009D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x47F), 0xFFFF); /* cmp word ds:[0x47F], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08AB8_0000A9;   /* je 0x00A9 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_08AB8_0000AB;                  /* jmp 0x00AB */
L_fn_08AB8_0000A9:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_08AB8_0000AB:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08B4A(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08B4A");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08B4A_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08B4A_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x47F), 0xFFFF); /* cmp word ds:[0x47F], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08B4A_000017;   /* je 0x0017 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_08B4A_000019;                  /* jmp 0x0019 */
L_fn_08B4A_000017:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_08B4A_000019:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08B64(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08B64");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08B64_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08B64_000012:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08D7A(cpu);                           /* call 0x0216 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_08B64_000076;   /* je 0x0076 */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08B64_000076;   /* je 0x0076 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8D1C)); /* add ax, 0x8D1C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* mov ax, word ds:[bx+-0x72D6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* mov dx, word ds:[bx+-0x72D8] */
    mem_write16(cpu, cpu->ds, 0x483, (uint16_t)(cpu->ax)); /* mov word ds:[0x483], ax */
    mem_write16(cpu, cpu->ds, 0x481, (uint16_t)(cpu->dx)); /* mov word ds:[0x481], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2], dx */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    mem_write16(cpu, cpu->ds, 0x47F, (uint16_t)(cpu->si)); /* mov word ds:[0x47F], si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00365(cpu);                           /* call 0000:0365 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08B64_000076:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08BDF(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08BDF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08BDF_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08BDF_000011:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x47F), 0xFFFF); /* cmp word ds:[0x47F], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08BDF_000034;   /* je 0x0034 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x47F)); /* mov ax, word ds:[0x47F] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8D1C)); /* add ax, 0x8D1C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00365(cpu);                           /* call 0000:0365 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08BDF_000034:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08BDF_000043;   /* ja 0x0043 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08BDF_000043:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEB), 0x0); /* cmp byte ds:[0x3DEB], 0x0 */
    if (cc_e(cpu)) goto L_fn_08BDF_00005B;   /* je 0x005B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0033A(cpu);                           /* call 0000:033A */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08FB5(cpu);                           /* call 0x03D6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_08BDF_00005B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x47B)); /* mov ax, word ds:[0x47B] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x47D); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x47D] */
    if (cc_e(cpu)) goto L_fn_08BDF_000074;   /* je 0x0074 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x47D)); /* push word ds:[0x47D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x47B)); /* push word ds:[0x47B] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08BDF_000074:;
    mem_write16(cpu, cpu->ds, 0x47F, (uint16_t)(0xFFFF)); /* mov word ds:[0x47F], 0xFFFF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08C17(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08C17");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08C17_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08C17_00000B:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEB), 0x0); /* cmp byte ds:[0x3DEB], 0x0 */
    if (cc_e(cpu)) goto L_fn_08C17_000023;   /* je 0x0023 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0033A(cpu);                           /* call 0000:033A */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08FB5(cpu);                           /* call 0x039E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_08C17_000023:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x47B)); /* mov ax, word ds:[0x47B] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x47D); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x47D] */
    if (cc_e(cpu)) goto L_fn_08C17_00003C;   /* je 0x003C */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x47D)); /* push word ds:[0x47D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x47B)); /* push word ds:[0x47B] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08C17_00003C:;
    mem_write16(cpu, cpu->ds, 0x47F, (uint16_t)(0xFFFF)); /* mov word ds:[0x47F], 0xFFFF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08C5A(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08C5A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08C5A_00000F;   /* ja 0x000F */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08C5A_00000F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08D7A(cpu);                           /* call 0x0120 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_08C5A_00002B;  /* jne 0x002B */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08C5A_00002B:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8D1C)); /* add ax, 0x8D1C */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08C93(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08C93");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08C93_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08C93_000011:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08C5A(cpu);                           /* call 0xFFC7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_ne(cpu)) goto L_fn_08C93_00002F;  /* jne 0x002F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08C93_00002F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08CCD(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08CCD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08CCD_00000F;   /* ja 0x000F */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08CCD_00000F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08D7A(cpu);                           /* call 0x00AD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08CCD_000031;   /* je 0x0031 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72DA), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x72DA], ax */
L_fn_08CCD_000031:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08D01(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08D01");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08D01_00000F;   /* ja 0x000F */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08D01_00000F:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_08D01_000070;                  /* jmp 0x0070 */
L_fn_08D01_000013:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08D7A(cpu);                           /* call 0x0079 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_08D01_000076;   /* je 0x0076 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* push word ds:[bx+-0x72D6] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* push word ds:[bx+-0x72D8] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x474)); /* mov ax, word ds:[0x474] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_e(cpu)) goto L_fn_08D01_00006B;   /* je 0x006B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x474)); /* mov ax, word ds:[0x474] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8D2C)); /* add ax, 0x8D2C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8D1C)); /* add ax, 0x8D1C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_08D01_00006B:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x474, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x474), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x474] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_08D01_000070:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x474)); /* cmp si, word ds:[0x474] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_08D01_000013;   /* jl 0x0013 */
L_fn_08D01_000076:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08D7A(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08D7A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08D7A_00000F;   /* ja 0x000F */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08D7A_00000F:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_08D7A_000031;                  /* jmp 0x0031 */
L_fn_08D7A_000013:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* mov ax, word ds:[bx+-0x72D6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* mov dx, word ds:[bx+-0x72D8] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_08D7A_000030;  /* jne 0x0030 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp dx, word ss:[bp+0x6] */
    if (cc_ne(cpu)) goto L_fn_08D7A_000030;  /* jne 0x0030 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08D7A_000030:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_08D7A_000031:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x474)); /* cmp si, word ds:[0x474] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_08D7A_000013;   /* jl 0x0013 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08DB7(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08DB7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x66)); /* sub sp, 0x66 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08DB7_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08DB7_000011:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEC)); /* mov al, byte ds:[0x3DEC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_08DB7_000022;  /* jne 0x0022 */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08DB7_000022:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x474)); /* mov ax, word ds:[0x474] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8D1C)); /* add ax, 0x8D1C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x14], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x485);             /* mov ax, 0x485 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_ne(cpu)) goto L_fn_08DB7_000074;  /* jne 0x0074 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x55A);             /* mov ax, 0x55A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x66)); /* lea ax, word ss:[bp+-0x66] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x66)); /* lea ax, word ss:[bp+-0x66] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_08DB7_000074:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov al, byte es:[bx+0x4] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_041B8(cpu);                           /* call 0000:41B8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x474)); /* mov bx, word ds:[0x474] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x72D6], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x72D8], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x474)); /* mov bx, word ds:[0x474] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* push word ds:[bx+-0x72D6] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* push word ds:[bx+-0x72D8] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov bx, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0xC], bx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0578C(cpu);                           /* call 0000:578C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00E50(cpu);                           /* call 0000:0E50 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x16] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov dx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_002BB(cpu);                           /* call 0000:02BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x474)); /* mov bx, word ds:[0x474] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* push word ds:[bx+-0x72D6] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* push word ds:[bx+-0x72D8] */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x474, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x474), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x474] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x474)); /* mov bx, word ds:[0x474] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(0x8D0C);            /* mov ax, 0x8D0C */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC)); /* add ax, 0xC */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word ds:[bx+0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov ax, word ds:[bx] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08DB7_0001CA;   /* ja 0x01CA */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08DB7_0001CA:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_e(cpu)) goto L_fn_08DB7_0001FC;   /* je 0x01FC */
    mem_write16(cpu, cpu->ds, 0x47F, (uint16_t)(0xFFFF)); /* mov word ds:[0x47F], 0xFFFF */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09035(cpu);                           /* call 0x027E */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_08DB7_0001F6;                  /* jmp 0x01F6 */
L_fn_08DB7_0001E0:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* push word ds:[bx+-0x72D6] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* push word ds:[bx+-0x72D8] */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08D01(cpu);                           /* call 0xFF4A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_08DB7_0001F6:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x474)); /* cmp si, word ds:[0x474] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_08DB7_0001E0;   /* jl 0x01E0 */
L_fn_08DB7_0001FC:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08F75(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08F75");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08F75_00000C;   /* ja 0x000C */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08F75_00000C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_e(cpu)) goto L_fn_08F75_00003E;   /* je 0x003E */
    mem_write16(cpu, cpu->ds, 0x47F, (uint16_t)(0xFFFF)); /* mov word ds:[0x47F], 0xFFFF */
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09035(cpu);                           /* call 0x00C0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_08F75_000038;                  /* jmp 0x0038 */
L_fn_08F75_000022:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D6))); /* push word ds:[bx+-0x72D6] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x72D8))); /* push word ds:[bx+-0x72D8] */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08D01(cpu);                           /* call 0xFD8C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_08F75_000038:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x474)); /* cmp si, word ds:[0x474] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_08F75_000022;   /* jl 0x0022 */
L_fn_08F75_00003E:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08FB5(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08FB5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_000012;   /* ja 0x0012 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_000012:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEC)); /* mov al, byte ds:[0x3DEC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_08FB5_000038;   /* je 0x0038 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_000038;   /* je 0x0038 */
    flags_cmp16(cpu, cpu->si, 0x3C);         /* cmp si, 0x3C */
    if (cc_l(cpu)) goto L_fn_08FB5_00002F;   /* jl 0x002F */
    flags_cmp16(cpu, cpu->si, 0x44);         /* cmp si, 0x44 */
    if (cc_g(cpu)) goto L_fn_08FB5_00002F;   /* jg 0x002F */
    cpu->si = (uint16_t)(0x3B);              /* mov si, 0x3B */
L_fn_08FB5_00002F:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0037E(cpu);                           /* call 0000:037E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_08FB5_000038:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_000046;   /* ja 0x0046 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_000046:;
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08F75(cpu);                           /* call 0xFFC0 */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086CC(cpu);                           /* call 0xF717 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_000061;   /* je 0x0061 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_000061;   /* je 0x0061 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00690(cpu);                           /* call 0000:0690 */
L_fn_08FB5_000061:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_00007F;   /* je 0x007F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FB5_00007F;   /* je 0x007F */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08FB5(cpu);                           /* call 0x0000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_004C9(cpu);                           /* call 0000:04C9 */
L_fn_08FB5_00007F:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_00008B;   /* ja 0x008B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_00008B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_08FB5_000095;  /* jne 0x0095 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08FB5_000095:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09054(cpu);                           /* call 0x009F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_08FB5_000095;  /* jne 0x0095 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FB5_0000AA;   /* ja 0x00AA */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FB5_0000AA:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_08FB5_0000BA;   /* je 0x00BA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_08FB5_0000BD;  /* jne 0x00BD */
L_fn_08FB5_0000BA:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_08FB5_0000BD:;
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_002B5(cpu);                           /* call 0000:02B5 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->al = (uint8_t)(0x4);                /* mov al, 0x4 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xF7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF7 */
    { uint8_t _r = cpu->al | 0x4; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x4 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xEF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xEF */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFD; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFD */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->di)); /* sub di, di */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    cpu->al = (uint8_t)(0x14);               /* mov al, 0x14 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xBF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xBF */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x17);               /* mov al, 0x17 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al | 0x40; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x40 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_08FF0(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_08FF0");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_08FF0_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_08FF0_00000B:;
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08F75(cpu);                           /* call 0xFF85 */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_086CC(cpu);                           /* call 0xF6DC */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DED), 0x0); /* cmp byte ds:[0x3DED], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FF0_000026;   /* je 0x0026 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46C), 0x0); /* cmp word ds:[0x46C], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FF0_000026;   /* je 0x0026 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_00690(cpu);                           /* call 0000:0690 */
L_fn_08FF0_000026:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DEC), 0x0); /* cmp byte ds:[0x3DEC], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FF0_000044;   /* je 0x0044 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_e(cpu)) goto L_fn_08FF0_000044;   /* je 0x0044 */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_08FB5(cpu);                           /* call 0xFFC5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_004C9(cpu);                           /* call 0000:04C9 */
L_fn_08FF0_000044:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09035(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09035");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_09035_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_09035_00000B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_09035_000015;  /* jne 0x0015 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_09035_000015:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0862);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09054(cpu);                           /* call 0x001F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09035_000015;  /* jne 0x0015 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09054(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09054");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_09054_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_09054_00000B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DEB)); /* mov al, byte ds:[0x3DEB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_09054_00001B;   /* je 0x001B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x46E), 0x0); /* cmp word ds:[0x46E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_09054_00001E;  /* jne 0x001E */
L_fn_09054_00001B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_09054_00001E:;
    push16(cpu, SEG_0862); push16(cpu, 0xFFFF); /* far call return addr */
    fn_002B5(cpu);                           /* call 0000:02B5 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09078(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09078");
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->al = (uint8_t)(0x4);                /* mov al, 0x4 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xF7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF7 */
    { uint8_t _r = cpu->al | 0x4; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x4 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xEF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xEF */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFD; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFD */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->di)); /* sub di, di */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    cpu->al = (uint8_t)(0x14);               /* mov al, 0x14 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xBF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xBF */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x17);               /* mov al, 0x17 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al | 0x40; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x40 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_090C9(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_090C9");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_090E4(cpu);                           /* call 0x001B */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_ne(cpu)) goto L_fn_090C9_00002C;  /* jne 0x002C */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    goto L_fn_090C9_00005E;                  /* jmp 0x005E */
    /* nop */                                /* nop */
L_fn_090C9_00002C:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
    if (cc_ne(cpu)) goto L_fn_090C9_000039;  /* jne 0x0039 */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    goto L_fn_090C9_00005E;                  /* jmp 0x005E */
    /* nop */                                /* nop */
L_fn_090C9_000039:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
    if (cc_ne(cpu)) goto L_fn_090C9_000046;  /* jne 0x0046 */
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    goto L_fn_090C9_00005E;                  /* jmp 0x005E */
    /* nop */                                /* nop */
L_fn_090C9_000046:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
    if (cc_ne(cpu)) goto L_fn_090C9_000054;  /* jne 0x0054 */
    push16(cpu, SEG_0907);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09078(cpu);                           /* call 0xFFAF */
    goto L_fn_090C9_000060;                  /* jmp 0x0060 */
    /* nop */                                /* nop */
L_fn_090C9_000054:;
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    cpu->bx = (uint16_t)(0x100);             /* mov bx, 0x100 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
L_fn_090C9_00005E:;
    bios_int10(cpu);                         /* int 0x10 */
L_fn_090C9_000060:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_090E4(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_090E4");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_ne(cpu)) goto L_fn_090E4_000011;  /* jne 0x0011 */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    goto L_fn_090E4_000043;                  /* jmp 0x0043 */
    /* nop */                                /* nop */
L_fn_090E4_000011:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
    if (cc_ne(cpu)) goto L_fn_090E4_00001E;  /* jne 0x001E */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    goto L_fn_090E4_000043;                  /* jmp 0x0043 */
    /* nop */                                /* nop */
L_fn_090E4_00001E:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
    if (cc_ne(cpu)) goto L_fn_090E4_00002B;  /* jne 0x002B */
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    goto L_fn_090E4_000043;                  /* jmp 0x0043 */
    /* nop */                                /* nop */
L_fn_090E4_00002B:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
    if (cc_ne(cpu)) goto L_fn_090E4_000039;  /* jne 0x0039 */
    push16(cpu, SEG_0907);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09078(cpu);                           /* call 0xFF94 */
    goto L_fn_090E4_000045;                  /* jmp 0x0045 */
    /* nop */                                /* nop */
L_fn_090E4_000039:;
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    cpu->bx = (uint16_t)(0x100);             /* mov bx, 0x100 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
L_fn_090E4_000043:;
    bios_int10(cpu);                         /* int 0x10 */
L_fn_090E4_000045:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_0912E(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_0912E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)), 0x40); /* cmp word ss:[bp+0x12], 0x40 */
    if (cc_le(cpu)) goto L_fn_0912E_00004A;  /* jle 0x004A */
    goto L_fn_0912E_000058;                  /* jmp 0x0058 */
    /* nop */                                /* nop */
L_fn_0912E_00004A:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    goto L_fn_0912E_0000A5;                  /* jmp 0x00A5 */
    /* nop */                                /* nop */
L_fn_0912E_000058:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov dx, word ss:[bp+0xE] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov bx, word ss:[bp+0x10] */
    { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
L_fn_0912E_000060:;
    flags_cmp16(cpu, cpu->bx, 0x8000);       /* cmp bx, 0x8000 */
    if (cc_ae(cpu)) goto L_fn_0912E_0000A5;  /* jae 0x00A5 */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_ne(cpu)) goto L_fn_0912E_00006E;  /* jne 0x006E */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_0912E_0000A5;   /* je 0x00A5 */
L_fn_0912E_00006E:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 0x1)); /* sub dx, 0x1 */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, 0x0, 16)); /* sbb bx, 0x0 */
    flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
    if (cc_e(cpu)) goto L_fn_0912E_000092;   /* je 0x0092 */
    cpu->al = (uint8_t)(flags_sub8(cpu, 0, cpu->al)); /* neg al */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 0x1)); /* sub dx, 0x1 */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, 0x0, 16)); /* sbb bx, 0x0 */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    RECOMP_TICK(cpu);
    goto L_fn_0912E_000060;                  /* jmp 0x0060 */
L_fn_0912E_000092:;
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->cx)); /* sub dx, cx */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, 0x0, 16)); /* sbb bx, 0x0 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    RECOMP_TICK(cpu);
    goto L_fn_0912E_000060;                  /* jmp 0x0060 */
L_fn_0912E_0000A5:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1)), cpu->al))); /* add byte ds:[bx+si+0x1], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5BE6), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5BE6)), cpu->ah))); /* add byte ds:[bx+si+-0x5BE6], ah */
    { uint8_t _r = cpu->al ^ 0xA8; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, 0xA8 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ah))); /* add byte ds:[bx+si], ah */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    fn_0920E(cpu); return;                   /* fallthrough 0x00920E */
}

/* Entered as 091D:003E. The page table and stride live at 091D:002E / 091D:002C
 * (fn_09429 writes them). Reading them from 0907 leaves the old arrow in place. */
void fn_0920E(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0920E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov di, word ss:[bp+0x10] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    { uint8_t _r = cpu->al | 0x1; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x1 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    flags_logic16(cpu, cpu->ax & 0x3);       /* test ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_0920E_00005D;   /* je 0x005D */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
L_fn_0920E_00005D:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bp = (uint16_t)(cpu->ax);           /* mov bp, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bp)); /* sub ax, bp */
L_fn_0920E_000066:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0920E_000066;  /* jne 0x0066 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09283(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09283");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov si, word ss:[bp+0x10] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    { uint8_t _r = cpu->al | 0x1; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x1 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    flags_logic16(cpu, cpu->ax & 0x3);       /* test ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_09283_00005D;   /* je 0x005D */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
L_fn_09283_00005D:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bp = (uint16_t)(cpu->ax);           /* mov bp, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bp)); /* sub ax, bp */
L_fn_09283_000066:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09283_000066;  /* jne 0x0066 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_092F8(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_092F8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bp, word ss:[bp+0xA] */
L_fn_092F8_000031:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_092F8_000031;  /* jne 0x0031 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0933A(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0933A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bp, word ss:[bp+0xA] */
L_fn_0933A_000031:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0933A_000031;  /* jne 0x0031 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0937C(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_0937C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x12] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov cx, word ds:[si] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bp, word ss:[bp+0xA] */
L_fn_0937C_000045:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0937C_000045;  /* jne 0x0045 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_093D2(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_093D2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x12] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bp, word ss:[bp+0xA] */
L_fn_093D2_000046:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_093D2_000046;  /* jne 0x0046 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09429(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09429");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    mem_write16(cpu, SEG_091D, 0x2C, (uint16_t)(cpu->ax)); /* mov word cs:[0x2C], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->al = (uint8_t)(0x13);               /* mov al, 0x13 */
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
    if (cc_e(cpu)) goto L_fn_09429_000080;   /* je 0x0080 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    cpu->al = (uint8_t)(0x18);               /* mov al, 0x18 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    cpu->bl = (uint8_t)(cpu->bh);            /* mov bl, bh */
    { uint8_t _r = cpu->bl & 0x10; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0x10 */
    { uint8_t _r = cpu->al & 0xEF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xEF */
    { uint8_t _r = cpu->al | cpu->bl; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, bl */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _r = cpu->bh & 0x40; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* and bh, 0x40 */
    { uint8_t _r = cpu->al & 0xBF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xBF */
    { uint8_t _r = cpu->al | cpu->bh; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, bh */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    cpu->al = (uint8_t)(0x10);               /* mov al, 0x10 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al | 0x20; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x20 */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    cpu->al = (uint8_t)(0x10);               /* mov al, 0x10 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->cx, 0xC8);         /* cmp cx, 0xC8 */
    if (cc_le(cpu)) goto L_fn_09429_000089;  /* jle 0x0089 */
L_fn_09429_000080:;
    cpu->bx = (uint16_t)(0xA000);            /* mov bx, 0xA000 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    goto L_fn_09429_0000A9;                  /* jmp 0x00A9 */
L_fn_09429_000089:;
    cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov bx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    flags_logic16(cpu, cpu->ax & 0xF);       /* test ax, 0xF */
    if (cc_e(cpu)) goto L_fn_09429_00009D;   /* je 0x009D */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
L_fn_09429_00009D:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA000)); /* add ax, 0xA000 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
L_fn_09429_0000A9:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    flags_logic16(cpu, cpu->ax & 0xF);       /* test ax, 0xF */
    if (cc_e(cpu)) goto L_fn_09429_0000B6;   /* je 0x00B6 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
L_fn_09429_0000B6:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    push16(cpu, SEG_091D);                   /* push cs */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(0x2E);              /* mov di, 0x2E */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09501(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09501");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    mem_write16(cpu, SEG_091D, 0x38, (uint16_t)(cpu->ax)); /* mov word cs:[0x38], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
L_fn_09501_000027:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x1);        /* test al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_09501_000027;   /* je 0x0027 */
L_fn_09501_00002C:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x1);        /* test al, 0x1 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09501_00002C;  /* jne 0x002C */
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    cpu->ah = (uint8_t)(cpu->ch);            /* mov ah, ch */
    cpu->al = (uint8_t)(0xC);                /* mov al, 0xC */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ah = (uint8_t)(cpu->cl);            /* mov ah, cl */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->flags |= FLAG_IF;                   /* sti */
L_fn_09501_000040:;
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09501_000040;  /* jne 0x0040 */
L_fn_09501_000048:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_09501_000048;   /* je 0x0048 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _r = cpu->bx & 0x3; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0x3 */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->al = (uint8_t)(0x33);               /* mov al, 0x33 */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    goto L_fn_09501_000061;                  /* jmp 0x0061 */
    /* nop */                                /* nop */
L_fn_09501_000061:;
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    goto L_fn_09501_000069;                  /* jmp 0x0069 */
    /* nop */                                /* nop */
L_fn_09501_000069:;
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09570(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09570");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_09570_000040;  /* jne 0x0040 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
L_fn_09570_000040:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_b(cpu)) goto L_fn_09570_000055;   /* jb 0x0055 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->di)); /* mov word ss:[bp+0x8], di */
L_fn_09570_000055:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0xA))); /* add di, word cs:[0xA] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    if (cc_e(cpu)) goto L_fn_09570_000088;   /* je 0x0088 */
    cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
    cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->cl)); /* sub ch, cl */
    cpu->cl = (uint8_t)(cpu->ch);            /* mov cl, ch */
    cpu->ch = (uint8_t)(0x0);                /* mov ch, 0x0 */
L_fn_09570_000074:;
    cpu->ax = (uint16_t)(0x1000);            /* mov ax, 0x1000 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_09570_000074; /* loopnz 0x0074 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_09570_000088:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_09570_0000AC:;
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_09626(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09626");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_b(cpu)) goto L_fn_09626_000036;   /* jb 0x0036 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->di)); /* mov word ss:[bp+0xA], di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->bx)); /* mov word ss:[bp+0xC], bx */
L_fn_09626_000036:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_09626_000056;  /* jne 0x0056 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
L_fn_09626_000056:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0xA))); /* add di, word cs:[0xA] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
    cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->cl)); /* sub ch, cl */
    cpu->cl = (uint8_t)(cpu->ch);            /* mov cl, ch */
    cpu->ch = (uint8_t)(0x0);                /* mov ch, 0x0 */
    cpu->ax = (uint16_t)(0x1000);            /* mov ax, 0x1000 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov bx, word cs:[0x2C] */
L_fn_09626_00008F:;
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_09626_00008F; /* loopnz 0x008F */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

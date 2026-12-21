#include "recomp_all.h"
#include "screen.h"



/* Screen enter 2619:0563. The lifter left it after a retf, so the far call missed. */
void fn_266F3(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_266F3");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26544_0001BA;   /* ja 0x01BA */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26544_0001BA:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
void fn_26707(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_26707");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26707_000013;   /* ja 0x0013 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26707_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* sub ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0xC], bx */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_26707_0000C0;                  /* jmp 0x00C0 */
L_fn_26707_000059:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_ne(cpu)) goto L_fn_26707_000077;  /* jne 0x0077 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
    goto L_fn_26707_0000B9;                  /* jmp 0x00B9 */
L_fn_26707_000077:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_ge(cpu)) goto L_fn_26707_00009E;  /* jge 0x009E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* cmp ax, word ss:[bp+0x12] */
    if (cc_ge(cpu)) goto L_fn_26707_00008E;  /* jge 0x008E */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    cpu->al = (uint8_t)(flags_sub8(cpu, 0, cpu->al)); /* neg al */
    goto L_fn_26707_000091;                  /* jmp 0x0091 */
L_fn_26707_00008E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov al, byte ss:[bp+0x12] */
L_fn_26707_000091:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
    cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
    goto L_fn_26707_0000B9;                  /* jmp 0x00B9 */
L_fn_26707_00009E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* cmp ax, word ss:[bp+0x12] */
    if (cc_ge(cpu)) goto L_fn_26707_0000AB;  /* jge 0x00AB */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    goto L_fn_26707_0000AE;                  /* jmp 0x00AE */
L_fn_26707_0000AB:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov al, byte ss:[bp+0x12] */
L_fn_26707_0000AE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
    cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, cpu->al)); /* add dl, al */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
L_fn_26707_0000B9:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_26707_0000C0:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp si, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_26707_000059;   /* jl 0x0059 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_101F0(cpu);                           /* call 0F0B:1140 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_267E8(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_267E8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov di, word ss:[bp+0x12] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_267E8_000016;   /* ja 0x0016 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_267E8_000016:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ge(cpu)) goto L_fn_267E8_000025;  /* jge 0x0025 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    goto L_fn_267E8_000027;                  /* jmp 0x0027 */
L_fn_267E8_000025:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_267E8_000027:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
L_fn_267E8_00002C:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_26707(cpu);                           /* call 0xFF1F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06C43(cpu);                           /* call 0693:0313 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_267E8_000082;   /* je 0x0082 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x6], cx */
    goto L_fn_267E8_00006E;                  /* jmp 0x006E */
L_fn_267E8_000069:;
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06C43(cpu);                           /* call 0693:0313 */
L_fn_267E8_00006E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_267E8_000069;   /* jg 0x0069 */
    if (cc_ne(cpu)) goto L_fn_267E8_000082;  /* jne 0x0082 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_267E8_000069;   /* ja 0x0069 */
L_fn_267E8_000082:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_267E8_00002C;  /* jne 0x002C */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_26876(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_26876");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26876_000011;   /* ja 0x0011 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26876_000011:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB40), 0x1); /* cmp word ds:[0xBB40], 0x1 */
    if (cc_e(cpu)) goto L_fn_26876_00001B;   /* je 0x001B */
    goto L_fn_26876_000208;                  /* jmp 0x0208 */
L_fn_26876_00001B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x32); /* cmp word ds:[0xBB42], 0x32 */
    if (cc_ne(cpu)) goto L_fn_26876_00002E;  /* jne 0x002E */
    mem_write16(cpu, cpu->ds, 0xBB38, (uint16_t)(0xC6)); /* mov word ds:[0xBB38], 0xC6 */
    mem_write16(cpu, cpu->ds, 0xBB3A, (uint16_t)(0x3)); /* mov word ds:[0xBB3A], 0x3 */
L_fn_26876_00002E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x3F); /* cmp word ds:[0xBB42], 0x3F */
    if (cc_ge(cpu)) goto L_fn_26876_000050;  /* jge 0x0050 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3D);              /* mov ax, 0x3D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB0);              /* mov ax, 0xB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_26876_000050:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x37); /* cmp word ds:[0xBB42], 0x37 */
    if (cc_ge(cpu)) goto L_fn_26876_00005A;  /* jge 0x005A */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_00005A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x3C); /* cmp word ds:[0xBB42], 0x3C */
    if (cc_ge(cpu)) goto L_fn_26876_0000A0;  /* jge 0x00A0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x37); /* cmp word ds:[0xBB42], 0x37 */
    if (cc_ne(cpu)) goto L_fn_26876_000078;  /* jne 0x0078 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_26876_000078:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB3A)); /* push word ds:[0xBB3A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB38)); /* push word ds:[0xBB38] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xBB38, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB38), 0xFFF7))); /* add word ds:[0xBB38], 0xFFF7 */
    mem_write16(cpu, cpu->ds, 0xBB3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB3A), 0xD))); /* add word ds:[0xBB3A], 0xD */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0000A0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x40); /* cmp word ds:[0xBB42], 0x40 */
    if (cc_ge(cpu)) goto L_fn_26876_0000F4;  /* jge 0x00F4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x3C); /* cmp word ds:[0xBB42], 0x3C */
    if (cc_ne(cpu)) goto L_fn_26876_0000BE;  /* jne 0x00BE */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_26876_0000BE:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x4)); /* mov word ds:[0x3C69], 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8C);              /* mov ax, 0x8C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB42)); /* mov ax, word ds:[0xBB42] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFCF)); /* add ax, 0xFFCF */
    flags_cmp16(cpu, cpu->ax, 0xD);          /* cmp ax, 0xD */
    if (cc_ge(cpu)) goto L_fn_26876_0000E5;  /* jge 0x00E5 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB42)); /* mov ax, word ds:[0xBB42] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFCF)); /* add ax, 0xFFCF */
    goto L_fn_26876_0000E8;                  /* jmp 0x00E8 */
L_fn_26876_0000E5:;
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
L_fn_26876_0000E8:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0000F4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x40); /* cmp word ds:[0xBB42], 0x40 */
    if (cc_e(cpu)) goto L_fn_26876_0000FE;   /* je 0x00FE */
    goto L_fn_26876_000193;                  /* jmp 0x0193 */
L_fn_26876_0000FE:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9B46);            /* mov ax, 0x9B46 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9BDF);            /* mov ax, 0x9BDF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8D);              /* mov ax, 0x8D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9C33);            /* mov ax, 0x9C33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8C);              /* mov ax, 0x8C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xAA);              /* mov ax, 0xAA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_267E8(cpu);                           /* call 0xFF72 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_000193:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x50); /* cmp word ds:[0xBB42], 0x50 */
    if (cc_ge(cpu)) goto L_fn_26876_00019D;  /* jge 0x019D */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_00019D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x50); /* cmp word ds:[0xBB42], 0x50 */
    if (cc_ne(cpu)) goto L_fn_26876_0001C4;  /* jne 0x01C4 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xAA);              /* mov ax, 0xAA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_267E8(cpu);                           /* call 0xFF72 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0001C4:;
    mem_write16(cpu, cpu->ds, 0xBB40, (uint16_t)(0x2)); /* mov word ds:[0xBB40], 0x2 */
    mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x0)); /* mov word ds:[0xBB42], 0x0 */
    mem_write16(cpu, cpu->ds, 0x69E6, (uint16_t)(0x0)); /* mov word ds:[0x69E6], 0x0 */
    mem_write16(cpu, cpu->ds, 0xA8CC, (uint16_t)(0x1)); /* mov word ds:[0xA8CC], 0x1 */
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x69D6);            /* mov ax, 0x69D6 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE3))); /* mov al, byte es:[bx+0xE3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1E)); /* add ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_26C68(cpu);                           /* call 0x03F2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_000208:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB40), 0x2); /* cmp word ds:[0xBB40], 0x2 */
    if (cc_e(cpu)) goto L_fn_26876_000212;   /* je 0x0212 */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_000212:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x69E6), 0x0); /* cmp word ds:[0x69E6], 0x0 */
    if (cc_e(cpu)) goto L_fn_26876_00021C;   /* je 0x021C */
    goto L_fn_26876_000352;                  /* jmp 0x0352 */
L_fn_26876_00021C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x30); /* cmp word ds:[0xBB42], 0x30 */
    if (cc_ne(cpu)) goto L_fn_26876_000258;  /* jne 0x0258 */
    cpu->ax = (uint16_t)(0x8D);              /* mov ax, 0x8D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9C33);            /* mov ax, 0x9C33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xAA);              /* mov ax, 0xAA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7C);              /* mov ax, 0x7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_267E8(cpu);                           /* call 0xFF72 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    goto L_fn_26876_000363;                  /* jmp 0x0363 */
L_fn_26876_000258:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x32); /* cmp word ds:[0xBB42], 0x32 */
    if (cc_le(cpu)) goto L_fn_26876_00026A;  /* jle 0x026A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x96); /* cmp word ds:[0xBB42], 0x96 */
    if (cc_ge(cpu)) goto L_fn_26876_00026A;  /* jge 0x026A */
    goto L_fn_26876_000363;                  /* jmp 0x0363 */
L_fn_26876_00026A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x64); /* cmp word ds:[0xBB42], 0x64 */
    if (cc_ne(cpu)) goto L_fn_26876_0002BB;  /* jne 0x02BB */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9B46);            /* mov ax, 0x9B46 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9BDF);            /* mov ax, 0x9BDF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xAA);              /* mov ax, 0xAA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_267E8(cpu);                           /* call 0xFF72 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    goto L_fn_26876_000363;                  /* jmp 0x0363 */
L_fn_26876_0002BB:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x64); /* cmp word ds:[0xBB42], 0x64 */
    if (cc_le(cpu)) goto L_fn_26876_0002CD;  /* jle 0x02CD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x96); /* cmp word ds:[0xBB42], 0x96 */
    if (cc_ge(cpu)) goto L_fn_26876_0002CD;  /* jge 0x02CD */
    goto L_fn_26876_000363;                  /* jmp 0x0363 */
L_fn_26876_0002CD:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x96); /* cmp word ds:[0xBB42], 0x96 */
    if (cc_ne(cpu)) goto L_fn_26876_000330;  /* jne 0x0330 */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9B46);            /* mov ax, 0x9B46 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x24);              /* mov ax, 0x24 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9BDF);            /* mov ax, 0x9BDF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8D);              /* mov ax, 0x8D */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9C33);            /* mov ax, 0x9C33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xAA);              /* mov ax, 0xAA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_267E8(cpu);                           /* call 0xFF72 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    goto L_fn_26876_000363;                  /* jmp 0x0363 */
L_fn_26876_000330:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0x96); /* cmp word ds:[0xBB42], 0x96 */
    if (cc_le(cpu)) goto L_fn_26876_000340;  /* jle 0x0340 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0xB4); /* cmp word ds:[0xBB42], 0xB4 */
    if (cc_l(cpu)) goto L_fn_26876_000363;   /* jl 0x0363 */
L_fn_26876_000340:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 0xB4); /* cmp word ds:[0xBB42], 0xB4 */
    if (cc_le(cpu)) goto L_fn_26876_000363;  /* jle 0x0363 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    goto L_fn_26876_000363;                  /* jmp 0x0363 */
    goto L_fn_26876_000363;                  /* jmp 0x0363 */
L_fn_26876_000352:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x69E6, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x69E6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x69E6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x69E6), 0x4); /* cmp word ds:[0x69E6], 0x4 */
    if (cc_ne(cpu)) goto L_fn_26876_000363;  /* jne 0x0363 */
    mem_write16(cpu, cpu->ds, 0x69E6, (uint16_t)(0x0)); /* mov word ds:[0x69E6], 0x0 */
L_fn_26876_000363:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8BC), 0x0); /* cmp word ds:[0xA8BC], 0x0 */
    if (cc_e(cpu)) goto L_fn_26876_000398;   /* je 0x0398 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1D4)); /* add dx, 0x1D4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_26876_000398;  /* jne 0x0398 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA2)); /* push word ds:[0xBAA2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA0)); /* push word ds:[0xBAA0] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_26876_000398:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB42)); /* mov ax, word ds:[0xBB42] */
    flags_cmp16(cpu, cpu->ax, 0x5A);         /* cmp ax, 0x5A */
    if (cc_e(cpu)) goto L_fn_26876_0003CA;   /* je 0x03CA */
    if (cc_g(cpu)) goto L_fn_26876_0003AE;   /* jg 0x03AE */
    flags_cmp16(cpu, cpu->ax, 0xF);          /* cmp ax, 0xF */
    if (cc_e(cpu)) goto L_fn_26876_0003BA;   /* je 0x03BA */
    flags_cmp16(cpu, cpu->ax, 0x1E);         /* cmp ax, 0x1E */
    if (cc_e(cpu)) goto L_fn_26876_0003C2;   /* je 0x03C2 */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0003AE:;
    flags_cmp16(cpu, cpu->ax, 0x5F);         /* cmp ax, 0x5F */
    if (cc_e(cpu)) goto L_fn_26876_0003D2;   /* je 0x03D2 */
    flags_cmp16(cpu, cpu->ax, 0x61);         /* cmp ax, 0x61 */
    if (cc_e(cpu)) goto L_fn_26876_0003DA;   /* je 0x03DA */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0003BA:;
    mem_write16(cpu, cpu->ds, 0xA8BA, (uint16_t)(0x1)); /* mov word ds:[0xA8BA], 0x1 */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0003C2:;
    mem_write16(cpu, cpu->ds, 0xA8BC, (uint16_t)(0x1)); /* mov word ds:[0xA8BC], 0x1 */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0003CA:;
    mem_write16(cpu, cpu->ds, 0xA8BC, (uint16_t)(0x0)); /* mov word ds:[0xA8BC], 0x0 */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0003D2:;
    mem_write16(cpu, cpu->ds, 0xA8BE, (uint16_t)(0x1)); /* mov word ds:[0xA8BE], 0x1 */
    goto L_fn_26876_0003EA;                  /* jmp 0x03EA */
L_fn_26876_0003DA:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_26876_0003EA:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB42), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB42] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_26C68(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_26C68");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26C68_000016;   /* ja 0x0016 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26C68_000016:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_26C68_00006E;  /* jne 0x006E */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA05F);            /* mov ax, 0xA05F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE4A)); /* mov ax, word ds:[0xBE4A] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE4A))); /* add ax, word ds:[0xBE4A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9ABF)); /* add ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9D5F);            /* mov ax, 0x9D5F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE0);              /* mov ax, 0xE0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_267E8(cpu);                           /* call 0xFB80 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
L_fn_26C68_00006E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBE4A)); /* mov al, byte ds:[0xBE4A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x82);              /* mov ax, 0x82 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2B);              /* mov ax, 0x2B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBE4A)); /* mov al, byte ds:[0xBE4A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x82);              /* mov ax, 0x82 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2B);              /* mov ax, 0x2B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_26C68_000123;                  /* jmp 0x0123 */
L_fn_26C68_0000CF:;
    cpu->al = (uint8_t)(0xE0);               /* mov al, 0xE0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0xE0);               /* mov al, 0xE0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_26C68_000123:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x2] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_26C68_0000CF;  /* jne 0x00CF */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x82);              /* mov ax, 0x82 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2B);              /* mov ax, 0x2B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_26C68_000197;  /* jne 0x0197 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9D5F);            /* mov ax, 0x9D5F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE0);              /* mov ax, 0xE0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_267E8(cpu);                           /* call 0xFB80 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
L_fn_26C68_000197:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26C68_0001A9;   /* ja 0x01A9 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26C68_0001A9:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x0)); /* mov word ds:[0xBB42], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBB40, (uint16_t)(0x1)); /* mov word ds:[0xBB40], 0x1 */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B62);            /* mov ax, 0x6B62 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E7F5(cpu);                           /* call 0D88:0F75 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ds, 0xBE4A, (uint16_t)(0x27)); /* mov word ds:[0xBE4A], 0x27 */
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(PIC_W);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FB30(cpu);                           /* call 0F0B:0A80 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B6F);            /* mov ax, 0x6B6F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->si = (uint16_t)(0x8);               /* mov si, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE3))); /* mov al, byte es:[bx+0xE3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x69BE);            /* mov ax, 0x69BE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_26C68(cpu);                           /* call 0x0000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2619)); /* mov word ds:[0x97E5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x6E6)); /* mov word ds:[0x97E3], 0x6E6 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2619)); /* mov word ds:[0x97ED], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x30)); /* mov word ds:[0x97EB], 0x30 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2619)); /* mov word ds:[0x97F1], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x563)); /* mov word ds:[0x97EF], 0x563 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B7C);            /* mov ax, 0x6B7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B86);            /* mov ax, 0x6B86 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B92);            /* mov ax, 0x6B92 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
    mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B9B);            /* mov ax, 0x6B9B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
    mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26C68_00038A;   /* ja 0x038A */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26C68_00038A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_26C68_0003C7;  /* jne 0x03C7 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F01D(cpu);                           /* call 0D88:179D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BA5);            /* mov ax, 0x6BA5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F01D(cpu);                           /* call 0D88:179D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_26C68_0003EA;                  /* jmp 0x03EA */
L_fn_26C68_0003C7:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB3E)); /* mov ax, word ds:[0xBB3E] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BA5);            /* mov ax, 0x6BA5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
L_fn_26C68_0003EA:;
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19962(cpu);                           /* call 1984:0122 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C029(cpu);                           /* call 0B29:0D99 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B37E(cpu);                           /* call 0B29:00EE */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26C68_000418;   /* ja 0x0418 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26C68_000418:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_26C68_000428;  /* jne 0x0428 */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
L_fn_26C68_000428:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_26E05(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_26E05");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26E05_00000C;   /* ja 0x000C */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26E05_00000C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x0)); /* mov word ds:[0xBB42], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBB40, (uint16_t)(0x1)); /* mov word ds:[0xBB40], 0x1 */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B62);            /* mov ax, 0x6B62 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E7F5(cpu);                           /* call 0D88:0F75 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    mem_write16(cpu, cpu->ds, 0xBE4A, (uint16_t)(0x27)); /* mov word ds:[0xBE4A], 0x27 */
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(PIC_W);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FB30(cpu);                           /* call 0F0B:0A80 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B6F);            /* mov ax, 0x6B6F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->si = (uint16_t)(0x8);               /* mov si, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE3))); /* mov al, byte es:[bx+0xE3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x69BE);            /* mov ax, 0x69BE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_26C68(cpu);                           /* call 0xFE63 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2619)); /* mov word ds:[0x97E5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x6E6)); /* mov word ds:[0x97E3], 0x6E6 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E1], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0xC0C)); /* mov word ds:[0x97DF], 0xC0C */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2619)); /* mov word ds:[0x97ED], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x30)); /* mov word ds:[0x97EB], 0x30 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2619)); /* mov word ds:[0x97F1], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x563)); /* mov word ds:[0x97EF], 0x563 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B7C);            /* mov ax, 0x6B7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B86);            /* mov ax, 0x6B86 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B92);            /* mov ax, 0x6B92 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
    mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6B9B);            /* mov ax, 0x6B9B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
    mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26E05_0001ED;   /* ja 0x01ED */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26E05_0001ED:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_26E05_00022A;  /* jne 0x022A */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F01D(cpu);                           /* call 0D88:179D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BA5);            /* mov ax, 0x6BA5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F01D(cpu);                           /* call 0D88:179D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_26E05_00024D;                  /* jmp 0x024D */
L_fn_26E05_00022A:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB3E)); /* mov ax, word ds:[0xBB3E] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BA5);            /* mov ax, 0x6BA5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
L_fn_26E05_00024D:;
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19962(cpu);                           /* call 1984:0122 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C029(cpu);                           /* call 0B29:0D99 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B37E(cpu);                           /* call 0B29:00EE */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2709F(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2709F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2709F_000011;   /* ja 0x0011 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2709F_000011:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6A08), 0xFFFF); /* cmp word ds:[0x6A08], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2709F_00004B;   /* je 0x004B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6A08)); /* push word ds:[0x6A08] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_2709F_00004B;   /* je 0x004B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_2709F_00004B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x13); /* cmp word ds:[0xBB3E], 0x13 */
    if (cc_ne(cpu)) goto L_fn_2709F_00006A;  /* jne 0x006A */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE2);              /* mov ax, 0xE2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xE0);              /* mov ax, 0xE0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EEDB(cpu);                           /* call 0D88:165B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_2709F_00006A:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2710D(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2710D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2710D_000014;   /* ja 0x0014 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2710D_000014:;
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_e(cpu)) goto L_fn_2710D_00001C;   /* je 0x001C */
    goto L_fn_2710D_0000BE;                  /* jmp 0x00BE */
L_fn_2710D_00001C:;
    flags_cmp16(cpu, cpu->dx, 0x64);         /* cmp dx, 0x64 */
    if (cc_l(cpu)) goto L_fn_2710D_00003D;   /* jl 0x003D */
    flags_cmp16(cpu, cpu->dx, 0x76);         /* cmp dx, 0x76 */
    if (cc_g(cpu)) goto L_fn_2710D_00003D;   /* jg 0x003D */
    mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(0xFFFF)); /* mov word ds:[0x6A08], 0xFFFF */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3E], ax */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_00003D:;
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_2710D_000051;   /* je 0x0051 */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_2710D_000077;   /* je 0x0077 */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_2710D_0000A0;   /* je 0x00A0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_000051:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2710D_00005F;   /* je 0x005F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3C), 0xFFFF); /* cmp word ds:[0xBB3C], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2710D_000067;   /* je 0x0067 */
L_fn_2710D_00005F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_000067:;
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB3E], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_000077:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x0); /* cmp word ds:[0xBB3E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2710D_000094;  /* jne 0x0094 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3E], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x13); /* cmp word ds:[0xBB3E], 0x13 */
    if (cc_ne(cpu)) goto L_fn_2710D_000098;  /* jne 0x0098 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB3E] */
    goto L_fn_2710D_000098;                  /* jmp 0x0098 */
    goto L_fn_2710D_000098;                  /* jmp 0x0098 */
L_fn_2710D_000094:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB3E] */
L_fn_2710D_000098:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_0000A0:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB3E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB3E)); /* cmp ax, word ds:[0xBB3E] */
    if (cc_g(cpu)) goto L_fn_2710D_0000B4;   /* jg 0x00B4 */
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(0x0)); /* mov word ds:[0xBB3E], 0x0 */
L_fn_2710D_0000B4:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_0000BE:;
    flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_2710D_0000D5;  /* jne 0x00D5 */
    flags_cmp16(cpu, cpu->dx, 0x64);         /* cmp dx, 0x64 */
    if (cc_l(cpu)) goto L_fn_2710D_0000E0;   /* jl 0x00E0 */
    flags_cmp16(cpu, cpu->dx, 0x76);         /* cmp dx, 0x76 */
    if (cc_g(cpu)) goto L_fn_2710D_0000E0;   /* jg 0x00E0 */
    mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(cpu->dx)); /* mov word ds:[0x6A08], dx */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_0000D5:;
    flags_cmp16(cpu, cpu->bx, 0x2);          /* cmp bx, 0x2 */
    if (cc_ne(cpu)) goto L_fn_2710D_0000E0;  /* jne 0x00E0 */
    mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(0xFFFF)); /* mov word ds:[0x6A08], 0xFFFF */
L_fn_2710D_0000E0:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


/* Screen enter 2742:000F. The lifter left it after a retf, so the far call missed. */
void fn_2742F(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2742F");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_271F1_000249;   /* ja 0x0249 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_271F1_000249:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
void fn_2744B(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2744B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2744B_00000E;   /* ja 0x000E */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2744B_00000E:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


void fn_274F1(CPU *cpu)
{
    cpu->cs = SEG_2742;
    RECOMP_ENTER("fn_274F1");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_274F1_00000B;   /* ja 0x000B */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_274F1_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BBF);            /* mov ax, 0x6BBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BC8);            /* mov ax, 0x6BC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2B)); /* mov word ds:[0x97E3], 0x2B */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x3B)); /* mov word ds:[0x97EB], 0x3B */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xF)); /* mov word ds:[0x97EF], 0xF */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_275D2(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_275D2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_275D2_000012;   /* ja 0x0012 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_275D2_000012:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE48)); /* push word ds:[0xBE48] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE46)); /* push word ds:[0xBE46] */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(cpu->si)); /* mov word ds:[0x6BBC], si */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_275D2_00003D;  /* jne 0x003D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_275D2_000040;                  /* jmp 0x0040 */
L_fn_275D2_00003D:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_275D2_000040:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_ne(cpu)) goto L_fn_275D2_000059;  /* jne 0x0059 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_275D2_00005C;                  /* jmp 0x005C */
L_fn_275D2_000059:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_275D2_00005C:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_275D2_000077;   /* ja 0x0077 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_275D2_000077:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
    mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BD1)); /* mov word ds:[0xBE46], 0x6BD1 */
    mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x4)); /* mov word ds:[0xBE56], 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0x0000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


/* Screen enter 2742:021E. The lifter left it after a retf, so the far call missed. */
void fn_2763E(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2763E");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_275D2_000077;   /* ja 0x0077 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_275D2_000077:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
    mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BD1)); /* mov word ds:[0xBE46], 0x6BD1 */
    mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x4)); /* mov word ds:[0xBE56], 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0x0000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
void fn_2768D(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2768D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2768D_00000E;   /* ja 0x000E */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2768D_00000E:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2769D(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2769D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2769D_000012;   /* ja 0x0012 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2769D_000012:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_be(cpu)) goto L_fn_2769D_00001D;  /* jbe 0x001D */
    goto L_fn_2769D_0000BA;                  /* jmp 0x00BA */
L_fn_2769D_00001D:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    /* jmp word cs:[bx+0x33C]. The table is in segment 2742 at offset 0x33C,
       right after this function's retf, and every target is a body still in
       fn_2769D. The lift read segment 2619 and returned, so the push bp /
       push si frame stayed live and these four cases never ran. */
    switch (cpu->bx) {
    case 0:  goto L_fn_2769D_000096;
    case 2:  goto L_fn_2769D_00007B;
    case 4:  goto L_fn_2769D_00006E;
    case 6:  goto L_fn_2769D_000024;
    default: goto L_fn_2769D_0000BA;
    }
L_fn_2769D_000024:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_2769D_000037;   /* je 0x0037 */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_2769D_00003F;   /* je 0x003F */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_2769D_000056;   /* je 0x0056 */
    goto L_fn_2769D_00006E;                  /* jmp 0x006E */
L_fn_2769D_000037:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    goto L_fn_2769D_00006E;                  /* jmp 0x006E */
L_fn_2769D_00003F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x0); /* cmp word ds:[0x6BBC], 0x0 */
    if (cc_e(cpu)) goto L_fn_2769D_00006E;   /* je 0x006E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BBC)); /* mov ax, word ds:[0x6BBC] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0xFF35 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_2769D_00006E;                  /* jmp 0x006E */
    goto L_fn_2769D_00006E;                  /* jmp 0x006E */
L_fn_2769D_000056:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6BBC)); /* cmp ax, word ds:[0x6BBC] */
    if (cc_le(cpu)) goto L_fn_2769D_00006E;  /* jle 0x006E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BBC)); /* mov ax, word ds:[0x6BBC] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0xFF35 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_2769D_00006E;                  /* jmp 0x006E */
L_fn_2769D_00006E:;
    mem_write8(cpu, cpu->ds, 0x6BBE, (uint8_t)(0x0)); /* mov byte ds:[0x6BBE], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBE5A, (uint16_t)(0x0)); /* mov word ds:[0xBE5A], 0x0 */
    goto L_fn_2769D_0000BA;                  /* jmp 0x00BA */
L_fn_2769D_00007B:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_2769D_000089;   /* je 0x0089 */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_2769D_000089;   /* je 0x0089 */
    goto L_fn_2769D_0000BA;                  /* jmp 0x00BA */
L_fn_2769D_000089:;
    mem_write16(cpu, cpu->ds, 0xBE5A, (uint16_t)(cpu->si)); /* mov word ds:[0xBE5A], si */
    mem_write8(cpu, cpu->ds, 0x6BBE, (uint8_t)(0xA)); /* mov byte ds:[0x6BBE], 0xA */
    goto L_fn_2769D_0000BA;                  /* jmp 0x00BA */
    goto L_fn_2769D_0000BA;                  /* jmp 0x00BA */
L_fn_2769D_000096:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x6BBE), 0x0); /* cmp byte ds:[0x6BBE], 0x0 */
    if (cc_e(cpu)) goto L_fn_2769D_0000BA;   /* je 0x00BA */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x6BBE, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x6BBE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x6BBE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x6BBE)); /* mov al, byte ds:[0x6BBE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2769D_0000BA;  /* jne 0x00BA */
    mem_write8(cpu, cpu->ds, 0x6BBE, (uint8_t)(0xA)); /* mov byte ds:[0x6BBE], 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE5A), 0x6); /* cmp word ds:[0xBE5A], 0x6 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2769D_000056;  /* jne 0x0056 */
    RECOMP_TICK(cpu);
    goto L_fn_2769D_00003F;                  /* jmp 0x003F */
    RECOMP_TICK(cpu);
    goto L_fn_2769D_000056;                  /* jmp 0x0056 */
L_fn_2769D_0000BA:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), 16)); /* adc ax, word ss:[bp+di] */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->ch = (uint8_t)(flags_add8(cpu, cpu->ch, cpu->bl)); /* add ch, bl */
    cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x3902)))); /* add ah, byte ds:[bx+di+0x3902] */
    cpu->al = (uint8_t)(port_in8(cpu, 0x3D)); /* in al, 0x3D */
    if (cc_a(cpu)) goto L_fn_2769D_0000D2;   /* ja 0x00D2 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2769D_0000D2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BDA);            /* mov ax, 0x6BDA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x27D)); /* mov word ds:[0x97EB], 0x27D */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x21E)); /* mov word ds:[0x97EF], 0x21E */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2769D_000198;   /* ja 0x0198 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2769D_000198:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
    mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BE3)); /* mov word ds:[0xBE46], 0x6BE3 */
    mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x7)); /* mov word ds:[0xBE56], 0x7 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0xFF35 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2769D_0001E7;   /* ja 0x01E7 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2769D_0001E7:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x27D)); /* mov word ds:[0x97EB], 0x27D */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x40A)); /* mov word ds:[0x97EF], 0x40A */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2769D_000293;   /* ja 0x0293 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2769D_000293:;
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x12D);             /* mov ax, 0x12D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BBC)); /* mov ax, word ds:[0x6BBC] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BED);            /* mov ax, 0x6BED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EC68(cpu);                           /* call 0D88:13E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2769D_0002DC;   /* ja 0x02DC */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2769D_0002DC:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(0x0)); /* mov word ds:[0x6BBC], 0x0 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27925(cpu);                           /* call 0x0288 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27764(CPU *cpu)
{
    cpu->cs = SEG_2742;
    RECOMP_ENTER("fn_27764");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27764_00000B;   /* ja 0x000B */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27764_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BDA);            /* mov ax, 0x6BDA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x27D)); /* mov word ds:[0x97EB], 0x27D */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x21E)); /* mov word ds:[0x97EF], 0x21E */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27764_0000D1;   /* ja 0x00D1 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27764_0000D1:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
    mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BE3)); /* mov word ds:[0xBE46], 0x6BE3 */
    mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x7)); /* mov word ds:[0xBE56], 0x7 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0xFE6E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


/* Screen enter 2742:040A. The lifter left it after a retf, so the far call missed. */
void fn_2782A(CPU *cpu)
{
    cpu->cs = SEG_2742;
    RECOMP_ENTER("fn_2782A");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27764_0000D1;   /* ja 0x00D1 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27764_0000D1:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
    mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BE3)); /* mov word ds:[0xBE46], 0x6BE3 */
    mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x7)); /* mov word ds:[0xBE56], 0x7 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_275D2(cpu);                           /* call 0xFE6E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
void fn_27879(CPU *cpu)
{
    cpu->cs = SEG_2742;
    RECOMP_ENTER("fn_27879");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27879_00000B;   /* ja 0x000B */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27879_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x27D)); /* mov word ds:[0x97EB], 0x27D */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x40A)); /* mov word ds:[0x97EF], 0x40A */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27925(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_27925");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27925_00000B;   /* ja 0x000B */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27925_00000B:;
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x12D);             /* mov ax, 0x12D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BBC)); /* mov ax, word ds:[0x6BBC] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BED);            /* mov ax, 0x6BED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EC68(cpu);                           /* call 0D88:13E8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27925_000054;   /* ja 0x0054 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27925_000054:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(0x0)); /* mov word ds:[0x6BBC], 0x0 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27925(cpu);                           /* call 0x0000 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


/* Screen enter 2742:054E. The lifter left it after a retf, so the far call missed. */
void fn_2796E(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2796E");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27925_000054;   /* ja 0x0054 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27925_000054:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(0x0)); /* mov word ds:[0x6BBC], 0x0 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27925(cpu);                           /* call 0x0000 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
void fn_279A7(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_279A7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_279A7_00000E;   /* ja 0x000E */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_279A7_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_279A7_000019;   /* je 0x0019 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_000019:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_279A7_00002D;   /* je 0x002D */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_279A7_000035;   /* je 0x0035 */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_279A7_00006E;   /* je 0x006E */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_00002D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_000035:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6BBC] */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27925(cpu);                           /* call 0xFF7E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x0); /* cmp word ds:[0x6BBC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_279A7_000053;  /* jne 0x0053 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_279A7_000053:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x4); /* cmp word ds:[0x6BBC], 0x4 */
    if (cc_e(cpu)) goto L_fn_279A7_0000A7;   /* je 0x00A7 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_00006E:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BBC] */
    push16(cpu, SEG_2619);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27925(cpu);                           /* call 0xFF7E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x4); /* cmp word ds:[0x6BBC], 0x4 */
    if (cc_ne(cpu)) goto L_fn_279A7_00008C;  /* jne 0x008C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_279A7_00008C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BBC), 0x0); /* cmp word ds:[0x6BBC], 0x0 */
    if (cc_e(cpu)) goto L_fn_279A7_0000A7;   /* je 0x00A7 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
    goto L_fn_279A7_0000A7;                  /* jmp 0x00A7 */
L_fn_279A7_0000A7:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_279A7_0000B6;   /* ja 0x00B6 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_279A7_0000B6:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BED);            /* mov ax, 0x6BED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x587)); /* mov word ds:[0x97EB], 0x587 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x54E)); /* mov word ds:[0x97EF], 0x54E */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_279A7_000173;   /* ja 0x0173 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_279A7_000173:;
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C42], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27A52(CPU *cpu)
{
    cpu->cs = SEG_2742;
    RECOMP_ENTER("fn_27A52");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27A52_00000B;   /* ja 0x000B */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27A52_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0xBE44, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE44], ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BED);            /* mov ax, 0x6BED */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x2742)); /* mov word ds:[0x97E5], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x26D)); /* mov word ds:[0x97E3], 0x26D */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x2742)); /* mov word ds:[0x97ED], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x587)); /* mov word ds:[0x97EB], 0x587 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x2742)); /* mov word ds:[0x97F1], 0x2742 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x54E)); /* mov word ds:[0x97EF], 0x54E */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x2619)); /* mov word ds:[0x97F5], 0x2619 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x189)); /* mov word ds:[0x97F3], 0x189 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_2742); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27B0F(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B0F");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27B0F_00000B;   /* ja 0x000B */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27B0F_00000B:;
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C42], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27B39(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B39");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27B39_00000E;   /* ja 0x000E */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27B39_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xBE5E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE5E], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27B39_000021;   /* ja 0x0021 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27B39_000021:;
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF10);            /* mov ax, 0xBF10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27B4F(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B4F");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27B4F_00000B;   /* ja 0x000B */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27B4F_00000B:;
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF10);            /* mov ax, 0xBF10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* auction_removed_proceeds (fn_27B6F), linear 0x27B6F, is in auction_removed_proceeds.c. */

void fn_27C6A(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27C6A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27C6A_000012;   /* ja 0x0012 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27C6A_000012:;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x40F0), (uint8_t)(0x1)); /* mov byte ds:[si+-0x40F0], 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27C84(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27C84");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27C84_000013;   /* ja 0x0013 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27C84_000013:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x6C40, (uint16_t)(0x0)); /* mov word ds:[0x6C40], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBE7C);            /* mov ax, 0xBE7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBE7C);            /* mov ax, 0xBE7C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_27C84_0000E7;                  /* jmp 0x00E7 */
L_fn_27C84_00004C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C40), 0x3); /* cmp word ds:[0x6C40], 0x3 */
    if (cc_ne(cpu)) goto L_fn_27C84_000056;  /* jne 0x0056 */
    goto L_fn_27C84_0000EF;                  /* jmp 0x00EF */
L_fn_27C84_000056:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xBE7C)); /* add ax, 0xBE7C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6C40)); /* mov bx, word ds:[0x6C40] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x418E], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4190], dx */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6C40, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6C40), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6C40] */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xBE7C)); /* add ax, 0xBE7C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    goto L_fn_27C84_0000D4;                  /* jmp 0x00D4 */
L_fn_27C84_000090:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_27C84_00009F;   /* je 0x009F */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20); /* cmp byte es:[bx], 0x20 */
    if (cc_ne(cpu)) goto L_fn_27C84_0000D0;  /* jne 0x00D0 */
L_fn_27C84_00009F:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F77(cpu);                           /* call 10AE:0497 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE5E)); /* cmp ax, word ds:[0xBE5E] */
    if (cc_le(cpu)) goto L_fn_27C84_0000C4;  /* jle 0x00C4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    goto L_fn_27C84_0000D9;                  /* jmp 0x00D9 */
L_fn_27C84_0000C4:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
L_fn_27C84_0000D0:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
L_fn_27C84_0000D4:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp si, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_27C84_000090;  /* jle 0x0090 */
L_fn_27C84_0000D9:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0xBE7C)); /* sub ax, 0xBE7C */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_27C84_0000E7:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp di, word ss:[bp+-0x4] */
    if (cc_ge(cpu)) goto L_fn_27C84_0000EF;  /* jge 0x00EF */
    RECOMP_TICK(cpu);
    goto L_fn_27C84_00004C;                  /* jmp 0x004C */
L_fn_27C84_0000EF:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27D79(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27D79");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27D79_000016;   /* ja 0x0016 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27D79_000016:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x22);              /* mov ax, 0x22 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE5E)); /* push word ds:[0xBE5E] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, 0x6C40); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[0x6C40] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_27D79_0000AC;                  /* jmp 0x00AC */
L_fn_27D79_000058:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E))); /* push word ds:[bx+-0x418E] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190))); /* push word ds:[bx+-0x4190] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE5E)); /* mov ax, word ds:[0xBE5E] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E))); /* push word ds:[bx+-0x418E] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190))); /* push word ds:[bx+-0x4190] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_27D79_0000AC:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x6C40)); /* cmp si, word ds:[0x6C40] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_27D79_000058;   /* jl 0x0058 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27E31(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27E31");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27E31_000015;   /* ja 0x0015 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27E31_000015:;
    flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
    if (cc_g(cpu)) goto L_fn_27E31_000023;   /* jg 0x0023 */
    flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
    if (cc_e(cpu)) goto L_fn_27E31_000023;   /* je 0x0023 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_27E31_000025;  /* jge 0x0025 */
L_fn_27E31_000023:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_27E31_000025:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x002E; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add bx, word ss:[bp+-0x2] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C46))); /* mov dx, word ds:[bx+0x6C46] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C44))); /* mov ax, word ds:[bx+0x6C44] */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27E31_000058;   /* ja 0x0058 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27E31_000058:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x1)); /* mov word ds:[0xBE64], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_27E31_00007D;  /* jne 0x007D */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x006E; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE66)); /* cmp dx, word ds:[0xBE66] */
    if (cc_l(cpu)) goto L_fn_27E31_00007D;   /* jl 0x007D */
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_27E31_00007D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE62)); /* cmp ax, word ds:[0xBE62] */
    if (cc_b(cpu)) goto L_fn_27E31_000098;   /* jb 0x0098 */
    if (cc_a(cpu)) goto L_fn_27E31_000092;   /* ja 0x0092 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE60)); /* cmp dx, word ds:[0xBE60] */
    if (cc_be(cpu)) goto L_fn_27E31_000098;  /* jbe 0x0098 */
L_fn_27E31_000092:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
L_fn_27E31_000098:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_27E7E(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27E7E");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27E7E_00000B;   /* ja 0x000B */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27E7E_00000B:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x1)); /* mov word ds:[0xBE64], 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_27E7E_000030;  /* jne 0x0030 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE66)); /* cmp dx, word ds:[0xBE66] */
    if (cc_l(cpu)) goto L_fn_27E7E_000030;   /* jl 0x0030 */
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_27E7E_000030:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE62)); /* cmp ax, word ds:[0xBE62] */
    if (cc_b(cpu)) goto L_fn_27E7E_00004B;   /* jb 0x004B */
    if (cc_a(cpu)) goto L_fn_27E7E_000045;   /* ja 0x0045 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE60)); /* cmp dx, word ds:[0xBE60] */
    if (cc_be(cpu)) goto L_fn_27E7E_00004B;  /* jbe 0x004B */
L_fn_27E7E_000045:;
    mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
L_fn_27E7E_00004B:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Auction bid step: raises current bid ds:[0xBE68/0xBE6A] by 5% (* 105 / 100),
 * rounded down to a multiple of $50 (or +$50 if unchanged), and saves the
 * previous bid in ds:[0xBE6C/0xBE6E]. */
void fn_27ECA(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27ECA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x64)); /* sub sp, 0x64 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27ECA_000011;   /* ja 0x0011 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27ECA_000011:;
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x19)); /* mov word ds:[0xBEF6], 0x19 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    mem_write16(cpu, cpu->ds, 0xBE6E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE6E], ax */
    mem_write16(cpu, cpu->ds, 0xBE6C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6C], dx */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x69);              /* mov bx, 0x69 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov dx, word ds:[0xBE6A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov ax, word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E)); /* cmp ax, word ds:[0xBE6E] */
    if (cc_ne(cpu)) goto L_fn_27ECA_0000A7;  /* jne 0x00A7 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C)); /* cmp dx, word ds:[0xBE6C] */
    if (cc_ne(cpu)) goto L_fn_27ECA_0000A7;  /* jne 0x00A7 */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE68), 0x32))); /* add word ds:[0xBE68], 0x32 */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBE6A), 0x0, 16))); /* adc word ds:[0xBE6A], 0x0 */
L_fn_27ECA_0000A7:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00B8; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CB2))); /* push word ds:[bx+0x6CB2] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CB0))); /* push word ds:[bx+0x6CB0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA)); /* push word ds:[0x6BFA] */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27E31(cpu);                           /* call 0xFF67 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6E)); /* push word ds:[0xBE6E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6C)); /* push word ds:[0xBE6C] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00E6; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CA6))); /* push word ds:[bx+0x6CA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CA4))); /* push word ds:[bx+0x6CA4] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6ED7);            /* mov ax, 0x6ED7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x1C)); /* add sp, 0x1C */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27C84(cpu);                           /* call 0xFDBA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_b(cpu)) goto L_fn_27ECA_00013A;   /* jb 0x013A */
    if (cc_a(cpu)) goto L_fn_27ECA_000129;   /* ja 0x0129 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_be(cpu)) goto L_fn_27ECA_00013A;  /* jbe 0x013A */
L_fn_27ECA_000129:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_27ECA_000151;                  /* jmp 0x0151 */
L_fn_27ECA_00013A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
    if (cc_e(cpu)) goto L_fn_27ECA_000151;   /* je 0x0151 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_27ECA_000151:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov ax, word ds:[0x6BFA] */
    mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C42], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_27ECA_000166;   /* ja 0x0166 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_27ECA_000166:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1C27D(cpu);                           /* call 1B5D:0CAD */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_28025(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28025");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28025_00000B;   /* ja 0x000B */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28025_00000B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1C27D(cpu);                           /* call 1B5D:0CAD */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_28063(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28063");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6C)); /* sub sp, 0x6C */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28063_000013;   /* ja 0x0013 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28063_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_00002A;   /* je 0x002A */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D11F(cpu);                           /* call 1D0A:007F */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_24D83(cpu);                           /* call 234B:18D3 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_28063_00002A:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_0000A4;   /* je 0x00A4 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_28063_00009F;                  /* jmp 0x009F */
L_fn_28063_000035:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6C2E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E))); /* mov ax, word ds:[bx+0x6C2E] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_28063_00005D;  /* jne 0x005D */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0050; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C2E], dx */
L_fn_28063_00005D:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    if (cc_le(cpu)) goto L_fn_28063_000067;  /* jle 0x0067 */
    cpu->si = (uint16_t)(0x6C);              /* mov si, 0x6C */
    goto L_fn_28063_000078;                  /* jmp 0x0078 */
L_fn_28063_000067:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    if (cc_e(cpu)) goto L_fn_28063_000070;   /* je 0x0070 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_28063_000075;  /* jne 0x0075 */
L_fn_28063_000070:;
    cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
    goto L_fn_28063_000078;                  /* jmp 0x0078 */
L_fn_28063_000075:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_28063_000078:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_28063_00009E;   /* je 0x009E */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C24))); /* push word ds:[bx+0x6C24] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C22))); /* push word ds:[bx+0x6C22] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_28063_00009E:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_28063_00009F:;
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_28063_000035;   /* jl 0x0035 */
L_fn_28063_0000A4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0xFFFF); /* cmp word ds:[0xBF28], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_28063_000103;   /* je 0x0103 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x57);              /* mov ax, 0x57 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF28)); /* mov ax, word ds:[0xBF28] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x46)); /* add ax, 0x46 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF28] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0xF); /* cmp word ds:[0xBF28], 0xF */
    if (cc_ne(cpu)) goto L_fn_28063_0000E3;  /* jne 0x00E3 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0000E3:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0x23); /* cmp word ds:[0xBF28], 0x23 */
    if (cc_ne(cpu)) goto L_fn_28063_00011B;  /* jne 0x011B */
    mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF28], 0xFFFF */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00F9; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF26], dx */
    goto L_fn_28063_00011B;                  /* jmp 0x011B */
    goto L_fn_28063_00011B;                  /* jmp 0x011B */
L_fn_28063_000103:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_00011B;   /* je 0x011B */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF26), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF26] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF26), 0x0); /* cmp word ds:[0xBF26], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_00011B;  /* jne 0x011B */
    mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0x0)); /* mov word ds:[0xBF28], 0x0 */
L_fn_28063_00011B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x1); /* cmp word ds:[0x6BFA], 0x1 */
    if (cc_e(cpu)) goto L_fn_28063_00013C;   /* je 0x013C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x81);              /* mov ax, 0x81 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_28063_00013C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x3); /* cmp word ds:[0x6BFA], 0x3 */
    if (cc_e(cpu)) goto L_fn_28063_00015D;   /* je 0x015D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x80);              /* mov ax, 0x80 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7A);              /* mov ax, 0x7A */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_28063_00015D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6C1C)); /* push word ds:[0x6C1C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6C1A)); /* push word ds:[0x6C1A] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF2E)); /* mov ax, word ds:[0xBF2E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x40)); /* add ax, 0x40 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF2C)); /* mov ax, word ds:[0xBF2C] */
    mem_write16(cpu, cpu->ds, 0xBF2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), cpu->ax))); /* add word ds:[0xBF2E], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), 0x3); /* cmp word ds:[0xBF2E], 0x3 */
    if (cc_ne(cpu)) goto L_fn_28063_000190;  /* jne 0x0190 */
    mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF2C], 0xFFFF */
    goto L_fn_28063_00019D;                  /* jmp 0x019D */
L_fn_28063_000190:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), 0x1); /* cmp word ds:[0xBF2E], 0x1 */
    if (cc_ne(cpu)) goto L_fn_28063_00019D;  /* jne 0x019D */
    mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0x1)); /* mov word ds:[0xBF2C], 0x1 */
L_fn_28063_00019D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_28063_0001A7;  /* jne 0x01A7 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_0001A7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
    if (cc_e(cpu)) goto L_fn_28063_000222;   /* je 0x0222 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C34))); /* mov si, word ds:[bx+0x6C34] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_28063_0001C6;  /* jne 0x01C6 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
    goto L_fn_28063_0001CA;                  /* jmp 0x01CA */
L_fn_28063_0001C6:;
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xBF32))); /* add si, word ds:[0xBF32] */
L_fn_28063_0001CA:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF30)); /* mov ax, word ds:[0xBF30] */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), cpu->ax))); /* add word ds:[0xBF32], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
    if (cc_l(cpu)) goto L_fn_28063_000206;   /* jl 0x0206 */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF30], 0xFFFF */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_000206:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x0); /* cmp word ds:[0xBF32], 0x0 */
    if (cc_le(cpu)) goto L_fn_28063_000210;  /* jle 0x0210 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_000210:;
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_000222:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF30)); /* mov ax, word ds:[0xBF30] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04)), cpu->ax))); /* add word ds:[bx+0x6C04], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* cmp dx, word ds:[bx+0x6C04] */
    if (cc_le(cpu)) goto L_fn_28063_00029F;  /* jle 0x029F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C04], dx */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27ECA(cpu);                           /* call 0xFE67 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_00029F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04)), 0xC8); /* cmp word ds:[bx+0x6C04], 0xC8 */
    if (cc_l(cpu)) goto L_fn_28063_0002C1;   /* jl 0x02C1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(0xC8)); /* mov word ds:[bx+0x6C04], 0xC8 */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
L_fn_28063_0002C1:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBEF4)); /* mov ax, word ds:[0xBEF4] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_28063_0002DB;   /* je 0x02DB */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_28063_0002D0;  /* jne 0x02D0 */
    goto L_fn_28063_00041C;                  /* jmp 0x041C */
L_fn_28063_0002D0:;
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_ne(cpu)) goto L_fn_28063_0002D8;  /* jne 0x02D8 */
    goto L_fn_28063_0005C9;                  /* jmp 0x05C9 */
L_fn_28063_0002D8:;
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0002DB:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_09054(cpu);                           /* call 0862:0A34 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_28063_000308;  /* jne 0x0308 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x02ED; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4566))); /* push word ds:[bx+-0x4566] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4568))); /* push word ds:[bx+-0x4568] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_000308:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_28063_000323;  /* jne 0x0323 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x031A; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x12)); /* add dx, 0x12 */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    goto L_fn_28063_000332;                  /* jmp 0x0332 */
L_fn_28063_000323:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFC)); /* mov bx, word ds:[0x6BFC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CBC))); /* mov al, byte ds:[bx+0x6CBC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_28063_000332:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27D79(cpu);                           /* call 0xFD16 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BFC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x14); /* cmp word ds:[0x6BFC], 0x14 */
    if (cc_ne(cpu)) goto L_fn_28063_000383;  /* jne 0x0383 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
L_fn_28063_000383:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 0x0); /* cmp word ds:[0xBEF6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0003AD;  /* jne 0x03AD */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x1)); /* mov word ds:[0xBEF4], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x0)); /* mov word ds:[0xBEF8], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEFA, (uint16_t)(0x0)); /* mov word ds:[0xBEFA], 0x0 */
    goto L_fn_28063_000408;                  /* jmp 0x0408 */
L_fn_28063_0003AD:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 0x5); /* cmp word ds:[0xBEF6], 0x5 */
    if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0003C4;  /* jne 0x03C4 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x0)); /* mov word ds:[0x3C5C], 0x0 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0003C4:;
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27E7E(cpu);                           /* call 0xFE1B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE64), 0x0); /* cmp word ds:[0xBE64], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0003E2;  /* jne 0x03E2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E)); /* cmp ax, word ds:[0xBE6E] */
    if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C)); /* cmp dx, word ds:[0xBE6C] */
    if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
L_fn_28063_0003E2:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x6);               /* mov bx, 0x6 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03EB; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFA], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov ax, word ds:[0x6BFA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6C42)); /* cmp ax, word ds:[0x6C42] */
    if (cc_ne(cpu)) goto L_fn_28063_000402;  /* jne 0x0402 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03FC; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFA], dx */
L_fn_28063_000402:;
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
L_fn_28063_000408:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
    if (cc_e(cpu)) goto L_fn_28063_000412;   /* je 0x0412 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_000412:;
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27ECA(cpu);                           /* call 0xFE67 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_00041C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFC)); /* mov ax, word ds:[0x6BFC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1B)); /* add ax, 0x1B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27D79(cpu);                           /* call 0xFD16 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
    if (cc_ne(cpu)) goto L_fn_28063_000470;  /* jne 0x0470 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27ECA(cpu);                           /* call 0xFE67 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_000470:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 0x0); /* cmp word ds:[0xBEF8], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_00047A;   /* je 0x047A */
    goto L_fn_28063_0005BF;                  /* jmp 0x05BF */
L_fn_28063_00047A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_28063_000484;   /* je 0x0484 */
    goto L_fn_28063_0005BF;                  /* jmp 0x05BF */
L_fn_28063_000484:;
    mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x14)); /* mov word ds:[0xBEF8], 0x14 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEFA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBEFA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 0x3); /* cmp word ds:[0xBEFA], 0x3 */
    if (cc_ge(cpu)) goto L_fn_28063_000498;  /* jge 0x0498 */
    goto L_fn_28063_00056F;                  /* jmp 0x056F */
L_fn_28063_000498:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_28063_0004E8;  /* jne 0x04E8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C))); /* sub dx, word ds:[0xBE6C] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E), 16)); /* sbb ax, word ds:[0xBE6E] */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C))); /* add dx, word ds:[0xBE6C] */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E), 16)); /* adc ax, word ds:[0xBE6E] */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(cpu->ax)); /* mov word ds:[0x585C], ax */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(cpu->dx)); /* mov word ds:[0x585A], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0004E8:;
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x2)); /* mov word ds:[0xBEF4], 0x2 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_28025(cpu);                           /* call 0xFFC2 */
    mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x14)); /* mov word ds:[0xBEF8], 0x14 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov bx, word ds:[0x6BFE] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40F0)), 0x0); /* cmp byte ds:[bx+-0x40F0], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_00050C;  /* jne 0x050C */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_00050C:;
    /* Auction seller cash settlement: pays out 90% of final bid (amount * 90 / 100,
     * 10% auction fee) into the 32-bit cash long at ds:0xBAD4 (low) / ds:0xBAD6 (high),
     * mirrored to ds:0x5C3A/0x5C3C and the quarter ledger slot. */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40F0), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x40F0], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6E)); /* mov cx, word ds:[0xBE6E] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6C)); /* mov bx, word ds:[0xBE6C] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x5A);              /* mov ax, 0x5A */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15)), cpu->dx))); /* add word ds:[bx+-0x3B15], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13)), cpu->ax, 16))); /* adc word ds:[bx+-0x3B13], ax */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_00056F:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0578; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFC], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 0x1); /* cmp word ds:[0xBEFA], 0x1 */
    if (cc_ne(cpu)) goto L_fn_28063_00058C;  /* jne 0x058C */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6EFE);            /* mov ax, 0x6EFE */
    goto L_fn_28063_000591;                  /* jmp 0x0591 */
L_fn_28063_00058C:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6F06);            /* mov ax, 0x6F06 */
L_fn_28063_000591:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6E)); /* push word ds:[0xBE6E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6C)); /* push word ds:[0xBE6C] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6EF6);            /* mov ax, 0x6EF6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27C84(cpu);                           /* call 0xFC21 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0005BF:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF8] */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0005C9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x0); /* cmp word ds:[0x6BFC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0005E0;  /* jne 0x05E0 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAAA)); /* push word ds:[0xBAAA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA8)); /* push word ds:[0xBAA8] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0005E0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x5); /* cmp word ds:[0x6BFC], 0x5 */
    if (cc_ne(cpu)) goto L_fn_28063_0005F7;  /* jne 0x05F7 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0005F7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x7); /* cmp word ds:[0x6BFC], 0x7 */
    if (cc_ge(cpu)) goto L_fn_28063_00060A;  /* jge 0x060A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xF0)); /* mov word ss:[bp+-0x2], 0xF0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x35)); /* mov word ss:[bp+-0x4], 0x35 */
    goto L_fn_28063_000614;                  /* jmp 0x0614 */
L_fn_28063_00060A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xE8)); /* mov word ss:[bp+-0x2], 0xE8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x34)); /* mov word ss:[bp+-0x4], 0x34 */
L_fn_28063_000614:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC)); /* push word ds:[0x6BFC] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xEA);              /* mov ax, 0xEA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x11); /* cmp word ds:[0x6BFC], 0x11 */
    if (cc_ne(cpu)) goto L_fn_28063_0006C7;  /* jne 0x06C7 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 0x0); /* cmp word ds:[0xBEF8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0006CD;  /* jne 0x06CD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_28063_0006BE;  /* jne 0x06BE */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
    mem_write16(cpu, cpu->ds, 0xBF2A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF2A], ax */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_24DF9(cpu);                           /* call 234B:1949 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0006BE:;
    /* nop */                                /* nop */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2873B(cpu);                           /* call 0x06D8 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0006C7:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BFC] */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0006CD:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1E440(cpu);                           /* call 1D0A:13A0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2873B(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_2873B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xCE)); /* sub sp, 0xCE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2873B_000014;   /* ja 0x0014 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2873B_000014:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCE)); /* lea ax, word ss:[bp+-0xCE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_000068;                  /* jmp 0x0068 */
L_fn_2873B_00003D:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2873B_000067;   /* je 0x0067 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov bx, word ds:[bx+0x4392] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCE)); /* lea ax, word ss:[bp+-0xCE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x1)); /* mov word ss:[bx], 0x1 */
L_fn_2873B_000067:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_000068:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_00003D;   /* jl 0x003D */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_000095;                  /* jmp 0x0095 */
L_fn_2873B_00007C:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCE)); /* lea ax, word ss:[bp+-0xCE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_2873B_000094;   /* je 0x0094 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x1))); /* add word ss:[bp+-0x8], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0, 16))); /* adc word ss:[bp+-0x6], 0x0 */
L_fn_2873B_000094:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_000095:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp si, word ds:[0x4742] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_00007C;   /* jl 0x007C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(0x7D0);             /* mov dx, 0x7D0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov cx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->cx = (uint16_t)(0x7D0);             /* mov cx, 0x7D0 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, cpu->dx, 16)); /* sbb bx, dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1D4C);            /* mov ax, 0x1D4C */
    { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ds, 0xBE66, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE66], ax */
    mem_write16(cpu, cpu->ds, 0xBE66, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE66), 0x19))); /* add word ds:[0xBE66], 0x19 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D760(cpu);                           /* call 28FF:4770 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2873B_000119;                  /* jmp 0x0119 */
L_fn_2873B_0000ED:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x40F0))); /* mov al, byte ds:[si+-0x40F0] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2873B_000118;  /* jne 0x0118 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_25019(cpu);                           /* call 234B:1B69 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2873B_000118;   /* je 0x0118 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x4104))); /* mov al, byte ds:[si+-0x4104] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2873B_000118;  /* jne 0x0118 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D772(cpu);                           /* call 28FF:4782 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2873B_000118:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_000119:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_2873B_0000ED;   /* jg 0x00ED */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF24), cpu->di); /* cmp word ds:[0xBF24], di */
    if (cc_ge(cpu)) goto L_fn_2873B_00012C;  /* jge 0x012C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF24)); /* mov ax, word ds:[0xBF24] */
    goto L_fn_2873B_00012E;                  /* jmp 0x012E */
L_fn_2873B_00012C:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
L_fn_2873B_00012E:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_000146;                  /* jmp 0x0146 */
L_fn_2873B_000134:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D79A(cpu);                           /* call 28FF:47AA */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea dx, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_000146:;
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000134;   /* jl 0x0134 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D760(cpu);                           /* call 28FF:4770 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_000168;                  /* jmp 0x0168 */
L_fn_2873B_000153:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D772(cpu);                           /* call 28FF:4782 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_000168:;
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000153;   /* jl 0x0153 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_000181;                  /* jmp 0x0181 */
L_fn_2873B_000170:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x40F0)), 0x0); /* cmp byte ds:[si+-0x40F0], 0x0 */
    if (cc_e(cpu)) goto L_fn_2873B_000180;   /* je 0x0180 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D772(cpu);                           /* call 28FF:4782 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_2873B_000180:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_000181:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp si, word ds:[0x4742] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000170;   /* jl 0x0170 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x1E)); /* mov word ds:[0xBEF6], 0x1E */
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF24, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF24), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF24] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D808(cpu);                           /* call 28FF:4818 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2873B_0001A9;  /* jne 0x01A9 */
    goto L_fn_2873B_0002E5;                  /* jmp 0x02E5 */
L_fn_2873B_0001A9:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2D79A(cpu);                           /* call 28FF:47AA */
    mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6BFE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0x0); /* cmp word ds:[0x6BFE], 0x0 */
    if (cc_ge(cpu)) goto L_fn_2873B_0001BB;  /* jge 0x01BB */
    goto L_fn_2873B_0002E5;                  /* jmp 0x02E5 */
L_fn_2873B_0001BB:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6BFE)); /* cmp ax, word ds:[0x6BFE] */
    if (cc_ge(cpu)) goto L_fn_2873B_0001C8;  /* jge 0x01C8 */
    goto L_fn_2873B_0002E5;                  /* jmp 0x02E5 */
L_fn_2873B_0001C8:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov bx, word ds:[0x6BFE] */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4104), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x4104], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x01E1; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4B)); /* add dx, 0x4B */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
    cpu->bx = (uint16_t)(0x1A);              /* mov bx, 0x1A */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov dx, word ds:[bx+0x4552] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov ax, word ds:[bx+0x4550] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ds, 0xBE62, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE62], dx */
    mem_write16(cpu, cpu->ds, 0xBE60, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE60], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x2);               /* mov dx, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* push word ds:[bx+0x4552] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* push word ds:[bx+0x4550] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    mem_write16(cpu, cpu->ds, 0xBE6E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE6E], ax */
    mem_write16(cpu, cpu->ds, 0xBE6C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6C], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17E0D(cpu);                           /* call 13C5:41BD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA6)); /* lea ax, word ss:[bp+-0xA6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_a(cpu)) goto L_fn_2873B_0002B7;   /* ja 0x02B7 */
    if (cc_b(cpu)) goto L_fn_2873B_0002A5;   /* jb 0x02A5 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_ae(cpu)) goto L_fn_2873B_0002B7;  /* jae 0x02B7 */
L_fn_2873B_0002A5:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_2873B_0002C6;                  /* jmp 0x02C6 */
L_fn_2873B_0002B7:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2873B_0002C6:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_2873B_000320;                  /* jmp 0x0320 */
L_fn_2873B_0002E5:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA6)); /* lea ax, word ss:[bp+-0xA6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_28025(cpu);                           /* call 0xF8EA */
    mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x32)); /* mov word ds:[0xBEF6], 0x32 */
L_fn_2873B_000320:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA6)); /* lea ax, word ss:[bp+-0xA6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27C84(cpu);                           /* call 0xF549 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2873B_00033F;   /* ja 0x033F */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2873B_00033F:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_0003B3;                  /* jmp 0x03B3 */
L_fn_2873B_000354:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0C))); /* push word ds:[bx+0x5B0C] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0A))); /* push word ds:[bx+0x5B0A] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B08))); /* push word ds:[bx+0x5B08] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B06))); /* push word ds:[bx+0x5B06] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B04))); /* push word ds:[bx+0x5B04] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
    if (cc_ne(cpu)) goto L_fn_2873B_0003B2;  /* jne 0x03B2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_2873B_0003B2:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_0003B3:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000354;   /* jl 0x0354 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_0003F3;                  /* jmp 0x03F3 */
L_fn_2873B_0003BC:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* mov ax, word ds:[bx+0x6C02] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1E)); /* add ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_0003F3:;
    flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_0003BC;   /* jl 0x03BC */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_e(cpu)) goto L_fn_2873B_000430;   /* je 0x0430 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_b(cpu)) goto L_fn_2873B_00043F;   /* jb 0x043F */
    if (cc_a(cpu)) goto L_fn_2873B_000430;   /* ja 0x0430 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_be(cpu)) goto L_fn_2873B_00043F;  /* jbe 0x043F */
L_fn_2873B_000430:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2873B_00043F:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_00045A;                  /* jmp 0x045A */
L_fn_2873B_000443:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x044C; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C2E], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_00045A:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000443;   /* jl 0x0443 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D591(cpu);                           /* call 1D0A:04F1 */
    mem_write16(cpu, cpu->ds, 0xBF2E, (uint16_t)(0x1)); /* mov word ds:[0xBF2E], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0x1)); /* mov word ds:[0xBF2C], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF28], 0xFFFF */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x047F; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF26], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2873B_000499;  /* jne 0x0499 */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
L_fn_2873B_000499:;
    cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27B39(cpu);                           /* call 0xF3FE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0xFFFF); /* cmp word ds:[0x6BFE], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2873B_0004C1;  /* jne 0x04C1 */
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x1E)); /* mov word ds:[0xBEF6], 0x1E */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2873B(cpu);                           /* call 0x0000 */
L_fn_2873B_0004C1:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


/* Screen enter 27B0:0F6E. The lifter left it after a retf, so the far call missed. */
void fn_28A6E(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28A6E");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2873B_00033F;   /* ja 0x033F */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2873B_00033F:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_0003B3;                  /* jmp 0x03B3 */
L_fn_2873B_000354:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0C))); /* push word ds:[bx+0x5B0C] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0A))); /* push word ds:[bx+0x5B0A] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B08))); /* push word ds:[bx+0x5B08] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B06))); /* push word ds:[bx+0x5B06] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B04))); /* push word ds:[bx+0x5B04] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
    if (cc_ne(cpu)) goto L_fn_2873B_0003B2;  /* jne 0x03B2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BA53(cpu);                           /* call 0B29:07C3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_2873B_0003B2:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_0003B3:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000354;   /* jl 0x0354 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_0003F3;                  /* jmp 0x03F3 */
L_fn_2873B_0003BC:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* mov ax, word ds:[bx+0x6C02] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1E)); /* add ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_0003F3:;
    flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_0003BC;   /* jl 0x03BC */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BCB4(cpu);                           /* call 0B29:0A24 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_e(cpu)) goto L_fn_2873B_000430;   /* je 0x0430 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_b(cpu)) goto L_fn_2873B_00043F;   /* jb 0x043F */
    if (cc_a(cpu)) goto L_fn_2873B_000430;   /* ja 0x0430 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_be(cpu)) goto L_fn_2873B_00043F;  /* jbe 0x043F */
L_fn_2873B_000430:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2873B_00043F:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2873B_00045A;                  /* jmp 0x045A */
L_fn_2873B_000443:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x044C; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C2E], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2873B_00045A:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2873B_000443;   /* jl 0x0443 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D591(cpu);                           /* call 1D0A:04F1 */
    mem_write16(cpu, cpu->ds, 0xBF2E, (uint16_t)(0x1)); /* mov word ds:[0xBF2E], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0x1)); /* mov word ds:[0xBF2C], 0x1 */
    mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF28], 0xFFFF */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x047F; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF26], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2873B_000499;  /* jne 0x0499 */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
L_fn_2873B_000499:;
    cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27B39(cpu);                           /* call 0xF3FE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFE), 0xFFFF); /* cmp word ds:[0x6BFE], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2873B_0004C1;  /* jne 0x04C1 */
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x1E)); /* mov word ds:[0xBEF6], 0x1E */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2873B(cpu);                           /* call 0x0000 */
L_fn_2873B_0004C1:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_28DF1(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28DF1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28DF1_000011;   /* ja 0x0011 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28DF1_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ds, 0xBE5C, (uint16_t)(0x0)); /* mov word ds:[0xBE5C], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C00), 0xFFFF); /* cmp word ds:[0x6C00], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_28DF1_00002A;  /* jne 0x002A */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0x6C00, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C00], ax */
L_fn_28DF1_00002A:;
    mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C4EE(cpu);                           /* call 0B29:125E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F26);            /* mov ax, 0x6F26 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x27B0)); /* mov word ds:[0x97E5], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x563)); /* mov word ds:[0x97E3], 0x563 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x27B0)); /* mov word ds:[0x97ED], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1100)); /* mov word ds:[0x97EB], 0x1100 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x27B0)); /* mov word ds:[0x97F1], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0xF6E)); /* mov word ds:[0x97EF], 0xF6E */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x27B0)); /* mov word ds:[0x97F5], 0x27B0 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x126C)); /* mov word ds:[0x97F3], 0x126C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F32);            /* mov ax, 0x6F32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F3F);            /* mov ax, 0x6F3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F4B);            /* mov ax, 0x6F4B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F58);            /* mov ax, 0x6F58 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F65);            /* mov ax, 0x6F65 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA2, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA2], dx */
    mem_write16(cpu, cpu->ds, 0xBAA0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA0], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F72);            /* mov ax, 0x6F72 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAA6, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAA6], dx */
    mem_write16(cpu, cpu->ds, 0xBAA4, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA4], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F7E);            /* mov ax, 0x6F7E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBAAA, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAAA], dx */
    mem_write16(cpu, cpu->ds, 0xBAA8, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAA8], ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(0x6)); /* mov word ds:[0x5858], 0x6 */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
    if (cc_g(cpu)) goto L_fn_28DF1_000181;   /* jg 0x0181 */
    if (cc_l(cpu)) goto L_fn_28DF1_000178;   /* jl 0x0178 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x1); /* cmp word ds:[0xBAD4], 0x1 */
    if (cc_ae(cpu)) goto L_fn_28DF1_000181;  /* jae 0x0181 */
L_fn_28DF1_000178:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov dx, word ds:[0xBAD6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov ax, word ds:[0xBAD4] */
    goto L_fn_28DF1_000186;                  /* jmp 0x0186 */
L_fn_28DF1_000181:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_28DF1_000186:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x585C)); /* push word ds:[0x585C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x585A)); /* push word ds:[0x585A] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_l(cpu)) goto L_fn_28DF1_0001B3;   /* jl 0x01B3 */
    if (cc_g(cpu)) goto L_fn_28DF1_00019F;   /* jg 0x019F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_be(cpu)) goto L_fn_28DF1_0001B3;  /* jbe 0x01B3 */
L_fn_28DF1_00019F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5858)); /* mov ax, word ds:[0x5858] */
    mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
    mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
    mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
L_fn_28DF1_0001B3:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE5C), 0x0); /* cmp word ds:[0xBE5C], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28DF1_0001E7;  /* jne 0x01E7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0x5); /* cmp word ds:[0x3C5C], 0x5 */
    if (cc_e(cpu)) goto L_fn_28DF1_0001E7;   /* je 0x01E7 */
    mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27B6F(cpu);                           /* call 0xED7E */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0x1); /* cmp byte ds:[0x3E02], 0x1 */
    if (cc_ne(cpu)) goto L_fn_28DF1_0001DD;  /* jne 0x01DD */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6C00)); /* mov ax, word ds:[0x6C00] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
L_fn_28DF1_0001DD:;
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27B0F(cpu);                           /* call 0xED1E */
    mem_write16(cpu, cpu->ds, 0x6C00, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C00], 0xFFFF */
L_fn_28DF1_0001E7:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_28FF0(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_28FF0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x68)); /* sub sp, 0x68 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28FF0_000012;   /* ja 0x0012 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28FF0_000012:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x16C);             /* mov dx, 0x16C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xBF5F, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF5F], dx */
    mem_write16(cpu, cpu->ds, 0xBF5D, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF5D], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBFC9, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFC9], dx */
    mem_write16(cpu, cpu->ds, 0xBFC7, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC7], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7005);            /* mov ax, 0x7005 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FFC);            /* mov ax, 0x6FFC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_ne(cpu)) goto L_fn_28FF0_00006F;  /* jne 0x006F */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7008);            /* mov ax, 0x7008 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_28FF0_0000B9;                  /* jmp 0x00B9 */
L_fn_28FF0_00006F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFC9)); /* push word ds:[0xBFC9] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFC7)); /* push word ds:[0xBFC7] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0x16C);        /* cmp si, 0x16C */
    if (cc_e(cpu)) {
        /* The 91 integers are in the guest buffer. Swap in the rebalanced
         * table when Economy is on. The file on disk is not written. */
        { extern void economy_loaded(CPU *cpu);
          economy_loaded(cpu); }
        goto L_fn_28FF0_0000B9;
    }
    cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7021);            /* mov ax, 0x7021 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68)); /* lea ax, word ss:[bp+-0x68] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68)); /* lea ax, word ss:[bp+-0x68] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28FF0_0000B9:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28FF0_0000D8;   /* ja 0x00D8 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28FF0_0000D8:;
    mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(0x0)); /* mov word ds:[0x6FB4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(0x0)); /* mov word ds:[0x6FB2], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF63], ax */
    mem_write16(cpu, cpu->ds, 0xBF61, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF61], ax */
    mem_write16(cpu, cpu->ds, 0xCCFA, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFA], ax */
    mem_write16(cpu, cpu->ds, 0xCCFC, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFC], ax */
    mem_write16(cpu, cpu->ds, 0xCCFE, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCFE], ax */
    mem_write16(cpu, cpu->ds, 0x6FB0, (uint16_t)(0x0)); /* mov word ds:[0x6FB0], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBFDB, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDB], ax */
    mem_write16(cpu, cpu->ds, 0xBFDD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDD], ax */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(0x0)); /* mov word ds:[0x6FCB], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(0x0)); /* mov word ds:[0x6FC9], 0x0 */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC00B);            /* mov ax, 0xC00B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF4E);            /* mov ax, 0xBF4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_28FF0_0002F2;                  /* jmp 0x02F2 */
L_fn_28FF0_0002D7:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4033], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4035], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_28FF0_0002F2:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_28FF0_0002D7;   /* jl 0x02D7 */
    mem_write8(cpu, cpu->ds, 0xBB37, (uint8_t)(0x1)); /* mov byte ds:[0xBB37], 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBD], ax */
    mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFBB], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0x6FBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBA], ax */
    mem_write16(cpu, cpu->ds, 0x6FB8, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FB8], dx */
    mem_write16(cpu, cpu->ds, 0x6FBE, (uint16_t)(0x0)); /* mov word ds:[0x6FBE], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FBC, (uint16_t)(0x0)); /* mov word ds:[0x6FBC], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_28FF0_00037F;                  /* jmp 0x037F */
L_fn_28FF0_000333:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E), (uint16_t)(0xFFFE)); /* mov word ds:[bx+0x438E], 0xFFFE */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390), (uint16_t)(0x0)); /* mov word ds:[bx+0x4390], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392), (uint16_t)(0xFFFF)); /* mov word ds:[bx+0x4392], 0xFFFF */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394), (uint16_t)(0x0)); /* mov word ds:[bx+0x4394], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4396), (uint16_t)(0x0)); /* mov word ds:[bx+0x4396], 0x0 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_28FF0_00037F:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_28FF0_000333;   /* jl 0x0333 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
    mem_write16(cpu, cpu->ds, 0x6FAE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FAE], ax */
    mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(0x0)); /* mov word ds:[0x6FC2], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(0x0)); /* mov word ds:[0x6FC0], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0x0)); /* mov word ds:[0x6FB6], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0x6FC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FC6], ax */
    mem_write16(cpu, cpu->ds, 0x6FC4, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FC4], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBFBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBF], ax */
    mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC3], ax */
    mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC5], ax */
    mem_write8(cpu, cpu->ds, 0xBFBA, (uint8_t)(0x0)); /* mov byte ds:[0xBFBA], 0x0 */
    mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x0)); /* mov byte ds:[0xBFB9], 0x0 */
    mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(0x0)); /* mov byte ds:[0xBF5C], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBF5A, (uint16_t)(0x0)); /* mov word ds:[0xBF5A], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFB7, (uint16_t)(0x0)); /* mov word ds:[0xBFB7], 0x0 */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D17], ax */
    mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C60], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x4530, (uint16_t)(cpu->ax)); /* mov word ds:[0x4530], ax */
    mem_write16(cpu, cpu->ds, 0x6870, (uint16_t)(cpu->ax)); /* mov word ds:[0x6870], ax */
    mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(0x0)); /* mov word ds:[0xBF9F], 0x0 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF97], ax */
    mem_write16(cpu, cpu->ds, 0xBF99, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF99], ax */
    mem_write16(cpu, cpu->ds, 0xBF9B, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9B], ax */
    mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF9D], ax */
    mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF24, (uint16_t)(0x0)); /* mov word ds:[0xBF24], 0x0 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(cpu->ax)); /* mov word ds:[0x6864], ax */
    mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(cpu->ax)); /* mov word ds:[0x6860], ax */
    mem_write16(cpu, cpu->ds, 0x6862, (uint16_t)(cpu->ax)); /* mov word ds:[0x6862], ax */
    mem_write16(cpu, cpu->ds, 0x5EE1, (uint16_t)(0xFFFF)); /* mov word ds:[0x5EE1], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x685C, (uint16_t)(0x0)); /* mov word ds:[0x685C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(0xFFFF)); /* mov word ds:[0x5852], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(0x0)); /* mov word ds:[0x5856], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(0x0)); /* mov word ds:[0x5854], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5858, (uint16_t)(0xFFFF)); /* mov word ds:[0x5858], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(0x0)); /* mov word ds:[0x585C], 0x0 */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(0x0)); /* mov word ds:[0x585A], 0x0 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


void fn_29462(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_29462");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_29462_000012;   /* ja 0x0012 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_29462_000012:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_033BB(cpu);                           /* call 0000:33BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_29462_00002B;   /* je 0x002B */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_29462_00008A;                  /* jmp 0x008A */
L_fn_29462_00002B:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7051);            /* mov ax, 0x7051 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x8], 0x0 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7053);            /* mov ax, 0x7053 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E49(cpu);                           /* call 0000:5E49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_29462_000087;   /* je 0x0087 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_29462_00008A;                  /* jmp 0x008A */
L_fn_29462_000087:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
L_fn_29462_00008A:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_294F3(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_294F3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_294F3_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_294F3_000013:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF40)); /* mov ax, word ds:[0xBF40] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3E)); /* mov dx, word ds:[0xBF3E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_294F3_00004C;                  /* jmp 0x004C */
L_fn_294F3_000027:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E49(cpu);                           /* call 0000:5E49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_294F3_000047;  /* jne 0x0047 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_294F3_000054;                  /* jmp 0x0054 */
L_fn_294F3_000047:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x4))); /* add word ss:[bp+-0x4], 0x4 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_294F3_00004C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3A)); /* mov ax, word ds:[0xBF3A] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_294F3_000027;   /* jg 0x0027 */
L_fn_294F3_000054:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2954F(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2954F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2954F_000016;   /* ja 0x0016 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2954F_000016:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9AB3)); /* mov ax, word ds:[0x9AB3] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2954F_000025;  /* jne 0x0025 */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_000025:;
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1277C(cpu);                           /* call 10AE:1C9C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    flags_cmp16(cpu, cpu->ax, 0x49);         /* cmp ax, 0x49 */
    if (cc_e(cpu)) goto L_fn_2954F_0000BF;   /* je 0x00BF */
    if (cc_g(cpu)) goto L_fn_2954F_00005F;   /* jg 0x005F */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_2954F_00004F;  /* jne 0x004F */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_00004F:;
    flags_cmp16(cpu, cpu->ax, 0x1C);         /* cmp ax, 0x1C */
    if (cc_ne(cpu)) goto L_fn_2954F_000057;  /* jne 0x0057 */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_000057:;
    flags_cmp16(cpu, cpu->ax, 0x48);         /* cmp ax, 0x48 */
    if (cc_e(cpu)) goto L_fn_2954F_00006F;   /* je 0x006F */
    goto L_fn_2954F_000131;                  /* jmp 0x0131 */
L_fn_2954F_00005F:;
    flags_cmp16(cpu, cpu->ax, 0x50);         /* cmp ax, 0x50 */
    if (cc_e(cpu)) goto L_fn_2954F_000082;   /* je 0x0082 */
    flags_cmp16(cpu, cpu->ax, 0x51);         /* cmp ax, 0x51 */
    if (cc_ne(cpu)) goto L_fn_2954F_00006C;  /* jne 0x006C */
    goto L_fn_2954F_0000F1;                  /* jmp 0x00F1 */
L_fn_2954F_00006C:;
    goto L_fn_2954F_000131;                  /* jmp 0x0131 */
L_fn_2954F_00006F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF34), 0x0); /* cmp word ds:[0xBF34], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2954F_000079;  /* jne 0x0079 */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_000079:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF34), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF34] */
    goto L_fn_2954F_000090;                  /* jmp 0x0090 */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_000082:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF34)); /* cmp ax, word ds:[0xBF34] */
    if (cc_le(cpu)) goto L_fn_2954F_000090;  /* jle 0x0090 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF34), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF34] */
L_fn_2954F_000090:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF34)); /* mov ax, word ds:[0xBF34] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_135BA(cpu);                           /* call 10AE:2ADA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF34)); /* mov ax, word ds:[0xBF34] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_127BB(cpu);                           /* call 10AE:1CDB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_0000BF:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_135BA(cpu);                           /* call 10AE:2ADA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_2954F_000127;                  /* jmp 0x0127 */
L_fn_2954F_0000F1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_135BA(cpu);                           /* call 10AE:2ADA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_2954F_000127:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
    mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF34], ax */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_000131:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_e(cpu)) goto L_fn_2954F_000165;   /* je 0x0165 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07A43(cpu);                           /* call 0693:1113 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07A8F(cpu);                           /* call 0693:115F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2954F_000165;   /* je 0x0165 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_135BA(cpu);                           /* call 10AE:2ADA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_2954F_000165;                  /* jmp 0x0165 */
L_fn_2954F_000165:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_ne(cpu)) goto L_fn_2954F_000170;  /* jne 0x0170 */
    goto L_fn_2954F_00025A;                  /* jmp 0x025A */
L_fn_2954F_000170:;
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_2954F_000180;   /* je 0x0180 */
    flags_cmp16(cpu, cpu->ax, 0x36);         /* cmp ax, 0x36 */
    if (cc_ne(cpu)) goto L_fn_2954F_00017D;  /* jne 0x017D */
    goto L_fn_2954F_0003B4;                  /* jmp 0x03B4 */
L_fn_2954F_00017D:;
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_000180:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF40)); /* push word ds:[0xBF40] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF3E)); /* push word ds:[0xBF3E] */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF34)); /* mov ax, word ds:[0xBF34] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_135BA(cpu);                           /* call 10AE:2ADA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF34)); /* mov ax, word ds:[0xBF34] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_127BB(cpu);                           /* call 10AE:1CDB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_e(cpu)) goto L_fn_2954F_0001CC;   /* je 0x01CC */
    cpu->ax = (uint16_t)(0xAF);              /* mov ax, 0xAF */
    goto L_fn_2954F_0001CF;                  /* jmp 0x01CF */
L_fn_2954F_0001CC:;
    cpu->ax = (uint16_t)(0xAC);              /* mov ax, 0xAC */
L_fn_2954F_0001CF:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x68);              /* mov ax, 0x68 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_e(cpu)) goto L_fn_2954F_0001F2;   /* je 0x01F2 */
    cpu->ax = (uint16_t)(0xB0);              /* mov ax, 0xB0 */
    goto L_fn_2954F_0001F5;                  /* jmp 0x01F5 */
L_fn_2954F_0001F2:;
    cpu->ax = (uint16_t)(0xAD);              /* mov ax, 0xAD */
L_fn_2954F_0001F5:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_e(cpu)) goto L_fn_2954F_000218;   /* je 0x0218 */
    cpu->ax = (uint16_t)(0xB1);              /* mov ax, 0xB1 */
    goto L_fn_2954F_00021B;                  /* jmp 0x021B */
L_fn_2954F_000218:;
    cpu->ax = (uint16_t)(0xAE);              /* mov ax, 0xAE */
L_fn_2954F_00021B:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x0)); /* mov word ds:[0x9ABB], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCD), 0x0); /* cmp word ds:[0x6FCD], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2954F_000242;  /* jne 0x0242 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_000242:;
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_127F8(cpu);                           /* call 10AE:1D18 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x6FCD, (uint16_t)(0x0)); /* mov word ds:[0x6FCD], 0x0 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_00025A:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_2954F_000274;   /* je 0x0274 */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_ne(cpu)) goto L_fn_2954F_000269;  /* jne 0x0269 */
    goto L_fn_2954F_000308;                  /* jmp 0x0308 */
L_fn_2954F_000269:;
    flags_cmp16(cpu, cpu->ax, 0x66);         /* cmp ax, 0x66 */
    if (cc_ne(cpu)) goto L_fn_2954F_000271;  /* jne 0x0271 */
    goto L_fn_2954F_000314;                  /* jmp 0x0314 */
L_fn_2954F_000271:;
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_000274:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_e(cpu)) goto L_fn_2954F_0002D8;   /* je 0x02D8 */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1277C(cpu);                           /* call 10AE:1C9C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA416)); /* cmp ax, word ds:[0xA416] */
    if (cc_ne(cpu)) goto L_fn_2954F_0002B5;  /* jne 0x02B5 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_294F3(cpu);                           /* call 0xFFA4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2954F_0002B5;  /* jne 0x02B5 */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2954F_0002B5:;
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2954F_0002FC;   /* je 0x02FC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF34)); /* push word ds:[0xBF34] */
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2A6EC(cpu);                           /* call 0x119D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    goto L_fn_2954F_0002FC;                  /* jmp 0x02FC */
    goto L_fn_2954F_0002FC;                  /* jmp 0x02FC */
L_fn_2954F_0002D8:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF34), 0xFFFF); /* cmp word ds:[0xBF34], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2954F_0002FC;   /* je 0x02FC */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBF34))); /* add bx, word ds:[0xBF34] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xFF); /* cmp byte es:[bx], 0xFF */
    if (cc_e(cpu)) goto L_fn_2954F_0002FC;   /* je 0x02FC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF34)); /* push word ds:[0xBF34] */
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2B038(cpu);                           /* call 0x1AE9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
L_fn_2954F_0002FC:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13622(cpu);                           /* call 10AE:2B42 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_000308:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13622(cpu);                           /* call 10AE:2B42 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_000314:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x34);              /* mov ax, 0x34 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_135BA(cpu);                           /* call 10AE:2ADA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_2954F_000358;                  /* jmp 0x0358 */
L_fn_2954F_00033F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20); /* cmp byte es:[bx], 0x20 */
    if (cc_ne(cpu)) goto L_fn_2954F_00035C;  /* jne 0x035C */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
    goto L_fn_2954F_000357;                  /* jmp 0x0357 */
    goto L_fn_2954F_00035C;                  /* jmp 0x035C */
L_fn_2954F_000357:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
L_fn_2954F_000358:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_2954F_00033F;  /* jge 0x033F */
L_fn_2954F_00035C:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF34)); /* mov ax, word ds:[0xBF34] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF3E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF3E + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF3E] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x67);              /* mov ax, 0x67 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_135BA(cpu);                           /* call 10AE:2ADA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_127BB(cpu);                           /* call 10AE:1CDB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_0003B4:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF34], ax */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF3E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF3E + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF3E] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    cpu->ax = (uint16_t)(0x66);              /* mov ax, 0x66 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    set_control(cpu);                           /* call 10AE:2C32 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x1); /* cmp word ds:[0x9ABB], 0x1 */
    if (cc_le(cpu)) goto L_fn_2954F_0003F6;  /* jle 0x03F6 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_127BB(cpu);                           /* call 10AE:1CDB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_2954F_0003F6;                  /* jmp 0x03F6 */
L_fn_2954F_0003F6:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2994D(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2994D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2994D_000012;   /* ja 0x0012 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2994D_000012:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_29462(cpu);                           /* call 0xFB15 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2994D_000026;  /* jne 0x0026 */
    goto L_fn_2994D_0000AE;                  /* jmp 0x00AE */
L_fn_2994D_000026:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7051);            /* mov ax, 0x7051 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19801(cpu);                           /* call 195E:0221 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint8_t)(0x0)); /* mov byte es:[bx+0x1E], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBF3A))); /* add bx, word ds:[0xBF3A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF3A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_2994D_0000B1;                  /* jmp 0x00B1 */
L_fn_2994D_0000AE:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_2994D_0000B1:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_29A05(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_29A05");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x304)); /* sub sp, 0x304 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_29A05_000014;   /* ja 0x0014 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_29A05_000014:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C4EE(cpu);                           /* call 0B29:125E */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x705A);            /* mov ax, 0x705A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xBF3C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF3C], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0xC1C);             /* mov dx, 0xC1C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xBF4C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF4C], dx */
    mem_write16(cpu, cpu->ds, 0xBF4A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF4A], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBF44, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF44], dx */
    mem_write16(cpu, cpu->ds, 0xBF42, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF42], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x194);             /* mov dx, 0x194 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xBF48, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF48], dx */
    mem_write16(cpu, cpu->ds, 0xBF46, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF46], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBF40, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF40], dx */
    mem_write16(cpu, cpu->ds, 0xBF3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF3E], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1A], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1C], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBF38, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF38], dx */
    mem_write16(cpu, cpu->ds, 0xBF36, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF36], ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF36)); /* push word ds:[0xBF36] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF44)); /* mov ax, word ds:[0xBF44] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF42)); /* mov dx, word ds:[0xBF42] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
    mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(0x0)); /* mov word ds:[0xBF3A], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FCD, (uint16_t)(0x0)); /* mov word ds:[0x6FCD], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x26], 0xFFFF */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23C)); /* lea ax, word ss:[bp+-0x23C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7063);            /* mov ax, 0x7063 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04158(cpu);                           /* call 0000:4158 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    goto L_fn_29A05_00019B;                  /* jmp 0x019B */
L_fn_29A05_00011E:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x21E)); /* lea ax, word ss:[bp+-0x21E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x22], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x24], ax */
    cpu->ax = (uint16_t)(0x2E);              /* mov ax, 0x2E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* push word ss:[bp+-0x22] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* push word ss:[bp+-0x24] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E0C(cpu);                           /* call 0000:5E0C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1E], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x20], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x1E] */
    if (cc_e(cpu)) goto L_fn_29A05_00018B;   /* je 0x018B */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x20] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* push word ss:[bp+-0x1E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_033F2(cpu);                           /* call 0000:33F2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x64); /* cmp word ss:[bp+-0x4], 0x64 */
    if (cc_ge(cpu)) goto L_fn_29A05_00019B;  /* jge 0x019B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* cmp ax, word ss:[bp+-0x26] */
    if (cc_le(cpu)) goto L_fn_29A05_00016A;  /* jle 0x016A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x26], ax */
L_fn_29A05_00016A:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* push word ss:[bp+-0x22] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* push word ss:[bp+-0x24] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2994D(cpu);                           /* call 0xFF48 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_29A05_00018B;   /* je 0x018B */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x1F))); /* add word ss:[bp+-0x14], 0x1F */
L_fn_29A05_00018B:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23C)); /* lea ax, word ss:[bp+-0x23C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0418B(cpu);                           /* call 0000:418B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_29A05_00019B:;
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_29A05_0001A3;   /* je 0x01A3 */
    RECOMP_TICK(cpu);
    goto L_fn_29A05_00011E;                  /* jmp 0x011E */
L_fn_29A05_0001A3:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF44)); /* mov ax, word ds:[0xBF44] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF42)); /* mov dx, word ds:[0xBF42] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF40)); /* mov ax, word ds:[0xBF40] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3E)); /* mov dx, word ds:[0xBF3E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_29A05_000222;                  /* jmp 0x0222 */
L_fn_29A05_0001E5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov dx, word ss:[bp+-0x14] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x1F))); /* add word ss:[bp+-0x14], 0x1F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x4))); /* add word ss:[bp+-0x18], 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x64); /* cmp word ss:[bp+-0x6], 0x64 */
    if (cc_ge(cpu)) goto L_fn_29A05_00021F;  /* jge 0x021F */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x1)); /* mov byte ss:[bx], 0x1 */
L_fn_29A05_00021F:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_29A05_000222:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF3A)); /* cmp ax, word ds:[0xBF3A] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_29A05_0001E5;   /* jl 0x01E5 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_ne(cpu)) goto L_fn_29A05_000235;  /* jne 0x0235 */
    goto L_fn_29A05_0002C2;                  /* jmp 0x02C2 */
L_fn_29A05_000235:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 0x64); /* cmp word ds:[0xBF3A], 0x64 */
    if (cc_ge(cpu)) goto L_fn_29A05_0002A1;  /* jge 0x02A1 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov dx, word ss:[bp+-0x14] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x4))); /* add word ss:[bp+-0x18], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_29A05_000280;                  /* jmp 0x0280 */
L_fn_29A05_00026B:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2A0)); /* lea ax, word ss:[bp+-0x2A0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_29A05_000286;   /* je 0x0286 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_29A05_000280:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x64); /* cmp word ss:[bp+-0x4], 0x64 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_29A05_00026B;   /* jl 0x026B */
L_fn_29A05_000286:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBF3A))); /* add bx, word ds:[0xBF3A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov al, byte ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF3A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3A)); /* mov ax, word ds:[0xBF3A] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF34], ax */
    goto L_fn_29A05_0002F5;                  /* jmp 0x02F5 */
L_fn_29A05_0002A1:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_29A05_0002F5;                  /* jmp 0x02F5 */
    goto L_fn_29A05_0002F5;                  /* jmp 0x02F5 */
L_fn_29A05_0002C2:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 0x0); /* cmp word ds:[0xBF3A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_29A05_0002EF;  /* jne 0x02EF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xCA);              /* mov ax, 0xCA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_29A05_0002EF:;
    mem_write16(cpu, cpu->ds, 0xBF34, (uint16_t)(0x0)); /* mov word ds:[0xBF34], 0x0 */
L_fn_29A05_0002F5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x82)); /* mov word ss:[bp+-0xA], 0x82 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xFA)); /* mov word ss:[bp+-0x8], 0xFA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(SCREEN_CX);              /* mov dx, 0xA0 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(SCREEN_CY);              /* mov dx, 0x64 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xF)); /* add dx, 0xF */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1EA], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E8), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x1E8], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1F0), (uint16_t)(0x6)); /* mov word ss:[bp+-0x1F0], 0x6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_e(cpu)) goto L_fn_29A05_000362;   /* je 0x0362 */
    cpu->ax = (uint16_t)(0xCD);              /* mov ax, 0xCD */
    goto L_fn_29A05_000365;                  /* jmp 0x0365 */
L_fn_29A05_000362:;
    cpu->ax = (uint16_t)(0xCC);              /* mov ax, 0xCC */
L_fn_29A05_000365:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EC), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x1EC], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1EE], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28), (uint16_t)(0x28FF)); /* mov word ss:[bp+-0x28], 0x28FF */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(0x55F)); /* mov word ss:[bp+-0x2A], 0x55F */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x1E2)); /* lea dx, word ss:[bp+-0x1E2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xE], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_29A05_000415;   /* je 0x0415 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x7)); /* mov word es:[bx], 0x7 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x66)); /* mov word es:[bx+0x2], 0x66 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x210)); /* lea ax, word ss:[bp+-0x210] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ss)); /* mov word es:[bx+0x14], ss */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x19)); /* mov word es:[bx+0xC], 0x19 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E4)), cpu->ax))); /* add word ss:[bp+-0x1E4], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1F0), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1F0)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x1F0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
L_fn_29A05_000415:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x5)); /* mov word es:[bx], 0x5 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x67)); /* mov word es:[bx+0x2], 0x67 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xAA)); /* mov word es:[bx+0x8], 0xAA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x8)); /* add si, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x2)); /* mov word es:[bx+0x2], 0x2 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6)))); /* add ax, word ss:[bp+-0x1E6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* sub ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFEC)); /* add ax, 0xFFEC */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x4)); /* mov word es:[bx+0x2], 0x4 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6)))); /* add ax, word ss:[bp+-0x1E6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* sub ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFEC)); /* add ax, 0xFFEC */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1C)); /* add ax, 0x1C */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_29A05_000549;                  /* jmp 0x0549 */
L_fn_29A05_0004FA:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x16))); /* add word ss:[bp+-0x10], 0x16 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x68)); /* add ax, 0x68 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E6))); /* mov ax, word ss:[bp+-0x1E6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1EA))); /* mov ax, word ss:[bp+-0x1EA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->si)); /* mov word es:[bx+0x6], si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
L_fn_29A05_000549:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x3); /* cmp word ss:[bp+-0x4], 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_29A05_0004FA;   /* jl 0x04FA */
L_fn_29A05_00054F:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1F0)); /* lea ax, word ss:[bp+-0x1F0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    run_dialog(cpu);                           /* call 10AE:1EED */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_29A05_000589;  /* jne 0x0589 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF3C), 0x0); /* cmp word ds:[0xBF3C], 0x0 */
    if (cc_ne(cpu)) goto L_fn_29A05_000589;  /* jne 0x0589 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_29A05_0005B3;                  /* jmp 0x05B3 */
L_fn_29A05_000589:;
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_29A05_0005B3;  /* jne 0x05B3 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x6FCD, (uint16_t)(0x1)); /* mov word ds:[0x6FCD], 0x1 */
    RECOMP_TICK(cpu);
    goto L_fn_29A05_00054F;                  /* jmp 0x054F */
L_fn_29A05_0005B3:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF4C)); /* push word ds:[0xBF4C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF4A)); /* push word ds:[0xBF4A] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF48)); /* push word ds:[0xBF48] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBF46)); /* push word ds:[0xBF46] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* push word ss:[bp+-0x1A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* push word ss:[bp+-0x1C] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_29FEE(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_29FEE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8A)); /* sub sp, 0x8A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_29FEE_000012;   /* ja 0x0012 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_29FEE_000012:;
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x1F);              /* mov ax, 0x1F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x706C);            /* mov ax, 0x706C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05F9D(cpu);                           /* call 0000:5F9D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB2);            /* mov ax, 0x6FB2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCFE);            /* mov ax, 0xCCFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCFC);            /* mov ax, 0xCCFC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCFA);            /* mov ax, 0xCCFA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF61);            /* mov ax, 0xBF61 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB0);            /* mov ax, 0x6FB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFDD);            /* mov ax, 0xBFDD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFDB);            /* mov ax, 0xBFDB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FCB);            /* mov ax, 0x6FCB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC00B);            /* mov ax, 0xC00B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFCB);            /* mov ax, 0xBFCB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB8);            /* mov ax, 0x6FB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBAD4);            /* mov ax, 0xBAD4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5C3A);            /* mov ax, 0x5C3A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FBC);            /* mov ax, 0x6FBC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FAE);            /* mov ax, 0x6FAE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBA96);            /* mov ax, 0xBA96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3C5E);            /* mov ax, 0x3C5E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3C5A);            /* mov ax, 0x3C5A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FC0);            /* mov ax, 0x6FC0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB6);            /* mov ax, 0x6FB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FC4);            /* mov ax, 0x6FC4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFBB);            /* mov ax, 0xBFBB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFBA);            /* mov ax, 0xBFBA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFB9);            /* mov ax, 0xBFB9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF5C);            /* mov ax, 0xBF5C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF5A);            /* mov ax, 0xBF5A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFB7);            /* mov ax, 0xBFB7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFA3);            /* mov ax, 0xBFA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFA1);            /* mov ax, 0xBFA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3D17);            /* mov ax, 0x3D17 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3C60);            /* mov ax, 0x3C60 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF9D);            /* mov ax, 0xBF9D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF9B);            /* mov ax, 0xBF9B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF99);            /* mov ax, 0xBF99 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF97);            /* mov ax, 0xBF97 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFDF);            /* mov ax, 0xBFDF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF65);            /* mov ax, 0xBF65 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FDC);            /* mov ax, 0x6FDC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FC9);            /* mov ax, 0x6FC9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BFE);            /* mov ax, 0x6BFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF24);            /* mov ax, 0xBF24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBEFC);            /* mov ax, 0xBEFC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF4E);            /* mov ax, 0xBF4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5852);            /* mov ax, 0x5852 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5854);            /* mov ax, 0x5854 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5858);            /* mov ax, 0x5858 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x585A);            /* mov ax, 0x585A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_197AD(cpu);                           /* call 195E:01CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2A6EC(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2A6EC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2A6EC_000011;   /* ja 0x0011 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2A6EC_000011:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x7053)); /* mov word ss:[bp+-0x8], 0x7053 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* add bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7075);            /* mov ax, 0x7075 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7081);            /* mov ax, 0x7081 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04A5F(cpu);                           /* call 0000:4A5F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_29FEE(cpu);                           /* call 0xF902 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2A79F(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2A79F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x92)); /* sub sp, 0x92 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2A79F_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2A79F_000013:;
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_290BC(cpu);                           /* call 0xE91D */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1F);              /* mov ax, 0x1F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2E)); /* lea ax, word ss:[bp+-0x2E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x706C);            /* mov ax, 0x706C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E49(cpu);                           /* call 0000:5E49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB2);            /* mov ax, 0x6FB2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCFE);            /* mov ax, 0xCCFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCFC);            /* mov ax, 0xCCFC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCFA);            /* mov ax, 0xCCFA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF61);            /* mov ax, 0xBF61 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB0);            /* mov ax, 0x6FB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFDD);            /* mov ax, 0xBFDD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFDB);            /* mov ax, 0xBFDB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FCB);            /* mov ax, 0x6FCB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC00B);            /* mov ax, 0xC00B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFCB);            /* mov ax, 0xBFCB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB8);            /* mov ax, 0x6FB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBAD4);            /* mov ax, 0xBAD4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5C3A);            /* mov ax, 0x5C3A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FBC);            /* mov ax, 0x6FBC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xA], 0x4384 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0xB91C)); /* mov word ss:[bp+-0xE], 0xB91C */
    goto L_fn_2A79F_000453;                  /* jmp 0x0453 */
L_fn_2A79F_000406:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x14))); /* add word ss:[bp+-0xA], 0x14 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x14))); /* add word ss:[bp+-0xE], 0x14 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2A79F_000453:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2A79F_000406;   /* jl 0x0406 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FAE);            /* mov ax, 0x6FAE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBA96);            /* mov ax, 0xBA96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3C5E);            /* mov ax, 0x3C5E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3C5A);            /* mov ax, 0x3C5A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C5A)); /* cmp ax, word ds:[0x3C5A] */
    if (cc_ne(cpu)) goto L_fn_2A79F_0004EF;  /* jne 0x04EF */
    mem_write16(cpu, cpu->ds, 0x3C5E, (uint16_t)(0x1)); /* mov word ds:[0x3C5E], 0x1 */
L_fn_2A79F_0004EF:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FC0);            /* mov ax, 0x6FC0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FB6);            /* mov ax, 0x6FB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FC4);            /* mov ax, 0x6FC4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFBB);            /* mov ax, 0xBFBB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFBA);            /* mov ax, 0xBFBA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFB9);            /* mov ax, 0xBFB9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF5C);            /* mov ax, 0xBF5C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF5A);            /* mov ax, 0xBF5A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFB7);            /* mov ax, 0xBFB7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFA3);            /* mov ax, 0xBFA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFA1);            /* mov ax, 0xBFA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3D17);            /* mov ax, 0x3D17 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3C60);            /* mov ax, 0x3C60 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF9D);            /* mov ax, 0xBF9D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF9B);            /* mov ax, 0xBF9B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF99);            /* mov ax, 0xBF99 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF97);            /* mov ax, 0xBF97 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFDF);            /* mov ax, 0xBFDF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF65);            /* mov ax, 0xBF65 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FDC);            /* mov ax, 0x6FDC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FC9);            /* mov ax, 0x6FC9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6BFE);            /* mov ax, 0x6BFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF24);            /* mov ax, 0xBF24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBEFC);            /* mov ax, 0xBEFC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBF4E);            /* mov ax, 0xBF4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5852);            /* mov ax, 0x5852 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5854);            /* mov ax, 0x5854 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5858);            /* mov ax, 0x5858 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x585A);            /* mov ax, 0x585A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x92)); /* lea ax, word ss:[bp+-0x92] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xCCFA))); /* add ax, word ds:[0xCCFA] */
    mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF63], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2B038(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2B038");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1E)); /* sub sp, 0x1E */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2B038_000012;   /* ja 0x0012 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2B038_000012:;
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* add bx, word ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7075);            /* mov ax, 0x7075 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1E)); /* lea ax, word ss:[bp+-0x1E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7005);            /* mov ax, 0x7005 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1E)); /* lea ax, word ss:[bp+-0x1E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04591(cpu);                           /* call 0000:4591 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7053);            /* mov ax, 0x7053 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05F65(cpu);                           /* call 0000:5F65 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2B038_000099;   /* je 0x0099 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2B038_000099:;
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_290BC(cpu);                           /* call 0xE084 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2A79F(cpu);                           /* call 0xF767 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_2B038_0000C4;   /* je 0x00C4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov ax, word ds:[0x3C5A] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
L_fn_2B038_0000C4:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0CCD7(cpu);                           /* call 0C6A:0637 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2B10F(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2B10F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x14)); /* sub sp, 0x14 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2B10F_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2B10F_000013:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov dx, word es:[bx+0xC] */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0026; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC7)); /* mov bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)))); /* sub ax, word es:[bx+0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033))); /* mov ax, word ds:[bx+-0x4033] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035))); /* mov dx, word ds:[bx+-0x4035] */
    mem_write16(cpu, cpu->ds, 0xBF58, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF58], ax */
    mem_write16(cpu, cpu->ds, 0xBF56, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF56], dx */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2B10F_00009B;                  /* jmp 0x009B */
L_fn_2B10F_000068:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2B10F_00009A;   /* je 0x009A */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov bx, word ds:[bx+0x4392] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D)), cpu->ax))); /* add word ds:[bx+-0x401D], ax */
L_fn_2B10F_00009A:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2B10F_00009B:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2B10F_000068;   /* jl 0x0068 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov ax, word es:[bx+0x22] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20))); /* mov dx, word es:[bx+0x20] */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFE1], ax */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFDF], dx */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2B10F_0000FF;                  /* jmp 0x00FF */
L_fn_2B10F_0000B9:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D)), 0x0); /* cmp word ds:[bx+-0x401D], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B10F_0000F2;   /* je 0x00F2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov cx, word es:[bx+0x26] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* mov bx, word es:[bx+0x24] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), cpu->ax))); /* add word ds:[0xBFDF], ax */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), cpu->dx, 16))); /* adc word ds:[0xBFE1], dx */
L_fn_2B10F_0000F2:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x401D)), 0x1); /* cmp word ds:[bx+-0x401D], 0x1 */
    if (cc_le(cpu)) goto L_fn_2B10F_0000FE;  /* jle 0x00FE */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2B10F_0000FE:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2B10F_0000FF:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x4742)); /* cmp si, word ds:[0x4742] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2B10F_0000B9;   /* jl 0x00B9 */
    goto L_fn_2B10F_000136;                  /* jmp 0x0136 */
L_fn_2B10F_000107:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A))); /* mov cx, word es:[bx+0x2A] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28))); /* mov bx, word es:[bx+0x28] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), cpu->ax))); /* add word ds:[0xBFDF], ax */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), cpu->dx, 16))); /* adc word ds:[0xBFE1], dx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_2B10F_000136:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2B10F_000107;  /* jne 0x0107 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2B10F_000192;                  /* jmp 0x0192 */
L_fn_2B10F_00013E:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2B10F_000191;   /* je 0x0191 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454E))); /* mov bx, word ds:[bx+0x454E] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2E))); /* mov cx, word es:[bx+0x2E] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov bx, word es:[bx+0x2C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), cpu->ax))); /* add word ds:[0xBFDF], ax */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), cpu->dx, 16))); /* adc word ds:[0xBFE1], dx */
L_fn_2B10F_000191:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2B10F_000192:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2B10F_00013E;   /* jl 0x013E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), 0x0); /* cmp word ds:[0xBFE1], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B10F_0001B1;  /* jne 0x01B1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), 0x64); /* cmp word ds:[0xBFDF], 0x64 */
    if (cc_ne(cpu)) goto L_fn_2B10F_0001B1;  /* jne 0x01B1 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
L_fn_2B10F_0001B1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAC), 0x0); /* cmp word ds:[0x6FAC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B10F_0001C6;  /* jne 0x01C6 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x94))); /* mov ax, word es:[bx+0x94] */
    mem_write16(cpu, cpu->ds, 0xCCF8, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCF8], ax */
    goto L_fn_2B10F_0001D6;                  /* jmp 0x01D6 */
L_fn_2B10F_0001C6:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98))); /* mov ax, word es:[bx+0x98] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, 0x6FAC); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[0x6FAC] */
    mem_write16(cpu, cpu->ds, 0xCCF8, (uint16_t)(cpu->ax)); /* mov word ds:[0xCCF8], ax */
L_fn_2B10F_0001D6:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCF8)); /* mov ax, word ds:[0xCCF8] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x12] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
    if (cc_a(cpu)) goto L_fn_2B10F_0001F9;   /* ja 0x01F9 */
    if (cc_b(cpu)) goto L_fn_2B10F_0001EB;   /* jb 0x01EB */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
    if (cc_ae(cpu)) goto L_fn_2B10F_0001F9;  /* jae 0x01F9 */
L_fn_2B10F_0001EB:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCF8)); /* mov ax, word ds:[0xCCF8] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x12] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
L_fn_2B10F_0001F9:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x2710)); /* mov word ss:[bp+-0x4], 0x2710 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2B10F_00022F;                  /* jmp 0x022F */
L_fn_2B10F_000207:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40B2)), 0x0); /* cmp word ds:[bx+-0x40B2], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B10F_00022E;   /* je 0x022E */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov dx, word es:[bx+0x10] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* add word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax, 16))); /* adc word ss:[bp+-0x2], ax */
L_fn_2B10F_00022E:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2B10F_00022F:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2B10F_000207;   /* jl 0x0207 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov cx, word ss:[bp+-0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x2710);            /* mov dx, 0x2710 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2B10F_0002AA;                  /* jmp 0x02AA */
L_fn_2B10F_000276:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
    if (cc_e(cpu)) goto L_fn_2B10F_0002A9;   /* je 0x02A9 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)), 0x0); /* cmp word ds:[bx+0x4394], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B10F_0002A9;   /* je 0x02A9 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), cpu->ax))); /* add word ss:[bp+-0xE], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
L_fn_2B10F_0002A9:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2B10F_0002AA:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2B10F_000276;   /* jl 0x0276 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_ge(cpu)) goto L_fn_2B10F_0002BC;  /* jge 0x02BC */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    goto L_fn_2B10F_0002E5;                  /* jmp 0x02E5 */
L_fn_2B10F_0002BC:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x0); /* cmp word ss:[bp+-0x10], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B10F_0002E0;   /* je 0x02E0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02C6; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x10] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add ax, word ds:[0xBFC7] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x38))); /* mov ax, word es:[bx+0x38] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    goto L_fn_2B10F_0002E5;                  /* jmp 0x02E5 */
L_fn_2B10F_0002E0:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
L_fn_2B10F_0002E5:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x46))); /* mov ax, word es:[bx+0x46] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x44))); /* mov dx, word es:[bx+0x44] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
    if (cc_b(cpu)) goto L_fn_2B10F_00034A;   /* jb 0x034A */
    if (cc_ne(cpu)) goto L_fn_2B10F_000335;  /* jne 0x0335 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
    if (cc_b(cpu)) goto L_fn_2B10F_00034A;   /* jb 0x034A */
L_fn_2B10F_000335:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4A))); /* mov ax, word es:[bx+0x4A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x48))); /* mov dx, word es:[bx+0x48] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    goto L_fn_2B10F_0003D2;                  /* jmp 0x03D2 */
L_fn_2B10F_00034A:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4E))); /* mov ax, word es:[bx+0x4E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4C))); /* mov dx, word es:[bx+0x4C] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
    if (cc_b(cpu)) goto L_fn_2B10F_000378;   /* jb 0x0378 */
    if (cc_ne(cpu)) goto L_fn_2B10F_000364;  /* jne 0x0364 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
    if (cc_b(cpu)) goto L_fn_2B10F_000378;   /* jb 0x0378 */
L_fn_2B10F_000364:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x52))); /* mov ax, word es:[bx+0x52] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x50))); /* mov dx, word es:[bx+0x50] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    goto L_fn_2B10F_0003D2;                  /* jmp 0x03D2 */
L_fn_2B10F_000378:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x56))); /* mov ax, word es:[bx+0x56] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x54))); /* mov dx, word es:[bx+0x54] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
    if (cc_b(cpu)) goto L_fn_2B10F_0003A6;   /* jb 0x03A6 */
    if (cc_ne(cpu)) goto L_fn_2B10F_000392;  /* jne 0x0392 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
    if (cc_b(cpu)) goto L_fn_2B10F_0003A6;   /* jb 0x03A6 */
L_fn_2B10F_000392:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5A))); /* mov ax, word es:[bx+0x5A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x58))); /* mov dx, word es:[bx+0x58] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    goto L_fn_2B10F_0003D2;                  /* jmp 0x03D2 */
L_fn_2B10F_0003A6:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5E))); /* mov ax, word es:[bx+0x5E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5C))); /* mov dx, word es:[bx+0x5C] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF58)); /* cmp ax, word ds:[0xBF58] */
    if (cc_b(cpu)) goto L_fn_2B10F_0003D2;   /* jb 0x03D2 */
    if (cc_ne(cpu)) goto L_fn_2B10F_0003C0;  /* jne 0x03C0 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBF56)); /* cmp dx, word ds:[0xBF56] */
    if (cc_b(cpu)) goto L_fn_2B10F_0003D2;   /* jb 0x03D2 */
L_fn_2B10F_0003C0:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x62))); /* mov ax, word es:[bx+0x62] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x60))); /* mov dx, word es:[bx+0x60] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
L_fn_2B10F_0003D2:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov cx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
    if (cc_le(cpu)) goto L_fn_2B10F_00046D;  /* jle 0x046D */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xCCFA))); /* add bx, word ds:[0xCCFA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x66))); /* mov ax, word es:[bx+0x66] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x64))); /* mov dx, word es:[bx+0x64] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x0); /* cmp word ds:[0xCCFC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B10F_000452;  /* jne 0x0452 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_a(cpu)) goto L_fn_2B10F_000452;   /* ja 0x0452 */
    if (cc_ne(cpu)) goto L_fn_2B10F_00044A;  /* jne 0x044A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x50); /* cmp word ss:[bp+-0xC], 0x50 */
    if (cc_a(cpu)) goto L_fn_2B10F_000452;   /* ja 0x0452 */
L_fn_2B10F_00044A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x14))); /* add word ss:[bp+-0xC], 0x14 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0, 16))); /* adc word ss:[bp+-0xA], 0x0 */
L_fn_2B10F_000452:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov cx, word ss:[bp+-0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov bx, word ss:[bp+-0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    goto L_fn_2B10F_000479;                  /* jmp 0x0479 */
L_fn_2B10F_00046D:;
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
L_fn_2B10F_000479:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x64)); /* mov word ss:[bp+-0x4], 0x64 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8C)); /* mov ax, word ds:[0x6F8C] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9E))); /* mov dx, word es:[bx+0x9E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9C))); /* mov ax, word es:[bx+0x9C] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
    if (cc_a(cpu)) goto L_fn_2B10F_0004CF;   /* ja 0x04CF */
    if (cc_b(cpu)) goto L_fn_2B10F_0004C7;   /* jb 0x04C7 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
    if (cc_ae(cpu)) goto L_fn_2B10F_0004CF;  /* jae 0x04CF */
L_fn_2B10F_0004C7:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* sub word ss:[bp+-0x4], 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0, 16))); /* sbb word ss:[bp+-0x2], 0x0 */
L_fn_2B10F_0004CF:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8E), 0x0); /* cmp word ds:[0x6F8E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B10F_0004EC;  /* jne 0x04EC */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x152))); /* mov ax, word es:[bx+0x152] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x150))); /* mov dx, word es:[bx+0x150] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* sub word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax, 16))); /* sbb word ss:[bp+-0x2], ax */
    goto L_fn_2B10F_00051C;                  /* jmp 0x051C */
L_fn_2B10F_0004EC:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8E)); /* mov ax, word ds:[0x6F8E] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
    if (cc_le(cpu)) goto L_fn_2B10F_0004FA;  /* jle 0x04FA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    goto L_fn_2B10F_0004FE;                  /* jmp 0x04FE */
L_fn_2B10F_0004FA:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8E)); /* mov ax, word ds:[0x6F8E] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
L_fn_2B10F_0004FE:;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x156))); /* mov dx, word es:[bx+0x156] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x154))); /* mov ax, word es:[bx+0x154] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
L_fn_2B10F_00051C:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov cx, word ss:[bp+-0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2)); /* push word ds:[0x6FC2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0)); /* push word ds:[0x6FC0] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_b(cpu)) goto L_fn_2B10F_00057B;   /* jb 0x057B */
    if (cc_a(cpu)) goto L_fn_2B10F_000574;   /* ja 0x0574 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_be(cpu)) goto L_fn_2B10F_00057B;  /* jbe 0x057B */
L_fn_2B10F_000574:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    goto L_fn_2B10F_00058F;                  /* jmp 0x058F */
L_fn_2B10F_00057B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2)); /* push word ds:[0x6FC2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0)); /* push word ds:[0x6FC0] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
L_fn_2B10F_00058F:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA6))); /* mov dx, word es:[bx+0xA6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA4))); /* mov ax, word es:[bx+0xA4] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->cx = (uint16_t)(0x64);              /* mov cx, 0x64 */
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->ax)); /* sub cx, ax */
    cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, cpu->dx, 16)); /* sbb bx, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2B10F_0005E0;                  /* jmp 0x05E0 */
L_fn_2B10F_0005D4:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), cpu->ax))); /* add word ss:[bp+-0x14], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2B10F_0005E0:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2B10F_0005D4;   /* jl 0x05D4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x0); /* cmp word ss:[bp+-0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B10F_0005F8;  /* jne 0x05F8 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
L_fn_2B10F_0005F8:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B10F_000612;   /* je 0x0612 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9B), 0x0); /* cmp word ds:[0xBF9B], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B10F_000612;  /* jne 0x0612 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(0x0)); /* mov word ds:[0xBFE1], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(0x0)); /* mov word ds:[0xBFDF], 0x0 */
L_fn_2B10F_000612:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x0); /* cmp word ds:[0xCCFC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B10F_000655;  /* jne 0x0655 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16A))); /* mov cx, word es:[bx+0x16A] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x168))); /* mov bx, word es:[bx+0x168] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ds, 0xBFE1, (uint16_t)(cpu->dx)); /* mov word ds:[0xBFE1], dx */
    mem_write16(cpu, cpu->ds, 0xBFDF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFDF], ax */
L_fn_2B10F_000655:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
    if (cc_l(cpu)) goto L_fn_2B10F_000677;   /* jl 0x0677 */
    if (cc_g(cpu)) goto L_fn_2B10F_000669;   /* jg 0x0669 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
    if (cc_be(cpu)) goto L_fn_2B10F_000677;  /* jbe 0x0677 */
L_fn_2B10F_000669:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    goto L_fn_2B10F_00067C;                  /* jmp 0x067C */
L_fn_2B10F_000677:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_2B10F_00067C:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_a(cpu)) goto L_fn_2B10F_0006CE;   /* ja 0x06CE */
    if (cc_b(cpu)) goto L_fn_2B10F_000696;   /* jb 0x0696 */
    flags_cmp16(cpu, cpu->ax, 0x20);         /* cmp ax, 0x20 */
    if (cc_ae(cpu)) goto L_fn_2B10F_0006CE;  /* jae 0x06CE */
L_fn_2B10F_000696:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
    if (cc_l(cpu)) goto L_fn_2B10F_0006B8;   /* jl 0x06B8 */
    if (cc_g(cpu)) goto L_fn_2B10F_0006AA;   /* jg 0x06AA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x1); /* cmp word es:[bx+0x8], 0x1 */
    if (cc_be(cpu)) goto L_fn_2B10F_0006B8;  /* jbe 0x06B8 */
L_fn_2B10F_0006AA:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov dx, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    goto L_fn_2B10F_0006BD;                  /* jmp 0x06BD */
L_fn_2B10F_0006B8:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_2B10F_0006BD:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    goto L_fn_2B10F_0006D1;                  /* jmp 0x06D1 */
L_fn_2B10F_0006CE:;
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
L_fn_2B10F_0006D1:;
    mem_write16(cpu, cpu->ds, 0xBFBF, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFBF], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov ax, word ds:[0xBFE1] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov dx, word ds:[0xBFDF] */
    mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FB2), cpu->dx))); /* add word ds:[0x6FB2], dx */
    mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x6FB4), cpu->ax, 16))); /* adc word ds:[0x6FB4], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov cx, word ds:[0xBFE1] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov bx, word ds:[0xBFDF] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF58)); /* mov dx, word ds:[0xBF58] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF56)); /* mov ax, word ds:[0xBF56] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov bx, word ds:[0xBAD6] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov cx, word ds:[0xBAD4] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->bx)); /* mov word ds:[0xBAD6], bx */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->cx)); /* mov word ds:[0xBAD4], cx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov cx, word ds:[0xBFE1] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov bx, word ds:[0xBFDF] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF58)); /* mov dx, word ds:[0xBF58] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF56)); /* mov ax, word ds:[0xBF56] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov bx, word ds:[0x5C3C] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov cx, word ds:[0x5C3A] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->bx)); /* mov word ds:[0x5C3C], bx */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->cx)); /* mov word ds:[0x5C3A], cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2B864(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2B864");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x78)); /* sub sp, 0x78 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2B864_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2B864_000013:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B864_00003E;   /* je 0x003E */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0x6F88] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x460A] */
L_fn_2B864_00003E:;
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_2B864_000174;                  /* jmp 0x0174 */
L_fn_2B864_000057:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2B864_00016B;                  /* jmp 0x016B */
L_fn_2B864_00005E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2B864_000092;  /* jne 0x0092 */
    goto L_fn_2B864_00016A;                  /* jmp 0x016A */
L_fn_2B864_000092:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_l(cpu)) goto L_fn_2B864_0000CB;   /* jl 0x00CB */
    if (cc_g(cpu)) goto L_fn_2B864_0000A5;   /* jg 0x00A5 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp dx, word ss:[bp+-0x8] */
    if (cc_be(cpu)) goto L_fn_2B864_0000CB;  /* jbe 0x00CB */
L_fn_2B864_0000A5:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bx] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    goto L_fn_2B864_00016A;                  /* jmp 0x016A */
L_fn_2B864_0000CB:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x1); /* cmp word ss:[bx], 0x1 */
    if (cc_le(cpu)) goto L_fn_2B864_0000E1;  /* jle 0x00E1 */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x7085);            /* mov ax, 0x7085 */
    goto L_fn_2B864_0000E6;                  /* jmp 0x00E6 */
L_fn_2B864_0000E1:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x708C);            /* mov ax, 0x708C */
L_fn_2B864_0000E6:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4D))); /* push word ds:[bx+0x5D4D] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4B))); /* push word ds:[bx+0x5D4B] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    cpu->ax = (uint16_t)(0x1B);              /* mov ax, 0x1B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), cpu->ax))); /* sub word ds:[bx+0x6F88], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), cpu->ax))); /* sub word ds:[bx+-0x460A], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
L_fn_2B864_00016A:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2B864_00016B:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
    if (cc_ge(cpu)) goto L_fn_2B864_000174;  /* jge 0x0174 */
    RECOMP_TICK(cpu);
    goto L_fn_2B864_00005E;                  /* jmp 0x005E */
L_fn_2B864_000174:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_2B864_00017B;   /* je 0x017B */
    RECOMP_TICK(cpu);
    goto L_fn_2B864_000057;                  /* jmp 0x0057 */
L_fn_2B864_00017B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4))); /* sub dx, word ds:[0xBAD4] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6), 16)); /* sbb ax, word ds:[0xBAD6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C05), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C05)), cpu->dx))); /* add word ds:[bx+-0x3C05], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C03), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3C03)), cpu->ax, 16))); /* adc word ds:[bx+-0x3C03], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B864_0001E0;   /* je 0x01E0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B864_0001DA;   /* je 0x01DA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6F88] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
    if (cc_e(cpu)) goto L_fn_2B864_0001E0;   /* je 0x01E0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x460A] */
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
L_fn_2B864_0001DA:;
    mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(0x0)); /* mov word ds:[0xBF97], 0x0 */
L_fn_2B864_0001E0:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2BA4A(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2BA4A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2BA4A_000016;   /* ja 0x0016 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2BA4A_000016:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2BA4A_000023;  /* jne 0x0023 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    goto L_fn_2BA4A_000094;                  /* jmp 0x0094 */
L_fn_2BA4A_000023:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x0); /* cmp word ss:[bp+0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2BA4A_00002E;  /* jne 0x002E */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x6], bx */
    goto L_fn_2BA4A_000094;                  /* jmp 0x0094 */
L_fn_2BA4A_00002E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BA4A_000042;   /* je 0x0042 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    goto L_fn_2BA4A_00004E;                  /* jmp 0x004E */
L_fn_2BA4A_000042:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
L_fn_2BA4A_00004E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_2BA4A_000082;                  /* jmp 0x0082 */
L_fn_2BA4A_00005E:;
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_le(cpu)) goto L_fn_2BA4A_00007A;  /* jle 0x007A */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->bx)); /* add cx, bx */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    goto L_fn_2BA4A_000082;                  /* jmp 0x0082 */
L_fn_2BA4A_00007A:;
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add cx, word ss:[bp+-0x2] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add si, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
L_fn_2BA4A_000082:;
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_2BA4A_00005E;   /* jg 0x005E */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BA4A_000091;   /* je 0x0091 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x6], si */
    goto L_fn_2BA4A_000094;                  /* jmp 0x0094 */
L_fn_2BA4A_000091:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x6], cx */
L_fn_2BA4A_000094:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* concession_staff_share (fn_2BAE7), linear 0x2BAE7, is in concession_staff_share.c. */

void fn_2BB56(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2BB56");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x48)); /* sub sp, 0x48 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2BB56_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2BB56_000013:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(0x0)); /* mov word ss:[bp+-0x46], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(0x0)); /* mov word ss:[bp+-0x48], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(0x0)); /* mov word ss:[bp+-0x46], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(0x0)); /* mov word ss:[bp+-0x48], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB2))); /* push word es:[bx+0xB2] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0))); /* push word es:[bx+0xB0] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x32], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x34], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x32] */
    if (cc_ne(cpu)) goto L_fn_2BB56_000056;  /* jne 0x0056 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32), (uint16_t)(0x0)); /* mov word ss:[bp+-0x32], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34), (uint16_t)(0x1)); /* mov word ss:[bp+-0x34], 0x1 */
L_fn_2BB56_000056:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* push word es:[bx+0xAE] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* push word es:[bx+0xAC] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x36], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x38], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F90)); /* mov ax, word ds:[0x6F90] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x40], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40)), 0x0); /* cmp word ss:[bp+-0x40], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2BB56_000085;  /* jne 0x0085 */
    goto L_fn_2BB56_000475;                  /* jmp 0x0475 */
L_fn_2BB56_000085:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2BB56_00046B;                  /* jmp 0x046B */
L_fn_2BB56_00008A:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2BAE7(cpu);                           /* call 0xFF91 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea dx, word ss:[bp+-0x44] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6)), 0x0); /* cmp word ds:[bx+0x6FA6], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_0000D9;   /* je 0x00D9 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea cx, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    goto L_fn_2BB56_0000EF;                  /* jmp 0x00EF */
L_fn_2BB56_0000D9:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
L_fn_2BB56_0000EF:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB2))); /* cmp ax, word es:[bx+0xB2] */
    if (cc_l(cpu)) goto L_fn_2BB56_000137;   /* jl 0x0137 */
    if (cc_g(cpu)) goto L_fn_2BB56_000115;   /* jg 0x0115 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0))); /* cmp dx, word es:[bx+0xB0] */
    if (cc_be(cpu)) goto L_fn_2BB56_000137;  /* jbe 0x0137 */
L_fn_2BB56_000115:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAA))); /* mov ax, word es:[si+0xAA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xA8))); /* mov dx, word es:[si+0xA8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
    goto L_fn_2BB56_0001B5;                  /* jmp 0x01B5 */
L_fn_2BB56_000137:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bx+0x2] */
    if (cc_e(cpu)) goto L_fn_2BB56_00019F;   /* je 0x019F */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* push word ss:[bp+-0x32] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* push word ss:[bp+-0x34] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* push word ss:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* mov dx, word ss:[bp+-0x36] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* mov ax, word ss:[bp+-0x38] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* mov cx, word es:[bx+0xAE] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov bx, word es:[bx+0xAC] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
    cpu->cx = (uint16_t)(flags_sbb(cpu, cpu->cx, cpu->dx, 16)); /* sbb cx, dx */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->si; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->si + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[si+0x2], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, cpu->si, (uint16_t)(cpu->ax)); /* mov word ss:[si], ax */
    goto L_fn_2BB56_0001B5;                  /* jmp 0x01B5 */
L_fn_2BB56_00019F:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
L_fn_2BB56_0001B5:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3A], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A)), 0x0); /* cmp word ss:[bp+-0x3A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2BB56_0001CB;  /* jne 0x01CB */
    goto L_fn_2BB56_0002BA;                  /* jmp 0x02BA */
L_fn_2BB56_0001CB:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea ax, word ss:[bp+-0x44] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01D8; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x3A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3C], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x44)); /* lea ax, word ss:[bp+-0x44] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01EB; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x3A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x3E], dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2E], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x30], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2A], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2C], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C)), 0x0); /* cmp word ss:[bp+-0x3C], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_000231;   /* je 0x0231 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C))); /* mov ax, word ss:[bp+-0x3C] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* mov dx, word ss:[bp+-0x36] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* mov ax, word ss:[bp+-0x38] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C)), cpu->ax))); /* add word ss:[bp+-0x2C], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)), cpu->dx, 16))); /* adc word ss:[bp+-0x2A], dx */
    goto L_fn_2BB56_00023B;                  /* jmp 0x023B */
L_fn_2BB56_000231:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2A], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2C], 0x0 */
L_fn_2BB56_00023B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E)), 0x0); /* cmp word ss:[bp+-0x3E], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_00025C;   /* je 0x025C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C))); /* mov ax, word ss:[bp+-0x3C] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* mov dx, word ss:[bp+-0x36] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* mov ax, word ss:[bp+-0x38] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30)), cpu->ax))); /* add word ss:[bp+-0x30], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E)), cpu->dx, 16))); /* adc word ss:[bp+-0x2E], dx */
    goto L_fn_2BB56_000268;                  /* jmp 0x0268 */
L_fn_2BB56_00025C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* mov ax, word ss:[bp+-0x2A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov dx, word ss:[bp+-0x2C] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2E], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x30], dx */
L_fn_2BB56_000268:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A))); /* mov ax, word ss:[bp+-0x3A] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A))); /* mov ax, word ss:[bp+-0x3A] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E)))); /* sub ax, word ss:[bp+-0x3E] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* mov dx, word ss:[bp+-0x2A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E))); /* mov ax, word ss:[bp+-0x3E] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E))); /* mov dx, word ss:[bp+-0x2E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30))); /* mov ax, word ss:[bp+-0x30] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea cx, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    goto L_fn_2BB56_0002D0;                  /* jmp 0x02D0 */
L_fn_2BB56_0002BA:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
L_fn_2BB56_0002D0:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bx+0x2] */
    if (cc_e(cpu)) goto L_fn_2BB56_000311;   /* je 0x0311 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02ED; recomp_div0("idiv16"); } } /* idiv bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02F9; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea cx, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), cpu->dx, 16))); /* adc word ss:[bx+0x2], dx */
L_fn_2BB56_000311:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE))); /* cmp ax, word es:[bx+0xAE] */
    if (cc_l(cpu)) goto L_fn_2BB56_000359;   /* jl 0x0359 */
    if (cc_g(cpu)) goto L_fn_2BB56_000337;   /* jg 0x0337 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* cmp dx, word es:[bx+0xAC] */
    if (cc_be(cpu)) goto L_fn_2BB56_000359;  /* jbe 0x0359 */
L_fn_2BB56_000337:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAE))); /* mov ax, word es:[si+0xAE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xAC))); /* mov dx, word es:[si+0xAC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
    goto L_fn_2BB56_000389;                  /* jmp 0x0389 */
L_fn_2BB56_000359:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 0x0); /* cmp word ss:[bx+0x2], 0x0 */
    if (cc_g(cpu)) goto L_fn_2BB56_000389;   /* jg 0x0389 */
    if (cc_ne(cpu)) goto L_fn_2BB56_000373;  /* jne 0x0373 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
    if (cc_a(cpu)) goto L_fn_2BB56_000389;   /* ja 0x0389 */
L_fn_2BB56_000373:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word ss:[bx+0x2], 0x0 */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
L_fn_2BB56_000389:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word ss:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov bx, word ss:[bx] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFE1)); /* mov dx, word ds:[0xBFE1] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea cx, word ss:[bp+-0x18] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word ss:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov bx, word ss:[bx] */
    cpu->si = (uint16_t)(cpu->di);           /* mov si, di */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->si; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->si = (uint16_t)(_r); } } /* shl si, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add si, word ds:[0xBFC7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xB6))); /* mov dx, word es:[si+0xB6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0xB4))); /* mov ax, word es:[si+0xB4] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea cx, word ss:[bp+-0x20] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bx+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x20)); /* lea cx, word ss:[bp+-0x20] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub dx, word ss:[bx] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 16)); /* sbb ax, word ss:[bx+0x2] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea cx, word ss:[bp+-0x28] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->cx)); /* add bx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->dx)); /* mov word ss:[bx], dx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46))); /* mov ax, word ss:[bp+-0x46] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov dx, word ss:[bp+-0x48] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, cpu->bx))); /* add dx, word ss:[bx] */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2)), 16)); /* adc ax, word ss:[bx+0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x46], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x48], dx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2BB56_00046B:;
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ge(cpu)) goto L_fn_2BB56_000473;  /* jge 0x0473 */
    RECOMP_TICK(cpu);
    goto L_fn_2BB56_00008A;                  /* jmp 0x008A */
L_fn_2BB56_000473:;
    goto L_fn_2BB56_0004A3;                  /* jmp 0x04A3 */
L_fn_2BB56_000475:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x22], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x24], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x26], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x28], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x46], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x48], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1C], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x20], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
L_fn_2BB56_0004A3:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44)), 0x0); /* cmp word ss:[bp+-0x44], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_000512;   /* je 0x0512 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* mov ax, word ss:[bp+-0x44] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_le(cpu)) goto L_fn_2BB56_0004D5;  /* jle 0x04D5 */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    goto L_fn_2BB56_0004F7;                  /* jmp 0x04F7 */
L_fn_2BB56_0004D5:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* mov ax, word ss:[bp+-0x44] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
L_fn_2BB56_0004F7:;
    mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC5], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x0); /* cmp word ds:[0x6FA6], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_000518;   /* je 0x0518 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFC5), 0x0); /* cmp word ds:[0xBFC5], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2BB56_000518;  /* jne 0x0518 */
    mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(0x1)); /* mov word ds:[0xBFC5], 0x1 */
    goto L_fn_2BB56_000518;                  /* jmp 0x0518 */
    goto L_fn_2BB56_000518;                  /* jmp 0x0518 */
L_fn_2BB56_000512:;
    mem_write16(cpu, cpu->ds, 0xBFC5, (uint16_t)(0x0)); /* mov word ds:[0xBFC5], 0x0 */
L_fn_2BB56_000518:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42)), 0x0); /* cmp word ss:[bp+-0x42], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_000587;   /* je 0x0587 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov ax, word ss:[bp+-0x42] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_le(cpu)) goto L_fn_2BB56_00054A;  /* jle 0x054A */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    goto L_fn_2BB56_00056C;                  /* jmp 0x056C */
L_fn_2BB56_00054A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov ax, word ss:[bp+-0x42] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov dx, word ss:[bp+-0x32] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
L_fn_2BB56_00056C:;
    mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC3], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA), 0x0); /* cmp word ds:[0x6FAA], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_00058D;   /* je 0x058D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFC3), 0x0); /* cmp word ds:[0xBFC3], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2BB56_00058D;  /* jne 0x058D */
    mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(0x1)); /* mov word ds:[0xBFC3], 0x1 */
    goto L_fn_2BB56_00058D;                  /* jmp 0x058D */
    goto L_fn_2BB56_00058D;                  /* jmp 0x058D */
L_fn_2BB56_000587:;
    mem_write16(cpu, cpu->ds, 0xBFC3, (uint16_t)(0x0)); /* mov word ds:[0xBFC3], 0x0 */
L_fn_2BB56_00058D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_00059B;   /* je 0x059B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9B), 0x1); /* cmp word ds:[0xBF9B], 0x1 */
    if (cc_e(cpu)) goto L_fn_2BB56_0005C5;   /* je 0x05C5 */
L_fn_2BB56_00059B:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* mov dx, word ss:[bp+-0x18] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3755), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3755)), cpu->dx))); /* add word ds:[bx+-0x3755], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3753), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3753)), cpu->ax, 16))); /* adc word ds:[bx+-0x3753], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* mov ax, word ss:[bp+-0x1E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* mov dx, word ss:[bp+-0x20] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3935), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3935)), cpu->dx))); /* add word ds:[bx+-0x3935], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3933), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3933)), cpu->ax, 16))); /* adc word ds:[bx+-0x3933], ax */
L_fn_2BB56_0005C5:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov dx, word ss:[bp+-0x14] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3845), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3845)), cpu->dx))); /* add word ds:[bx+-0x3845], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3843), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3843)), cpu->ax, 16))); /* adc word ds:[bx+-0x3843], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* mov ax, word ss:[bp+-0x1A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov dx, word ss:[bp+-0x1C] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A25), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A25)), cpu->dx))); /* add word ds:[bx+-0x3A25], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A23), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A23)), cpu->ax, 16))); /* adc word ds:[bx+-0x3A23], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40))); /* mov ax, word ss:[bp+-0x40] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3575), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x3575], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46))); /* mov ax, word ss:[bp+-0x46] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov dx, word ss:[bp+-0x48] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* add word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* adc word ds:[0x5C3C], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA8), 0x0); /* cmp word ds:[0x6FA8], 0x0 */
    if (cc_e(cpu)) goto L_fn_2BB56_00065C;   /* je 0x065C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov ax, word ds:[0x6FA8] */
    cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_le(cpu)) goto L_fn_2BB56_00063B;  /* jle 0x063B */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    goto L_fn_2BB56_000653;                  /* jmp 0x0653 */
L_fn_2BB56_00063B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov ax, word ds:[0x6FA8] */
    cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
L_fn_2BB56_000653:;
    mem_write16(cpu, cpu->ds, 0xBFC1, (uint16_t)(cpu->ax)); /* mov word ds:[0xBFC1], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2BB56_00065C:;
    mem_write16(cpu, cpu->ds, 0xBFC1, (uint16_t)(0x0)); /* mov word ds:[0xBFC1], 0x0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2BB56_000675;   /* ja 0x0675 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2BB56_000675:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2BB56_0007D4;                  /* jmp 0x07D4 */
L_fn_2BB56_00067A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBE))); /* mov dx, word es:[bx+0xBE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBC))); /* mov ax, word es:[bx+0xBC] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)), cpu->di))); /* sub word ds:[bx+0x6F94], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->di))); /* sub word ds:[bx+-0x461C], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEE))); /* mov dx, word es:[bx+0xEE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEC))); /* mov ax, word es:[bx+0xEC] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* add word ds:[bx+0x6F9A], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), 0x3E7); /* cmp word ds:[bx+0x6F9A], 0x3E7 */
    if (cc_le(cpu)) goto L_fn_2BB56_000723;  /* jle 0x0723 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC19)); /* add ax, 0xFC19 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(0x3E7)); /* mov word ds:[bx+0x6F9A], 0x3E7 */
L_fn_2BB56_000723:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* add word ds:[bx+-0x4616], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), 0x3E7); /* cmp word ds:[bx+-0x4616], 0x3E7 */
    if (cc_le(cpu)) goto L_fn_2BB56_000741;  /* jle 0x0741 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(0x3E7)); /* mov word ds:[bx+-0x4616], 0x3E7 */
L_fn_2BB56_000741:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCA))); /* mov dx, word es:[bx+0xCA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC8))); /* mov ax, word es:[bx+0xC8] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* sub word ds:[bx+0x6F9A], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* sub word ds:[bx+-0x4616], di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x146))); /* mov dx, word es:[bx+0x146] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x144))); /* mov ax, word es:[bx+0x144] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0)), cpu->di))); /* sub word ds:[bx+0x6FA0], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610)), cpu->di))); /* sub word ds:[bx+-0x4610], di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2BB56_0007D4:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    if (cc_ge(cpu)) goto L_fn_2BB56_0007DC;  /* jge 0x07DC */
    RECOMP_TICK(cpu);
    goto L_fn_2BB56_00067A;                  /* jmp 0x067A */
L_fn_2BB56_0007DC:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2C1BE(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C1BE");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C1BE_00000D;   /* ja 0x000D */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C1BE_00000D:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2C1BE_00016C;                  /* jmp 0x016C */
L_fn_2C1BE_000012:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBE))); /* mov dx, word es:[bx+0xBE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xBC))); /* mov ax, word es:[bx+0xBC] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)), cpu->di))); /* sub word ds:[bx+0x6F94], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->di))); /* sub word ds:[bx+-0x461C], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEE))); /* mov dx, word es:[bx+0xEE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xEC))); /* mov ax, word es:[bx+0xEC] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* add word ds:[bx+0x6F9A], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), 0x3E7); /* cmp word ds:[bx+0x6F9A], 0x3E7 */
    if (cc_le(cpu)) goto L_fn_2C1BE_0000BB;  /* jle 0x00BB */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC19)); /* add ax, 0xFC19 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(0x3E7)); /* mov word ds:[bx+0x6F9A], 0x3E7 */
L_fn_2C1BE_0000BB:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* add word ds:[bx+-0x4616], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), 0x3E7); /* cmp word ds:[bx+-0x4616], 0x3E7 */
    if (cc_le(cpu)) goto L_fn_2C1BE_0000D9;  /* jle 0x00D9 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(0x3E7)); /* mov word ds:[bx+-0x4616], 0x3E7 */
L_fn_2C1BE_0000D9:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FAE))); /* add bx, word ds:[0x6FAE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCA))); /* mov dx, word es:[bx+0xCA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC8))); /* mov ax, word es:[bx+0xC8] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)), cpu->di))); /* sub word ds:[bx+0x6F9A], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4616)), cpu->di))); /* sub word ds:[bx+-0x4616], di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0))); /* mov ax, word ds:[bx+0x6FA0] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x146))); /* mov dx, word es:[bx+0x146] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x144))); /* mov ax, word es:[bx+0x144] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA0)), cpu->di))); /* sub word ds:[bx+0x6FA0], di */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4610)), cpu->di))); /* sub word ds:[bx+-0x4610], di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C1BE_00016C:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    if (cc_ge(cpu)) goto L_fn_2C1BE_000174;  /* jge 0x0174 */
    RECOMP_TICK(cpu);
    goto L_fn_2C1BE_000012;                  /* jmp 0x0012 */
L_fn_2C1BE_000174:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2C335(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C335");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x72)); /* sub sp, 0x72 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C335_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C335_000013:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
    if (cc_e(cpu)) goto L_fn_2C335_000029;   /* je 0x0029 */
    mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x0)); /* mov byte ds:[0xBFB9], 0x0 */
L_fn_2C335_000029:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2C335_000053;                  /* jmp 0x0053 */
L_fn_2C335_000032:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2C335_000052;   /* je 0x0052 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), cpu->ax))); /* add word ss:[bp+-0xC], ax */
L_fn_2C335_000052:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C335_000053:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2C335_000032;   /* jl 0x0032 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x0); /* cmp word ss:[bp+-0xC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C335_000061;  /* jne 0x0061 */
    goto L_fn_2C335_0002E6;                  /* jmp 0x02E6 */
L_fn_2C335_000061:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2C335_000071;                  /* jmp 0x0071 */
L_fn_2C335_000065:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), cpu->ax))); /* add word ss:[bp+-0xA], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C335_000071:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2C335_000065;   /* jl 0x0065 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C335_000080;  /* jne 0x0080 */
    goto L_fn_2C335_00022E;                  /* jmp 0x022E */
L_fn_2C335_000080:;
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    goto L_fn_2C335_0000F7;                  /* jmp 0x00F7 */
L_fn_2C335_00009D:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2C335_0000F6;   /* je 0x00F6 */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454A))); /* mov ax, word ds:[bx+0x454A] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[bx+0x4394] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454C))); /* mov bx, word ds:[bx+0x454C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), cpu->ax))); /* add word ss:[bp+-0xE], ax */
L_fn_2C335_0000F6:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C335_0000F7:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2C335_00009D;   /* jl 0x009D */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2C335_000224;                  /* jmp 0x0224 */
L_fn_2C335_000101:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C335_000113;  /* jne 0x0113 */
    goto L_fn_2C335_000223;                  /* jmp 0x0223 */
L_fn_2C335_000113:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFB9), 0x0); /* cmp byte ds:[0xBFB9], 0x0 */
    if (cc_e(cpu)) goto L_fn_2C335_000134;   /* je 0x0134 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
L_fn_2C335_000134:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2C335_000207;                  /* jmp 0x0207 */
L_fn_2C335_000139:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx)); /* cmp ax, word ss:[bx] */
    if (cc_be(cpu)) goto L_fn_2C335_0001D2;  /* jbe 0x01D2 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub ax, word ss:[bx] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x6F94], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* mov ax, word ds:[bx+-0x461C] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub ax, word ss:[bx] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x461C], ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
    goto L_fn_2C335_00020F;                  /* jmp 0x020F */
L_fn_2C335_0001D2:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* sub word ss:[bx], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(0x0)); /* mov word ds:[bx+0x6F94], 0x0 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C335_000207:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    if (cc_ge(cpu)) goto L_fn_2C335_00020F;  /* jge 0x020F */
    RECOMP_TICK(cpu);
    goto L_fn_2C335_000139;                  /* jmp 0x0139 */
L_fn_2C335_00020F:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
    if (cc_e(cpu)) goto L_fn_2C335_000223;   /* je 0x0223 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
L_fn_2C335_000223:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2C335_000224:;
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ge(cpu)) goto L_fn_2C335_00022C;  /* jge 0x022C */
    RECOMP_TICK(cpu);
    goto L_fn_2C335_000101;                  /* jmp 0x0101 */
L_fn_2C335_00022C:;
    goto L_fn_2C335_000233;                  /* jmp 0x0233 */
L_fn_2C335_00022E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
L_fn_2C335_000233:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C335_00023C;  /* jne 0x023C */
    goto L_fn_2C335_0002DA;                  /* jmp 0x02DA */
L_fn_2C335_00023C:;
    mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0), 0x7))); /* add word ds:[0x6FC0], 0x7 */
    mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x6FC2), 0x0, 16))); /* adc word ds:[0x6FC2], 0x0 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x024F; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
    if (cc_e(cpu)) goto L_fn_2C335_000259;   /* je 0x0259 */
    goto L_fn_2C335_0002E6;                  /* jmp 0x02E6 */
L_fn_2C335_000259:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x4); /* cmp word ds:[0x3C5A], 0x4 */
    if (cc_ne(cpu)) goto L_fn_2C335_000263;  /* jne 0x0263 */
    goto L_fn_2C335_0002E6;                  /* jmp 0x02E6 */
L_fn_2C335_000263:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C335_000286;  /* jne 0x0286 */
    cpu->ax = (uint16_t)(0x89);              /* mov ax, 0x89 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_2C335_0002B5;                  /* jmp 0x02B5 */
L_fn_2C335_000286:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x1); /* cmp word ss:[bp+-0xC], 0x1 */
    if (cc_le(cpu)) goto L_fn_2C335_000293;  /* jle 0x0293 */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x7091);            /* mov ax, 0x7091 */
    goto L_fn_2C335_000298;                  /* jmp 0x0298 */
L_fn_2C335_000293:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x7097);            /* mov ax, 0x7097 */
L_fn_2C335_000298:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_2C335_0002B5:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBF5C) | 0x40; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(_r)); } /* or byte ds:[0xBF5C], 0x40 */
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
L_fn_2C335_0002DA:;
    mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(0x0)); /* mov word ds:[0x6FC2], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(0x0)); /* mov word ds:[0x6FC0], 0x0 */
L_fn_2C335_0002E6:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2C621(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C621");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x36)); /* sub sp, 0x36 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C621_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C621_000013:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2C621_000027;                  /* jmp 0x0027 */
L_fn_2C621_000019:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)))); /* add di, word ds:[bx+0x4394] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C621_000027:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2C621_000019;   /* jl 0x0019 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2C621_00012F;                  /* jmp 0x012F */
L_fn_2C621_000031:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)), 0x1); /* cmp word ds:[bx+0x4394], 0x1 */
    if (cc_g(cpu)) goto L_fn_2C621_000044;   /* jg 0x0044 */
    goto L_fn_2C621_00012E;                  /* jmp 0x012E */
L_fn_2C621_000044:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov bx, word ds:[bx+0x4394] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0056; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0068; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    if (cc_le(cpu)) goto L_fn_2C621_000075;  /* jle 0x0075 */
    goto L_fn_2C621_00012E;                  /* jmp 0x012E */
L_fn_2C621_000075:;
    if (cc_l(cpu)) goto L_fn_2C621_00007F;   /* jl 0x007F */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    if (cc_b(cpu)) goto L_fn_2C621_00007F;   /* jb 0x007F */
    goto L_fn_2C621_00012E;                  /* jmp 0x012E */
L_fn_2C621_00007F:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x122))); /* mov ax, word es:[bx+0x122] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x120))); /* mov dx, word es:[bx+0x120] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x009C; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    if (cc_le(cpu)) goto L_fn_2C621_0000A9;  /* jle 0x00A9 */
    goto L_fn_2C621_00012E;                  /* jmp 0x012E */
L_fn_2C621_0000A9:;
    if (cc_l(cpu)) goto L_fn_2C621_0000B0;   /* jl 0x00B0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    if (cc_ae(cpu)) goto L_fn_2C621_00012E;  /* jae 0x012E */
L_fn_2C621_0000B0:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0x4394] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17E0D(cpu);                           /* call 13C5:41BD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x87);              /* mov ax, 0x87 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36)); /* lea ax, word ss:[bp+-0x36] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36)); /* lea ax, word ss:[bp+-0x36] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_2C621_00012E:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C621_00012F:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_ge(cpu)) goto L_fn_2C621_000137;  /* jge 0x0137 */
    RECOMP_TICK(cpu);
    goto L_fn_2C621_000031;                  /* jmp 0x0031 */
L_fn_2C621_000137:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2C75E(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C75E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C75E_000015;   /* ja 0x0015 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C75E_000015:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4384)); /* add ax, 0x4384 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB91C)); /* add ax, 0xB91C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x10] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x10] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C75E_000059;  /* jne 0x0059 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xE], 0xFFFF */
L_fn_2C75E_000059:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C75E_00006F;  /* jne 0x006F */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xE], 0xFFFF */
L_fn_2C75E_00006F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_2C75E_00007F;   /* je 0x007F */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D253(cpu);                           /* call 1D0A:01B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_2C75E_00007F:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2C7E2(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C7E2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C7E2_000016;   /* ja 0x0016 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C7E2_000016:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    cpu->di = (uint16_t)(0x4);               /* mov di, 0x4 */
    goto L_fn_2C7E2_00004B;                  /* jmp 0x004B */
L_fn_2C7E2_00002F:;
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->si))); /* sub word ss:[bp+-0x4], si */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_2C7E2_00004B:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_2C7E2_00002F;   /* jg 0x002F */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2C849(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C849");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x9A)); /* sub sp, 0x9A */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C849_000013;   /* ja 0x0013 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C849_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FC6)); /* cmp ax, word ds:[0x6FC6] */
    if (cc_ge(cpu)) goto L_fn_2C849_000023;  /* jge 0x0023 */
    goto L_fn_2C849_0000CC;                  /* jmp 0x00CC */
L_fn_2C849_000023:;
    if (cc_g(cpu)) goto L_fn_2C849_00002E;   /* jg 0x002E */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6FC4)); /* cmp dx, word ds:[0x6FC4] */
    if (cc_a(cpu)) goto L_fn_2C849_00002E;   /* ja 0x002E */
    goto L_fn_2C849_0000CC;                  /* jmp 0x00CC */
L_fn_2C849_00002E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov cx, word ds:[0x5C3C] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov bx, word ds:[0x5C3A] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x6FC4))); /* sub bx, word ds:[0x6FC4] */
    cpu->cx = (uint16_t)(flags_sbb(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x6FC6), 16)); /* sbb cx, word ds:[0x6FC6] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ds:[0xBFC7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x13E))); /* mov dx, word es:[si+0x13E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x13C))); /* mov ax, word es:[si+0x13C] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_21D62(cpu);                           /* call 202C:1AA2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9A)); /* lea ax, word ss:[bp+-0x9A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9A)); /* lea ax, word ss:[bp+-0x9A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub dx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 16)); /* sbb ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
L_fn_2C849_0000CC:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0x6FC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FC6], ax */
    mem_write16(cpu, cpu->ds, 0x6FC4, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FC4], dx */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x18);              /* mov ax, 0x18 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C7E2(cpu);                           /* call 0xFF99 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C849_0001DB;   /* ja 0x01DB */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C849_0001DB:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x2)); /* sub bx, 0x2 */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
    if (cc_a(cpu)) goto L_fn_2C849_000215;   /* ja 0x0215 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3A74)); /* jmp word cs:[bx+0x3A74] */
      switch (_t) {
        case 0x3A47: goto L_fn_2C849_0001EE;
        case 0x3A4C: goto L_fn_2C849_0001F3;
        case 0x3A6E: goto L_fn_2C849_000215;
        default: recomp_dispatch(cpu, SEG_28FF, _t); return;
      } }
L_fn_2C849_0001EE:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_2C849_000217;                  /* jmp 0x0217 */
L_fn_2C849_0001F3:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
    if (cc_e(cpu)) goto L_fn_2C849_00020E;   /* je 0x020E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5A], ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2CA18(cpu);                           /* call 0x01CF */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov ax, word ds:[0x3C5A] */
    mem_write16(cpu, cpu->ds, 0x3C5E, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5E], ax */
    goto L_fn_2C849_000217;                  /* jmp 0x0217 */
L_fn_2C849_00020E:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_2C849_000217;                  /* jmp 0x0217 */
    goto L_fn_2C849_000217;                  /* jmp 0x0217 */
L_fn_2C849_000215:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_2C849_000217:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->cl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3A))); /* cmp cl, byte ds:[si+0x3A] */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->ch, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x3A))); /* cmp ch, byte ss:[bp+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->dl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75))); /* cmp dl, byte ds:[di+-0x75] */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA0)); /* sub sp, 0xA0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2C849_000241;   /* ja 0x0241 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C849_000241:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF61)); /* mov ax, word ds:[0xBF61] */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x024D; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x3], 0x1 */
    goto L_fn_2C849_0004AC;                  /* jmp 0x04AC */
L_fn_2C849_000259:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBF5C)); /* mov al, byte ds:[0xBF5C] */
    { uint8_t _r = cpu->al & mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)); flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, byte ss:[bp+-0x3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2C849_000268;   /* je 0x0268 */
    goto L_fn_2C849_0004A9;                  /* jmp 0x04A9 */
L_fn_2C849_000268:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0271; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    if (cc_l(cpu)) goto L_fn_2C849_00027B;   /* jl 0x027B */
    goto L_fn_2C849_0004A9;                  /* jmp 0x04A9 */
L_fn_2C849_00027B:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, cpu->bx, 0x7);          /* cmp bx, 0x7 */
    if (cc_be(cpu)) goto L_fn_2C849_00028B;  /* jbe 0x028B */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_00028B:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3D14)); /* jmp word cs:[bx+0x3D14] */
      switch (_t) {
        case 0x3AEB: goto L_fn_2C849_000292;
        case 0x3B30: goto L_fn_2C849_0002D7;
        case 0x3CFB: goto L_fn_2C849_0004A2;
        case 0x3BE4: goto L_fn_2C849_00038B;
        case 0x3CC1: goto L_fn_2C849_000468;
        default: recomp_dispatch(cpu, SEG_28FF, _t); return;
      } }
L_fn_2C849_000292:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8E), 0x0); /* cmp word ds:[0x6F8E], 0x0 */
    if (cc_e(cpu)) goto L_fn_2C849_00029C;   /* je 0x029C */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_00029C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
    if (cc_ne(cpu)) goto L_fn_2C849_0002A8;  /* jne 0x02A8 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_0002A8:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02B8; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x8B)); /* add dx, 0x8B */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_0002D7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x8); /* cmp word ds:[0xBF63], 0x8 */
    if (cc_ge(cpu)) goto L_fn_2C849_0002E1;  /* jge 0x02E1 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_0002E1:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8C)); /* mov ax, word ds:[0x6F8C] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9E))); /* mov dx, word es:[bx+0x9E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9C))); /* mov ax, word es:[bx+0x9C] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
    if (cc_be(cpu)) goto L_fn_2C849_000305;  /* jbe 0x0305 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_000305:;
    if (cc_b(cpu)) goto L_fn_2C849_000310;   /* jb 0x0310 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
    if (cc_b(cpu)) goto L_fn_2C849_000310;   /* jb 0x0310 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_000310:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2C849_000383;                  /* jmp 0x0383 */
L_fn_2C849_000331:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2C849_00037D;                  /* jmp 0x037D */
L_fn_2C849_000335:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)), cpu->dx))); /* sub word ds:[bx+0x6F94], dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->dx))); /* sub word ds:[bx+-0x461C], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C849_00037D:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2C849_000335;   /* jl 0x0335 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2C849_000383:;
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2C849_000331;   /* jl 0x0331 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_00038B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0xA); /* cmp word ds:[0xBF63], 0xA */
    if (cc_ge(cpu)) goto L_fn_2C849_000395;  /* jge 0x0395 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_000395:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
    if (cc_e(cpu)) goto L_fn_2C849_00039F;   /* je 0x039F */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_00039F:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x03A8; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14A))); /* cmp dx, word es:[bx+0x14A] */
    if (cc_le(cpu)) goto L_fn_2C849_0003BB;  /* jle 0x03BB */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_0003BB:;
    if (cc_l(cpu)) goto L_fn_2C849_0003C7;   /* jl 0x03C7 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x148))); /* cmp ax, word es:[bx+0x148] */
    if (cc_b(cpu)) goto L_fn_2C849_0003C7;   /* jb 0x03C7 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_0003C7:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x03D0; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_2C849_00045F;                  /* jmp 0x045F */
L_fn_2C849_0003DC:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_ne(cpu)) goto L_fn_2C849_0003E3;  /* jne 0x03E3 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_2C849_0003E3:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2C849_00045E;   /* je 0x045E */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17E0D(cpu);                           /* call 13C5:41BD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C75E(cpu);                           /* call 0xFF15 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_00045E:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2C849_00045F:;
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    if (cc_e(cpu)) goto L_fn_2C849_000466;   /* je 0x0466 */
    RECOMP_TICK(cpu);
    goto L_fn_2C849_0003DC;                  /* jmp 0x03DC */
L_fn_2C849_000466:;
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_000468:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x687B)); /* mov ax, word ds:[0x687B] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp dx, word ds:[0xBAD6] */
    if (cc_g(cpu)) goto L_fn_2C849_0004A2;   /* jg 0x04A2 */
    if (cc_l(cpu)) goto L_fn_2C849_00047A;   /* jl 0x047A */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp ax, word ds:[0xBAD4] */
    if (cc_ae(cpu)) goto L_fn_2C849_0004A2;  /* jae 0x04A2 */
L_fn_2C849_00047A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAC), 0x3); /* cmp word ds:[0x6FAC], 0x3 */
    if (cc_ge(cpu)) goto L_fn_2C849_0004A2;  /* jge 0x04A2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xE5);              /* mov ax, 0xE5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
    goto L_fn_2C849_0004A2;                  /* jmp 0x04A2 */
L_fn_2C849_0004A2:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBF5C) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(_r)); } /* or byte ds:[0xBF5C], al */
L_fn_2C849_0004A9:;
    { uint8_t _v = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3), (uint8_t)(_r)); } } /* shl byte ss:[bp+-0x3], 0x1 */
L_fn_2C849_0004AC:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)), 0x20); /* cmp byte ss:[bp+-0x3], 0x20 */
    if (cc_a(cpu)) goto L_fn_2C849_0004B5;   /* ja 0x04B5 */
    RECOMP_TICK(cpu);
    goto L_fn_2C849_000259;                  /* jmp 0x0259 */
L_fn_2C849_0004B5:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    recomp_dispatch(cpu, 0x2CD4, 0x0); return; /* tail-jmp 0x02CD40 */ /* jmp 0x04F7 */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)) ^ cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(_r)); } /* xor byte ss:[bp+di], bh */
    cpu->flags |= FLAG_IF;                   /* sti */
    flags_cmp8(cpu, cpu->al, 0xE4);          /* cmp al, 0xE4 */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
    flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
    flags_cmp8(cpu, cpu->al, 0xC1);          /* cmp al, 0xC1 */
    flags_cmp8(cpu, cpu->al, 0x39);          /* cmp al, 0x39 */
    cpu->al = (uint8_t)(port_in8(cpu, 0x3D)); /* in al, 0x3D */
    if (cc_a(cpu)) goto L_fn_2C849_0004D6;   /* ja 0x04D6 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2C849_0004D6:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2C849_0004E8;  /* jne 0x04E8 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17777(cpu);                           /* call 13C5:3B27 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17257(cpu);                           /* call 13C5:3607 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2C849_0004E8:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x2); /* cmp word ds:[0x3C5A], 0x2 */
    if (cc_e(cpu)) goto L_fn_2C849_0004F6;   /* je 0x04F6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x7); /* cmp word ds:[0x3C5A], 0x7 */
    if (cc_ne(cpu)) goto L_fn_2C849_0004FB;  /* jne 0x04FB */
L_fn_2C849_0004F6:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D591(cpu);                           /* call 1D0A:04F1 */
L_fn_2C849_0004FB:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2CA18(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CA18");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2CA18_00000C;   /* ja 0x000C */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2CA18_00000C:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x2)); /* sub bx, 0x2 */
    flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
    if (cc_a(cpu)) goto L_fn_2CA18_000046;   /* ja 0x0046 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3A74)); /* jmp word cs:[bx+0x3A74] */
      switch (_t) {
        case 0x3A47: goto L_fn_2CA18_00001F;
        case 0x3A4C: goto L_fn_2CA18_000024;
        case 0x3A6E: goto L_fn_2CA18_000046;
        default: recomp_dispatch(cpu, SEG_28FF, _t); return;
      } }
L_fn_2CA18_00001F:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
L_fn_2CA18_000024:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
    if (cc_e(cpu)) goto L_fn_2CA18_00003F;   /* je 0x003F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
    mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5A], ax */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2CA18(cpu);                           /* call 0x0000 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov ax, word ds:[0x3C5A] */
    mem_write16(cpu, cpu->ds, 0x3C5E, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5E], ax */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
L_fn_2CA18_00003F:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
    goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
L_fn_2CA18_000046:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_2CA18_000048:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->cl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3A))); /* cmp cl, byte ds:[si+0x3A] */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    flags_cmp8(cpu, cpu->ch, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x3A))); /* cmp ch, byte ss:[bp+0x3A] */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    recomp_dispatch(cpu, 0x2CA7, 0x5); return; /* fallthrough 0x02CA75 */
}

void fn_2CA76(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CA76");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA0)); /* sub sp, 0xA0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2CA76_000014;   /* ja 0x0014 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2CA76_000014:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF61)); /* mov ax, word ds:[0xBF61] */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0020; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x3], 0x1 */
    goto L_fn_2CA76_00027F;                  /* jmp 0x027F */
L_fn_2CA76_00002C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBF5C)); /* mov al, byte ds:[0xBF5C] */
    { uint8_t _r = cpu->al & mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)); flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, byte ss:[bp+-0x3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2CA76_00003B;   /* je 0x003B */
    goto L_fn_2CA76_00027C;                  /* jmp 0x027C */
L_fn_2CA76_00003B:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0044; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
    if (cc_l(cpu)) goto L_fn_2CA76_00004E;   /* jl 0x004E */
    goto L_fn_2CA76_00027C;                  /* jmp 0x027C */
L_fn_2CA76_00004E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, cpu->bx, 0x7);          /* cmp bx, 0x7 */
    if (cc_be(cpu)) goto L_fn_2CA76_00005E;  /* jbe 0x005E */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_00005E:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3D14)); /* jmp word cs:[bx+0x3D14] */
      switch (_t) {
        case 0x3AEB: goto L_fn_2CA76_000065;
        case 0x3B30: goto L_fn_2CA76_0000AA;
        case 0x3CFB: goto L_fn_2CA76_000275;
        case 0x3BE4: goto L_fn_2CA76_00015E;
        case 0x3CC1: goto L_fn_2CA76_00023B;
        default: recomp_dispatch(cpu, SEG_28FF, _t); return;
      } }
L_fn_2CA76_000065:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8E), 0x0); /* cmp word ds:[0x6F8E], 0x0 */
    if (cc_e(cpu)) goto L_fn_2CA76_00006F;   /* je 0x006F */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_00006F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
    if (cc_ne(cpu)) goto L_fn_2CA76_00007B;  /* jne 0x007B */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_00007B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x008B; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x8B)); /* add dx, 0x8B */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_0000AA:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x8); /* cmp word ds:[0xBF63], 0x8 */
    if (cc_ge(cpu)) goto L_fn_2CA76_0000B4;  /* jge 0x00B4 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_0000B4:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8C)); /* mov ax, word ds:[0x6F8C] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9E))); /* mov dx, word es:[bx+0x9E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9C))); /* mov ax, word es:[bx+0x9C] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
    if (cc_be(cpu)) goto L_fn_2CA76_0000D8;  /* jbe 0x00D8 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_0000D8:;
    if (cc_b(cpu)) goto L_fn_2CA76_0000E3;   /* jb 0x00E3 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
    if (cc_b(cpu)) goto L_fn_2CA76_0000E3;   /* jb 0x00E3 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_0000E3:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2CA76_000156;                  /* jmp 0x0156 */
L_fn_2CA76_000104:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2CA76_000150;                  /* jmp 0x0150 */
L_fn_2CA76_000108:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)), cpu->dx))); /* sub word ds:[bx+0x6F94], dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->dx))); /* sub word ds:[bx+-0x461C], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2CA76_000150:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2CA76_000108;   /* jl 0x0108 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2CA76_000156:;
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2CA76_000104;   /* jl 0x0104 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_00015E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0xA); /* cmp word ds:[0xBF63], 0xA */
    if (cc_ge(cpu)) goto L_fn_2CA76_000168;  /* jge 0x0168 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_000168:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
    if (cc_e(cpu)) goto L_fn_2CA76_000172;   /* je 0x0172 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_000172:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x017B; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14A))); /* cmp dx, word es:[bx+0x14A] */
    if (cc_le(cpu)) goto L_fn_2CA76_00018E;  /* jle 0x018E */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_00018E:;
    if (cc_l(cpu)) goto L_fn_2CA76_00019A;   /* jl 0x019A */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x148))); /* cmp ax, word es:[bx+0x148] */
    if (cc_b(cpu)) goto L_fn_2CA76_00019A;   /* jb 0x019A */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_00019A:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01A3; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_2CA76_000232;                  /* jmp 0x0232 */
L_fn_2CA76_0001AF:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_ne(cpu)) goto L_fn_2CA76_0001B6;  /* jne 0x01B6 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_2CA76_0001B6:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2CA76_000231;   /* je 0x0231 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17E0D(cpu);                           /* call 13C5:41BD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C75E(cpu);                           /* call 0xFCE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_000231:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2CA76_000232:;
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    if (cc_e(cpu)) goto L_fn_2CA76_000239;   /* je 0x0239 */
    RECOMP_TICK(cpu);
    goto L_fn_2CA76_0001AF;                  /* jmp 0x01AF */
L_fn_2CA76_000239:;
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_00023B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x687B)); /* mov ax, word ds:[0x687B] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp dx, word ds:[0xBAD6] */
    if (cc_g(cpu)) goto L_fn_2CA76_000275;   /* jg 0x0275 */
    if (cc_l(cpu)) goto L_fn_2CA76_00024D;   /* jl 0x024D */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp ax, word ds:[0xBAD4] */
    if (cc_ae(cpu)) goto L_fn_2CA76_000275;  /* jae 0x0275 */
L_fn_2CA76_00024D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAC), 0x3); /* cmp word ds:[0x6FAC], 0x3 */
    if (cc_ge(cpu)) goto L_fn_2CA76_000275;  /* jge 0x0275 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xE5);              /* mov ax, 0xE5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
L_fn_2CA76_000275:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
    { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBF5C) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(_r)); } /* or byte ds:[0xBF5C], al */
L_fn_2CA76_00027C:;
    { uint8_t _v = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3), (uint8_t)(_r)); } } /* shl byte ss:[bp+-0x3], 0x1 */
L_fn_2CA76_00027F:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)), 0x20); /* cmp byte ss:[bp+-0x3], 0x20 */
    if (cc_a(cpu)) goto L_fn_2CA76_000288;   /* ja 0x0288 */
    RECOMP_TICK(cpu);
    goto L_fn_2CA76_00002C;                  /* jmp 0x002C */
L_fn_2CA76_000288:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    recomp_dispatch(cpu, 0x2CD4, 0x0); return; /* tail-jmp 0x02CD40 */ /* jmp 0x02CA */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)) ^ cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(_r)); } /* xor byte ss:[bp+di], bh */
    cpu->flags |= FLAG_IF;                   /* sti */
    flags_cmp8(cpu, cpu->al, 0xE4);          /* cmp al, 0xE4 */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
    flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
    flags_cmp8(cpu, cpu->al, 0xC1);          /* cmp al, 0xC1 */
    recomp_dispatch(cpu, 0x2CD1, 0x3); return; /* fallthrough 0x02CD13 */
}

void fn_2CD14(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CD14");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2CD14_00000B;   /* ja 0x000B */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2CD14_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2CD14_00001D;  /* jne 0x001D */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17777(cpu);                           /* call 13C5:3B27 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17257(cpu);                           /* call 13C5:3607 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2CD14_00001D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x2); /* cmp word ds:[0x3C5A], 0x2 */
    if (cc_e(cpu)) goto L_fn_2CD14_00002B;   /* je 0x002B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x7); /* cmp word ds:[0x3C5A], 0x7 */
    if (cc_ne(cpu)) goto L_fn_2CD14_000030;  /* jne 0x0030 */
L_fn_2CD14_00002B:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D591(cpu);                           /* call 1D0A:04F1 */
L_fn_2CD14_000030:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

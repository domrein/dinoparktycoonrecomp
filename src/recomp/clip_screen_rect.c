/*
 * clip_screen_rect.c - cleaned body of fn_0FDC1 (linear 0x0FDC1).
 *
 * Far call. After push bp and a one-word local: a byte at bp+6, x at
 * bp+8, y at bp+0xA, width at bp+0xC, height at bp+0xE. retf drops the
 * return (SP += 4). There is no direct caller in the lift.
 *
 * Rejects a rectangle whose y is signed-above 199, whose x is
 * signed-above 319, or whose x+width or y+height is signed-below 0.
 * Otherwise trims height to 200-y when y+height is signed-above 200,
 * and width to 320-x when x+width is signed-above 320. The 199/319
 * tests and the 200/320 trims are not the same bound. They stay.
 *
 * Then it calls one graphics-driver slot. Mode word ds:[0xA27E] nonzero
 * calls ds:[0xA29E]. Mode 0 calls ds:[0xA2A2] when the byte argument is
 * 0, and ds:[0xA2B2] otherwise. See docs/examples/fn_0FDC1.md.
 *
 * The name clip_screen_rect is inferred from the 199/319 reject, the
 * 200/320 trim, and the blit-slot call. There is no symbol. fn_0FDC1
 * stays a one-line shim. The dispatch entry for 0x0FDC1 points at
 * clip_screen_rect.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_0FDC1(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0FDC1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FDC1_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FDC1_000019:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0xC7); /* cmp word ss:[bp+0xA], 0xC7 */
//     if (cc_le(cpu)) goto L_fn_0FDC1_000023;  /* jle 0x0023 */
//     goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
// L_fn_0FDC1_000023:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     if (cc_ge(cpu)) goto L_fn_0FDC1_00002E;  /* jge 0x002E */
//     goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
// L_fn_0FDC1_00002E:;
//     flags_cmp16(cpu, cpu->si, 0x13F);        /* cmp si, 0x13F */
//     if (cc_le(cpu)) goto L_fn_0FDC1_000037;  /* jle 0x0037 */
//     goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
// L_fn_0FDC1_000037:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     if (cc_ge(cpu)) goto L_fn_0FDC1_000040;  /* jge 0x0040 */
//     goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
// L_fn_0FDC1_000040:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_0FDC1_000054;  /* jle 0x0054 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* sub ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xE], ax */
// L_fn_0FDC1_000054:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_le(cpu)) goto L_fn_0FDC1_000064;  /* jle 0x0064 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_0FDC1_000064:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0FDC1_0000DF;   /* je 0x00DF */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FDC1_000079;  /* jne 0x0079 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     goto L_fn_0FDC1_000086;                  /* jmp 0x0086 */
// L_fn_0FDC1_000079:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
// L_fn_0FDC1_000086:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0FDC1_000097;  /* jne 0x0097 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x8);               /* mov bx, 0x8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0F0B; cpu->ip = 0x0093; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
// L_fn_0FDC1_000097:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_0FDC1_0000A8;  /* jne 0x00A8 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0F0B; cpu->ip = 0x00A4; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
// L_fn_0FDC1_0000A8:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0FDC1_0000B9;  /* jne 0x00B9 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0F0B; cpu->ip = 0x00B5; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
// L_fn_0FDC1_0000B9:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA29E; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA29E] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FDC1_0000DF:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0FDC1_000109;  /* jne 0x0109 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     { uint16_t _o=0xA2A2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2A2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0FDC1_000109:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _o=0xA2B2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2B2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
// L_fn_0FDC1_00012C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }


static void retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void epilogue(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf(cpu);
}

/* The divisors are the immediates 8, 4, and 2, so the lift's div0 path
 * is unreachable. cwd and idiv leave the flags alone; the add sets them. */
static void add_x_remainder(CPU *cpu, uint16_t divisor)
{
    int32_t n;
    int16_t d;
    long long q;

    cpu->ax = cpu->si;
    cpu->bx = divisor;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    d = (int16_t)cpu->bx;
    q = d ? (long long)n / d : 0;
    if (d && q >= -32768 && q <= 32767) {
        cpu->ax = (uint16_t)(int16_t)q;
        cpu->dx = (uint16_t)(int16_t)((long long)n % d);
    }
    cpu->di = flags_add16(cpu, cpu->di, cpu->dx);
}

static void call_slot(CPU *cpu, uint16_t slot, uint16_t drop)
{
    uint16_t off = mem_read16(cpu, cpu->ds, slot);
    uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2));

    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, seg, off);
    cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

/* neg / sbb ax, ax / inc. Stores 1 when the byte is 0, else 0. */
static uint8_t zero_to_one(CPU *cpu, uint16_t value)
{
    int carry;

    cpu->ax = value;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);
    cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
    carry = (cpu->flags & FLAG_CF) != 0;
    cpu->ax = flags_add16(cpu, cpu->ax, 1);
    if (carry)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
    return cpu->al;
}

void clip_screen_rect(CPU *cpu)
{
    uint16_t y;
    uint8_t arg;

    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("clip_screen_rect");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 2);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->di = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0F0B);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), SCREEN_BOTTOM);
    if (!cc_le(cpu))
        goto reject;
    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    cpu->ax = y;
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
    if (!cc_ge(cpu))
        goto reject;
    flags_cmp16(cpu, cpu->si, SCREEN_RIGHT);
    if (!cc_le(cpu))
        goto reject;
    cpu->ax = cpu->si;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->di);
    if (!cc_ge(cpu))
        goto reject;

    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    cpu->ax = y;
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
    flags_cmp16(cpu, cpu->ax, SCREEN_H);
    if (!cc_le(cpu)) {
        cpu->ax = SCREEN_H;
        cpu->ax = flags_sub16(cpu, cpu->ax, y);
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), cpu->ax);
    }
    cpu->ax = cpu->si;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->di);
    flags_cmp16(cpu, cpu->ax, SCREEN_W);
    if (!cc_le(cpu)) {
        cpu->ax = SCREEN_W;
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si);
        cpu->di = cpu->ax;
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0);
    if (!cc_e(cpu)) {
        arg = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
        flags_cmp8(cpu, arg, 0);
        if (!cc_ne(cpu)) {
            cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
            mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 1), cpu->al);
        } else {
            cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
            cpu->ah = 0;
            mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 1), zero_to_one(cpu, cpu->ax));
        }

        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 1);
        if (!cc_ne(cpu))
            add_x_remainder(cpu, 8);
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 4);
        if (!cc_ne(cpu))
            add_x_remainder(cpu, 4);
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 2);
        if (!cc_ne(cpu))
            add_x_remainder(cpu, 2);

        cpu->ax = 0;
        flags_logic16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
        push16(cpu, cpu->di);
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
        push16(cpu, cpu->si);
        cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 1));
        cpu->ah = 0;
        push16(cpu, cpu->ax);
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
        push16(cpu, cpu->si);
        cpu->ax = 2;
        push16(cpu, cpu->ax);
        call_slot(cpu, 0xA29E, 0x12);
        epilogue(cpu);
        return;
    }

    arg = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    flags_cmp8(cpu, arg, 0);
    if (!cc_ne(cpu)) {
        cpu->ax = 0;
        flags_logic16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
        push16(cpu, cpu->di);
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
        push16(cpu, cpu->si);
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
        push16(cpu, cpu->si);
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5));
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3));
        call_slot(cpu, 0xA2A2, 0x12);
        epilogue(cpu);
        return;
    }

    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
    push16(cpu, cpu->di);
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
    push16(cpu, cpu->si);
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5));
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
    push16(cpu, cpu->si);
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1));
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF));
    call_slot(cpu, 0xA2B2, 0x14);
reject:
    epilogue(cpu);
}

void fn_0FDC1(CPU *cpu) { clip_screen_rect(cpu); }

/*
 * draw_hline.c - cleaned body of fn_0A379 (linear 0x0A379).
 *
 * Far. Entry 091D:11A9. Two far calls of that entry are in the image,
 * from fn_0F7A8 and fn_0F905. Each pushes six words, calls, then adds
 * 0xC to SP. Neither reads a register after the call.
 *
 * [bp+0xA] and [bp+0xC] are the two x endpoints. They are ordered as
 * unsigned values. The inclusive span is (higher - lower) + 1 in 16
 * bits, so the pair 0 and 0xFFFF has span 0 and draws nothing.
 * [bp+0xE] is y. [bp+0x10] supplies the color. Only its low byte is
 * used.
 *
 * [bp+6]/[bp+8] is a far pointer. When the segment is 0 this is a
 * screen line: ES is the first window segment at cs:[0x2E], and DI is
 * the lower x plus the low 16 bits of y * 0x140. That multiply is a
 * real MUL. The span is then rep stosb of the color byte. cs:[0x1C]
 * is left alone. 0x140 was not widened. The screen path does not
 * hardcode 0xA000.
 *
 * When the segment is not 0 this is a bitmap line. The word at the far
 * pointer is the stride. DI starts 4 bytes past that pointer. y times
 * the stride is a real MUL. If the high word is not 0, ES gains 0x1000
 * once. It does not gain the high word times 0x1000. The low word is
 * then normalized to a paragraph, and the lower x plus the pointer
 * offset is added to the nibble with a 16-bit add that is not
 * normalized again. The span is stored at cs:[0x1C]. AX and BX are
 * pushed around that normalize so the words they leave below SP match
 * the lift. An odd span writes one leading byte with stosb, then the
 * remaining pairs are rep stosw of the color byte in both halves of AX.
 *
 * stosb and stosw honor DF. A word store still writes its high byte at
 * the next higher address; DF only changes DI afterwards.
 *
 * The opening mov ds/es, 0x3020 is overwritten before either segment is
 * used for a load or a store, so the cleaned body does not repeat it.
 * An unreachable nop between the high-word test and the ES bump is
 * omitted. Both branches jump over it.
 *
 * On the screen path AX ends as the color with AH cleared, BX is the
 * span, and DX is the high 16 bits of y * 0x140. On the bitmap path AX
 * is the color byte in both halves, BX is the lower x plus the pointer
 * offset, and DX is 0 or the bitmap segment plus 0x1000. CX ends 0.
 * SI, DI, ES, DS, and BP are popped back. CS stays SEG_091D. retf does
 * not write cpu->cs.
 *
 * src/recomp/fn_0A379_test.c runs a verbatim lifted copy beside this body.
 *
 * The name draw_hline is inferred from painting a horizontal span.
 * fn_0A379 is a one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0A379(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0A379");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
//     flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
//     if (cc_b(cpu)) goto L_fn_0A379_00001E;   /* jb 0x001E */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
// L_fn_0A379_00001E:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0A379_000086;   /* je 0x0086 */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->bx)); /* mov word cs:[0x1C], bx */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_0A379_000043;  /* jne 0x0043 */
//     goto L_fn_0A379_00004B;                  /* jmp 0x004B */
//     /* nop */                                /* nop */
// L_fn_0A379_000043:;
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
// L_fn_0A379_00004B:;
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
//     cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
//     flags_logic16(cpu, cpu->cx & 0x1);       /* test cx, 0x1 */
//     if (cc_e(cpu)) goto L_fn_0A379_00007C;   /* je 0x007C */
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
// L_fn_0A379_00007C:;
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0A379_000086:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->cx = (uint16_t)(0x140);             /* mov cx, 0x140 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2E)); /* mov ax, word cs:[0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void shr1(CPU *cpu, uint16_t *reg)
{
    uint16_t v = *reg;
    uint16_t result = (uint16_t)(v >> 1);
    int carry = v & 1;
    int overflow = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (carry ? FLAG_CF : 0) |
        (overflow ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    *reg = result;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void stosb(CPU *cpu)
{
    mem_write8(cpu, cpu->es, cpu->di, cpu->al);
    cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
}

static void stosw(CPU *cpu)
{
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
    cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -2 : 2));
}

static void rep_stosb(CPU *cpu)
{
    while (cpu->cx != 0) {
        cpu->cx--;
        stosb(cpu);
    }
}

static void rep_stosw(CPU *cpu)
{
    while (cpu->cx != 0) {
        cpu->cx--;
        stosw(cpu);
    }
}

void draw_hline(CPU *cpu)
{
    uint16_t x0, x1, lower, span, y, far_seg, far_off, stride;
    uint32_t product;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("draw_hline");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    x0 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    x1 = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    if (x0 < x1) {
        lower = x0;
        span = (uint16_t)(x1 - x0 + 1);
    } else {
        lower = x1;
        span = (uint16_t)(x0 - x1 + 1);
    }
    cpu->bx = span;

    far_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    if (far_seg == 0) {
        product = (uint32_t)y * SCREEN_W;
        cpu->di = lower;
        cpu->di = flags_add16(cpu, cpu->di, (uint16_t)product);
        cpu->dx = (uint16_t)(product >> 16);
        cpu->ax = mem_read16(cpu, SEG_091D, 0x2E);
        cpu->es = cpu->ax;
        cpu->cx = span;
        cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
        cpu->ah = 0;
        flags_logic8(cpu, cpu->ah);
        rep_stosb(cpu);
    } else {
        mem_write16(cpu, SEG_091D, 0x1C, span);
        far_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
        cpu->es = far_seg;
        cpu->di = far_off;
        stride = mem_read16(cpu, cpu->es, cpu->di);
        cpu->di = (uint16_t)(cpu->di + 4);
        product = (uint32_t)y * stride;
        cpu->ax = (uint16_t)product;
        if ((uint16_t)(product >> 16) != 0) {
            cpu->dx = (uint16_t)(cpu->es + 0x1000);
            cpu->es = cpu->dx;
        } else {
            cpu->dx = 0;
        }
        cpu->bx = (uint16_t)(lower + cpu->di);
        cpu->di = cpu->ax;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->bx);
        cpu->es = (uint16_t)(cpu->es + (uint16_t)((cpu->di & 0xFFF0) >> 4));
        cpu->di = (uint16_t)(cpu->di & 0xF);
        cpu->bx = pop16(cpu);
        cpu->ax = pop16(cpu);
        cpu->di = flags_add16(cpu, cpu->di, cpu->bx);
        cpu->cx = mem_read16(cpu, SEG_091D, 0x1C);
        cpu->al = (uint8_t)mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
        cpu->ah = cpu->al;
        if (cpu->cx & 1)
            stosb(cpu);
        shr1(cpu, &cpu->cx);
        rep_stosw(cpu);
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_0A379(CPU *cpu) { draw_hline(cpu); }

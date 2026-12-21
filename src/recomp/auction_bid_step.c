/*
 * auction_bid_step.c - cleaned body of fn_27ECA (linear 0x27ECA).
 *
 * Near call, entry 27B0:031A. No arguments. Frame of 0x64 bytes:
 *   ss:[bp-0x64] char text[0x64] (message buffer)
 * Called from fn_28063 (auction, recomp_013.c), three sites.
 *
 *   ds:0xBEF4 = 0; ds:0xBEF6 = 0x19
 *   previous bid ds:0xBE6C/0xBE6E = current bid ds:0xBE68/0xBE6A (int32)
 *   bid = bid * 105 / 100 / 50 * 50   (fn_0163F multiply, fn_01736
 *         unsigned 32-bit divide): +5 %, rounded down to a multiple of $50
 *   if bid == previous bid: bid += 50
 *   sprintf(text, "%s $%ld from the %s.  %s $%ld?" (ds:0x6ED7),
 *           phrase ds:0x6CB0[rand % 3] ("Do I hear" ...), fn_27E31(...),
 *           phrase ds:0x6CA4[rand % 3] ("We have a bid of" ...),
 *           bid, previous bid)
 *   fn_27C84(text)
 *   if bid > working cash ds:0xBAD4: fn_0BF31(8, 0)   (bid button off)
 *   else if ds:0x6BFA != 7:          fn_0BF31(8, 1)   (bid button on)
 *   ds:0x6C42 = ds:0x6BFA
 *
 * The lifted body continues after its retf into a second routine (stack
 * check, fn_0BF31(1, 0), fn_0BF31(5, 0), fn_0BF31(8, 0), fn_1C27D). No
 * jump reaches it and it has no dispatch entry, so it is unreachable from
 * this entry; it is kept verbatim after the return.
 *
 * The name auction_bid_step is inferred from behavior (balance survey:
 * "Auction: 5% bid step"). fn_27ECA is a one-line shim.
 *
 * src/recomp/fn_27ECA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
// Old lifted code, kept for review:
//
// void fn_27ECA(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27ECA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x64)); /* sub sp, 0x64 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27ECA_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27ECA_000011:;
//     mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x19)); /* mov word ds:[0xBEF6], 0x19 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     mem_write16(cpu, cpu->ds, 0xBE6E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE6E], ax */
//     mem_write16(cpu, cpu->ds, 0xBE6C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6C], dx */
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     cpu->bx = (uint16_t)(0x69);              /* mov bx, 0x69 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov dx, word ds:[0xBE6A] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov ax, word ds:[0xBE68] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
//     mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
//     mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x32);              /* mov dx, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01736(cpu);                           /* call 0000:1736 */
//     mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
//     mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6A], dx */
//     mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E)); /* cmp ax, word ds:[0xBE6E] */
//     if (cc_ne(cpu)) goto L_fn_27ECA_0000A7;  /* jne 0x00A7 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C)); /* cmp dx, word ds:[0xBE6C] */
//     if (cc_ne(cpu)) goto L_fn_27ECA_0000A7;  /* jne 0x00A7 */
//     mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE68), 0x32))); /* add word ds:[0xBE68], 0x32 */
//     mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBE6A), 0x0, 16))); /* adc word ds:[0xBE6A], 0x0 */
// L_fn_27ECA_0000A7:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6A)); /* push word ds:[0xBE6A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE68)); /* push word ds:[0xBE68] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00B8; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CB2))); /* push word ds:[bx+0x6CB2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CB0))); /* push word ds:[bx+0x6CB0] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA)); /* push word ds:[0x6BFA] */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27E31(cpu);                           /* call 0xFF67 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6E)); /* push word ds:[0xBE6E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6C)); /* push word ds:[0xBE6C] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00E6; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
//     cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CA6))); /* push word ds:[bx+0x6CA6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CA4))); /* push word ds:[bx+0x6CA4] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6ED7);            /* mov ax, 0x6ED7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x1C)); /* add sp, 0x1C */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64)); /* lea ax, word ss:[bp+-0x64] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27C84(cpu);                           /* call 0xFDBA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
//     if (cc_b(cpu)) goto L_fn_27ECA_00013A;   /* jb 0x013A */
//     if (cc_a(cpu)) goto L_fn_27ECA_000129;   /* ja 0x0129 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
//     if (cc_be(cpu)) goto L_fn_27ECA_00013A;  /* jbe 0x013A */
// L_fn_27ECA_000129:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_27ECA_000151;                  /* jmp 0x0151 */
// L_fn_27ECA_00013A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
//     if (cc_e(cpu)) goto L_fn_27ECA_000151;   /* je 0x0151 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_27ECA_000151:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov ax, word ds:[0x6BFA] */
//     mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C42], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27ECA_000166;   /* ja 0x0166 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27ECA_000166:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1C27D(cpu);                           /* call 1B5D:0CAD */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x27ECA. */
void auction_bid_step(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27ECA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x64)); /* sub sp, 0x64 */
    stack_check(cpu, SEG_27B0);

    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x0)); /* mov word ds:[0xBEF4], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(0x19)); /* mov word ds:[0xBEF6], 0x19 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    mem_write16(cpu, cpu->ds, 0xBE6E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE6E], ax */
    mem_write16(cpu, cpu->ds, 0xBE6C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBE6C], dx */
    /* bid = bid * 105 / 100 / 50 * 50 (unsigned 32-bit) */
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
    /* if the bid did not change, raise it by $50 */
    mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE68], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E)); /* cmp ax, word ds:[0xBE6E] */
    if (cc_e(cpu)) {                 /* jne 0x00A7 */
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C)); /* cmp dx, word ds:[0xBE6C] */
        if (cc_e(cpu)) {             /* jne 0x00A7 */
            mem_write16(cpu, cpu->ds, 0xBE68, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE68), 0x32))); /* add word ds:[0xBE68], 0x32 */
            mem_write16(cpu, cpu->ds, 0xBE6A, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBE6A), 0x0, 16))); /* adc word ds:[0xBE6A], 0x0 */
        }
    }

    /* message: random phrase, species, new bid, previous bid */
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

    /* bid button: off if bid > working cash, else on unless ds:0x6BFA == 7 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_b(cpu)) {                 /* jb 0x013A */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
        if (!cc_e(cpu)) {            /* je 0x0151 */
            cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
            fn_0BF31(cpu);                           /* call 0B29:0CA1 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        }
    } else if (cc_a(cpu)) {          /* ja 0x0129 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
        fn_0BF31(cpu);                           /* call 0B29:0CA1 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    } else {
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
        if (!cc_be(cpu)) {           /* jbe 0x013A */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
            fn_0BF31(cpu);                           /* call 0B29:0CA1 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        } else {
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
            if (!cc_e(cpu)) {        /* je 0x0151 */
                cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
                fn_0BF31(cpu);                           /* call 0B29:0CA1 */
                cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
            }
        }
    }

    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov ax, word ds:[0x6BFA] */
    mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(cpu->ax)); /* mov word ds:[0x6C42], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                 /* retf */
    return;

    /* Unreachable tail: a second routine decoded after the retf. Kept
    * verbatim so behavior matches the lift even if it were entered. */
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

/* 0x27ECA: address shim for existing call sites. */
void fn_27ECA(CPU *cpu) { auction_bid_step(cpu); }

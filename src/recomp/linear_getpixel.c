/*
 * linear_getpixel.c - cleaned body of fn_0A34C (linear 0x0A34C).
 *
 * Far call, two words: x at bp+6, y at bp+8. retf drops the return
 * (SP += 4). There is no direct caller in the lift.
 *
 * Returns the byte at A000:(y * 0x140 + x), zero-extended in AX. Only
 * the low 16 bits of the multiply are added to x, so the offset wraps.
 * DX keeps the high half. The stride is the immediate 0x140, not
 * cs:[0x2C]. See docs/examples/fn_0A34C.md.
 *
 * The image also loads DS and ES with 0x3020 and then replaces both
 * before any read. Those two moves are omitted. The pops still restore
 * the caller's DS and ES.
 *
 * The name linear_getpixel is inferred from that byte read. There is no
 * symbol. fn_0A34C stays as a one-line shim; the dispatch entry for
 * 0x0A34C points at linear_getpixel.
 */
#include "gen/recomp_all.h"
#include "screen.h"

static void retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0A34C(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0A34C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->cx = (uint16_t)(0x140);             /* mov cx, 0x140 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
//     cpu->bx = (uint16_t)(0xA000);            /* mov bx, 0xA000 */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void linear_getpixel(CPU *cpu)
{
    uint16_t x, y;
    uint32_t prod;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("linear_getpixel");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    x = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    y = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8));
    cpu->bx = x;
    cpu->ax = y;
    cpu->cx = SCREEN_W;
    prod = (uint32_t)cpu->ax * cpu->cx;
    cpu->ax = (uint16_t)prod;
    cpu->dx = (uint16_t)(prod >> 16);
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (cpu->dx ? (FLAG_CF | FLAG_OF) : 0);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    cpu->di = cpu->bx;
    cpu->bx = 0xA000;
    cpu->es = cpu->bx;
    cpu->al = mem_read8(cpu, cpu->es, cpu->di);
    cpu->ah = 0;
    flags_logic8(cpu, cpu->ah);

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf(cpu);
}

void fn_0A34C(CPU *cpu) { linear_getpixel(cpu); }

/*
 * auction_bidding_continues.c - cleaned body of fn_27E7E (linear 0x27E7E, 27B0:037E).
 *
 * Near call (push cs / call), no arguments, no frame. Stack check.
 * Called from animate_auction_scene (fn_28063) in the bidding phase when the
 * timer is 5; the caller picks a bidding pen when ds:[0xBE64] != 0 or the
 * current bid equals the final bid.
 *
 *   ds:[0xBE64] = 1
 *   if ds:[0x6C42] (lots taken) == 7:
 *     r = rand() (fn_01B4D); if r % 100 >= ds:[0xBE66] (signed):
 *       ds:[0xBE64] = 0; return r / 100
 *   if current bid ds:[0xBE68/0xBE6A] > start bid ds:[0xBE60/0xBE62]
 *   (unsigned 32-bit): ds:[0xBE64] = 0
 *   return ds:[0xBE6A]
 *
 * The name auction_bidding_continues is inferred from behavior. fn_27E7E is
 * a one-line shim.
 *
 * src/recomp/fn_27E7E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27E7E(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27E7E");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27E7E_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27E7E_00000B:;
//     mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x1)); /* mov word ds:[0xBE64], 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_27E7E_000030;  /* jne 0x0030 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE66)); /* cmp dx, word ds:[0xBE66] */
//     if (cc_l(cpu)) goto L_fn_27E7E_000030;   /* jl 0x0030 */
//     mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_27E7E_000030:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE62)); /* cmp ax, word ds:[0xBE62] */
//     if (cc_b(cpu)) goto L_fn_27E7E_00004B;   /* jb 0x004B */
//     if (cc_a(cpu)) goto L_fn_27E7E_000045;   /* ja 0x0045 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE60)); /* cmp dx, word ds:[0xBE60] */
//     if (cc_be(cpu)) goto L_fn_27E7E_00004B;  /* jbe 0x004B */
// L_fn_27E7E_000045:;
//     mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
// L_fn_27E7E_00004B:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define BID_GOES_ON    0xBE64
#define AUCTION_PRICE  0xBE66
#define START_BID_LO   0xBE60
#define START_BID_HI   0xBE62
#define CUR_BID_LO     0xBE68
#define CUR_BID_HI     0xBE6A
#define LOTS_TAKEN     0x6C42

/* Linear 0x27E7E. */
void auction_bidding_continues(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27E7E");
    stack_check(cpu, SEG_27B0);
    mem_write16(cpu, cpu->ds, BID_GOES_ON, 0x1);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LOTS_TAKEN), 0x7);
    if (cc_e(cpu)) {
        /* Last lot: rand % 100 < price keeps bidding; else stop and return rand / 100. */
        far_call(cpu, SEG_27B0, fn_01B4D);    /* rand */
        cpu->bx = 0x64;
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, AUCTION_PRICE));
        if (!cc_l(cpu)) {
            mem_write16(cpu, cpu->ds, BID_GOES_ON, 0x0);
            far_return(cpu);
            return;
        }
    }
    /* Unsigned 32-bit compare: current bid ds:0xBE68/0xBE6A > start bid ds:0xBE60/0xBE62 stops bidding. */
    cpu->ax = mem_read16(cpu, cpu->ds, CUR_BID_HI);
    cpu->dx = mem_read16(cpu, cpu->ds, CUR_BID_LO);
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, START_BID_HI));
    if (!cc_b(cpu)) {
        int above;
        if (cc_a(cpu)) {
            above = 1;
        } else {
            flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, START_BID_LO));
            above = !cc_be(cpu);
        }
        if (above)
            mem_write16(cpu, cpu->ds, BID_GOES_ON, 0x0);
    }
    far_return(cpu);
}

/* 0x27E7E: address shim for existing call sites. */
void fn_27E7E(CPU *cpu) { auction_bidding_continues(cpu); }

/*
 * pick_random_bidder_string.c - cleaned body of fn_27E31 (linear 0x27E31).
 *
 * Near call (push cs / call near), entry 27B0:0331. Argument ss:[bp+0x6]:
 * string group. Frame of 2 bytes: [bp-2] rand() % 3. SI saved. Called
 * from auction_bid_step (fn_27ECA).
 *
 *   SI = group; if SI > 7 or SI == 6 (signed) or SI < 0: SI = 0
 *   DX:AX = far pointer ds:0x6C44[(SI * 3 + rand() % 3) * 4]
 *
 * The unreachable tail after the retf (the next routine) is kept
 * verbatim.
 *
 * The name pick_random_bidder_string is inferred from behavior. fn_27E31 is kept as a one-line shim.
 *
 * src/recomp/fn_27E31_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27E31(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27E31");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27E31_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27E31_000015:;
//     flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
//     if (cc_g(cpu)) goto L_fn_27E31_000023;   /* jg 0x0023 */
//     flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
//     if (cc_e(cpu)) goto L_fn_27E31_000023;   /* je 0x0023 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_27E31_000025;  /* jge 0x0025 */
// L_fn_27E31_000023:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_27E31_000025:;
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x002E; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add bx, word ss:[bp+-0x2] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C46))); /* mov dx, word ds:[bx+0x6C46] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C44))); /* mov ax, word ds:[bx+0x6C44] */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27E31_000058;   /* ja 0x0058 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27E31_000058:;
//     mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x1)); /* mov word ds:[0xBE64], 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_27E31_00007D;  /* jne 0x007D */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x006E; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE66)); /* cmp dx, word ds:[0xBE66] */
//     if (cc_l(cpu)) goto L_fn_27E31_00007D;   /* jl 0x007D */
//     mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_27E31_00007D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE62)); /* cmp ax, word ds:[0xBE62] */
//     if (cc_b(cpu)) goto L_fn_27E31_000098;   /* jb 0x0098 */
//     if (cc_a(cpu)) goto L_fn_27E31_000092;   /* ja 0x0092 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE60)); /* cmp dx, word ds:[0xBE60] */
//     if (cc_be(cpu)) goto L_fn_27E31_000098;  /* jbe 0x0098 */
// L_fn_27E31_000092:;
//     mem_write16(cpu, cpu->ds, 0xBE64, (uint16_t)(0x0)); /* mov word ds:[0xBE64], 0x0 */
// L_fn_27E31_000098:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments */
#define ARG_KIND            0x6         /* string group 0..7 except 6 */

/* Frame slots */
#define FRAME_LOCALS        0x2
#define LOCAL_REMAINDER     (-0x2)      /* rand() % 3 */

/* DGROUP globals */
#define BIDDER_STRINGS      0x6C44      /* far pointers, 3 per group, 4 bytes each */

/* Linear 0x27E31. */
void pick_random_bidder_string(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27E31");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, ARG_KIND);
    stack_check(cpu, SEG_27B0);

    /* SI outside 0..7, or 6: SI = 0 */
    flags_cmp16(cpu, cpu->si, 0x7);
    if (cc_g(cpu)) {
        cpu->si = logic16(cpu, 0); /* xor si, si */
    } else {
        flags_cmp16(cpu, cpu->si, 0x6);
        if (cc_e(cpu)) {
            cpu->si = logic16(cpu, 0); /* xor si, si */
        } else {
            cpu->si = or16(cpu, cpu->si, cpu->si); /* or si, si */
            if (!cc_ge(cpu)) {
                cpu->si = logic16(cpu, 0); /* xor si, si */
            }
        }
    }

    far_call(cpu, SEG_27B0, fn_01B4D); /* rand */
    cpu->bx = 0x3;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x002E; recomp_div0("idiv16"); } } /* idiv bx */
    set_bp16(cpu, LOCAL_REMAINDER, cpu->dx);

    /* BX = (SI * 3 + remainder) * 4 */
    cpu->bx = cpu->si;
    cpu->bx = shl16(cpu, cpu->bx, 0x1);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->si);
    cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOCAL_REMAINDER));
    cpu->cl = 0x2;
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
    cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BIDDER_STRINGS + 2));
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BIDDER_STRINGS));

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
    return;

    /* Unreachable tail after the retf (the next routine, decoded as part of this body), kept verbatim. */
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

/* 0x27E31: address shim for existing call sites. */
void fn_27E31(CPU *cpu) { pick_random_bidder_string(cpu); }

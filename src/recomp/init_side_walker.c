/*
 * init_side_walker.c - cleaned body of fn_25AAD (linear 0x25AAD).
 *
 * Far (retf), entry 234B:25FD. Called with push cs / call near from two
 * places in recomp_012.c (lines 11582 and 11935).
 *
 * Argument [bp+6] slot n (SI). Locals [bp-4]/[bp-2]: far pointer to the
 * record ds:[0xBB0C]:(ds:[0xBB0A] + n * 16).
 *
 * fn_01B4D() is called twice and its AX is divided with cwd / idiv (by 2,
 * then by 3): it looks like rand(). The record gets
 *   odd first roll:  +0xC = 1, +8 = 1,      +4 = 0x6E
 *   even first roll: +0xC = 0, +8 = 0xFFFF, +4 = 0x131
 *   +0xA = 0xC8, +0 = n * 3 + 8, +2 = second roll % 3,
 *   +6 = 0x60 - byte [far ds:[0x97F9] + rec[0] * 0x19 + 2] + (n < 4 ? -1 : n < 7 ? 0 : 1).
 *
 * The lifted function also holds the body of the next routine after its
 * retf (from 0x25B76: fn_2597F, fn_0BB0B, fn_0BCB4, fn_0B977 calls). That
 * code cannot run from this entry (the retf returns first) and there is no
 * dispatch entry or call to 0x25B76, so the cleaned body ends at the retf.
 *
 * The name init_side_walker is inferred from behavior (no symbols or debug info).
 * fn_25AAD is a one-line shim.
 *
 * src/recomp/fn_25AAD_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_25AAD(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_25AAD");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25AAD_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25AAD_000015:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB0C)); /* mov dx, word ds:[0xBB0C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB0A)); /* mov bx, word ds:[0xBB0A] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0034; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_25AAD_000051;   /* je 0x0051 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x1)); /* mov word es:[bx+0xC], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x1)); /* mov word es:[bx+0x8], 0x1 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x6E)); /* mov word es:[bx+0x4], 0x6E */
//     goto L_fn_25AAD_000066;                  /* jmp 0x0066 */
// L_fn_25AAD_000051:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x8], 0xFFFF */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x131)); /* mov word es:[bx+0x4], 0x131 */
// L_fn_25AAD_000066:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0xC8)); /* mov word es:[bx+0xA], 0xC8 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0084; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x60);              /* mov dx, 0x60 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_ge(cpu)) goto L_fn_25AAD_0000B1;  /* jge 0x00B1 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     goto L_fn_25AAD_0000BD;                  /* jmp 0x00BD */
// L_fn_25AAD_0000B1:;
//     flags_cmp16(cpu, cpu->si, 0x7);          /* cmp si, 0x7 */
//     if (cc_ge(cpu)) goto L_fn_25AAD_0000BA;  /* jge 0x00BA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_25AAD_0000BD;                  /* jmp 0x00BD */
// L_fn_25AAD_0000BA:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_25AAD_0000BD:;
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25AAD_0000D7;   /* ja 0x00D7 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25AAD_0000D7:;
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2597F(cpu);                           /* call 0xFED2 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25AAD_0000F9;   /* je 0x00F9 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_25AAD_000105;                  /* jmp 0x0105 */
// L_fn_25AAD_0000F9:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_25AAD_000105:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6958);            /* mov ax, 0x6958 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC3);              /* mov ax, 0xC3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFBD); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFBD] */
//     if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5C3C); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5C3C] */
//     if (cc_e(cpu)) goto L_fn_25AAD_000160;   /* je 0x0160 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x696F);            /* mov ax, 0x696F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC3);              /* mov ax, 0xC3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF2);              /* mov ax, 0xF2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC2);              /* mov ax, 0xC2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
// L_fn_25AAD_000160:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0169; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA92], dx */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* les bx, ss:[bp-4]: the record pointer. */
static void load_record(CPU *cpu)
{
    cpu->bx = bp16(cpu, -0x4);
    cpu->es = bp16(cpu, -0x2);
}

/* cwd; idiv bx. BX is 2 or 3 here, so the divide never faults. Flags are
 * untouched, as in the lift. */
static void cwd_idiv_bx(CPU *cpu)
{
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    int32_t n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    int16_t d = (int16_t)cpu->bx;
    cpu->ax = (uint16_t)(int16_t)(n / d);
    cpu->dx = (uint16_t)(int16_t)(n % d);
}

static void set_field(CPU *cpu, uint16_t off, uint16_t v)
{
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + off), v);
}

void init_side_walker(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("init_side_walker");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, 0x6);                       /* slot n */
    stack_check(cpu, SEG_234B);

    cpu->ax = cpu->si;
    cpu->cl = 0x4;
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl);         /* n * 16 */
    cpu->dx = mem_read16(cpu, cpu->ds, 0xBB0C);
    cpu->bx = mem_read16(cpu, cpu->ds, 0xBB0A);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    set_bp16(cpu, -0x2, cpu->dx);
    set_bp16(cpu, -0x4, cpu->bx);

    far_call(cpu, SEG_234B, fn_01B4D);              /* roll */
    cpu->bx = 0x2;
    cwd_idiv_bx(cpu);
    cpu->dx = logic16(cpu, cpu->dx);                /* or dx, dx */
    load_record(cpu);
    if (!cc_e(cpu)) {                               /* odd: from the left */
        set_field(cpu, 0xC, 0x1);
        set_field(cpu, 0x8, 0x1);
        set_field(cpu, 0x4, 0x6E);                   /* screen: start x 110 (left entry), screen-relative */
    } else {                                        /* even: from the right */
        set_field(cpu, 0xC, 0x0);
        set_field(cpu, 0x8, 0xFFFF);
        set_field(cpu, 0x4, 0x131);                  /* screen: start x 305 (right entry), assumes SCREEN_W 320 */
    }
    load_record(cpu);
    set_field(cpu, 0xA, SCREEN_H);                       /* screen: SCREEN_H 200 */
    cpu->ax = cpu->si;
    cpu->ax = shl16(cpu, cpu->ax, 0x1);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->si);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x8);       /* n * 3 + 8 */
    set_field(cpu, 0x0, cpu->ax);

    far_call(cpu, SEG_234B, fn_01B4D);              /* roll */
    cpu->bx = 0x3;
    cwd_idiv_bx(cpu);
    load_record(cpu);
    set_field(cpu, 0x2, cpu->dx);

    cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);    /* picture record index */
    cpu->dx = 0x19;
    imul16(cpu, cpu->dx);
    cpu->bx = mem_read16(cpu, cpu->ds, 0x97F9);
    cpu->es = mem_read16(cpu, cpu->ds, 0x97FB);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
    cpu->ah = 0x0;
    cpu->dx = 0x60;
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);   /* 0x60 - height */
    push16(cpu, cpu->dx);
    flags_cmp16(cpu, cpu->si, 0x4);
    if (!cc_ge(cpu)) {
        cpu->ax = 0xFFFF;
    } else {
        flags_cmp16(cpu, cpu->si, 0x7);
        if (!cc_ge(cpu))
            cpu->ax = logic16(cpu, 0);              /* xor ax, ax */
        else
            cpu->ax = 0x1;
    }
    cpu->dx = pop16(cpu);
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
    load_record(cpu);
    set_field(cpu, 0x6, cpu->dx);

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_25AAD(CPU *cpu) { init_side_walker(cpu); }

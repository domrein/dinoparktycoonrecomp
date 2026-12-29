/*
 * init_park_actors.c - cleaned body of fn_1555C (linear 0x1555C).
 *
 * Near call (push cs), entry 13C5:190C. No arguments, no BP frame; SI and DI
 * saved. Stack check. Called by setup_park_screen (fn_17777).
 *
 * The name init_park_actors is inferred from behavior. fn_1555C is a
 * one-line shim.
 *
 * src/recomp/fn_1555C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_1555C(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_1555C");
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1555C_00000D;   /* ja 0x000D */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1555C_00000D:;
//     cpu->ax = (uint16_t)(0x3A);              /* mov ax, 0x3A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA498);            /* mov ax, 0xA498 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1555C_00003C;                  /* jmp 0x003C */
// L_fn_1555C_000025:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x002E; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B2C), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5B2C], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1555C_00003C:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1555C_000025;   /* jl 0x0025 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1555C_000059;                  /* jmp 0x0059 */
// L_fn_1555C_000045:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA5EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA5EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA5EE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x12], 0xFFFF */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1555C_000059:;
//     flags_cmp16(cpu, cpu->si, 0x20);         /* cmp si, 0x20 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1555C_000045;   /* jl 0x0045 */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov di, word ds:[0xBFBF] */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_1555C_000072;  /* jne 0x0072 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
//     if (cc_e(cpu)) goto L_fn_1555C_000072;   /* je 0x0072 */
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
// L_fn_1555C_000072:;
//     mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(0x0)); /* mov word ds:[0x452C], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1555C_000081;                  /* jmp 0x0081 */
// L_fn_1555C_00007C:;
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1518F(cpu);                           /* call 0xFC33 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1555C_000081:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1555C_00007C;   /* jl 0x007C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x452C)); /* mov ax, word ds:[0x452C] */
//     mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(cpu->ax)); /* mov word ds:[0x452E], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8C), 0x0); /* cmp word ds:[0x6F8C], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1555C_0000B2;  /* jne 0x00B2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 0x0); /* cmp word ds:[0xA5F6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1555C_0000B2;   /* je 0x00B2 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0xA5F6); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x009F; recomp_div0("idiv16"); } } /* idiv word ds:[0xA5F6] */
//     cpu->bx = (uint16_t)(0xB);               /* mov bx, 0xB */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5BD8), (uint16_t)(0x86)); /* mov word ds:[bx+-0x5BD8], 0x86 */
// L_fn_1555C_0000B2:;
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_141ED(cpu);                           /* call 0xEC91 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void init_park_actors(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_1555C");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_13C5);
    cpu->ax = (uint16_t)(0x3A);              /* mov ax, 0x3A */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA498);            /* mov ax, 0xA498 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_05000);                           /* call 0000:5000 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
        /* loop test, 0x003C */
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu))                          /* jl 0x0025 */
            break;
    far_call(cpu, SEG_13C5, fn_01B4D);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x002E; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B2C), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5B2C], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
        /* loop test, 0x0059 */
    flags_cmp16(cpu, cpu->si, 0x20);         /* cmp si, 0x20 */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu))                          /* jl 0x0045 */
            break;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA5EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA5EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA5EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x12], 0xFFFF */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov di, word ds:[0xBFBF] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (!cc_ne(cpu)) {                          /* jne 0x0072 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
        if (!cc_e(cpu))                          /* je 0x0072 */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    }
    mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(0x0)); /* mov word ds:[0x452C], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
        /* loop test, 0x0081 */
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu))                          /* jl 0x007C */
            break;
    far_call(cpu, SEG_13C5, fn_1518F);        /* push cs / call 0xFC33  */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x452C)); /* mov ax, word ds:[0x452C] */
    mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(cpu->ax)); /* mov word ds:[0x452E], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8C), 0x0); /* cmp word ds:[0x6F8C], 0x0 */
    if (!cc_ne(cpu)) {                          /* jne 0x00B2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 0x0); /* cmp word ds:[0xA5F6], 0x0 */
        if (!cc_e(cpu)) {                       /* je 0x00B2 */
    far_call(cpu, SEG_13C5, fn_01B4D);                           /* call 0000:1B4D */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0xA5F6); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x009F; recomp_div0("idiv16"); } } /* idiv word ds:[0xA5F6] */
    cpu->bx = (uint16_t)(0xB);               /* mov bx, 0xB */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5BD8), (uint16_t)(0x86)); /* mov word ds:[bx+-0x5BD8], 0x86 */
        }
    }
    far_call(cpu, SEG_13C5, fn_141ED);        /* push cs / call 0xEC91  */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    far_return(cpu);                         /* retf */
}

/* 0x1555C: address shim for existing call sites. */
void fn_1555C(CPU *cpu) { init_park_actors(cpu); }

/*
 * take_random_species_from_pool.c - cleaned body of fn_2D79A (linear 0x2D79A).
 *
 * Far (retf), entry 28FF:47AA. No arguments. Local picked [bp-2]. SI saved.
 * Stack check. Called twice by setup_auction_scene (fn_2873B), which stores
 * the result as the auctioned species.
 *
 * If count ds:[0x6FDC] == 0: AX = 0. Otherwise i = rand() % count (signed
 * idiv of the sign-extended AX), picked = pool[i], and if i < count - 1 the
 * entries after i move down one slot (fn_04FB8, (count - i - 1) * 2 bytes,
 * from &pool[i+1] to &pool[i]); count--; AX = picked.
 *
 * The lifted body runs past its retf into fn_2D808 (0x2D808, the next
 * function, which has its own callers). No jump reaches that tail; it stays
 * only in the commented lifted copy and in the test's verbatim copy.
 *
 * The name take_random_species_from_pool is inferred from behavior.
 *
 * fn_2D79A is a one-line shim.
 *
 * src/recomp/fn_2D79A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define POOL_COUNT   0x6FDC   /* number of species in the pool */
#define POOL         0xBF65   /* word array of species (bx-0x409B) */
#define LOCAL_PICKED (-0x2)

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2D79A(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D79A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D79A_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D79A_000012:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FDC), 0x0); /* cmp word ds:[0x6FDC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2D79A_000020;  /* jne 0x0020 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2D79A_000020:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x6FDC); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0026; recomp_div0("idiv16"); } } /* idiv word ds:[0x6FDC] */
//     cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x409B))); /* mov ax, word ds:[bx+-0x409B] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FDC)); /* mov ax, word ds:[0x6FDC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     if (cc_le(cpu)) goto L_fn_2D79A_000062;  /* jle 0x0062 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FDC)); /* mov ax, word ds:[0x6FDC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xBF67)); /* add ax, 0xBF67 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xBF65)); /* add ax, 0xBF65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_2D79A_000062:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FDC, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6FDC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6FDC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D79A_000079;   /* ja 0x0079 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D79A_000079:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FDC)); /* mov ax, word ds:[0x6FDC] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
/* idiv word ds:[0x6FDC]: DX:AX / count, quotient in AX, remainder in DX. */
static void idiv_pool_count(CPU *cpu)
{
    int32_t n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    int16_t d = (int16_t)mem_read16(cpu, cpu->ds, POOL_COUNT);
    long long q = d ? (long long)n / d : 0;
    if (d && q >= -32768 && q <= 32767) {
        cpu->ax = (uint16_t)(int16_t)q;
        cpu->dx = (uint16_t)(int16_t)((long long)n % d);
    } else {
        cpu->cs = SEG_28FF;
        cpu->ip = 0x0026;
        recomp_div0("idiv16");
    }
}

void take_random_species_from_pool(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D79A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_28FF);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, POOL_COUNT), 0x0); /* cmp word ds:[0x6FDC], 0x0 */
    if (cc_e(cpu)) {                         /* jne 0x0020 */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    } else {
        far_call(cpu, SEG_28FF, fn_01B4D);    /* call 0000:1B4D rand */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        idiv_pool_count(cpu);                /* idiv word ds:[0x6FDC] */
        cpu->si = cpu->dx;                   /* mov si, dx */
        cpu->bx = cpu->si;                   /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, 0x1);  /* shl bx, 0x1 */
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + POOL)); /* mov ax, word ds:[bx+-0x409B] */
        set_bp16(cpu, LOCAL_PICKED, cpu->ax); /* mov word ss:[bp+-0x2], ax */
        cpu->ax = mem_read16(cpu, cpu->ds, POOL_COUNT); /* mov ax, word ds:[0x6FDC] */
        cpu->ax = dec16(cpu, cpu->ax);       /* dec ax */
        flags_cmp16(cpu, cpu->ax, cpu->si);  /* cmp ax, si */
        if (cc_g(cpu)) {                     /* jle 0x0062 */
            /* Not the last entry: move the entries after it down one slot */
            cpu->ax = mem_read16(cpu, cpu->ds, POOL_COUNT); /* mov ax, word ds:[0x6FDC] */
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si); /* sub ax, si */
            cpu->ax = dec16(cpu, cpu->ax);   /* dec ax */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = cpu->si;               /* mov ax, si */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            cpu->ax = flags_add16(cpu, cpu->ax, POOL + 2); /* add ax, 0xBF67 */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = cpu->si;               /* mov ax, si */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            cpu->ax = flags_add16(cpu, cpu->ax, POOL); /* add ax, 0xBF65 */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_28FF, fn_04FB8); /* call 0000:4FB8 */
            pop_args(cpu, 0xA);              /* add sp, 0xA */
        }
        mem_write16(cpu, cpu->ds, POOL_COUNT, dec16(cpu, mem_read16(cpu, cpu->ds, POOL_COUNT))); /* dec word ds:[0x6FDC] */
        cpu->ax = bp16(cpu, LOCAL_PICKED);   /* mov ax, word ss:[bp+-0x2] */
    }
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2D79A: address shim for existing call sites. */
void fn_2D79A(CPU *cpu) { take_random_species_from_pool(cpu); }

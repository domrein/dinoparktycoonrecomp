/*
 * update_park_actor_sprites.c - cleaned body of fn_15615 (linear 0x15615).
 *
 * Near call (push cs), entry 13C5:19C5. No arguments. BP and SI saved; 4
 * bytes of locals (far pointer). Stack check. Called by update_pen_dinos
 * (fn_1446A).
 *
 * The name update_park_actor_sprites is inferred from behavior. fn_15615 is
 * a one-line shim.
 *
 * src/recomp/fn_15615_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_15615(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_15615");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_15615_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_15615_000012:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
//     if (cc_ne(cpu)) goto L_fn_15615_00001C;  /* jne 0x001C */
//     goto L_fn_15615_0000A9;                  /* jmp 0x00A9 */
// L_fn_15615_00001C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov ax, word ds:[0xA5F0] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov dx, word ds:[0xA5EE] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3F0)); /* add dx, 0x3F0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x50); /* cmp word es:[bx+0x12], 0x50 */
//     if (cc_e(cpu)) goto L_fn_15615_00007E;   /* je 0x007E */
//     mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0x2))); /* sub word ds:[0xA4DA], 0x2 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x18] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 0x0); /* cmp word es:[bx+0x18], 0x0 */
//     if (cc_g(cpu)) goto L_fn_15615_00008B;   /* jg 0x008B */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x12] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x78); /* cmp word es:[bx+0x12], 0x78 */
//     if (cc_le(cpu)) goto L_fn_15615_000071;  /* jle 0x0071 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x77)); /* mov word es:[bx+0x12], 0x77 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFFEC); /* cmp word ds:[0xA4DA], 0xFFEC */
//     if (cc_ge(cpu)) goto L_fn_15615_000071;  /* jge 0x0071 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x50)); /* mov word es:[bx+0x12], 0x50 */
//     mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(0xFF9C)); /* mov word ds:[0xA4DA], 0xFF9C */
// L_fn_15615_000071:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(0x2)); /* mov word es:[bx+0x18], 0x2 */
//     goto L_fn_15615_00008B;                  /* jmp 0x008B */
//     goto L_fn_15615_00008B;                  /* jmp 0x008B */
// L_fn_15615_00007E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
//     mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(cpu->ax)); /* mov word ds:[0xA4DA], ax */
// L_fn_15615_00008B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A)), 0x0); /* cmp word es:[bx+0x1A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_15615_00009A;   /* je 0x009A */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     goto L_fn_15615_00009D;                  /* jmp 0x009D */
// L_fn_15615_00009A:;
//     cpu->ax = (uint16_t)(0xFFFE);            /* mov ax, 0xFFFE */
// L_fn_15615_00009D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ds, 0xA4DC, (uint16_t)(cpu->dx)); /* mov word ds:[0xA4DC], dx */
// L_fn_15615_0000A9:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov ax, word ds:[0xA5F0] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov dx, word ds:[0xA5EE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_15615_000104;                  /* jmp 0x0104 */
// L_fn_15615_0000BA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0xFFFF); /* cmp word es:[bx+0x12], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_15615_0000FF;   /* je 0x00FF */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x3); /* cmp word es:[bx+0xC], 0x3 */
//     if (cc_e(cpu)) goto L_fn_15615_0000FF;   /* je 0x00FF */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* mov bx, word es:[bx+0x14] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4532)))); /* add ax, word ds:[bx+0x4532] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1426B(cpu);                           /* call 0xEC56 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_15615_0000FF;   /* je 0x00FF */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_15437(cpu);                           /* call 0xFE22 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_15615_0000FF:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x30))); /* add word ss:[bp+-0x4], 0x30 */
// L_fn_15615_000104:;
//     flags_cmp16(cpu, cpu->si, 0x20);         /* cmp si, 0x20 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_15615_0000BA;   /* jl 0x00BA */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void update_park_actor_sprites(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_15615");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_13C5);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
    if (cc_ne(cpu)) {                           /* jne 0x001C; else jmp 0x00A9 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov ax, word ds:[0xA5F0] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov dx, word ds:[0xA5EE] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3F0)); /* add dx, 0x3F0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x50); /* cmp word es:[bx+0x12], 0x50 */
        if (!cc_e(cpu)) {                       /* je 0x007E */
    mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0x2))); /* sub word ds:[0xA4DA], 0x2 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x18] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 0x0); /* cmp word es:[bx+0x18], 0x0 */
            if (!cc_g(cpu)) {                   /* jg 0x008B */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x12] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x78); /* cmp word es:[bx+0x12], 0x78 */
                if (!cc_le(cpu)) {              /* jle 0x0071 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x77)); /* mov word es:[bx+0x12], 0x77 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFFEC); /* cmp word ds:[0xA4DA], 0xFFEC */
                    if (!cc_ge(cpu)) {          /* jge 0x0071 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x50)); /* mov word es:[bx+0x12], 0x50 */
    mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(0xFF9C)); /* mov word ds:[0xA4DA], 0xFF9C */
                    }
                }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(0x2)); /* mov word es:[bx+0x18], 0x2 */
                /* the unreachable second jmp 0x008B at 0x007B is kept only in the commented copy */
            }
        } else {
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
    mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(cpu->ax)); /* mov word ds:[0xA4DA], ax */
        }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A)), 0x0); /* cmp word es:[bx+0x1A], 0x0 */
        if (!cc_e(cpu)) {                       /* je 0x009A */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        } else {
    cpu->ax = (uint16_t)(0xFFFE);            /* mov ax, 0xFFFE */
        }
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ds, 0xA4DC, (uint16_t)(cpu->dx)); /* mov word ds:[0xA4DC], dx */
    }
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov ax, word ds:[0xA5F0] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov dx, word ds:[0xA5EE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    for (;;) {
        /* loop test, 0x0104 */
    flags_cmp16(cpu, cpu->si, 0x20);         /* cmp si, 0x20 */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu))                          /* jl 0x00BA */
            break;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0xFFFF); /* cmp word es:[bx+0x12], 0xFFFF */
        if (!cc_e(cpu)) {                       /* je 0x00FF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x3); /* cmp word es:[bx+0xC], 0x3 */
            if (!cc_e(cpu)) {                   /* je 0x00FF */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1A))); /* push word es:[bx+0x1A] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* mov bx, word es:[bx+0x14] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4532)))); /* add ax, word ds:[bx+0x4532] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_1426B);        /* push cs / call 0xEC56  */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
                if (!cc_e(cpu)) {               /* je 0x00FF */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_13C5, fn_15437);        /* push cs / call 0xFE22  */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
                }
            }
        }
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x30))); /* add word ss:[bp+-0x4], 0x30 */
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x15615: address shim for existing call sites. */
void fn_15615(CPU *cpu) { update_park_actor_sprites(cpu); }

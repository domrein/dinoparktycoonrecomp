/*
 * concession_staff_share.c - cleaned body of fn_2BAE7 (linear 0x2BAE7).
 *
 * Far, entry 28FF:2AF7. One word argument at ss:[bp+0x6]: kind (kept in
 * SI). Frame of 6 bytes:
 *   ss:[bp-0x6]  staff   = ds:0x6F90 (concessions staff count)
 *   ss:[bp-0x4]  other   = building count of the other kind
 *   ss:[bp-0x2]  own     = building count of this kind
 * Saves SI and DI. Returns the share in AX.
 *
 * Building counts are int16 at ds:0x6FA6, stride 4 bytes (index * 4).
 * own   = ds:0x6FA6[kind * 4]
 * other = ds:0x6FA6[(kind == 0 ? 1 : 0) * 4]   (the neg/sbb/inc idiom)
 * share = fn_2BA4A(kind, own, other, staff)    (near call, 4 words)
 * Then, if kind != 0 and own != 0 and ds:0xBF9D != 0 and
 * ds:0xBF9B == 1, share = staff (all concession staff for this kind).
 *
 * Callers: fn_2BB56 (concession sales, recomp_013.c, once per kind) and
 * fn_22A6D (recomp_012.c, with kind 0), plus dispatch entry 0x2BAE7.
 * What ds:0xBF9B / ds:0xBF9D mean is not traced.
 *
 * The name concession_staff_share is inferred from behavior. fn_2BAE7 is
 * a one-line shim.
 *
 * src/recomp/fn_2BAE7_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define CONCESSION_STAFF  0x6F90   /* staff count: concessions (inferred) */
#define BUILDING_COUNTS   0x6FA6   /* int16 building counts, stride 4 */
#define LOCAL_STAFF       (-0x6)
#define LOCAL_OTHER       (-0x4)
#define LOCAL_OWN         (-0x2)

// Old lifted code, kept for review:
//
// void fn_2BAE7(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2BAE7");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2BAE7_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2BAE7_000016:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F90)); /* mov ax, word ds:[0x6F90] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, 0, cpu->bx)); /* neg bx */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, cpu->bx, 16)); /* sbb bx, bx */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2BA4A(cpu);                           /* call 0xFF63 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_2BAE7_000067;   /* je 0x0067 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BAE7_000067;   /* je 0x0067 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BAE7_000067;   /* je 0x0067 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9B), 0x1); /* cmp word ds:[0xBF9B], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_2BAE7_000067;  /* jne 0x0067 */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov di, word ss:[bp+-0x6] */
// L_fn_2BAE7_000067:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* shl reg, 1 with the lift's flag update. */
static uint16_t shl1(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)(v << 1);
    int carry = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (carry ? FLAG_CF : 0) |
                            ((((r >> 15) & 1) ^ carry) ? FLAG_OF : 0));
    flags_shift16(cpu, r);
    return r;
}

/* Linear 0x2BAE7. */
void concession_staff_share(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2BAE7");
    push16(cpu, cpu->bp);                        /* push bp */
    cpu->bp = cpu->sp;                           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6);    /* sub sp, 0x6 */
    push16(cpu, cpu->si);                        /* push si */
    push16(cpu, cpu->di);                        /* push di */
    cpu->si = bp16(cpu, 0x6);                    /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_28FF);

    /* staff = ds:0x6F90 */
    cpu->ax = mem_read16(cpu, cpu->ds, CONCESSION_STAFF); /* mov ax, word ds:[0x6F90] */
    set_bp16(cpu, LOCAL_STAFF, cpu->ax);          /* mov word ss:[bp+-0x6], ax */

    /* own = building count of this kind */
    cpu->bx = cpu->si;                           /* mov bx, si */
    cpu->bx = shl1(cpu, cpu->bx);                /* shl bx, 0x1 */
    cpu->bx = shl1(cpu, cpu->bx);                /* shl bx, 0x1 */
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS)); /* mov ax, word ds:[bx+0x6FA6] */
    set_bp16(cpu, LOCAL_OWN, cpu->ax);            /* mov word ss:[bp+-0x2], ax */

    /* other = building count of kind (kind == 0 ? 1 : 0) */
    cpu->bx = cpu->si;                           /* mov bx, si */
    cpu->bx = flags_sub16(cpu, 0, cpu->bx);      /* neg bx */
    cpu->bx = flags_sbb(cpu, cpu->bx, cpu->bx, 16); /* sbb bx, bx */
    { int c = cf(cpu); cpu->bx = flags_add16(cpu, cpu->bx, 1); cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF)); } /* inc bx */
    cpu->bx = shl1(cpu, cpu->bx);                /* shl bx, 0x1 */
    cpu->bx = shl1(cpu, cpu->bx);                /* shl bx, 0x1 */
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS)); /* mov ax, word ds:[bx+0x6FA6] */
    set_bp16(cpu, LOCAL_OTHER, cpu->ax);          /* mov word ss:[bp+-0x4], ax */

    /* share = fn_2BA4A(kind, own, other, staff) */
    push16(cpu, bp16(cpu, LOCAL_STAFF));          /* push word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                        /* push ax */
    push16(cpu, bp16(cpu, LOCAL_OWN));            /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->si);                        /* push si */
    push16(cpu, SEG_28FF);                       /* push cs */
    near_call(cpu, fn_2BA4A);
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->di = cpu->ax;                           /* mov di, ax */

    /* kind != 0 && own != 0 && ds:0xBF9D != 0 && ds:0xBF9B == 1: all staff */
    cpu->si = logic16(cpu, (uint16_t)(cpu->si | cpu->si)); /* or si, si */
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, bp16(cpu, LOCAL_OWN), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
        if (!cc_e(cpu)) {
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
            if (!cc_e(cpu)) {
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9B), 0x1); /* cmp word ds:[0xBF9B], 0x1 */
                if (cc_e(cpu))
                    cpu->di = bp16(cpu, LOCAL_STAFF); /* mov di, word ss:[bp+-0x6] */
            }
        }
    }

    cpu->ax = cpu->di;                           /* mov ax, di */
    cpu->di = pop16(cpu);                        /* pop di */
    cpu->si = pop16(cpu);                        /* pop si */
    cpu->sp = cpu->bp;                           /* mov sp, bp */
    cpu->bp = pop16(cpu);                        /* pop bp */
    far_return(cpu);
}

/* 0x2BAE7: address shim for existing call sites. */
void fn_2BAE7(CPU *cpu) { concession_staff_share(cpu); }

/*
 * allocate_concession_staff (inferred) - linear 0x2BA4A (28FF:2A5A).
 *
 * Far call (also reached by near push-cs / call from concession_staff_share).
 * Arguments:
 *   ss:[bp+0x6]  kind (0 or non-zero; selects which bucket receives the rounding
 *                surplus when splitting the final partial round)
 *   ss:[bp+0x8]  own concession count
 *   ss:[bp+0xA]  other concession count
 *   ss:[bp+0xC]  total staff to distribute (kept in BX)
 * SI and DI are saved; frame of 6 bytes: [bp-2] weight_b, [bp-4] weight_a,
 * [bp-6] result. Returns allocated staff for "own" in AX.
 *
 *   if own == 0: return 0
 *   if other == 0: return staff
 *   (weight_a, weight_b) = kind ? (own, other) : (other, own)
 *   round_total = weight_a + weight_b
 *   cx = si = 0
 *   while (int16_t)staff > 0:
 *     if (int16_t)round_total > (int16_t)staff:
 *       half = staff / 2   (truncating toward zero)
 *       si += half
 *       cx += staff - half
 *       staff = 0
 *     else:
 *       cx += weight_b
 *       si += weight_a
 *       staff -= round_total
 *   return kind ? si : cx
 */
#include "clean_ops.h"

// void fn_2BA4A(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2BA4A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2BA4A_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2BA4A_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2BA4A_000023;  /* jne 0x0023 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     goto L_fn_2BA4A_000094;                  /* jmp 0x0094 */
// L_fn_2BA4A_000023:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x0); /* cmp word ss:[bp+0xA], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2BA4A_00002E;  /* jne 0x002E */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x6], bx */
//     goto L_fn_2BA4A_000094;                  /* jmp 0x0094 */
// L_fn_2BA4A_00002E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BA4A_000042;   /* je 0x0042 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     goto L_fn_2BA4A_00004E;                  /* jmp 0x004E */
// L_fn_2BA4A_000042:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
// L_fn_2BA4A_00004E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_2BA4A_000082;                  /* jmp 0x0082 */
// L_fn_2BA4A_00005E:;
//     flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
//     if (cc_le(cpu)) goto L_fn_2BA4A_00007A;  /* jle 0x007A */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->bx)); /* add cx, bx */
//     { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
//     goto L_fn_2BA4A_000082;                  /* jmp 0x0082 */
// L_fn_2BA4A_00007A:;
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add cx, word ss:[bp+-0x2] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add si, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
// L_fn_2BA4A_000082:;
//     { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_2BA4A_00005E;   /* jg 0x005E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2BA4A_000091;   /* je 0x0091 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x6], si */
//     goto L_fn_2BA4A_000094;                  /* jmp 0x0094 */
// L_fn_2BA4A_000091:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x6], cx */
// L_fn_2BA4A_000094:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_KIND            0x6
#define ARG_OWN             0x8
#define ARG_OTHER           0xA
#define ARG_STAFF           0xC

/* Frame slots */
#define FRAME_LOCALS        0x6
#define LOCAL_WEIGHT_B      (-0x2)
#define LOCAL_WEIGHT_A      (-0x4)
#define LOCAL_RESULT        (-0x6)

/* Linear 0x2BA4A. */
void allocate_concession_staff(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2BA4A");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->bx = bp16(cpu, ARG_STAFF);
    stack_check(cpu, SEG_28FF);

    flags_cmp16(cpu, bp16(cpu, ARG_OWN), 0);
    if (cc_e(cpu)) {
        set_bp16(cpu, LOCAL_RESULT, 0);
    } else {
        flags_cmp16(cpu, bp16(cpu, ARG_OTHER), 0);
        if (cc_e(cpu)) {
            set_bp16(cpu, LOCAL_RESULT, cpu->bx);
        } else {
            /* Map (own, other) into (weight_a, weight_b) according to kind. */
            flags_cmp16(cpu, bp16(cpu, ARG_KIND), 0);
            if (!cc_e(cpu)) {
                cpu->ax = bp16(cpu, ARG_OWN);
                set_bp16(cpu, LOCAL_WEIGHT_A, cpu->ax);
                cpu->ax = bp16(cpu, ARG_OTHER);
                set_bp16(cpu, LOCAL_WEIGHT_B, cpu->ax);
            } else {
                cpu->ax = bp16(cpu, ARG_OWN);
                set_bp16(cpu, LOCAL_WEIGHT_B, cpu->ax);
                cpu->ax = bp16(cpu, ARG_OTHER);
                set_bp16(cpu, LOCAL_WEIGHT_A, cpu->ax);
            }

            /* DI = weight_b + weight_a; CX = si = 0 */
            cpu->ax = bp16(cpu, LOCAL_WEIGHT_B);
            cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, LOCAL_WEIGHT_A));
            cpu->di = cpu->ax;
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            cpu->cx = cpu->ax;
            cpu->si = cpu->ax;

            /* Distribute staff in full rounds, then split any partial remainder. */
            for (;;) {
                cpu->bx = or16(cpu, cpu->bx, cpu->bx);
                RECOMP_TICK(cpu);
                if (!cc_g(cpu))
                    break;

                flags_cmp16(cpu, cpu->di, cpu->bx);
                if (!cc_le(cpu)) {
                    cpu->ax = cpu->bx;
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
                    cpu->ax = sar16(cpu, cpu->ax, 1);
                    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);

                    cpu->ax = cpu->bx;
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
                    cpu->ax = sar16(cpu, cpu->ax, 1);
                    cpu->bx = flags_sub16(cpu, cpu->bx, cpu->ax);
                    cpu->cx = flags_add16(cpu, cpu->cx, cpu->bx);
                    cpu->bx = logic16(cpu, 0); /* xor bx, bx */
                } else {
                    cpu->cx = flags_add16(cpu, cpu->cx, bp16(cpu, LOCAL_WEIGHT_B));
                    cpu->si = flags_add16(cpu, cpu->si, bp16(cpu, LOCAL_WEIGHT_A));
                    cpu->bx = flags_sub16(cpu, cpu->bx, cpu->di);
                }
            }

            flags_cmp16(cpu, bp16(cpu, ARG_KIND), 0);
            if (!cc_e(cpu))
                set_bp16(cpu, LOCAL_RESULT, cpu->si);
            else
                set_bp16(cpu, LOCAL_RESULT, cpu->cx);
        }
    }

    cpu->ax = bp16(cpu, LOCAL_RESULT);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2BA4A: address shim for existing call sites. */
void fn_2BA4A(CPU *cpu) { allocate_concession_staff(cpu); }

/*
 * update_mall_sound.c - cleaned body of fn_1CD27 (linear 0x1CD27).
 *
 * Far (SEG_1B5D), entry 1B5D:1757. No arguments. Frame of 6 bytes: the
 * object table far pointer ds:0x91D1 at [bp-4], volume at [bp-6]. SI saved.
 * Called from the mall animation loop fn_1BDA2 (push cs / near call).
 *
 * Does nothing while ds:[0xA8B8] is 0. Otherwise, with obj = ds:0x91D1 far:
 *   1 time in 20 (rand() % 20 == 0): obj+0x8B == 2 -> obj+0x8B += 1 or -1
 *     at random (rand() % 2); otherwise obj+0x8B -= obj+0x8B - 2 (so 2).
 *   volume = 0x7F - obj+0x89 / 2 (signed, toward zero), clamped to 0..0x7F;
 *     the image evaluates that expression three times (once more for the
 *     upper-bound check, once more for the value), kept as is.
 *   play_sound_effect (fn_08FB5) with the volume.
 *
 * The name update_mall_sound is inferred from behavior. fn_1CD27 is kept as a one-line shim.
 *
 * src/recomp/fn_1CD27_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1CD27(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1CD27");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1CD27_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1CD27_000012:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8B8), 0x0); /* cmp word ds:[0xA8B8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1CD27_00001C;  /* jne 0x001C */
//     goto L_fn_1CD27_0000DF;                  /* jmp 0x00DF */
// L_fn_1CD27_00001C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0032; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_1CD27_000071;  /* jne 0x0071 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_1CD27_000050;   /* je 0x0050 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), cpu->si))); /* sub word es:[bx+0x8B], si */
//     goto L_fn_1CD27_000071;                  /* jmp 0x0071 */
// L_fn_1CD27_000050:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0059; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_1CD27_000069;   /* je 0x0069 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8B] */
//     goto L_fn_1CD27_000071;                  /* jmp 0x0071 */
// L_fn_1CD27_000069:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x8B] */
// L_fn_1CD27_000071:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     if (cc_ge(cpu)) goto L_fn_1CD27_000089;  /* jge 0x0089 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_1CD27_00009D;                  /* jmp 0x009D */
// L_fn_1CD27_000089:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
// L_fn_1CD27_00009D:;
//     flags_cmp16(cpu, cpu->ax, 0x7F);         /* cmp ax, 0x7F */
//     if (cc_ge(cpu)) goto L_fn_1CD27_0000D0;  /* jge 0x00D0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x7F);              /* mov dx, 0x7F */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     if (cc_ge(cpu)) goto L_fn_1CD27_0000BA;  /* jge 0x00BA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_1CD27_0000CE;                  /* jmp 0x00CE */
// L_fn_1CD27_0000BA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
// L_fn_1CD27_0000CE:;
//     goto L_fn_1CD27_0000D3;                  /* jmp 0x00D3 */
// L_fn_1CD27_0000D0:;
//     cpu->ax = (uint16_t)(0x7F);              /* mov ax, 0x7F */
// L_fn_1CD27_0000D3:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08FB5(cpu);                           /* call 0862:0995 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1CD27_0000DF:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Frame slots */
#define LOCAL_OBJ_SEG       (-0x2)      /* far pointer to the object table: segment */
#define LOCAL_OBJ_OFF       (-0x4)      /* far pointer to the object table: offset */
#define LOCAL_VOLUME        (-0x6)
#define FRAME_LOCALS        0x6

/* DGROUP globals */
#define MALL_OBJ_ACTIVE     0xA8B8      /* word: first object's active flag (inferred) */
#define OBJECT_TABLE_LO     0x91D1      /* far pointer to the object table */
#define OBJECT_TABLE_HI     0x91D3
#define OBJ_X               0x89        /* word: object x */
#define OBJ_Y               0x8B        /* word: object y */
#define OBJ_Y_REST          0x2
#define VOLUME_MAX          0x7F

#define LES_OBJ(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_OBJ_OFF); (cpu)->es = bp16((cpu), LOCAL_OBJ_SEG); } while (0)

/* ax = object x / 2, signed, rounding toward zero (cwd / sub ax, dx / sar ax, 1). */
#define HALF_OBJ_X(cpu) do { \
    LES_OBJ(cpu); \
    (cpu)->ax = mem_read16((cpu), (cpu)->es, (uint16_t)((cpu)->bx + OBJ_X)); \
    (cpu)->dx = ((cpu)->ax & 0x8000) ? 0xFFFF : 0x0000; \
    (cpu)->ax = flags_sub16((cpu), (cpu)->ax, (cpu)->dx); \
    (cpu)->ax = sar16((cpu), (cpu)->ax, 0x1); \
} while (0)

/* Linear 0x1CD27. */
void update_mall_sound(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1CD27");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_1B5D);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MALL_OBJ_ACTIVE), 0x0);
    if (cc_ne(cpu)) {
        /* [bp-4] = object table far pointer ds:0x91D1. */
        cpu->ax = mem_read16(cpu, cpu->ds, OBJECT_TABLE_HI);
        cpu->dx = mem_read16(cpu, cpu->ds, OBJECT_TABLE_LO);
        set_bp16(cpu, LOCAL_OBJ_SEG, cpu->ax);
        set_bp16(cpu, LOCAL_OBJ_OFF, cpu->dx);

        /* One time in 20: move y. y == 2 jitters by +/-1, otherwise y returns to 2. */
        far_call(cpu, SEG_1B5D, fn_01B4D);       /* call 0000:1B4D */
        cpu->bx = 0x14;
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0032; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->dx = logic16(cpu, cpu->dx | cpu->dx); /* or dx, dx */
        if (cc_e(cpu)) {
            LES_OBJ(cpu);
            cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_Y));
            cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE);
            cpu->si = cpu->ax;
            cpu->si = logic16(cpu, cpu->si | cpu->si); /* or si, si */
            if (cc_ne(cpu)) {
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_Y), flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_Y)), cpu->si));
            } else {
                far_call(cpu, SEG_1B5D, fn_01B4D);       /* call 0000:1B4D */
                cpu->bx = 0x2;
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x0059; recomp_div0("idiv16"); } } /* idiv bx */
                cpu->dx = logic16(cpu, cpu->dx | cpu->dx); /* or dx, dx */
                LES_OBJ(cpu);
                if (cc_ne(cpu)) {
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_Y), dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_Y))));
                } else {
                    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_Y), inc16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_Y))));
                }
            }
        }

        /* volume = clamp(0x7F - x / 2, 0, 0x7F), computed as in the image (the
         * clamp expression is evaluated again for the upper bound check and
         * again for the result). */
        HALF_OBJ_X(cpu);
        cpu->dx = VOLUME_MAX;
        cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
        if (cc_l(cpu)) {
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        } else {
            HALF_OBJ_X(cpu);
            push16(cpu, cpu->ax);
            cpu->ax = VOLUME_MAX;
            cpu->dx = pop16(cpu);
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
        }
        flags_cmp16(cpu, cpu->ax, VOLUME_MAX);
        if (cc_l(cpu)) {
            HALF_OBJ_X(cpu);
            cpu->dx = VOLUME_MAX;
            cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
            if (cc_l(cpu)) {
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            } else {
                HALF_OBJ_X(cpu);
                push16(cpu, cpu->ax);
                cpu->ax = VOLUME_MAX;
                cpu->dx = pop16(cpu);
                cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
            }
        } else {
            cpu->ax = VOLUME_MAX;
        }
        set_bp16(cpu, LOCAL_VOLUME, cpu->ax);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_1B5D, fn_08FB5);       /* call 0862:0995 */
        pop_args(cpu, 0x2);
    }

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1CD27: address shim for existing call sites. */
void fn_1CD27(CPU *cpu) { update_mall_sound(cpu); }

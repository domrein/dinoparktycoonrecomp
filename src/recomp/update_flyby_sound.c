/*
 * update_flyby_sound.c - cleaned body of fn_1FF1C (linear 0x1FF1C).
 *
 * Far (SEG_1D0A). No arguments, no frame. Called from
 * update_flyby_critter (fn_1FFA3), setup_critter_screen and recomp_011.c.
 *
 *   ds:[0x5EE9] == -1 -> ds:[0x5EE9] = ds:[0xBA92]
 *   ds:[0x5EE9] += rand() % 100 - rand() % 100 (signed idiv)
 *   clamp ds:[0x5EE9] to ds:[0xBA92] - 1000 .. ds:[0xBA92] + 1000 (signed)
 *   fn_08CCD(ds:0xBA50 far, ds:[0x5EE9]) sets the sound parameter;
 *   fn_08B64(ds:0xBA50 far) plays it.
 *
 * setup_critter_screen loads "beezd.abt" into ds:0xBA50 and stores its
 * +0xA word in ds:[0xBA92].
 *
 * The name update_flyby_sound is inferred from behavior. fn_1FF1C is kept as a one-line shim.
 *
 * src/recomp/fn_1FF1C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1FF1C(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1FF1C");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FF1C_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FF1C_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9), 0xFFFF); /* cmp word ds:[0x5EE9], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1FF1C_000018;  /* jne 0x0018 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
// L_fn_1FF1C_000018:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x002D; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9), cpu->ax))); /* add word ds:[0x5EE9], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC18)); /* add ax, 0xFC18 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE9)); /* cmp ax, word ds:[0x5EE9] */
//     if (cc_le(cpu)) goto L_fn_1FF1C_00004D;  /* jle 0x004D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFC18)); /* add ax, 0xFC18 */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
//     goto L_fn_1FF1C_000062;                  /* jmp 0x0062 */
// L_fn_1FF1C_00004D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E8)); /* add ax, 0x3E8 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5EE9)); /* cmp ax, word ds:[0x5EE9] */
//     if (cc_ge(cpu)) goto L_fn_1FF1C_000062;  /* jge 0x0062 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E8)); /* add ax, 0x3E8 */
//     mem_write16(cpu, cpu->ds, 0x5EE9, (uint16_t)(cpu->ax)); /* mov word ds:[0x5EE9], ax */
// L_fn_1FF1C_000062:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5EE9)); /* push word ds:[0x5EE9] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA52)); /* push word ds:[0xBA52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA50)); /* push word ds:[0xBA50] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08CCD(cpu);                           /* call 0862:06AD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA52)); /* push word ds:[0xBA52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA50)); /* push word ds:[0xBA50] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08B64(cpu);                           /* call 0862:0544 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* DGROUP globals */
#define FLYBY_SOUND_PARAM   0x5EE9      /* word: current sound parameter, -1 = not initialised */
#define FLYBY_SOUND_BASE    0xBA92      /* word: base value (the +0xA word of the beezd resource, inferred) */
#define FLYBY_SOUND_LO      0xBA50      /* far pointer to the beezd sound */
#define FLYBY_SOUND_HI      0xBA52
#define RAND_MOD            0x64
#define PARAM_RANGE         0x3E8       /* 1000 */
#define PARAM_RANGE_NEG     0xFC18      /* -1000 */

/* Linear 0x1FF1C. */
void update_flyby_sound(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FF1C");
    stack_check(cpu, SEG_1D0A);

    /* First use: start from the base value. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FLYBY_SOUND_PARAM), 0xFFFF);
    if (cc_e(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, FLYBY_SOUND_BASE);
        mem_write16(cpu, cpu->ds, FLYBY_SOUND_PARAM, cpu->ax);
    }

    /* param += rand() % 100 - rand() % 100 (signed idiv). */
    far_call(cpu, SEG_1D0A, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = RAND_MOD;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
    push16(cpu, cpu->dx);
    far_call(cpu, SEG_1D0A, fn_01B4D);       /* call 0000:1B4D */
    cpu->bx = RAND_MOD;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x002D; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = pop16(cpu);
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    mem_write16(cpu, cpu->ds, FLYBY_SOUND_PARAM, flags_add16(cpu, mem_read16(cpu, cpu->ds, FLYBY_SOUND_PARAM), cpu->ax));

    /* Clamp to base - 1000 .. base + 1000 (signed). */
    cpu->ax = mem_read16(cpu, cpu->ds, FLYBY_SOUND_BASE);
    cpu->ax = flags_add16(cpu, cpu->ax, PARAM_RANGE_NEG);
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, FLYBY_SOUND_PARAM));
    if (cc_g(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, FLYBY_SOUND_BASE);
        cpu->ax = flags_add16(cpu, cpu->ax, PARAM_RANGE_NEG);
        mem_write16(cpu, cpu->ds, FLYBY_SOUND_PARAM, cpu->ax);
    } else {
        cpu->ax = mem_read16(cpu, cpu->ds, FLYBY_SOUND_BASE);
        cpu->ax = flags_add16(cpu, cpu->ax, PARAM_RANGE);
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, FLYBY_SOUND_PARAM));
        if (cc_l(cpu)) {
            cpu->ax = mem_read16(cpu, cpu->ds, FLYBY_SOUND_BASE);
            cpu->ax = flags_add16(cpu, cpu->ax, PARAM_RANGE);
            mem_write16(cpu, cpu->ds, FLYBY_SOUND_PARAM, cpu->ax);
        }
    }

    /* Set the sound parameter (fn_08CCD) and play the sound (fn_08B64). */
    push16(cpu, mem_read16(cpu, cpu->ds, FLYBY_SOUND_PARAM));
    push16(cpu, mem_read16(cpu, cpu->ds, FLYBY_SOUND_HI));
    push16(cpu, mem_read16(cpu, cpu->ds, FLYBY_SOUND_LO));
    far_call(cpu, SEG_1D0A, fn_08CCD);       /* call 0862:06AD */
    pop_args(cpu, 0x6);
    push16(cpu, mem_read16(cpu, cpu->ds, FLYBY_SOUND_HI));
    push16(cpu, mem_read16(cpu, cpu->ds, FLYBY_SOUND_LO));
    far_call(cpu, SEG_1D0A, fn_08B64);       /* call 0862:0544 */
    pop_args(cpu, 0x4);
    far_return(cpu);
}

/* 0x1FF1C: address shim for existing call sites. */
void fn_1FF1C(CPU *cpu) { update_flyby_sound(cpu); }

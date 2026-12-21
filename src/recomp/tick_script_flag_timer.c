/*
 * tick_script_flag_timer.c - cleaned body of fn_1C161 (linear 0x1C161).
 *
 * Far (SEG_1B5D:0B91), called from fn_1BDA2 for indices 0..4 and
 * ds:[0xB8E7]. Argument: int16_t index at ss:[bp+6]. SI is saved.
 *
 * Per-index countdown word ds:0xB8E9[index] (ds:[bx - 0x4717]) and script
 * flag word ds:0xA8B8[index] (ds:[bx - 0x5748]):
 *   countdown != 0: decrement it; if it reached 0, flag = 1, and for
 *     index 0 or 2 play the sound at far ds:[0xBA98];
 *   countdown == 0: if flag == 0, countdown = rand() % 1000.
 * Returns AX = 1.
 *
 * The unreachable duplicate jmp after the sound call is not kept.
 * Name inferred from behavior. fn_1C161 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1C161(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1C161");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1C161_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1C161_000012:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717)), 0x0); /* cmp word ds:[bx+-0x4717], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C161_000057;   /* je 0x0057 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x4717] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717)), 0x0); /* cmp word ds:[bx+-0x4717], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C161_000075;  /* jne 0x0075 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(0x1)); /* mov word ds:[bx+-0x5748], 0x1 */
//     flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
//     if (cc_e(cpu)) goto L_fn_1C161_000043;   /* je 0x0043 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_1C161_000075;  /* jne 0x0075 */
// L_fn_1C161_000043:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08B64(cpu);                           /* call 0862:0544 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1C161_000075;                  /* jmp 0x0075 */
//     goto L_fn_1C161_000075;                  /* jmp 0x0075 */
// L_fn_1C161_000057:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748)), 0x0); /* cmp word ds:[bx+-0x5748], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C161_000075;  /* jne 0x0075 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3E8);             /* mov bx, 0x3E8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x006B; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4717], dx */
// L_fn_1C161_000075:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_INDEX        0x6
#define FLAG_COUNTDOWN   (-0x4717) /* ds:0xB8E9 */
#define SCRIPT_FLAGS     (-0x5748) /* ds:0xA8B8 */
#define SOUND_LO         0xBA98
#define SOUND_HI         0xBA9A
#define RANDOM_RANGE     0x3E8

/* bx = index * 2 */
#define INDEX_X2 cpu->bx = cpu->si; cpu->bx = shl16(cpu, cpu->bx, 1)

/* Linear 0x1C161. */
void tick_script_flag_timer(CPU *cpu)
{
    int play_sound;
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1C161");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, ARG_INDEX);
    stack_check(cpu, SEG_1B5D);

    INDEX_X2;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_COUNTDOWN)), 0x0);
    if (!cc_e(cpu)) {
        /* Count down; on expiry raise the flag (and sound for 0 or 2). */
        INDEX_X2;
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_COUNTDOWN),
                    dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_COUNTDOWN))));
        INDEX_X2;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_COUNTDOWN)), 0x0);
        if (cc_e(cpu)) {
            INDEX_X2;
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + SCRIPT_FLAGS), 0x1);
            flags_cmp16(cpu, cpu->si, 0x2);
            play_sound = cc_e(cpu);
            if (!play_sound) {
                cpu->si = logic16(cpu, cpu->si | cpu->si);
                play_sound = !cc_ne(cpu);
            }
            if (play_sound) {
                push16(cpu, mem_read16(cpu, cpu->ds, SOUND_HI));
                push16(cpu, mem_read16(cpu, cpu->ds, SOUND_LO));
                far_call(cpu, SEG_1B5D, fn_08B64);
                pop_args(cpu, 0x4);
            }
        }
    } else {
        /* Idle: start a new random countdown unless the flag is set. */
        INDEX_X2;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SCRIPT_FLAGS)), 0x0);
        if (cc_e(cpu)) {
            far_call(cpu, SEG_1B5D, fn_01B4D);
            cpu->bx = RANDOM_RANGE;
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x006B; recomp_div0("idiv16"); } } /* idiv bx */
            INDEX_X2;
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + FLAG_COUNTDOWN), cpu->dx);
        }
    }

    cpu->ax = 0x1;
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1C161: address shim for existing call sites. */
void fn_1C161(CPU *cpu) { tick_script_flag_timer(cpu); }

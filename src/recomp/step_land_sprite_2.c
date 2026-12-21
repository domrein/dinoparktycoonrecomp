/*
 * step_land_sprite_2.c - cleaned body of fn_1DAC2 (linear 0x1DAC2).
 *
 * Near (SEG_1D0A), called from animate_land_screen (fn_1DBE5, push cs /
 * near call). No arguments. Frame of 4 bytes: far pointer ds:0xBA6C at
 * [bp-4]. Jump table at cs:0xB3B indexed by the state word +4 (states
 * 0..4; above 4 unsigned does nothing). The third 10-byte land sprite
 * record ds:0xBA6C = ds:0xBA58 + 2 * 0xA: +0 x, +2 y, +4 state, +6 frame,
 * +8 timer.
 *
 *   0: frame 0xE, state 1, x = ds:[0x5C4E], y = ds:[0x5C50]
 *   1: frame == 0x11 -> frame 0xE, else frame++; x--; x == 0xF2 ->
 *      frame 0xE, state 3, timer 0x64
 *   4: frame 0x12, state 2, timer 0xA
 *   2: frame 0x13 -> fn_08AB8(ds:0xBA9C far); frame 0x16 -> frame -1,
 *      state 7; else timer != 0 -> timer--, else frame++
 *   3: timer != 0 -> timer--
 *
 * The unreachable tail after the retf is kept verbatim.
 *
 * The name step_land_sprite_2 is inferred from behavior. fn_1DAC2 is kept as a one-line shim.
 *
 * src/recomp/fn_1DAC2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1DAC2(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1DAC2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1DAC2_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1DAC2_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBA6C)); /* mov word ss:[bp+-0x4], 0xBA6C */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
//     flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
//     if (cc_be(cpu)) goto L_fn_1DAC2_000028;  /* jbe 0x0028 */
//     goto L_fn_1DAC2_000115;                  /* jmp 0x0115 */
// L_fn_1DAC2_000028:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0xB3B)); /* jmp word cs:[bx+0xB3B] */
//       switch (_t) {
//         case 0x0A51: goto L_fn_1DAC2_00002F;
//         case 0x0A71: goto L_fn_1DAC2_00004F;
//         case 0x0ACD: goto L_fn_1DAC2_0000AB;
//         case 0x0B22: goto L_fn_1DAC2_000100;
//         case 0x0AB4: goto L_fn_1DAC2_000092;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1DAC2_00002F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xE)); /* mov word es:[bx+0x6], 0xE */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x1)); /* mov word es:[bx+0x4], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C4E)); /* mov ax, word ds:[0x5C4E] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C50)); /* mov ax, word ds:[0x5C50] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1DAC2_00004F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x11); /* cmp word es:[bx+0x6], 0x11 */
//     if (cc_ne(cpu)) goto L_fn_1DAC2_000061;  /* jne 0x0061 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xE)); /* mov word es:[bx+0x6], 0xE */
//     goto L_fn_1DAC2_000068;                  /* jmp 0x0068 */
// L_fn_1DAC2_000061:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x6] */
// L_fn_1DAC2_000068:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0xF2); /* cmp word es:[bx], 0xF2 */
//     if (cc_e(cpu)) goto L_fn_1DAC2_000078;   /* je 0x0078 */
//     goto L_fn_1DAC2_000115;                  /* jmp 0x0115 */
// L_fn_1DAC2_000078:;
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xE)); /* mov word es:[bx+0x6], 0xE */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x3)); /* mov word es:[bx+0x4], 0x3 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x64)); /* mov word es:[bx+0x8], 0x64 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1DAC2_000092:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x12)); /* mov word es:[bx+0x6], 0x12 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x2)); /* mov word es:[bx+0x4], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xA)); /* mov word es:[bx+0x8], 0xA */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1DAC2_0000AB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x13); /* cmp word es:[bx+0x6], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_1DAC2_0000C5;  /* jne 0x00C5 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1DAC2_0000C5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x16); /* cmp word es:[bx+0x6], 0x16 */
//     if (cc_ne(cpu)) goto L_fn_1DAC2_0000DF;  /* jne 0x00DF */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x6], 0xFFFF */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x7)); /* mov word es:[bx+0x4], 0x7 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1DAC2_0000DF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1DAC2_0000F1;   /* je 0x00F1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1DAC2_0000F1:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x6] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1DAC2_000100:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1DAC2_000115;   /* je 0x0115 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1DAC2_000115:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->cx);                    /* push cx */
//     { uint8_t _r = cpu->dh | mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xA)); flags_logic8(cpu, _r); cpu->dh = (uint8_t)(_r); } /* or dh, byte ds:[bx+di+0xA] */
//     int_handler(cpu, 0x0A);                  /* int 0xA */
//     { uint8_t _r = cpu->cl & mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)); flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* and cl, byte ss:[bp+di] */
//     cpu->ah = (uint8_t)(0xA);                /* mov ah, 0xA */
//     fn_1DBE5(cpu); return;                   /* fallthrough 0x01DBE5 */
// }

/* Frame slots */
#define LOCAL_SPR_SEG       (-0x2)      /* far pointer ds:0xBA6C: segment */
#define LOCAL_SPR_OFF       (-0x4)      /* far pointer ds:0xBA6C: offset */
#define FRAME_LOCALS        0x4

/* DGROUP globals */
#define LAND_SPRITE_2       0xBA6C      /* third 10-byte land sprite record (ds:0xBA58 + 2 * 0xA) */
#define SPR_X               0x0
#define SPR_Y               0x2
#define SPR_STATE           0x4
#define SPR_FRAME           0x6
#define SPR_TIMER           0x8
#define SPR2_START_X        0x5C4E      /* word: initial x */
#define SPR2_START_Y        0x5C50      /* word: initial y */
#define SOUND_BA9C_LO       0xBA9C      /* far pointer to a sound */
#define SOUND_BA9C_HI       0xBA9E
#define JUMP_TABLE          0xB3B       /* cs:0xB3B: jump table for states 0..4 */

#define LES_SPR(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_SPR_OFF); (cpu)->es = bp16((cpu), LOCAL_SPR_SEG); } while (0)
#define SPR16(cpu, off) mem_read16((cpu), (cpu)->es, (uint16_t)((cpu)->bx + (off)))
#define SET_SPR16(cpu, off, v) mem_write16((cpu), (cpu)->es, (uint16_t)((cpu)->bx + (off)), (uint16_t)(v))

/* Epilogue: drop the frame, retf. */
#define EPILOGUE(cpu) do { \
    (cpu)->sp = (cpu)->bp; \
    (cpu)->bp = pop16(cpu); \
    far_return(cpu); \
} while (0)

/* Linear 0x1DAC2. */
void step_land_sprite_2(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1DAC2");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_1D0A);

    /* [bp-4] = ds:0xBA6C; BX = state (+4). States above 4 (unsigned) do nothing. */
    set_bp16(cpu, LOCAL_SPR_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_SPR_OFF, LAND_SPRITE_2);
    LES_SPR(cpu);
    cpu->bx = SPR16(cpu, SPR_STATE);
    flags_cmp16(cpu, cpu->bx, 0x4);
    if (cc_a(cpu)) {
        EPILOGUE(cpu);
        return;
    }
    cpu->bx = shl16(cpu, cpu->bx, 0x1);
    { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + JUMP_TABLE)); /* jmp word cs:[bx+0xB3B] */
      switch (_t) {
        case 0x0A51:
            /* State 0: start walking in: frame 0xE, state 1, x/y from ds:0x5C4E/0x5C50. */
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_FRAME, 0xE);
            SET_SPR16(cpu, SPR_STATE, 0x1);
            cpu->ax = mem_read16(cpu, cpu->ds, SPR2_START_X);
            SET_SPR16(cpu, SPR_X, cpu->ax);
            cpu->ax = mem_read16(cpu, cpu->ds, SPR2_START_Y);
            SET_SPR16(cpu, SPR_Y, cpu->ax);
            break;
        case 0x0A71:
            /* State 1: cycle frames 0xE..0x11 and move x left; at x == 0xF2 wait in state 3. */
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0x11);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_FRAME, 0xE);
            } else {
                LES_SPR(cpu);
                SET_SPR16(cpu, SPR_FRAME, inc16(cpu, SPR16(cpu, SPR_FRAME)));
            }
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_X, dec16(cpu, SPR16(cpu, SPR_X)));
            flags_cmp16(cpu, SPR16(cpu, SPR_X), 0xF2);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_FRAME, 0xE);
                SET_SPR16(cpu, SPR_STATE, 0x3);
                SET_SPR16(cpu, SPR_TIMER, 0x64);
            }
            break;
        case 0x0AB4:
            /* State 4: begin the action animation: frame 0x12, state 2, timer 0xA. */
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_FRAME, 0x12);
            SET_SPR16(cpu, SPR_STATE, 0x2);
            SET_SPR16(cpu, SPR_TIMER, 0xA);
            break;
        case 0x0ACD:
            /* State 2: play the sound at frame 0x13; at frame 0x16 hide (frame -1, state 7);
             * otherwise count the timer down, then advance the frame. */
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0x13);
            if (cc_e(cpu)) {
                push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_HI));
                push16(cpu, mem_read16(cpu, cpu->ds, SOUND_BA9C_LO));
                far_call(cpu, SEG_1D0A, fn_08AB8);       /* call 0862:0498 */
                pop_args(cpu, 0x4);
            }
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_FRAME), 0x16);
            if (cc_e(cpu)) {
                SET_SPR16(cpu, SPR_FRAME, 0xFFFF);
                SET_SPR16(cpu, SPR_STATE, 0x7);
                break;
            }
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_TIMER), 0x0);
            if (cc_ne(cpu)) {
                SET_SPR16(cpu, SPR_TIMER, dec16(cpu, SPR16(cpu, SPR_TIMER)));
                break;
            }
            LES_SPR(cpu);
            SET_SPR16(cpu, SPR_FRAME, inc16(cpu, SPR16(cpu, SPR_FRAME)));
            break;
        case 0x0B22:
            /* State 3: count the timer down while it is non-zero. */
            LES_SPR(cpu);
            flags_cmp16(cpu, SPR16(cpu, SPR_TIMER), 0x0);
            if (cc_ne(cpu)) {
                LES_SPR(cpu);
                SET_SPR16(cpu, SPR_TIMER, dec16(cpu, SPR16(cpu, SPR_TIMER)));
            }
            break;
        default:
            recomp_dispatch(cpu, SEG_1D0A, _t);
            return;
      } }
    EPILOGUE(cpu);
    return;

    /* Unreachable tail after the retf (data bytes decoded as code), kept verbatim. */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint8_t _r = cpu->dh | mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xA)); flags_logic8(cpu, _r); cpu->dh = (uint8_t)(_r); } /* or dh, byte ds:[bx+di+0xA] */
    int_handler(cpu, 0x0A);                  /* int 0xA */
    { uint8_t _r = cpu->cl & mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)); flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* and cl, byte ss:[bp+di] */
    cpu->ah = (uint8_t)(0xA);                /* mov ah, 0xA */
    fn_1DBE5(cpu); return;                   /* fallthrough 0x01DBE5 */
}

/* 0x1DAC2: address shim for existing call sites. */
void fn_1DAC2(CPU *cpu) { step_land_sprite_2(cpu); }

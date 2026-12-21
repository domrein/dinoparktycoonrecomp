/*
 * set_act_anim_mode.c - cleaned body of fn_1AAAE (linear 0x1AAAE).
 *
 * Far (SEG_1A4E:05CE), ACT script command handler called from fn_1A649.
 * Argument: uint8_t mode at ss:[bp+6] (5 = forward, 6 = reverse, 7 = ping-pong).
 * Zeroes the current object's 32-byte frame sequence (+0xAD) via fn_05000,
 * fills indices 0..frame_count-1 (+0x99), and for mode 7 appends the
 * descending frames frame_count-2..1 followed by a 0xFF terminator.
 * Stores mode (+0xAB), resets sequence index (+0xAC) to 0, and initializes
 * current frame (+0x9A) to frame_count-1 for mode 6 or 0 otherwise.
 * Returns AX = 0.
 *
 * Name inferred from behavior. fn_1AAAE is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AAAE(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AAAE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AAAE_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AAAE_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xAD)); /* add ax, 0xAD */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     goto L_fn_1AAAE_000053;                  /* jmp 0x0053 */
// L_fn_1AAAE_000042:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add bx, word ss:[bp+-0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xAD], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
// L_fn_1AAAE_000053:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_1AAAE_000042;   /* jg 0x0042 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x7); /* cmp byte ss:[bp+0x6], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_1AAAE_0000A4;  /* jne 0x00A4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_1AAAE_000092;                  /* jmp 0x0092 */
// L_fn_1AAAE_00007E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add bx, word ss:[bp+-0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xAD], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x8] */
// L_fn_1AAAE_000092:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_1AAAE_00007E;   /* jg 0x007E */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add bx, word ss:[bp+-0x6] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD), (uint8_t)(0xFF)); /* mov byte es:[bx+0xAD], 0xFF */
// L_fn_1AAAE_0000A4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xAB], al */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB)), 0x6); /* cmp byte es:[bx+0xAB], 0x6 */
//     if (cc_ne(cpu)) goto L_fn_1AAAE_0000CB;  /* jne 0x00CB */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec al */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x9A], al */
//     goto L_fn_1AAAE_0000D4;                  /* jmp 0x00D4 */
// L_fn_1AAAE_0000CB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(0x0)); /* mov byte es:[bx+0x9A], 0x0 */
// L_fn_1AAAE_0000D4:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_MODE           0x6    /* uint8_t animation mode */
#define FRAME_LOCALS       0x8
#define LOCAL_OBJ_SEG      (-0x2) /* far pointer to current object (seg) */
#define LOCAL_OBJ_OFF      (-0x4) /* far pointer to current object (off) */
#define LOCAL_SEQ_IDX      (-0x6) /* sequence write index */
#define LOCAL_REV_FRAME    (-0x8) /* descending frame index for ping-pong */
#define CUR_OBJECT         0x580E /* current ACT object index */
#define OBJECTS_BASE       0xA8F8 /* ds:0xA8F8: ACT object table */
#define OBJECT_RECORD_SIZE 0xEA
#define OBJ_FRAME_COUNT    0x99   /* int8_t number of frames */
#define OBJ_CUR_FRAME      0x9A   /* uint8_t current frame index */
#define OBJ_ANIM_MODE      0xAB   /* uint8_t animation mode */
#define OBJ_ANIM_POS       0xAC   /* uint8_t sequence position */
#define OBJ_ANIM_SEQ       0xAD   /* uint8_t[32] frame sequence */
#define ANIM_SEQ_LEN       0x20
#define MODE_REVERSE       0x6
#define MODE_PINGPONG      0x7

#define LES_OBJ(cpu)     do {         (cpu)->bx = bp16((cpu), LOCAL_OBJ_OFF);         (cpu)->es = bp16((cpu), LOCAL_OBJ_SEG);     } while (0)

/* Linear 0x1AAAE. */
void set_act_anim_mode(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AAAE");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_1A4E);

    /* Compute far pointer to current ACT object record. */
    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, OBJECTS_BASE);
    set_bp16(cpu, LOCAL_OBJ_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_OBJ_OFF, cpu->ax);

    /* Zero the 32-byte animation sequence array at obj+0xAD. */
    cpu->ax = ANIM_SEQ_LEN;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    cpu->ax = flags_add16(cpu, bp16(cpu, LOCAL_OBJ_OFF), OBJ_ANIM_SEQ);
    push16(cpu, bp16(cpu, LOCAL_OBJ_SEG));
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1A4E, fn_05000);
    pop_args(cpu, 0x8);

    /* Fill ascending frame sequence 0 .. frame_count - 1. */
    set_bp16(cpu, LOCAL_SEQ_IDX, 0);
    for (;;) {
        LES_OBJ(cpu);
        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAME_COUNT));
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
        flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_SEQ_IDX));
        RECOMP_TICK(cpu);
        if (!cc_g(cpu))
            break;
        LES_OBJ(cpu);
        cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOCAL_SEQ_IDX));
        cpu->al = bp8(cpu, LOCAL_SEQ_IDX);
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_SEQ), cpu->al);
        set_bp16(cpu, LOCAL_SEQ_IDX, inc16(cpu, bp16(cpu, LOCAL_SEQ_IDX)));
    }

    /* Mode 7 (ping-pong): append descending frames frame_count-2 .. 1, then 0xFF. */
    flags_cmp8(cpu, bp8(cpu, ARG_MODE), MODE_PINGPONG);
    if (cc_e(cpu)) {
        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAME_COUNT));
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
        set_bp16(cpu, LOCAL_SEQ_IDX, cpu->ax);

        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAME_COUNT));
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
        cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFE);
        set_bp16(cpu, LOCAL_REV_FRAME, cpu->ax);

        for (;;) {
            flags_cmp16(cpu, bp16(cpu, LOCAL_REV_FRAME), 0);
            RECOMP_TICK(cpu);
            if (!cc_g(cpu))
                break;
            LES_OBJ(cpu);
            cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOCAL_SEQ_IDX));
            cpu->al = bp8(cpu, LOCAL_REV_FRAME);
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_SEQ), cpu->al);
            set_bp16(cpu, LOCAL_SEQ_IDX, inc16(cpu, bp16(cpu, LOCAL_SEQ_IDX)));
            set_bp16(cpu, LOCAL_REV_FRAME, dec16(cpu, bp16(cpu, LOCAL_REV_FRAME)));
        }

        LES_OBJ(cpu);
        cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOCAL_SEQ_IDX));
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_SEQ), 0xFF);
    }

    /* Commit mode, reset sequence position, and set starting frame. */
    LES_OBJ(cpu);
    cpu->al = bp8(cpu, ARG_MODE);
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_MODE), cpu->al);
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_POS), 0);

    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ANIM_MODE)), MODE_REVERSE);
    if (cc_e(cpu)) {
        cpu->al = dec8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAME_COUNT)));
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_CUR_FRAME), cpu->al);
    } else {
        LES_OBJ(cpu);
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_CUR_FRAME), 0);
    }

    cpu->ax = logic16(cpu, 0);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AAAE: address shim for existing call sites. */
void fn_1AAAE(CPU *cpu) { set_act_anim_mode(cpu); }

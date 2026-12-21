/*
 * reset_land_sprites.c - cleaned body of fn_1D746 (linear 0x1D746).
 *
 * Far (SEG_1D0A), entry 1D0A:06A6. No arguments. Frame of 4 bytes: far
 * pointer to the current record at [bp-4]. Called from
 * land_screen_handler (fn_1DFF3, when ds:[0xBA96] == -1) and
 * start_period_view.
 *
 * For each of the three 10-byte land sprite records at ds:0xBA58 (i < 3,
 * signed): words +4 (state), +6 (frame) and +8 (timer) = 0.
 *
 * The name reset_land_sprites is inferred from behavior. fn_1D746 is kept as a one-line shim.
 *
 * src/recomp/fn_1D746_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1D746(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D746");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D746_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D746_000011:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBA58)); /* mov word ss:[bp+-0x4], 0xBA58 */
//     goto L_fn_1D746_000037;                  /* jmp 0x0037 */
// L_fn_1D746_00001D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x0)); /* mov word es:[bx+0x4], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x0)); /* mov word es:[bx+0x6], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
// L_fn_1D746_000037:;
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1D746_00001D;   /* jl 0x001D */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Frame slots */
#define LOCAL_REC_SEG       (-0x2)      /* far pointer to the current record: segment */
#define LOCAL_REC_OFF       (-0x4)      /* far pointer to the current record: offset */
#define FRAME_LOCALS        0x4

/* DGROUP globals */
#define LAND_SPRITES        0xBA58      /* three 10-byte land sprite records */
#define LAND_SPRITE_SIZE    0xA
#define LAND_SPRITE_COUNT   0x3
#define SPR_STATE           0x4         /* word +4: animation state */
#define SPR_FRAME           0x6         /* word +6: frame, -1 = hidden */
#define SPR_TIMER           0x8         /* word +8 */

#define LES_REC(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_REC_OFF); (cpu)->es = bp16((cpu), LOCAL_REC_SEG); } while (0)

/* Linear 0x1D746. */
void reset_land_sprites(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D746");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_1D0A);

    /* AX counts the records; [bp-4] walks the three 10-byte records at ds:0xBA58. */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    set_bp16(cpu, LOCAL_REC_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_REC_OFF, LAND_SPRITES);
    for (;;) {
        flags_cmp16(cpu, cpu->ax, LAND_SPRITE_COUNT); /* cmp ax, 0x3 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        LES_REC(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + SPR_STATE), 0);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + SPR_FRAME), 0);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + SPR_TIMER), 0);
        cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
        set_bp16(cpu, LOCAL_REC_OFF, flags_add16(cpu, bp16(cpu, LOCAL_REC_OFF), LAND_SPRITE_SIZE));
    }

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1D746: address shim for existing call sites. */
void fn_1D746(CPU *cpu) { reset_land_sprites(cpu); }

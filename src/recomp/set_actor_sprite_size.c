/*
 * set_actor_sprite_size.c - cleaned body of fn_15723 (linear 0x15723).
 *
 * Far, entry 13C5:1AD3. Argument: far pointer to an actor at
 * ss:[bp+6]:[bp+8]. No locals.
 *
 * Copies the size of the actor's sprite from the static sprite table at
 * ds:0xA4E0 (0x19-byte shape records, index = actor word +0x2C):
 *   actor word +0x16 = record width (word +0);
 *   actor word +0x18 = record height (byte +2).
 * Called by the pen dino update code.
 *
 * The name set_actor_sprite_size is inferred from behavior. fn_15723 is a
 * one-line shim.
 *
 * src/recomp/fn_15723_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ACTOR_OFF 0x6
#define ARG_ACTOR_SEG 0x8
#define ACTOR_WIDTH   0x16
#define ACTOR_HEIGHT  0x18
#define ACTOR_SPRITE  0x2C      /* index into the static sprite table */
#define SPRITE_TABLE  0xA4E0    /* 0x19-byte shape records */
#define SPRITE_SIZE   0x19
#define SPR_WIDTH     0x0
#define SPR_HEIGHT    0x2       /* byte */

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_15723(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_15723");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_15723_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_15723_00000E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B20))); /* mov ax, word ds:[bx+-0x5B20] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x16], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B1E))); /* mov al, byte ds:[bx+-0x5B1E] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x18], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void set_actor_sprite_size(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_15723");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_13C5);

    /* actor->width (+0x16) = sprite table[actor->+0x2C].width (+0) */
    { uint16_t _o = bp16(cpu, ARG_ACTOR_OFF); uint16_t _s = bp16(cpu, ARG_ACTOR_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + ACTOR_SPRITE))); /* mov ax, word es:[bx+0x2C] */
    cpu->dx = (uint16_t)(SPRITE_SIZE);       /* mov dx, 0x19 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPRITE_TABLE + SPR_WIDTH))); /* mov ax, word ds:[bx+-0x5B20] */
    cpu->bx = bp16(cpu, ARG_ACTOR_OFF); /* mov bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + ACTOR_WIDTH), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x16], ax */

    /* actor->height (+0x18) = sprite table[actor->+0x2C].height (byte +2) */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + ACTOR_SPRITE))); /* mov ax, word es:[bx+0x2C] */
    cpu->dx = (uint16_t)(SPRITE_SIZE);       /* mov dx, 0x19 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + SPRITE_TABLE + SPR_HEIGHT))); /* mov al, byte ds:[bx+-0x5B1E] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = bp16(cpu, ARG_ACTOR_OFF); /* mov bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + ACTOR_HEIGHT), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x18], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_15723(CPU *cpu) { set_actor_sprite_size(cpu); }

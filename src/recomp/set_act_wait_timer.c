/*
 * set_act_wait_timer.c - cleaned body of fn_1A9E4 (linear 0x1A9E4).
 *
 * Far (SEG_1A4E:0504), ACT script command handler called from fn_1A649.
 * Argument: int16_t delay at ss:[bp+6].
 * Sign-extends delay to 32 bits, adds it to the 32-bit tick timer at
 * ds:0x258/0x25A, and stores the resulting wake-up tick into the current
 * object record ds:0xA8F8[ds:0x580E] at +0xD1/+0xD3 (ds:[bx - 0x5637] /
 * ds:[bx - 0x5635]). Returns AX = 0.
 *
 * Name inferred from behavior. fn_1A9E4 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1A9E4(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1A9E4");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A9E4_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A9E4_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5635), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5635], ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5637), (uint16_t)(cpu->cx)); /* mov word ds:[bx+-0x5637], cx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_DELAY          0x6       /* int16_t tick delay */
#define TIMER_LO           0x258     /* 32-bit global tick counter (low) */
#define TIMER_HI           0x25A     /* 32-bit global tick counter (high) */
#define CUR_OBJECT         0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE 0xEA
#define OBJ_WAIT_LO        (-0x5637) /* ds:0xA8F8 + 0xD1: wait timer low */
#define OBJ_WAIT_HI        (-0x5635) /* ds:0xA8F8 + 0xD3: wait timer high */

/* Linear 0x1A9E4. */
void set_act_wait_timer(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A9E4");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_1A4E);

    /* Sign-extend delay and add to 32-bit tick timer ds:0x25A:0x258. */
    cpu->ax = bp16(cpu, ARG_DELAY);
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    cpu->bx = mem_read16(cpu, cpu->ds, TIMER_HI);
    cpu->cx = mem_read16(cpu, cpu->ds, TIMER_LO);
    cpu->cx = flags_add16(cpu, cpu->cx, cpu->ax);
    cpu->bx = flags_adc(cpu, cpu->bx, cpu->dx, 16);

    /* Store wait-until timer into current object record. */
    cpu->ax = mem_read16(cpu, cpu->ds, CUR_OBJECT);
    cpu->dx = OBJECT_RECORD_SIZE;
    imul16(cpu, cpu->dx);
    {
        uint16_t tmp = cpu->ax;
        cpu->ax = cpu->bx;
        cpu->bx = tmp;
    }
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_WAIT_HI), cpu->ax);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_WAIT_LO), cpu->cx);

    cpu->ax = logic16(cpu, 0);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1A9E4: address shim for existing call sites. */
void fn_1A9E4(CPU *cpu) { set_act_wait_timer(cpu); }

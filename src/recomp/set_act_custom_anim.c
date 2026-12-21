/*
 * set_act_custom_anim.c - cleaned body of fn_1AA17 (linear 0x1AA17).
 *
 * Far (SEG_1A4E:0537), ACT script command handler called from fn_1A649.
 * Arguments: uint8_t mode at ss:[bp+6], int16_t count at ss:[bp+8].
 * Zeroes the current object's 32-byte animation sequence at +0xAD via
 * fn_05000 (_fmemset), copies count bytes from the staging buffer at
 * ds:0xB882 (ds:[si - 0x477E]) into +0xAD, sets animation mode (+0xAB)
 * to mode and sequence index (+0xAC) to 0xFF, and sets the 32-bit next-
 * frame timer (+0xA7/+0xA9) to global timer - 1. Returns AX = 0.
 *
 * Name inferred from behavior. fn_1AA17 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_1AA17(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1AA17");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1AA17_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1AA17_000013:;
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA9A5)); /* add ax, 0xA9A5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1AA17_00004A;                  /* jmp 0x004A */
// L_fn_1AA17_000033:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x477E))); /* mov al, byte ds:[si+-0x477E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x565B), (uint8_t)(cpu->al)); /* mov byte ds:[bx+-0x565B], al */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1AA17_00004A:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1AA17_000033;   /* jl 0x0033 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x565D), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x565D], dl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x565C), (uint8_t)(0xFF)); /* mov byte ds:[bx+-0x565C], 0xFF */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFF)); /* add dx, 0xFFFF */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0xFFFF, 16)); /* adc ax, 0xFFFF */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x565F), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x565F], ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5661), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5661], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_MODE           0x6       /* uint8_t animation mode */
#define ARG_COUNT          0x8       /* int16_t frame sequence length */
#define TIMER_LO           0x258     /* 32-bit global tick counter (low) */
#define TIMER_HI           0x25A     /* 32-bit global tick counter (high) */
#define CUR_OBJECT         0x580E    /* current ACT object index */
#define OBJECT_RECORD_SIZE 0xEA
#define SEQ_STAGING_BUF    (-0x477E) /* ds:0xB882: staged frame sequence */
#define OBJ_ANIM_TIMER_LO  (-0x5661) /* ds:0xA8F8 + 0xA7: anim timer low */
#define OBJ_ANIM_TIMER_HI  (-0x565F) /* ds:0xA8F8 + 0xA9: anim timer high */
#define OBJ_ANIM_MODE      (-0x565D) /* ds:0xA8F8 + 0xAB: anim mode byte */
#define OBJ_ANIM_POS       (-0x565C) /* ds:0xA8F8 + 0xAC: anim seq index */
#define OBJ_ANIM_SEQ       (-0x565B) /* ds:0xA8F8 + 0xAD: 32-byte frame seq */
#define OBJ_ANIM_SEQ_ABS   0xA9A5    /* (uint16_t)(0xA8F8 + 0xAD) */
#define ANIM_SEQ_LEN       0x20

#define MUL_CUR_RECORD(cpu)     do {         (cpu)->ax = mem_read16((cpu), (cpu)->ds, CUR_OBJECT);         (cpu)->dx = OBJECT_RECORD_SIZE;         imul16((cpu), (cpu)->dx);     } while (0)

/* Linear 0x1AA17. */
void set_act_custom_anim(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1AA17");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_COUNT);
    stack_check(cpu, SEG_1A4E);

    /* Zero the object's 32-byte animation sequence array. */
    cpu->ax = ANIM_SEQ_LEN;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    MUL_CUR_RECORD(cpu);
    cpu->ax = flags_add16(cpu, cpu->ax, OBJ_ANIM_SEQ_ABS);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1A4E, fn_05000);
    pop_args(cpu, 0x8);

    /* Copy count bytes from staging buffer ds:0xB882 into +0xAD. */
    cpu->si = logic16(cpu, 0);
    for (;;) {
        flags_cmp16(cpu, cpu->si, cpu->di);
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + SEQ_STAGING_BUF));
        push16(cpu, cpu->ax);
        MUL_CUR_RECORD(cpu);
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->si);
        cpu->bx = cpu->ax;
        cpu->ax = pop16(cpu);
        mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_ANIM_SEQ), cpu->al);
        cpu->si = inc16(cpu, cpu->si);
    }

    /* Set animation mode and reset sequence position to 0xFF. */
    MUL_CUR_RECORD(cpu);
    cpu->dl = bp8(cpu, ARG_MODE);
    cpu->bx = cpu->ax;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_ANIM_MODE), cpu->dl);

    MUL_CUR_RECORD(cpu);
    cpu->bx = cpu->ax;
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_ANIM_POS), 0xFF);

    /* Arm animation timer to global_timer - 1 so next tick advances immediately. */
    cpu->ax = mem_read16(cpu, cpu->ds, TIMER_HI);
    cpu->dx = mem_read16(cpu, cpu->ds, TIMER_LO);
    cpu->dx = flags_add16(cpu, cpu->dx, 0xFFFF);
    cpu->ax = flags_adc(cpu, cpu->ax, 0xFFFF, 16);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    MUL_CUR_RECORD(cpu);
    cpu->bx = cpu->ax;
    cpu->ax = pop16(cpu);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_ANIM_TIMER_HI), cpu->ax);
    cpu->ax = pop16(cpu);
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_ANIM_TIMER_LO), cpu->ax);

    cpu->ax = logic16(cpu, 0);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1AA17: address shim for existing call sites. */
void fn_1AA17(CPU *cpu) { set_act_custom_anim(cpu); }

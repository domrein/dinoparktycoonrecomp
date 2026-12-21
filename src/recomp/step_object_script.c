/*
 * step_object_script.c - cleaned body of fn_1A4EA (linear 0x1A4EA).
 *
 * Far, entry 1A4E:000A. One word argument: ss:[bp+6] (execute flag).
 * BP and SI saved; 8 bytes of locals: command byte [bp-7], length
 * [bp-6], two decoded operands [bp-4] and [bp-2]. Stack check.
 *
 * Steps the script of the current object ds:[0x580E] (0xEA-byte records
 * at ds:0xA8F8, far script pointer at +0):
 *   length = fn_1B2AC(&[bp-7] command, &[bp-4], &[bp-2], script pointer)
 *     (near call with CS pushed; decodes the next command)
 *   result = argument != 0 ? fn_1A649(command, [bp-4], [bp-2]) : 0
 *   if result == 0: script pointer offset += length
 *   AX = result
 * Called from step_level_object_scripts (fn_1A39A) with 1, and from
 * fn_1A3xx neighbours with 0 (decode only).
 *
 * The name step_object_script is inferred from behavior. fn_1A4EA is a
 * one-line shim.
 *
 * src/recomp/fn_1A4EA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_1A4EA(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1A4EA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A4EA_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A4EA_000012:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5706))); /* push word ds:[bx+-0x5706] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708))); /* push word ds:[bx+-0x5708] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2)); /* lea ax, word ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7)); /* lea ax, word ss:[bp+-0x7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1B2AC(cpu);                           /* call 0x0DC2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1A4EA_00005E;   /* je 0x005E */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7))); /* mov al, byte ss:[bp+-0x7] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1A4E);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1A649(cpu);                           /* call 0x015F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_1A4EA_000060;                  /* jmp 0x0060 */
// L_fn_1A4EA_00005E:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_1A4EA_000060:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_1A4EA_000075;  /* jne 0x0075 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)), cpu->ax))); /* add word ds:[bx+-0x5708], ax */
// L_fn_1A4EA_000075:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_EXECUTE        0x6
#define LOCAL_COMMAND      (-0x7)   /* byte */
#define LOCAL_LENGTH       (-0x6)
#define LOCAL_OPERAND1     (-0x4)
#define LOCAL_OPERAND2     (-0x2)
#define FRAME_LOCALS       0x8
#define CUR_OBJECT         0x580E   /* current object index */
#define OBJECT_RECORD_SIZE 0xEA
#define OBJ_SCRIPT_OFF     (-0x5708) /* ds:0xA8F8 + 0x00: script pointer offset */
#define OBJ_SCRIPT_SEG     (-0x5706) /* ds:0xA8F8 + 0x02: script pointer segment */

/* bx = ds:[0x580E] * 0xEA */
#define BX_CUR_RECORD(cpu) \
    do { \
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CUR_OBJECT)); \
        cpu->dx = (uint16_t)(OBJECT_RECORD_SIZE); \
        imul16(cpu, cpu->dx); \
        cpu->bx = (uint16_t)(cpu->ax); \
    } while (0)

void step_object_script(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1A4EA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1A4E);

    cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */

    /* Decode the next command of the current object's script. */
    BX_CUR_RECORD(cpu);
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_SCRIPT_SEG))); /* push word ds:[bx+-0x5706] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_SCRIPT_OFF))); /* push word ds:[bx+-0x5708] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_OPERAND2)); /* lea ax, word ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_OPERAND1)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_COMMAND)); /* lea ax, word ss:[bp+-0x7] */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, cpu->cs);                    /* push cs */
    near_call(cpu, fn_1B2AC);                /* call 0x0DC2 */
    pop_args(cpu, 0x10);                     /* add sp, 0x10 */
    set_bp16(cpu, LOCAL_LENGTH, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */

    /* Execute it unless the argument is 0. */
    flags_cmp16(cpu, bp16(cpu, ARG_EXECUTE), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x005E */
        push16(cpu, bp16(cpu, LOCAL_OPERAND2)); /* push word ss:[bp+-0x2] */
        push16(cpu, bp16(cpu, LOCAL_OPERAND1)); /* push word ss:[bp+-0x4] */
        cpu->al = (uint8_t)(bp8(cpu, LOCAL_COMMAND)); /* mov al, byte ss:[bp+-0x7] */
        cpu->ah = (uint8_t)(0x0);            /* mov ah, 0x0 */
        push16(cpu, cpu->ax);                /* push ax */
        /* nop */                            /* nop */
        push16(cpu, cpu->cs);                /* push cs */
        near_call(cpu, fn_1A649);            /* call 0x015F */
        pop_args(cpu, 0x6);                  /* add sp, 0x6 */
        cpu->si = (uint16_t)(cpu->ax);       /* mov si, ax */
    }

    /* A zero result advances the script pointer by the command length. */
    cpu->si = logic16(cpu, cpu->si | cpu->si); /* or si, si */
    if (cc_e(cpu)) {                         /* jne 0x0075 */
        BX_CUR_RECORD(cpu);
        cpu->ax = (uint16_t)(bp16(cpu, LOCAL_LENGTH)); /* mov ax, word ss:[bp+-0x6] */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_SCRIPT_OFF), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJ_SCRIPT_OFF)), cpu->ax))); /* add word ds:[bx+-0x5708], ax */
    }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1A4EA(CPU *cpu) { step_object_script(cpu); }

/*
 * picture_text_help_key_handler.c - cleaned body of fn_26319 (linear 0x26319).
 *
 * Far, entry 2619:0189. One word argument ss:[bp+6]: hovered id. BP
 * saved, frame of 4 bytes: text far pointer [bp-4]. Stack check.
 * Help key handler installed as ds:[0x97F3] = 2619:0189 by
 * start_picture_screen, enter_text_screen, enter_theories_screen and
 * others.
 *
 *   id == 0: find_object_by_id(6) != 0:0 ? text = get_string(6)
 *                                        : text = get_string(7)
 *   id != 0: text = 0:0
 *   text != 0:0: show_message_box(text, 0, 0, 0)
 *
 * Name inferred from behavior. fn_26319 is a one-line shim.
 *
 * src/recomp/fn_26319_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_26319(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_26319");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26319_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26319_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_26319_00001A;   /* je 0x001A */
//     goto L_fn_26319_000054;                  /* jmp 0x0054 */
// L_fn_26319_00001A:;
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
//     if (cc_e(cpu)) goto L_fn_26319_00003E;   /* je 0x003E */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_26319_00005E;                  /* jmp 0x005E */
// L_fn_26319_00003E:;
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_26319_00005E;                  /* jmp 0x005E */
//     goto L_fn_26319_00005E;                  /* jmp 0x005E */
// L_fn_26319_000054:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
// L_fn_26319_00005E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_26319_00007B;   /* je 0x007B */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_26319_00007B:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID          0x6
#define LOC_TEXT_OFF    (-0x4)
#define LOC_TEXT_SEG    (-0x2)

/* Linear 0x26319. */
void picture_text_help_key_handler(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_26319");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    stack_check(cpu, SEG_234B);

    cpu->ax = bp16(cpu, ARG_ID);
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax);
    if (cc_e(cpu)) {
        cpu->ax = 0x6;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_234B, fn_0BACC);            /* find_object_by_id */
        pop_args(cpu, 0x2);
        cpu->ax = logic16(cpu, cpu->ax | cpu->dx);
        if (!cc_e(cpu)) {
            cpu->ax = 0x6;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_234B, fn_195ED);        /* get_string */
            pop_args(cpu, 0x2);
        } else {
            cpu->ax = 0x7;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_234B, fn_195ED);
            pop_args(cpu, 0x2);
        }
        set_bp16(cpu, LOC_TEXT_SEG, cpu->dx);
        set_bp16(cpu, LOC_TEXT_OFF, cpu->ax);
    } else {
        set_bp16(cpu, LOC_TEXT_SEG, 0x0);
        set_bp16(cpu, LOC_TEXT_OFF, 0x0);
    }

    cpu->ax = bp16(cpu, LOC_TEXT_OFF);
    cpu->ax = logic16(cpu, cpu->ax | bp16(cpu, LOC_TEXT_SEG));
    if (!cc_e(cpu)) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        push16(cpu, cpu->ax);                        /* 0 */
        cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx);
        push16(cpu, cpu->ax);                        /* 0 */
        push16(cpu, cpu->dx);                        /* 0 */
        push16(cpu, bp16(cpu, LOC_TEXT_SEG));
        push16(cpu, bp16(cpu, LOC_TEXT_OFF));
        far_call(cpu, SEG_234B, fn_13336);            /* show_message_box */
        pop_args(cpu, 0xA);
    }
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x26319: address shim for existing call sites. */
void fn_26319(CPU *cpu) { picture_text_help_key_handler(cpu); }

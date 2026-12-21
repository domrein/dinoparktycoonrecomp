/*
 * fade_palette_fully.c - cleaned body of fn_267E8 (linear 0x267E8).
 *
 * Near call (push cs / call near), entry 2619:0658; also reached by far
 * calls through the dispatch table. Arguments: the same seven words
 * step_palette_toward takes:
 *   ss:[bp+0x6]:[bp+0x8]   far pointer to the current palette
 *   ss:[bp+0xA]:[bp+0xC]   far pointer to the target palette
 *   ss:[bp+0xE]            first palette index
 *   ss:[bp+0x10]           last palette index
 *   ss:[bp+0x12]           step (DI); negative = wait -step BIOS ticks
 *                          after each fade step
 * SI and DI are saved; frame of 6 bytes: [bp-2] step result, [bp-6]/[bp-4]
 * wait deadline. Called from draw_text_lines_panel (fn_26C68) and
 * fn_26876.
 *
 * Repeats until the palette reaches the target:
 *   changed = step_palette_toward(cur, target, first, last, DI) (near)
 *   update_cursor()
 *   if SI (the delay) != 0: deadline = BIOS timer ds:[0x25A]:[0x258] + SI
 *     (sign-extended); while deadline > timer (signed compare of the high
 *     words, unsigned of the low words) call update_cursor()
 *   until changed == 0.
 * A negative step is replaced by 1 and its magnitude becomes the delay.
 *
 * The name fade_palette_fully is inferred from behavior. fn_267E8 is kept as a one-line shim.
 *
 * src/recomp/fn_267E8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_267E8(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_267E8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov di, word ss:[bp+0x12] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_267E8_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_267E8_000016:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ge(cpu)) goto L_fn_267E8_000025;  /* jge 0x0025 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     goto L_fn_267E8_000027;                  /* jmp 0x0027 */
// L_fn_267E8_000025:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_267E8_000027:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
// L_fn_267E8_00002C:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_26707(cpu);                           /* call 0xFF1F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_267E8_000082;   /* je 0x0082 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
//     cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0x6], cx */
//     goto L_fn_267E8_00006E;                  /* jmp 0x006E */
// L_fn_267E8_000069:;
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
// L_fn_267E8_00006E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_267E8_000069;   /* jg 0x0069 */
//     if (cc_ne(cpu)) goto L_fn_267E8_000082;  /* jne 0x0082 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_267E8_000069;   /* ja 0x0069 */
// L_fn_267E8_000082:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_267E8_00002C;  /* jne 0x002C */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame): the same seven words step_palette_toward takes */
#define ARG_STEP            0x12        /* step; negative = delay of -step ticks per fade step */

/* Frame slots */
#define FRAME_LOCALS        0x6
#define LOCAL_CHANGED       (-0x2)      /* result of step_palette_toward: 0 when the fade is done */
#define LOCAL_DEADLINE_HI   (-0x4)      /* deadline = BIOS timer + delay */
#define LOCAL_DEADLINE_LO   (-0x6)

/* DGROUP globals */
#define TIMER_LO            0x258       /* BIOS timer tick count, low word */
#define TIMER_HI            0x25A       /* high word */

/* Linear 0x267E8. */
void fade_palette_fully(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_267E8");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_STEP);
    stack_check(cpu, SEG_2619);

    /* DI = step passed on; SI = delay in ticks (0 when the step is >= 0). */
    cpu->di = or16(cpu, cpu->di, cpu->di); /* or di, di */
    if (cc_ge(cpu)) {
        cpu->si = logic16(cpu, 0); /* xor si, si */
    } else {
        cpu->ax = cpu->di;
        cpu->ax = flags_sub16(cpu, 0, cpu->ax); /* neg ax */
        cpu->si = cpu->ax;
        cpu->di = 1;
    }

    set_bp16(cpu, LOCAL_CHANGED, 1);
    do {
        /* step_palette_toward(cur, target, first, last, DI) (near call) */
        push16(cpu, cpu->di);
        push16(cpu, bp16(cpu, 0x10));
        push16(cpu, bp16(cpu, 0xE));
        push16(cpu, bp16(cpu, 0xC));
        push16(cpu, bp16(cpu, 0xA));
        push16(cpu, bp16(cpu, 0x8));
        push16(cpu, bp16(cpu, 0x6));
        far_call(cpu, SEG_2619, step_palette_toward); /* push cs / call near */
        pop_args(cpu, 0xE);
        set_bp16(cpu, LOCAL_CHANGED, cpu->ax);
        far_call(cpu, SEG_2619, update_cursor);

        cpu->si = or16(cpu, cpu->si, cpu->si); /* or si, si */
        if (!cc_e(cpu)) {
            /* deadline = timer + SI (SI sign-extended) */
            cpu->ax = cpu->si;
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            cpu->bx = mem_read16(cpu, cpu->ds, TIMER_HI);
            cpu->cx = mem_read16(cpu, cpu->ds, TIMER_LO);
            cpu->cx = flags_add16(cpu, cpu->cx, cpu->ax);
            cpu->bx = flags_adc(cpu, cpu->bx, cpu->dx, 16);
            set_bp16(cpu, LOCAL_DEADLINE_HI, cpu->bx);
            set_bp16(cpu, LOCAL_DEADLINE_LO, cpu->cx);
            /* wait while deadline > timer (signed high word, unsigned low word) */
            for (;;) {
                cpu->ax = bp16(cpu, LOCAL_DEADLINE_HI);
                cpu->dx = bp16(cpu, LOCAL_DEADLINE_LO);
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, TIMER_HI));
                RECOMP_TICK(cpu);
                if (cc_g(cpu)) {
                    far_call(cpu, SEG_2619, update_cursor);
                    continue;
                }
                if (cc_ne(cpu)) {
                    break;
                }
                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, TIMER_LO));
                RECOMP_TICK(cpu);
                if (!cc_a(cpu)) {
                    break;
                }
                far_call(cpu, SEG_2619, update_cursor);
            }
        }

        flags_cmp16(cpu, bp16(cpu, LOCAL_CHANGED), 0);
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x267E8: address shim for existing call sites. */
void fn_267E8(CPU *cpu) { fade_palette_fully(cpu); }

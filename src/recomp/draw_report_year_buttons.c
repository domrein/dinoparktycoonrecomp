/*
 * draw_report_year_buttons.c - cleaned body of fn_20BF0 (linear 0x20BF0, 202C:0930).
 *
 * Far, no arguments. Frame of 6 bytes: x [bp-0x2] = 0x24A, width [bp-0x4] = 0x21,
 * button height [bp-0x6] = font_height() + 8. SI and DI saved. Stack check.
 * Called near from office_screen_handler (fn_2220C) for office pages 4 and 5,
 * after fn_20E95(page).
 *
 *   first index si = 1 when month ds:[0xCCFE] == 0 and ds:[0x6FCB] == 0, else 0
 *   y = di = 0x2D
 *   while si <= min(ds:[0xCCFC], 4) (signed; the year count, at most 4):
 *     add_hotspot(0x24A, y, 0x24A + 0x21, y + height, si + 0xFB,
 *                 ds:0x6542 "Show history", caller ds)
 *     draw_report_year_button(si) (fn_20ADE, near call)
 *     y += height + 1; si++
 *
 * The name draw_report_year_buttons is inferred from behavior. fn_20BF0 is a one-line shim.
 *
 * src/recomp/fn_20BF0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_20BF0(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_20BF0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_20BF0_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_20BF0_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x24A)); /* mov word ss:[bp+-0x2], 0x24A */
//     cpu->di = (uint16_t)(0x2D);              /* mov di, 0x2D */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x21)); /* mov word ss:[bp+-0x4], 0x21 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x0); /* cmp word ds:[0xCCFE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_20BF0_000039;  /* jne 0x0039 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0x0); /* cmp word ds:[0x6FCB], 0x0 */
//     if (cc_e(cpu)) goto L_fn_20BF0_00003D;   /* je 0x003D */
// L_fn_20BF0_000039:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_20BF0_000040;                  /* jmp 0x0040 */
// L_fn_20BF0_00003D:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_20BF0_000040:;
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_20BF0_000077;                  /* jmp 0x0077 */
// L_fn_20BF0_000044:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6542);            /* mov ax, 0x6542 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFB)); /* add ax, 0xFB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20ADE(cpu);                           /* call 0xFEEE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_20BF0_000077:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x4); /* cmp word ds:[0xCCFC], 0x4 */
//     if (cc_ge(cpu)) goto L_fn_20BF0_000083;  /* jge 0x0083 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
//     goto L_fn_20BF0_000086;                  /* jmp 0x0086 */
// L_fn_20BF0_000083:;
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
// L_fn_20BF0_000086:;
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     RECOMP_TICK(cpu);
//     if (cc_ge(cpu)) goto L_fn_20BF0_000044;  /* jge 0x0044 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_X       (-0x2)
#define LOCAL_WIDTH   (-0x4)
#define LOCAL_HEIGHT  (-0x6)
#define MONTH         0xCCFE
#define FEES_DISABLED 0x6FCB
#define YEAR          0xCCFC
#define STR_SHOW_HISTORY 0x6542

/* Linear 0x20BF0. */
void draw_report_year_buttons(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_20BF0");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_202C);

    set_bp16(cpu, LOCAL_X, 0x24A);
    cpu->di = 0x2D;
    set_bp16(cpu, LOCAL_WIDTH, 0x21);
    far_call(cpu, SEG_202C, fn_10F4A);        /* font_height */
    cpu->ax = flags_add16(cpu, cpu->ax, 0x8);
    set_bp16(cpu, LOCAL_HEIGHT, cpu->ax);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MONTH), 0x0);
    if (!cc_ne(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FEES_DISABLED), 0x0);
        if (cc_e(cpu)) {
            cpu->ax = 0x1;
        } else {
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        }
    } else {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    }
    cpu->si = cpu->ax;

    for (;;) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, YEAR), 0x4);
        if (cc_ge(cpu))
            cpu->ax = 0x4;
        else
            cpu->ax = mem_read16(cpu, cpu->ds, YEAR);
        flags_cmp16(cpu, cpu->ax, cpu->si);
        RECOMP_TICK(cpu);
        if (!cc_ge(cpu))
            break;

        push16(cpu, cpu->ds);
        cpu->ax = STR_SHOW_HISTORY;
        push16(cpu, cpu->ax);
        cpu->ax = cpu->si;
        cpu->ax = flags_add16(cpu, cpu->ax, 0xFB);
        push16(cpu, cpu->ax);
        cpu->ax = cpu->di;
        cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, LOCAL_HEIGHT));
        push16(cpu, cpu->ax);
        cpu->ax = bp16(cpu, LOCAL_X);
        cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, LOCAL_WIDTH));
        push16(cpu, cpu->ax);
        push16(cpu, cpu->di);
        push16(cpu, bp16(cpu, LOCAL_X));
        far_call(cpu, SEG_202C, fn_0B977);    /* add_hotspot */
        pop_args(cpu, 0xE);
        push16(cpu, cpu->si);
        push16(cpu, SEG_202C);               /* push cs */
        near_call(cpu, fn_20ADE);            /* draw_report_year_button */
        pop_args(cpu, 0x2);
        cpu->ax = bp16(cpu, LOCAL_HEIGHT);
        cpu->ax = inc16(cpu, cpu->ax);
        cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
        cpu->si = inc16(cpu, cpu->si);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x20BF0: address shim for existing call sites. */
void fn_20BF0(CPU *cpu) { draw_report_year_buttons(cpu); }

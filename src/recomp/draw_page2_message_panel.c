/*
 * draw_page2_message_panel.c - cleaned body of fn_24DF9 (linear 0x24DF9).
 *
 * Far. Entry 234B:18C9 (linear 0x24DF9). Arguments: [bp+6] image number
 * (0xFFFF = none), [bp+8]/[bp+0xA] far pointer (0:0 = none). Names are
 * inferred.
 *
 * The panel rectangle is x 0x14E (334), y 0xA1 (161), width 0xC8 (200),
 * height 0x1B (27), kept in SI, DI, [bp-2], [bp-4]. It lies on page 2,
 * the 640-wide map page, so x 334 is a page-2 coordinate, and 200 is the
 * panel width, not the screen height.
 *
 * 1. fn_0DC3F(word ds:[0x9964]).
 * 2. fill_rect_on_page (fn_0FA1E)(page 2, x, y, 200, 27, colour 0xFA).
 * 3. fn_10F17(1).
 * 4. Pointer non-zero: fn_1101A(ptr, x, y, 2, colour 0xFC), then
 *    ds:[0xBB0E] = fn_10FD9(ptr). Pointer zero: ds:[0xBB0E] = 1.
 * 5. Image != 0xFFFF: fn_10224(image, 2, x + 10, fn_10F4A(0) + 0xA3).
 * 6. fn_0C33E(x, y, 200, 27), fn_0DC76(), fn_10F17(0).
 *
 * The byte pushes (mov al, imm; push ax) keep the AH left by the previous
 * callee, as in the lift. Exit: AX from fn_10F17, flags from add sp, 2;
 * DI, SI, BP popped.
 *
 * Widescreen: no screen constant. The panel position and size are fixed
 * page-2 coordinates (named below for step 3).
 *
 * The name draw_page2_message_panel is inferred from behavior (no symbols or debug info).
 * fn_24DF9 is a one-line shim.
 *
 * src/recomp/fn_24DF9_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_24DF9(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24DF9");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24DF9_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24DF9_000013:;
//     cpu->si = (uint16_t)(0x14E);             /* mov si, 0x14E */
//     cpu->di = (uint16_t)(0xA1);              /* mov di, 0xA1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xC8)); /* mov word ss:[bp+-0x2], 0xC8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1B)); /* mov word ss:[bp+-0x4], 0x1B */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9964)); /* push word ds:[0x9964] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(0xFA);               /* mov al, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xA] */
//     if (cc_e(cpu)) goto L_fn_24DF9_000083;   /* je 0x0083 */
//     cpu->al = (uint8_t)(0xFC);               /* mov al, 0xFC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBB0E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB0E], ax */
//     goto L_fn_24DF9_000089;                  /* jmp 0x0089 */
// L_fn_24DF9_000083:;
//     mem_write16(cpu, cpu->ds, 0xBB0E, (uint16_t)(0x1)); /* mov word ds:[0xBB0E], 0x1 */
// L_fn_24DF9_000089:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0xFFFF); /* cmp word ss:[bp+0x6], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_24DF9_0000B0;   /* je 0x00B0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA3)); /* add ax, 0xA3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_24DF9_0000B0:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

/* Panel rectangle on page 2 (the 640-wide map page). These are page
 * coordinates, not screen-size constants. */
#define PANEL_X 0x14E   /* 334: panel left on page 2 (page-2 coordinate, not 320) */
#define PANEL_Y 0xA1    /* 161: panel top */
#define PANEL_W 0xC8    /* 200: panel width (not the screen height 200) */
#define PANEL_H 0x1B    /* 27: panel height */
#define PAGE_2  2       /* page number: the 640-wide map page */
#define A_IMAGE 0x6     /* [bp+6] image number, 0xFFFF = none (inferred) */
#define L_W     0x2     /* [bp-2] panel width */
#define L_H     0x4     /* [bp-4] panel height */

static uint16_t arg(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static uint16_t loc(CPU *cpu, uint16_t neg) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg)); }
static void set_loc(CPU *cpu, uint16_t neg, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v); }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_234B);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* add sp, n after a call */
static void drop(CPU *cpu, uint16_t n) { cpu->sp = flags_add16(cpu, cpu->sp, n); }

/* push the panel rectangle as (x, y, w, h) */
static void push_rect(CPU *cpu)
{
    push16(cpu, loc(cpu, L_H));
    push16(cpu, loc(cpu, L_W));
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
}

void draw_page2_message_panel(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("draw_page2_message_panel");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x4);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_234B);

    cpu->si = PANEL_X;
    cpu->di = PANEL_Y;
    set_loc(cpu, L_W, PANEL_W);
    set_loc(cpu, L_H, PANEL_H);

    push16(cpu, mem_read16(cpu, cpu->ds, 0x9964));
    far_call(cpu, fn_0DC3F);
    drop(cpu, 2);

    /* fill_rect_on_page(2, x, y, w, h, 0xFA); byte pushes keep AH */
    cpu->al = 0xFA;
    push16(cpu, cpu->ax);
    push_rect(cpu);
    cpu->al = PAGE_2;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0FA1E);
    drop(cpu, 0xC);

    cpu->ax = 1;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_10F17);
    drop(cpu, 2);

    cpu->ax = (uint16_t)(arg(cpu, 0x8) | arg(cpu, 0xA));
    if (cpu->ax != 0) {
        cpu->al = 0xFC;
        push16(cpu, cpu->ax);
        cpu->ax = PAGE_2;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        push16(cpu, arg(cpu, 0xA));
        push16(cpu, arg(cpu, 0x8));
        far_call(cpu, fn_1101A);
        drop(cpu, 0xC);
        push16(cpu, arg(cpu, 0xA));
        push16(cpu, arg(cpu, 0x8));
        far_call(cpu, fn_10FD9);
        drop(cpu, 4);
        mem_write16(cpu, cpu->ds, 0xBB0E, cpu->ax);
    } else {
        mem_write16(cpu, cpu->ds, 0xBB0E, 1);
    }

    if (arg(cpu, A_IMAGE) != 0xFFFF) {
        cpu->ax = 0;
        push16(cpu, cpu->ax);
        far_call(cpu, fn_10F4A);
        cpu->ax = (uint16_t)(cpu->ax + 0xA3);      /* y = fn_10F4A(0) + 163 */
        push16(cpu, cpu->ax);
        cpu->ax = (uint16_t)(cpu->si + 0xA);       /* x = panel left + 10 */
        push16(cpu, cpu->ax);
        cpu->ax = PAGE_2;
        push16(cpu, cpu->ax);
        push16(cpu, arg(cpu, A_IMAGE));
        far_call(cpu, fn_10224);
        drop(cpu, 0xA);
    }

    push_rect(cpu);
    far_call(cpu, fn_0C33E);
    drop(cpu, 8);
    far_call(cpu, fn_0DC76);
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_10F17);
    drop(cpu, 2);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_24DF9(CPU *cpu) { draw_page2_message_panel(cpu); }

/*
 * dialog_park_loop.c - cleaned body of fn_13638 (linear 0x13638).
 *
 * Far, entry 10AE:2B58. Caller: run_dialog, after dim_dialog_palette.
 * No arguments; returns DG_RESULT in AX.
 *
 * Runs the park behind a dialog until a control sets DG_RESULT. Each frame
 * waits until the 32-bit BIOS tick count has advanced by the signed value
 * ds:[0x3C69], updating the cursor meanwhile. The clock reads, the 32-bit
 * subtraction with borrow, the comparisons and the compiler barriers are
 * unchanged. Paul approved cleaning this function on 2026-12-29 on the
 * condition that its clock wait stays exactly as is.
 *
 * The name dialog_park_loop is inferred from behavior. fn_13638 is a
 * one-line shim.
 *
 * src/recomp/fn_13638_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "dgroup.h"

#define TIMER_LO        0x0258      /* BIOS tick count, low word */
#define TIMER_HI        0x025A      /* BIOS tick count, high word */
#define FRAME_DELAY     0x3C69      /* signed ticks per dialog park frame */
#define FADE_PENDING    0x3DF2
#define PAGE_SELECT     0x4292
#define DG_4295         0x4295
#define SAVED_TICKS_HI  (-2)
#define SAVED_TICKS_LO  (-4)

static void enter_frame(CPU *cpu)
{
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    stack_check(cpu, SEG_10AE);
}

static void leave_frame(CPU *cpu)
{
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* Re-read the clock, high word first, and remember it in the frame. */
static void save_current_ticks(CPU *cpu)
{
    cpu->ax = mem_read16(cpu, cpu->ds, TIMER_HI);
    cpu->dx = mem_read16(cpu, cpu->ds, TIMER_LO);
    set_bp16(cpu, SAVED_TICKS_HI, cpu->ax);
    set_bp16(cpu, SAVED_TICKS_LO, cpu->dx);
}

/* Signed 32-bit comparison: FRAME_DELAY > (now - saved), where the elapsed
 * time is a modulo-2^32 subtraction (sub / sbb). Every check re-reads the
 * delay and both clock words. The RECOMP_TICK barriers stay where the lift
 * has them, so the side thread's clock updates are seen. */
static int frame_delay_pending(CPU *cpu)
{
    cpu->ax = mem_read16(cpu, cpu->ds, FRAME_DELAY);
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    cpu->bx = mem_read16(cpu, cpu->ds, TIMER_HI);
    cpu->cx = mem_read16(cpu, cpu->ds, TIMER_LO);
    cpu->cx = flags_sub16(cpu, cpu->cx, bp16(cpu, SAVED_TICKS_LO));
    cpu->bx = (uint16_t)flags_sbb(cpu, cpu->bx, bp16(cpu, SAVED_TICKS_HI), 16);
    flags_cmp16(cpu, cpu->dx, cpu->bx);
    RECOMP_TICK(cpu);
    if (cc_g(cpu))
        return 1;
    if (cc_ne(cpu))
        return 0;
    flags_cmp16(cpu, cpu->ax, cpu->cx);
    RECOMP_TICK(cpu);
    return cc_a(cpu);
}

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_13638(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_13638");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13638_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13638_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x42A6, (uint16_t)(0x0)); /* mov word ds:[0x42A6], 0x0 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1005A(cpu);                           /* call 0F0B:0FAA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_13638_000041;   /* je 0x0041 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F6A4(cpu);                           /* call 0F0B:05F4 */
// L_fn_13638_000041:;
//     mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A6D(cpu);                           /* call 0693:113D */
// L_fn_13638_00004C:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135AA(cpu);                           /* call 0xFF72 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C029(cpu);                           /* call 0B29:0D99 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     goto L_fn_13638_00007A;                  /* jmp 0x007A */
// L_fn_13638_00006A:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_072B0(cpu);                           /* call 0693:0980 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_13638_00007A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C69)); /* mov ax, word ds:[0x3C69] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub cx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 16)); /* sbb bx, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->dx, cpu->bx);      /* cmp dx, bx */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_13638_00006A;   /* jg 0x006A */
//     if (cc_ne(cpu)) goto L_fn_13638_000096;  /* jne 0x0096 */
//     flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_13638_00006A;   /* ja 0x006A */
// L_fn_13638_000096:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B5A0(cpu);                           /* call 0B29:0310 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     park_frame(cpu);                        /* call 1B5D:0CD6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B4E7(cpu);                           /* call 0B29:0257 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A6), 0x0); /* cmp word ds:[0x42A6], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_13638_00004C;   /* je 0x004C */
//     mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07C26(cpu);                           /* call 07AC:0166 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x42A6)); /* mov ax, word ds:[0x42A6] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//

void dialog_park_loop(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_13638");
    enter_frame(cpu);

    save_current_ticks(cpu);
    mem_write16(cpu, cpu->ds, DG_SCAN, 0);
    mem_write16(cpu, cpu->ds, DG_RESULT, 0);
    /* Only AL is cleared; AH still holds the high byte of the clock's high word. */
    cpu->al = 0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_10AE, fn_1005A);          /* present_page */
    pop_args(cpu, 2);
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, FADE_PENDING), 0);
    if (!cc_e(cpu))
        far_call(cpu, SEG_10AE, fn_0F6A4);      /* fade_in_palette */
    mem_write16(cpu, cpu->ds, DG_4295, 0);
    far_call(cpu, SEG_10AE, fn_07A6D);

    do {
        /* The other page: 1 when the current page byte is 0, else 0. */
        cpu->al = mem_read8(cpu, cpu->ds, PAGE_SELECT);
        cpu->ah = 0;
        cpu->ax = flags_sub16(cpu, 0, cpu->ax);
        cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
        cpu->ax = inc16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_10AE, fn_135AA);      /* push cs; near call dialog_leave_noop */
        pop_args(cpu, 2);
        far_call(cpu, SEG_10AE, fn_0C029);      /* scroll_bottom_icon_bar */
        far_call(cpu, SEG_10AE, fn_06939);      /* save_under_cursor */

        while (frame_delay_pending(cpu)) {
            far_call(cpu, SEG_10AE, fn_06C43);  /* update_cursor */
            cpu->ax = logic16(cpu, 0);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_10AE, fn_072B0);  /* fn_072B0(0) */
            pop_args(cpu, 2);
        }

        save_current_ticks(cpu);
        far_call(cpu, SEG_10AE, fn_06C43);      /* update_cursor */
        far_call(cpu, SEG_10AE, fn_0B5A0);      /* play_demo_record */
        cpu->ax = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        push16(cpu, mem_read16(cpu, cpu->ds, DG_SCROLL));
        far_call(cpu, SEG_10AE, park_frame);
        pop_args(cpu, 4);
        far_call(cpu, SEG_10AE, fn_0B4E7);      /* handle_ctrl_hotkeys */

        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_RESULT), 0);
        RECOMP_TICK(cpu);
    } while (cc_e(cpu));

    mem_write16(cpu, cpu->ds, DG_SCAN, 0);
    far_call(cpu, SEG_10AE, fn_07C26);
    cpu->ax = mem_read16(cpu, cpu->ds, DG_RESULT);
    leave_frame(cpu);
}

/* 0x13638: address shim for existing call sites. */
void fn_13638(CPU *cpu) { dialog_park_loop(cpu); }

/*
 * copy_wide_rect_to_screen.c - cleaned body of fn_10176 (linear 0x10176).
 *
 * Far, entry 0F0B:10C6. Callers: fn_0C1F6, fn_17D62, fn_17E58, fn_1C1DC.
 *
 * Arguments: [bp+6] x and [bp+8] y (kept in SI and DI), then [bp+0xA],
 * [bp+0xC], [bp+0xE], [bp+0x10], [bp+0x12] passed through.
 *
 * Stack check, then set_plane_stride(0x280). When the video-mode flag
 * ds:[0xA27E] is nonzero (Mode X) it calls copy_wide_to_mode_x (fn_09A10)
 * with (SI, DI, [bp+0xA], [bp+0xC], [bp+0xE], [bp+0x10], [bp+0x12]);
 * otherwise the linear copy fn_0AA8F with (far ptr ds:[0xA0BF], SI, DI,
 * far ptr ds:[0xA0C3], [bp+0xC], [bp+0xE], [bp+0x10], [bp+0x12]); the
 * [bp+0xA] argument is not passed on that path. Then set_plane_stride(0x140).
 *
 * The name copy_wide_rect_to_screen is inferred from behavior (no symbols or debug info).
 * fn_10176 is a one-line shim.
 *
 * src/recomp/fn_10176_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10176(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_10176");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10176_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10176_000016:;
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_10176_000044;   /* je 0x0044 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09A10(cpu);                           /* call 091D:0840 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     goto L_fn_10176_00006A;                  /* jmp 0x006A */
// L_fn_10176_000044:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* push word ss:[bp+0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0AA8F(cpu);                           /* call 091D:18BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
// L_fn_10176_00006A:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void copy_wide_rect_to_screen(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("copy_wide_rect_to_screen");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, 0x6);
    cpu->di = bp16(cpu, 0x8);
    stack_check(cpu, SEG_0F0B);

    /* Rows are 640 bytes while copying from the wide buffer. */
    cpu->ax = WORLD_STRIDE;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0F0B, fn_0B099);         /* set_plane_stride */
    pop_args(cpu, 0x2);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0);
    if (!cc_e(cpu)) {
        /* Mode X: copy_wide_to_mode_x(si, di, a, b, c, d, e). */
        push16(cpu, bp16(cpu, 0x12));
        push16(cpu, bp16(cpu, 0x10));
        push16(cpu, bp16(cpu, 0xE));
        push16(cpu, bp16(cpu, 0xC));
        push16(cpu, bp16(cpu, 0xA));
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        far_call(cpu, SEG_0F0B, fn_09A10);
        pop_args(cpu, 0xE);
    } else {
        /* Linear: fn_0AA8F(buf A0BF, si, di, buf A0C3, b, c, d, e). */
        push16(cpu, bp16(cpu, 0x12));
        push16(cpu, bp16(cpu, 0x10));
        push16(cpu, bp16(cpu, 0xE));
        push16(cpu, bp16(cpu, 0xC));
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5));
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3));
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1));
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF));
        far_call(cpu, SEG_0F0B, fn_0AA8F);
        pop_args(cpu, 0x14);
    }

    /* Back to 320-byte rows. */
    cpu->ax = SCREEN_STRIDE;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0F0B, fn_0B099);         /* set_plane_stride */
    pop_args(cpu, 0x2);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_10176(CPU *cpu) { copy_wide_rect_to_screen(cpu); }

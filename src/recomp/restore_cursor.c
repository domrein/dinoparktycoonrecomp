/*
 * restore_cursor.c - cleaned body of fn_06A12 (linear 0x06A12).
 *
 * Far call, no arguments. retf drops the return (SP += 4). Twelve
 * callers. Two of them (recomp_008.c) overwrite AL and then push AX,
 * so AH is live. See docs/examples/fn_06A12.md.
 *
 * If ds:[DG_CURSOR_SAVED] is 0, nothing was saved and this returns.
 * Otherwise it stores 0 there and blits the rectangle fn_06939 saved
 * at DG_CURSOR_X/Y/W. The height is the byte DG_CURSOR_H. When the
 * signed sum y + height is greater than 200, the height passed to the
 * blit becomes 0xC8 - y. That 200 stays. This is not a widescreen
 * behavior change.
 *
 * Mode (ds:[0xA27E]) nonzero calls far ds:[0xA2C2]. Mode 0 calls far
 * ds:[0xA248]. The name restore_cursor is inferred from that flag
 * protocol. There is no symbol. fn_06A12 stays as a one-line shim; the
 * dispatch entry for 0x06A12 points at restore_cursor.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

static void retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_06A12(CPU *cpu)
// {
//     cpu->cs = SEG_0693;
//     RECOMP_ENTER("fn_06A12");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06A12_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06A12_00000C:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06A12_000026;  /* jle 0x0026 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_06A12_000026:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06A12_000079;   /* je 0x0079 */
//     mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x0)); /* mov word ds:[0xAF], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06A12_00005D;   /* je 0x005D */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_06A12_00005D:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_06A12_000079:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }


void restore_cursor(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("restore_cursor");
    push16(cpu, cpu->si);

    /* cmp ds:[DG_STACK_LIM], sp / ja. The overflow call is skipped only
     * when the limit is unsigned-above SP. Callers hit that path. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0693);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    /* mov al, byte ds:[DG_CURSOR_H] / mov ah, 0 / mov si, ax.
     * mov does not change flags. */
    cpu->al = mem_read8(cpu, cpu->ds, DG_CURSOR_H);
    cpu->ah = 0;
    cpu->si = cpu->ax;

    /* add ax, si / cmp ax, 0xC8 / jle. Signed. A wrapped negative sum
     * is not trimmed. The 0xC8 bound is unchanged. */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_CURSOR_Y);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->si);
    flags_cmp16(cpu, cpu->ax, SCREEN_H);
    if (!cc_le(cpu)) {
        cpu->ax = SCREEN_H;
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_CURSOR_Y));
        cpu->si = cpu->ax;
    }

    /* cmp word ds:[DG_CURSOR_SAVED], 0 / je epilogue. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_CURSOR_SAVED), 0);
    if (!cc_e(cpu)) {
        mem_write16(cpu, cpu->ds, DG_CURSOR_SAVED, 0);
#ifdef DINO_DYNAMIC_VGA
        wide_wings_clear_cursor_overlay();
#endif
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0);
        if (!cc_e(cpu)) {
            /* Mode X. Last push is the first argument. Width is w + 3. */
            uint16_t blit_x = mem_read16(cpu, cpu->ds, DG_CURSOR_X);
            uint16_t blit_w = mem_read16(cpu, cpu->ds, DG_CURSOR_W);
            int do_blit = 1;
#ifdef DINO_DYNAMIC_VGA
            do_blit = wide_wings_clip_guest_rect(&blit_x, &blit_w);
#endif
            if (!do_blit) {
                cpu->si = pop16(cpu);
                retf(cpu);
                return;
            }
            push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88));
            push16(cpu, cpu->si);
            cpu->ax = flags_add16(cpu, blit_w, 3);
            push16(cpu, cpu->ax);
            push16(cpu, mem_read16(cpu, cpu->ds, DG_CURSOR_Y));
            push16(cpu, blit_x);
            cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
            cpu->ah = 0;
            push16(cpu, cpu->ax);
            {
                uint16_t o = 0xA2C2;
                uint16_t s = cpu->ds;
                push16(cpu, SEG_0693);
                push16(cpu, 0xFFFF);
                dispatch_far(cpu, mem_read16(cpu, s, (uint16_t)(o + 2)), mem_read16(cpu, s, o));
            }
            cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
            cpu->si = pop16(cpu);
            retf(cpu);
            return;
        }
        /* Mode 0. Width is not adjusted. */
        {
            uint16_t blit_x = mem_read16(cpu, cpu->ds, DG_CURSOR_X);
            uint16_t blit_w = mem_read16(cpu, cpu->ds, DG_CURSOR_W);
            int do_blit = 1;
#ifdef DINO_DYNAMIC_VGA
            do_blit = wide_wings_clip_guest_rect(&blit_x, &blit_w);
#endif
            if (!do_blit) {
                cpu->si = pop16(cpu);
                retf(cpu);
                return;
            }
            push16(cpu, mem_read16(cpu, cpu->ds, 0x4290));
            push16(cpu, mem_read16(cpu, cpu->ds, 0x428E));
            push16(cpu, cpu->si);
            push16(cpu, blit_w);
            push16(cpu, mem_read16(cpu, cpu->ds, DG_CURSOR_Y));
            push16(cpu, blit_x);
        }
        {
            uint16_t o = 0xA248;
            uint16_t s = cpu->ds;
            push16(cpu, SEG_0693);
            push16(cpu, 0xFFFF);
            dispatch_far(cpu, mem_read16(cpu, s, (uint16_t)(o + 2)), mem_read16(cpu, s, o));
        }
        cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
    }

    cpu->si = pop16(cpu);
    retf(cpu);
}

void fn_06A12(CPU *cpu) { restore_cursor(cpu); }

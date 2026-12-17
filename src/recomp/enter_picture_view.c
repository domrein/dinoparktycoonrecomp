/*
 * enter_picture_view.c - cleaned body of fn_208E6 (linear 0x208E6).
 *
 * Far, no arguments. Entry 202C:0626. One local: [bp-2] = ds:[0x3C5E]
 * on entry, copied to ds:[0x3C5C] at the end when ds:[0x3E02] is non-zero.
 *
 * fn_0D885(ds:0x64AC); fn_071EF(1, 0) (AL set, AH as left); fn_0C2C3 for
 * the selected window and for the other one (!ds:[0x4292]); fn_0BB0B. Draw
 * slots: ds:[0x97E3] 202C:02F0, ds:[0x97DF] 13C5:4112, ds:[0x97E7]
 * 1B5D:0CD6, ds:[0x97EB] 202C:04CE, ds:[0x97EF] 202C:0557, ds:[0x97F3]
 * 202C:000A. load_picture(ds:0x64B8, null, keep 0, palette 1, index 0).
 * set_plane_stride(0x280); blit_rect_to_window(ds:[0xA240] far, 0, 0, 0,
 * 0, 0x140, 0xC8, mode 2): the whole 320 x 200 picture into the 640-wide
 * world window; set_plane_stride(0x140). fn_0C2EF; DG_SCROLL = 0;
 * ds:[0xBA90] = ds:[0x6FCB]; fn_0C596; fn_0B73A(5, ds:[0x3F60] - 1);
 * fn_0C5AC; fn_08F75; fn_0E659(ds:[0x3F60] - 1).
 *
 * The name enter_picture_view is inferred from behavior (no symbols or debug info).
 * fn_208E6 is a one-line shim.
 *
 * src/recomp/fn_208E6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_208E6(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_208E6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_208E6_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_208E6_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x64AC);            /* mov ax, 0x64AC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x202C)); /* mov word ds:[0x97E5], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2F0)); /* mov word ds:[0x97E3], 0x2F0 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x202C)); /* mov word ds:[0x97ED], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x4CE)); /* mov word ds:[0x97EB], 0x4CE */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x202C)); /* mov word ds:[0x97F1], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x557)); /* mov word ds:[0x97EF], 0x557 */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x202C)); /* mov word ds:[0x97F5], 0x202C */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0xA)); /* mov word ds:[0x97F3], 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x64B8);            /* mov ax, 0x64B8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E7F5(cpu);                           /* call 0D88:0F75 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FB30(cpu);                           /* call 0F0B:0A80 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FCB)); /* mov ax, word ds:[0x6FCB] */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA90], ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0x0); /* cmp byte ds:[0x3E02], 0x0 */
//     if (cc_e(cpu)) goto L_fn_208E6_000140;   /* je 0x0140 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
// L_fn_208E6_000140:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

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

#define WORLD_STRIDE    0x280     /* 640: world width (plane stride) */
#define SCREEN_STRIDE   0x140     /* 320: screen width (plane stride) */
#define SCREEN_WIDTH    0x140     /* 320: blit width, full screen */
#define SCREEN_HEIGHT   0xC8      /* 200: blit height, full screen */

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_202C);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void push_zero(CPU *cpu)
{
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
}

static void set_slot(CPU *cpu, uint16_t slot, uint16_t seg, uint16_t off)
{
    mem_write16(cpu, cpu->ds, (uint16_t)(slot + 2), seg);
    mem_write16(cpu, cpu->ds, slot, off);
}

static void call_set_plane_stride(CPU *cpu, uint16_t stride)
{
    cpu->ax = stride;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B099, 2);
}

void enter_picture_view(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("enter_picture_view");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 2);
    stack_check(cpu, SEG_202C);

    cpu->ax = dsw(cpu, 0x3C5E);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x64AC;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0D885, 4);
    cpu->al = 0;
    push16(cpu, cpu->ax);
    cpu->al = 1;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_071EF, 4);

    /* Both windows: the selected one, then the other. */
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C2C3, 2);
    cpu->al = mem_read8(cpu, cpu->ds, 0x4292);
    cpu->ah = 0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);                 /* neg */
    cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
    cpu->ax = inc16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C2C3, 2);
    far_call(cpu, fn_0BB0B, 0);

    set_slot(cpu, 0x97E3, 0x202C, 0x02F0);
    set_slot(cpu, 0x97DF, 0x13C5, 0x4112);
    set_slot(cpu, 0x97E7, 0x1B5D, 0x0CD6);
    set_slot(cpu, 0x97EB, 0x202C, 0x04CE);
    set_slot(cpu, 0x97EF, 0x202C, 0x0557);
    set_slot(cpu, 0x97F3, 0x202C, 0x000A);

    /* load_picture(ds:0x64B8, null, 0, 1, 0) */
    push_zero(cpu);
    cpu->al = 1;
    push16(cpu, cpu->ax);
    cpu->al = 0;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    cpu->dx = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ds);
    cpu->ax = 0x64B8;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0E7F5, 0xE);

    /* The whole picture into the 640-wide world window. */
    call_set_plane_stride(cpu, WORLD_STRIDE);
    cpu->al = 2;
    push16(cpu, cpu->ax);                       /* mode 2 */
    cpu->ax = SCREEN_HEIGHT;
    push16(cpu, cpu->ax);
    cpu->ax = SCREEN_WIDTH;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, dsw(cpu, 0xA242));
    push16(cpu, dsw(cpu, 0xA240));
    far_call(cpu, fn_0FB30, 0x12);
    call_set_plane_stride(cpu, SCREEN_STRIDE);

    far_call(cpu, fn_0C2EF, 0);
    mem_write16(cpu, cpu->ds, DG_SCROLL, 0);
    cpu->ax = dsw(cpu, 0x6FCB);
    mem_write16(cpu, cpu->ds, 0xBA90, cpu->ax);
    far_call(cpu, fn_0C596, 0);
    cpu->ax = dec16(cpu, dsw(cpu, 0x3F60));
    push16(cpu, cpu->ax);
    cpu->ax = 5;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B73A, 4);
    far_call(cpu, fn_0C5AC, 0);
    far_call(cpu, fn_08F75, 0);
    cpu->ax = dec16(cpu, dsw(cpu, 0x3F60));
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0E659, 2);

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0);
    if (mem_read8(cpu, cpu->ds, 0x3E02) != 0) {
        cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2));
        mem_write16(cpu, cpu->ds, 0x3C5C, cpu->ax);
    }
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_208E6(CPU *cpu) { enter_picture_view(cpu); }

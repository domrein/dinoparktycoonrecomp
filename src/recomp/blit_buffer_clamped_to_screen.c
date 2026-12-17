/*
 * blit_buffer_clamped_to_screen.c - cleaned body of fn_10E25 (linear 0x10E25).
 *
 * Far. Entry 10AE:0365 (linear 0x10E25). Arguments: [bp+6] mode word
 * (its low byte is passed on), [bp+8] x, [bp+0xA] y. Names are inferred.
 *
 * 1. When the far pointer ds:[0x42A0..0x42A2] (cached) differs from
 *    ds:[0x91D5..0x91D7], fn_10DBC(ds:[0x91D5..0x91D7]) is called (push cs,
 *    near call) and the cache is updated.
 * 2. x is clamped so x + w < 320 (w = ds:[0xA2E0]): if not, x = 320 - w.
 *    y is clamped so y + h < 200 (h = ds:[0xA2E2]): if not, y = 200 - h.
 *    Signed compares.
 * 3. blit_rect_to_window (fn_0FB30)(ds:[0xA2E8] far, 0, 0, x, y, w, h,
 *    mode byte). The byte is pushed as mov al, [bp+6]; push ax, so AH is
 *    what the clamp left in AX.
 * 4. x += DG_SCROLL. Mode word 0: fn_0C3F6(x, y, w, h); else
 *    mark_dirty_tiles (fn_0C434)(x, y, w, h).
 *
 * Exit: flags from add sp, 8; DI, SI, BP popped. The lift has the two
 * mode paths each with its own epilogue; the cleaned body shares one.
 *
 * The bytes after the second retf are fn_10EEB, which has its own dispatch
 * entry and lifted body, and nothing here jumps there, so the cleaned body
 * stops at the retf (playbook section 4, case b).
 *
 * Widescreen: 0x140 (screen width 320) and 0xC8 (screen height 200) are
 * the clamp limits, named SCREEN_W_320 and SCREEN_H_200 below.
 *
 * The name blit_buffer_clamped_to_screen is inferred from behavior (no symbols or debug info).
 * fn_10E25 is a one-line shim.
 *
 * src/recomp/fn_10E25_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10E25(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10E25");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10E25_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10E25_000016:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x42A2)); /* mov ax, word ds:[0x42A2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x42A0)); /* mov dx, word ds:[0x42A0] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x91D7)); /* cmp ax, word ds:[0x91D7] */
//     if (cc_ne(cpu)) goto L_fn_10E25_000029;  /* jne 0x0029 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x91D5)); /* cmp dx, word ds:[0x91D5] */
//     if (cc_e(cpu)) goto L_fn_10E25_000046;   /* je 0x0046 */
// L_fn_10E25_000029:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x91D7)); /* push word ds:[0x91D7] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x91D5)); /* push word ds:[0x91D5] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10DBC(cpu);                           /* call 0xFF97 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D7)); /* mov ax, word ds:[0x91D7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D5)); /* mov dx, word ds:[0x91D5] */
//     mem_write16(cpu, cpu->ds, 0x42A2, (uint16_t)(cpu->ax)); /* mov word ds:[0x42A2], ax */
//     mem_write16(cpu, cpu->ds, 0x42A0, (uint16_t)(cpu->dx)); /* mov word ds:[0x42A0], dx */
// L_fn_10E25_000046:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E0))); /* add ax, word ds:[0xA2E0] */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_l(cpu)) goto L_fn_10E25_00005A;   /* jl 0x005A */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E0))); /* sub ax, word ds:[0xA2E0] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_10E25_00005A:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E2))); /* add ax, word ds:[0xA2E2] */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_l(cpu)) goto L_fn_10E25_00006E;   /* jl 0x006E */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA2E2))); /* sub ax, word ds:[0xA2E2] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_10E25_00006E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E0)); /* push word ds:[0xA2E0] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EA)); /* push word ds:[0xA2EA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E8)); /* push word ds:[0xA2E8] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FB30(cpu);                           /* call 0F0B:0A80 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add si, word ds:[0x3DEE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10E25_0000B0;  /* jne 0x00B0 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E0)); /* push word ds:[0xA2E0] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C3F6(cpu);                           /* call 0B29:1166 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_10E25_0000B0:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E0)); /* push word ds:[0xA2E0] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C434(cpu);                           /* call 0B29:11A4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10E25_0000D1;   /* ja 0x00D1 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10E25_0000D1:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2F0)); /* push word ds:[0xA2F0] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EE)); /* push word ds:[0xA2EE] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA382)); /* push word ds:[0xA382] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA380)); /* push word ds:[0xA380] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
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

/* Screen constants (step 3 routes these through screen.h). */
#define SCREEN_W_320 SCREEN_W /* screen width 320: x clamp limit */
#define SCREEN_H_200 SCREEN_H /* screen height 200: y clamp limit */

#define BUF_W   0xA2E0   /* word: buffer width (inferred) */
#define BUF_H   0xA2E2   /* word: buffer height (inferred) */
#define BUF_PTR 0xA2E8   /* far pointer: buffer (inferred) */

static uint16_t arg(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* The compiler's stack check (fn_031FF with a far frame when the limit
 * is not above SP); flags stay from the compare. */
static void stack_check(CPU *cpu)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu))
        far_call(cpu, fn_031FF);
}

/* push (x, y, w, h) */
static void push_rect(CPU *cpu)
{
    push16(cpu, dsw(cpu, BUF_H));
    push16(cpu, dsw(cpu, BUF_W));
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
}

void blit_buffer_clamped_to_screen(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("blit_buffer_clamped_to_screen");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = arg(cpu, 0x8);                      /* x */
    cpu->di = arg(cpu, 0xA);                      /* y */
    stack_check(cpu);

    cpu->ax = dsw(cpu, 0x42A2);
    cpu->dx = dsw(cpu, 0x42A0);
    if (cpu->ax != dsw(cpu, 0x91D7) || cpu->dx != dsw(cpu, 0x91D5)) {
        push16(cpu, dsw(cpu, 0x91D7));
        push16(cpu, dsw(cpu, 0x91D5));
        far_call(cpu, fn_10DBC);                  /* push cs; near call */
        cpu->sp = flags_add16(cpu, cpu->sp, 4);
        cpu->ax = dsw(cpu, 0x91D7);
        cpu->dx = dsw(cpu, 0x91D5);
        mem_write16(cpu, cpu->ds, 0x42A2, cpu->ax);
        mem_write16(cpu, cpu->ds, 0x42A0, cpu->dx);
    }

    cpu->ax = (uint16_t)(cpu->si + dsw(cpu, BUF_W));
    if ((int16_t)cpu->ax >= SCREEN_W_320) {
        cpu->ax = (uint16_t)(SCREEN_W_320 - dsw(cpu, BUF_W));
        cpu->si = cpu->ax;
    }
    cpu->ax = (uint16_t)(cpu->di + dsw(cpu, BUF_H));
    if ((int16_t)cpu->ax >= SCREEN_H_200) {
        cpu->ax = (uint16_t)(SCREEN_H_200 - dsw(cpu, BUF_H));
        cpu->di = cpu->ax;
    }

    /* blit_rect_to_window(buffer, 0, 0, x, y, w, h, mode byte); AH kept */
    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6));
    push16(cpu, cpu->ax);
    push_rect(cpu);
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, dsw(cpu, BUF_PTR + 2));
    push16(cpu, dsw(cpu, BUF_PTR));
    far_call(cpu, fn_0FB30);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x12);

    cpu->si = (uint16_t)(cpu->si + dsw(cpu, DG_SCROLL));
    push_rect(cpu);
    if (arg(cpu, 0x6) == 0)
        far_call(cpu, fn_0C3F6);
    else
        far_call(cpu, fn_0C434);
    cpu->sp = flags_add16(cpu, cpu->sp, 8);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_10E25(CPU *cpu) { blit_buffer_clamped_to_screen(cpu); }

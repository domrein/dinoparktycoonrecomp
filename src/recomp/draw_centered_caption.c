/*
 * draw_centered_caption.c - cleaned body of fn_1E47D (linear 0x1E47D).
 *
 * Far, C convention. Entry 1D0A:13DD. Arguments: [bp+6] passed to
 * draw_text_buffer (fn_1101A) as its mode, [bp+8] left x (SI), [bp+0xA] y,
 * [bp+0xC] span width (DI), [bp+0xE] passed on to fn_0C434.
 *
 * Colour byte [bp-2] = 0xFD when fn_0C5D0 returns non-zero, else 0xF5.
 * fn_10032 sets the clip rectangle twice: (0, 0, 0xC7, 0x27F), the world
 * (199 bottom, 639 right), then (0, 0, 0xC7, 0x13F), the screen (319 right);
 * only the second stays. fn_10F17(0) is called, the far string returned by
 * fn_21D62(ds:[0xBAD4] far) is copied into the 0x14-byte buffer at [bp-0x1A]
 * (fn_05E79), and its width is measured (fn_10FD9). The text x is
 * x + (width - text width) / 2 (cwd / sub / sar: signed, rounding toward
 * zero). fn_1101A draws it; then fn_0C434(text x + DG_SCROLL, y,
 * end x - text x, [bp+0xE]). No value is set for the caller.
 *
 * 0xC7, 0x27F and 0x13F are screen / world edges, kept as in the image.
 *
 * The name draw_centered_caption is inferred from behavior (no symbols or debug info).
 * fn_1E47D is a one-line shim.
 *
 * src/recomp/fn_1E47D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1E47D(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E47D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1A)); /* sub sp, 0x1A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E47D_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E47D_000019:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1E47D_000029;   /* je 0x0029 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xFD)); /* mov word ss:[bp+-0x2], 0xFD */
//     goto L_fn_1E47D_00002E;                  /* jmp 0x002E */
// L_fn_1E47D_000029:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xF5)); /* mov word ss:[bp+-0x2], 0xF5 */
// L_fn_1E47D_00002E:;
//     cpu->ax = (uint16_t)(0x27F);             /* mov ax, 0x27F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x13F);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC7);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6)); /* push word ds:[0xBAD6] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4)); /* push word ds:[0xBAD4] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x4], si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C434(cpu);                           /* call 0B29:11A4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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

#define SCREEN_BOTTOM   0xC7      /* 199: screen bottom edge (200 - 1) */
#define WORLD_RIGHT     0x27F     /* 639: world right edge (640 - 1) */
#define SCREEN_RIGHT    0x13F     /* 319: screen right edge (320 - 1) */
#define COLOUR_ON       0xFD
#define COLOUR_OFF      0xF5
#define DG_CAPTION_SRC  0xBAD4    /* far: argument for fn_21D62 */

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_1D0A);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

/* fn_10032(0, 0, bottom, right): the clip rectangle. */
static void set_clip(CPU *cpu, uint16_t bottom, uint16_t right)
{
    cpu->ax = right;
    push16(cpu, cpu->ax);
    cpu->ax = bottom;
    push16(cpu, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_10032, 8);
}

/* push ss; lea ax, [bp-0x1A]; push ax: the far address of the buffer. */
static void push_buffer(CPU *cpu)
{
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x1A);
    push16(cpu, cpu->ax);
}

/* sar r16, 1 with the lift's flags. */
static uint16_t sar16_1(CPU *cpu, uint16_t value)
{
    int16_t v = (int16_t)value;
    int16_t r = (int16_t)(v >> 1);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((v & 1) ? FLAG_CF : 0));
    flags_shift16(cpu, (uint16_t)r);
    return (uint16_t)r;
}

void draw_centered_caption(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("draw_centered_caption");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x1A);  /* [bp-0x1A] buffer, [bp-6..-2] */
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = arg16(cpu, 0x8);                  /* left x */
    cpu->di = arg16(cpu, 0xC);                  /* span width */
    stack_check(cpu, SEG_1D0A);

    far_call(cpu, fn_0C5D0, 0);
    flags_logic16(cpu, cpu->ax);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), cpu->ax != 0 ? COLOUR_ON : COLOUR_OFF);

    set_clip(cpu, SCREEN_BOTTOM, WORLD_RIGHT);
    set_clip(cpu, SCREEN_BOTTOM, SCREEN_RIGHT);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_10F17, 2);

    /* Copy the caption into the local buffer. */
    push16(cpu, mem_read16(cpu, cpu->ds, DG_CAPTION_SRC + 2));
    push16(cpu, mem_read16(cpu, cpu->ds, DG_CAPTION_SRC));
    far_call(cpu, fn_21D62, 4);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    push_buffer(cpu);
    far_call(cpu, fn_05E79, 8);

    /* Centre it: x += (width - text width) / 2. */
    push_buffer(cpu);
    far_call(cpu, fn_10FD9, 4);
    cpu->dx = flags_sub16(cpu, cpu->di, cpu->ax);
    cpu->ax = cpu->dx;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0;  /* cwd */
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->ax = sar16_1(cpu, cpu->ax);
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), cpu->si);

    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 2));
    push16(cpu, cpu->ax);                       /* colour; AH as left */
    push16(cpu, arg16(cpu, 0x6));
    push16(cpu, arg16(cpu, 0xA));
    push16(cpu, cpu->si);
    push_buffer(cpu);
    far_call(cpu, fn_1101A, 0xC);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 6), cpu->ax);

    /* Mark the drawn span, in world coordinates. */
    cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4)));
    cpu->di = cpu->ax;
    push16(cpu, arg16(cpu, 0xE));
    push16(cpu, cpu->ax);
    push16(cpu, arg16(cpu, 0xA));
    cpu->ax = flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, DG_SCROLL));
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0C434, 8);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1E47D(CPU *cpu) { draw_centered_caption(cpu); }

/*
 * draw_line.c - cleaned body of fn_10942 (linear 0x10942).
 *
 * Far, entry 0F0B:1892; reached by near calls that push CS and 0xFFFF.
 * Arguments: page byte ss:[bp+6], x1 ss:[bp+8], y1 ss:[bp+0xA],
 * x2 ss:[bp+0xC], y2 ss:[bp+0xE], colour ss:[bp+0x10]. BP, SI, DI saved;
 * 0x1A bytes of locals. Stack check. draw_text_control calls it four
 * times to draw the border lines of a text field.
 *
 *   - x1 == x2: fill_rect_cols fn_0F7E9(page, x1, y1, y2, colour);
 *   - y1 == y2: fill_rect_rows fn_0F905(page, x1, x2, y1, colour);
 *   - otherwise Bresenham: step x [bp-0xE] = +-1 toward x2, step y
 *     [bp-0x10] = +-1 toward y2; dx = x2 - x1, dy = y2 - y1;
 *     if |dy| <= |dx| (signed compare of the absolutes): major = dx,
 *     minor = dy, [bp-0x14] = 1, [bp-0x12] = 0; else swapped;
 *     [bp-0x18] = |minor|, [bp-0x16] = |major|;
 *     error [bp-0x2] = 2 * |major| - |minor|; [bp-0x8] = 2 * (|major| -
 *     |minor|); [bp-0xA] = 2 * |major|;
 *     [bp-0x12] *= step x, [bp-0x14] *= step y (IMUL);
 *     steps [bp-0x1A] = max(|dx|, |dy|);
 *     plot (x1, y1) with fn_10903(page, x, y, colour); then for i = 1 ..
 *     steps - 1: if error >= 0 step both axes and add [bp-0x8], else step
 *     the minor-only axes ([bp-0x12], [bp-0x14]) and add [bp-0xA]; plot.
 *
 * The name draw_line is inferred from behavior. fn_10942 is a one-line
 * shim.
 *
 * src/recomp/fn_10942_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PAGE     0x6
#define ARG_X1       0x8
#define ARG_Y1       0xA
#define ARG_X2       0xC
#define ARG_Y2       0xE
#define ARG_COLOUR   0x10
#define LOC_ERR      (-0x2)
#define LOC_DX       (-0x4)
#define LOC_DY       (-0x6)
#define LOC_E_DIAG   (-0x8)
#define LOC_E_STEP   (-0xA)
#define LOC_I        (-0xC)
#define LOC_STEP_X   (-0xE)
#define LOC_STEP_Y   (-0x10)
#define LOC_MINOR_X  (-0x12)  /* 1 when y is the major axis, then * step x */
#define LOC_MINOR_Y  (-0x14)  /* 1 when x is the major axis, then * step y */
#define LOC_MAJOR    (-0x16)
#define LOC_MINOR    (-0x18)
#define LOC_STEPS    (-0x1A)

/* cwd: DX = sign of AX. */
#define CWD() (cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000)
/* AX = |AX| (cwd / xor / sub), as the lift does it. */
#define ABS_AX() do { CWD(); cpu->ax = logic16(cpu, cpu->ax ^ cpu->dx); cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx); } while (0)

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10942(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_10942");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1A)); /* sub sp, 0x1A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10942_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10942_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp ax, word ss:[bp+0xC] */
//     if (cc_ne(cpu)) goto L_fn_10942_000039;  /* jne 0x0039 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0F7E9(cpu);                           /* call 0xEEA7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_10942_000039:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* cmp ax, word ss:[bp+0xE] */
//     if (cc_ne(cpu)) goto L_fn_10942_00005F;  /* jne 0x005F */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0F905(cpu);                           /* call 0xEFC3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_10942_00005F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp ax, word ss:[bp+0xC] */
//     if (cc_le(cpu)) goto L_fn_10942_00006E;  /* jle 0x006E */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0xE], 0xFFFF */
//     goto L_fn_10942_000073;                  /* jmp 0x0073 */
// L_fn_10942_00006E:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x1)); /* mov word ss:[bp+-0xE], 0x1 */
// L_fn_10942_000073:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* cmp ax, word ss:[bp+0xA] */
//     if (cc_le(cpu)) goto L_fn_10942_000082;  /* jle 0x0082 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x1)); /* mov word ss:[bp+-0x10], 0x1 */
//     goto L_fn_10942_000087;                  /* jmp 0x0087 */
// L_fn_10942_000082:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x10], 0xFFFF */
// L_fn_10942_000087:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)))); /* sub ax, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* sub ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
//     if (cc_le(cpu)) goto L_fn_10942_0000C4;  /* jle 0x00C4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x1)); /* mov word ss:[bp+-0x14], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x0)); /* mov word ss:[bp+-0x12], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
//     goto L_fn_10942_0000DA;                  /* jmp 0x00DA */
// L_fn_10942_0000C4:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x1)); /* mov word ss:[bp+-0x12], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
// L_fn_10942_0000DA:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* mov ax, word ss:[bp+-0x18] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)))); /* sub ax, word ss:[bp+-0x18] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)))); /* sub ax, word ss:[bp+-0x18] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
//     if (cc_le(cpu)) goto L_fn_10942_00013D;  /* jle 0x013D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     goto L_fn_10942_000145;                  /* jmp 0x0145 */
// L_fn_10942_00013D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
// L_fn_10942_000145:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10903(cpu);                           /* call 0xFFC1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x1)); /* mov word ss:[bp+-0xC], 0x1 */
//     goto L_fn_10942_000198;                  /* jmp 0x0198 */
// L_fn_10942_000165:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_l(cpu)) goto L_fn_10942_000179;   /* jl 0x0179 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)))); /* add di, word ss:[bp+-0x10] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add si, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax))); /* add word ss:[bp+-0x2], ax */
//     goto L_fn_10942_000185;                  /* jmp 0x0185 */
// L_fn_10942_000179:;
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)))); /* add di, word ss:[bp+-0x14] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)))); /* add si, word ss:[bp+-0x12] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax))); /* add word ss:[bp+-0x2], ax */
// L_fn_10942_000185:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10903(cpu);                           /* call 0xFFC1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
// L_fn_10942_000198:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* cmp ax, word ss:[bp+-0x1A] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_10942_000165;   /* jl 0x0165 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
/* fn_10903(page, x, y, colour): plot one pixel of the line. */
static void plot_point(CPU *cpu)
{
    push16(cpu, bp16(cpu, ARG_COLOUR));       /* push word ss:[bp+0x10] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = bp8(cpu, ARG_PAGE);            /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0F0B);                   /* push cs */
    near_call(cpu, fn_10903);                /* call 0xFFC1 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
}

void draw_line(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_10942");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x1A); /* sub sp, 0x1A */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0F0B);

    /* Vertical line: x1 == x2 */
    cpu->ax = bp16(cpu, ARG_X1);             /* mov ax, [bp+0x8] */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_X2)); /* cmp ax, [bp+0xC] */
    if (cc_e(cpu)) {
        cpu->al = bp8(cpu, ARG_COLOUR);      /* mov al, [bp+0x10] */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, ARG_Y2));      /* push word ss:[bp+0xE] */
        push16(cpu, bp16(cpu, ARG_Y1));      /* push word ss:[bp+0xA] */
        push16(cpu, bp16(cpu, ARG_X1));      /* push word ss:[bp+0x8] */
        cpu->al = bp8(cpu, ARG_PAGE);        /* mov al, [bp+0x6] */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, SEG_0F0B);               /* push cs */
        near_call(cpu, fn_0F7E9);            /* call 0xEEA7 */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
    } else {
        /* Horizontal line: y1 == y2 */
        cpu->ax = bp16(cpu, ARG_Y1);         /* mov ax, [bp+0xA] */
        flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_Y2)); /* cmp ax, [bp+0xE] */
        if (cc_e(cpu)) {
            cpu->al = bp8(cpu, ARG_COLOUR);  /* mov al, [bp+0x10] */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, bp16(cpu, ARG_Y1));  /* push word ss:[bp+0xA] */
            push16(cpu, bp16(cpu, ARG_X2));  /* push word ss:[bp+0xC] */
            push16(cpu, bp16(cpu, ARG_X1));  /* push word ss:[bp+0x8] */
            cpu->al = bp8(cpu, ARG_PAGE);    /* mov al, [bp+0x6] */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, SEG_0F0B);           /* push cs */
            near_call(cpu, fn_0F905);        /* call 0xEFC3 */
            pop_args(cpu, 0xA);              /* add sp, 0xA */
        } else {
            /* Bresenham setup: step directions */
            cpu->ax = bp16(cpu, ARG_X1);     /* mov ax, [bp+0x8] */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_X2)); /* cmp ax, [bp+0xC] */
            if (cc_g(cpu))
                set_bp16(cpu, LOC_STEP_X, 0xFFFF); /* mov word [bp-0xE], 0xFFFF */
            else
                set_bp16(cpu, LOC_STEP_X, 0x1); /* mov word [bp-0xE], 0x1 */
            cpu->ax = bp16(cpu, ARG_Y2);     /* mov ax, [bp+0xE] */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_Y1)); /* cmp ax, [bp+0xA] */
            if (cc_g(cpu))
                set_bp16(cpu, LOC_STEP_Y, 0x1); /* mov word [bp-0x10], 0x1 */
            else
                set_bp16(cpu, LOC_STEP_Y, 0xFFFF); /* mov word [bp-0x10], 0xFFFF */
            cpu->ax = bp16(cpu, ARG_X2);     /* mov ax, [bp+0xC] */
            cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, ARG_X1)); /* sub ax, [bp+0x8] */
            set_bp16(cpu, LOC_DX, cpu->ax);  /* mov [bp-0x4], ax */
            cpu->ax = bp16(cpu, ARG_Y2);     /* mov ax, [bp+0xE] */
            cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, ARG_Y1)); /* sub ax, [bp+0xA] */
            set_bp16(cpu, LOC_DY, cpu->ax);  /* mov [bp-0x6], ax */

            /* Choose the major axis: |dy| > |dx| ? y : x */
            ABS_AX();                        /* |dy| */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = bp16(cpu, LOC_DX);     /* mov ax, [bp-0x4] */
            ABS_AX();                        /* |dx| */
            cpu->dx = pop16(cpu);            /* pop dx */
            flags_cmp16(cpu, cpu->dx, cpu->ax); /* cmp dx, ax */
            if (cc_g(cpu)) {
                set_bp16(cpu, LOC_MINOR_Y, 0x1); /* mov word [bp-0x14], 0x1 */
                set_bp16(cpu, LOC_MINOR_X, 0x0); /* mov word [bp-0x12], 0x0 */
                set_bp16(cpu, LOC_MAJOR, bp16(cpu, LOC_DX)); /* mov ax, [bp-0x4] */
                set_bp16(cpu, LOC_MINOR, bp16(cpu, LOC_DY)); /* mov ax, [bp-0x6] */
            } else {
                set_bp16(cpu, LOC_MINOR_Y, 0x0); /* mov word [bp-0x14], 0x0 */
                set_bp16(cpu, LOC_MINOR_X, 0x1); /* mov word [bp-0x12], 0x1 */
                set_bp16(cpu, LOC_MAJOR, bp16(cpu, LOC_DY)); /* mov ax, [bp-0x6] */
                set_bp16(cpu, LOC_MINOR, bp16(cpu, LOC_DX)); /* mov ax, [bp-0x4] */
            }
            cpu->ax = bp16(cpu, LOC_MINOR);  /* mov ax, [bp-0x18] */
            ABS_AX();                        /* cwd / xor ax, dx / sub ax, dx */
            set_bp16(cpu, LOC_MINOR, cpu->ax); /* mov [bp-0x18], ax */
            cpu->ax = bp16(cpu, LOC_MAJOR);  /* mov ax, [bp-0x16] */
            ABS_AX();                        /* cwd / xor ax, dx / sub ax, dx */
            set_bp16(cpu, LOC_MAJOR, cpu->ax); /* mov [bp-0x16], ax */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, LOC_MINOR)); /* sub ax, [bp-0x18] */
            set_bp16(cpu, LOC_ERR, cpu->ax); /* mov [bp-0x2], ax */
            cpu->ax = bp16(cpu, LOC_MAJOR);  /* mov ax, [bp-0x16] */
            cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, LOC_MINOR)); /* sub ax, [bp-0x18] */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            set_bp16(cpu, LOC_E_DIAG, cpu->ax); /* mov [bp-0x8], ax */
            cpu->ax = bp16(cpu, LOC_MAJOR);  /* mov ax, [bp-0x16] */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            set_bp16(cpu, LOC_E_STEP, cpu->ax); /* mov [bp-0xA], ax */
            cpu->ax = bp16(cpu, LOC_MINOR_X); /* mov ax, [bp-0x12] */
            imul16(cpu, bp16(cpu, LOC_STEP_X)); /* imul word [bp-0xE] */
            set_bp16(cpu, LOC_MINOR_X, cpu->ax); /* mov [bp-0x12], ax */
            cpu->ax = bp16(cpu, LOC_MINOR_Y); /* mov ax, [bp-0x14] */
            imul16(cpu, bp16(cpu, LOC_STEP_Y)); /* imul word [bp-0x10] */
            set_bp16(cpu, LOC_MINOR_Y, cpu->ax); /* mov [bp-0x14], ax */

            /* Number of steps = max(|dx|, |dy|) */
            cpu->ax = bp16(cpu, LOC_DY);     /* mov ax, [bp-0x6] */
            ABS_AX();                        /* |dy| */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = bp16(cpu, LOC_DX);     /* mov ax, [bp-0x4] */
            ABS_AX();                        /* |dx| */
            cpu->dx = pop16(cpu);            /* pop dx */
            flags_cmp16(cpu, cpu->dx, cpu->ax); /* cmp dx, ax */
            if (cc_g(cpu)) {
                cpu->ax = bp16(cpu, LOC_DY); /* mov ax, [bp-0x6] */
                ABS_AX();
            } else {
                cpu->ax = bp16(cpu, LOC_DX); /* mov ax, [bp-0x4] */
                ABS_AX();
            }
            set_bp16(cpu, LOC_STEPS, cpu->ax); /* mov [bp-0x1A], ax */

            /* Plot the start point, then step */
            cpu->si = bp16(cpu, ARG_X1);     /* mov si, [bp+0x8] */
            cpu->di = bp16(cpu, ARG_Y1);     /* mov di, [bp+0xA] */
            plot_point(cpu);
            set_bp16(cpu, LOC_I, 0x1);       /* mov word [bp-0xC], 0x1 */
            for (;;) {
                cpu->ax = bp16(cpu, LOC_I);  /* mov ax, [bp-0xC] */
                flags_cmp16(cpu, cpu->ax, bp16(cpu, LOC_STEPS)); /* cmp ax, [bp-0x1A] */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu))
                    break;
                flags_cmp16(cpu, bp16(cpu, LOC_ERR), 0x0); /* cmp word [bp-0x2], 0x0 */
                if (cc_l(cpu)) {
                    cpu->di = flags_add16(cpu, cpu->di, bp16(cpu, LOC_MINOR_Y)); /* add di, [bp-0x14] */
                    cpu->si = flags_add16(cpu, cpu->si, bp16(cpu, LOC_MINOR_X)); /* add si, [bp-0x12] */
                    cpu->ax = bp16(cpu, LOC_E_STEP); /* mov ax, [bp-0xA] */
                    set_bp16(cpu, LOC_ERR, flags_add16(cpu, bp16(cpu, LOC_ERR), cpu->ax)); /* add [bp-0x2], ax */
                } else {
                    cpu->di = flags_add16(cpu, cpu->di, bp16(cpu, LOC_STEP_Y)); /* add di, [bp-0x10] */
                    cpu->si = flags_add16(cpu, cpu->si, bp16(cpu, LOC_STEP_X)); /* add si, [bp-0xE] */
                    cpu->ax = bp16(cpu, LOC_E_DIAG); /* mov ax, [bp-0x8] */
                    set_bp16(cpu, LOC_ERR, flags_add16(cpu, bp16(cpu, LOC_ERR), cpu->ax)); /* add [bp-0x2], ax */
                }
                plot_point(cpu);
                set_bp16(cpu, LOC_I, inc16(cpu, bp16(cpu, LOC_I))); /* inc word [bp-0xC] */
            }
        }
    }
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_10942(CPU *cpu) { draw_line(cpu); }

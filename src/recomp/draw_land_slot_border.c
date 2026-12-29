/*
 * draw_land_slot_border.c - cleaned body of fn_1D1A4 (linear 0x1D1A4).
 *
 * Far, entry 1B5D:1BD4 (the lift sets cs = SEG_1B5D); called by
 * draw_land_slot (fn_1D253, push cs / near call) as
 * fn_1D1A4(SI, DI, w, h, saved+0xA) when saved+0xA > -1.
 * Arguments: x [bp+6], y [bp+8], w [bp+0xA], h [bp+0xC], shape index
 * [bp+0xE]. Locals: right [bp-2] = x + w - 4, bottom [bp-4] = y + h - 4,
 * shape [bp-6] = ds:0x5C40[index]. SI and DI saved. Stack check.
 *
 *   for SI = x; SI <= right; SI += 4:
 *     draw_shape_clipped(shape, 2, SI, y, 0); draw_shape_clipped(shape, 2, SI, bottom, 0)
 *   for DI = y; DI <= bottom; DI += 4:
 *     draw_shape_clipped(shape, 2, x, DI, 0); draw_shape_clipped(shape, 2, right, DI, 0)
 * (a dotted border of 4-pixel-spaced shapes around the slot).
 *
 * The name draw_land_slot_border is inferred from behavior. fn_1D1A4 is a
 * one-line shim.
 *
 * src/recomp/fn_1D1A4_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1D1A4(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1D1A4");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D1A4_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D1A4_000013:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C40))); /* mov ax, word ds:[bx+0x5C40] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFC)); /* add ax, 0xFFFC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFC)); /* add ax, 0xFFFC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     goto L_fn_1D1A4_00006B;                  /* jmp 0x006B */
// L_fn_1D1A4_00003C:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
// L_fn_1D1A4_00006B:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp si, word ss:[bp+-0x2] */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_1D1A4_00003C;  /* jle 0x003C */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     goto L_fn_1D1A4_0000A4;                  /* jmp 0x00A4 */
// L_fn_1D1A4_000075:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
// L_fn_1D1A4_0000A4:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp di, word ss:[bp+-0x4] */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_1D1A4_000075;  /* jle 0x0075 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_X        0x6
#define ARG_Y        0x8
#define ARG_W        0xA
#define ARG_H        0xC
#define ARG_SHAPE    0xE
#define SHAPE_TABLE  0x5C40
#define LOCAL_RIGHT  -0x2
#define LOCAL_BOTTOM -0x4
#define LOCAL_SHAPE  -0x6

void draw_land_slot_border(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1D1A4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1B5D);

    cpu->bx = bp16(cpu, ARG_SHAPE);          /* mov bx, word ss:[bp+0xE] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SHAPE_TABLE)); /* mov ax, word ds:[bx+0x5C40] */
    set_bp16(cpu, LOCAL_SHAPE, cpu->ax);     /* mov word ss:[bp+-0x6], ax */
    cpu->ax = bp16(cpu, ARG_X);              /* mov ax, word ss:[bp+0x6] */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_W)); /* add ax, word ss:[bp+0xA] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFC); /* add ax, 0xFFFC */
    set_bp16(cpu, LOCAL_RIGHT, cpu->ax);     /* mov word ss:[bp+-0x2], ax */
    cpu->ax = bp16(cpu, ARG_Y);              /* mov ax, word ss:[bp+0x8] */
    cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_H)); /* add ax, word ss:[bp+0xC] */
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFC); /* add ax, 0xFFFC */
    set_bp16(cpu, LOCAL_BOTTOM, cpu->ax);    /* mov word ss:[bp+-0x4], ax */

    /* Top and bottom edges. */
    cpu->si = bp16(cpu, ARG_X);              /* mov si, word ss:[bp+0x6] */
    for (;;) {
        flags_cmp16(cpu, cpu->si, bp16(cpu, LOCAL_RIGHT)); /* cmp si, word ss:[bp+-0x2] */
        RECOMP_TICK(cpu);
        if (!cc_le(cpu))                     /* jle 0x003C */
            break;
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, ARG_Y));       /* push word ss:[bp+0x8] */
        push16(cpu, cpu->si);                /* push si */
        cpu->ax = 0x2;                       /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, LOCAL_SHAPE)); /* push word ss:[bp+-0x6] */
        far_call(cpu, SEG_1B5D, fn_10224);   /* call 0F0B:1174 draw_shape_clipped */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, LOCAL_BOTTOM)); /* push word ss:[bp+-0x4] */
        push16(cpu, cpu->si);                /* push si */
        cpu->ax = 0x2;                       /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, LOCAL_SHAPE)); /* push word ss:[bp+-0x6] */
        far_call(cpu, SEG_1B5D, fn_10224);   /* call 0F0B:1174 draw_shape_clipped */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        cpu->si = flags_add16(cpu, cpu->si, 0x4); /* add si, 0x4 */
    }

    /* Left and right edges. */
    cpu->di = bp16(cpu, ARG_Y);              /* mov di, word ss:[bp+0x8] */
    for (;;) {
        flags_cmp16(cpu, cpu->di, bp16(cpu, LOCAL_BOTTOM)); /* cmp di, word ss:[bp+-0x4] */
        RECOMP_TICK(cpu);
        if (!cc_le(cpu))                     /* jle 0x0075 */
            break;
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->di);                /* push di */
        push16(cpu, bp16(cpu, ARG_X));       /* push word ss:[bp+0x6] */
        cpu->ax = 0x2;                       /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, LOCAL_SHAPE)); /* push word ss:[bp+-0x6] */
        far_call(cpu, SEG_1B5D, fn_10224);   /* call 0F0B:1174 draw_shape_clipped */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->di);                /* push di */
        push16(cpu, bp16(cpu, LOCAL_RIGHT)); /* push word ss:[bp+-0x2] */
        cpu->ax = 0x2;                       /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, LOCAL_SHAPE)); /* push word ss:[bp+-0x6] */
        far_call(cpu, SEG_1B5D, fn_10224);   /* call 0F0B:1174 draw_shape_clipped */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        cpu->di = flags_add16(cpu, cpu->di, 0x4); /* add di, 0x4 */
    }

    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1D1A4: address shim for existing call sites. */
void fn_1D1A4(CPU *cpu) { draw_land_slot_border(cpu); }

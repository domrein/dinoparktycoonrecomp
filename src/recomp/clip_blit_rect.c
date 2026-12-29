/*
 * clip_blit_rect (inferred) - linear 0x0FF69 (0F0B:0EB9).
 *
 * Far call. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]   far pointer to two out words (skip x, skip y),
 *                          both set to 0 first
 *   ss:[bp+0xA]            x (DX)
 *   ss:[bp+0xC]            y (CX)
 *   ss:[bp+0xE]:[bp+0x10]  far pointer to the width word
 *   ss:[bp+0x12]:[bp+0x14] far pointer to the height word
 *   ss:[bp+0x16]           flip flag (DI)
 * BP, SI, DI saved. Stack check. No direct call in the image; reached
 * through the dispatch table.
 *
 * Clips the rectangle x, y, *width, *height against the clip rectangle
 * ds:[0xA282] top, ds:[0xA284] left, ds:[0xA286] bottom, ds:[0xA288] right
 * (signed compares), the same words draw_sprite_clipped uses:
 *   x < left, flip != 0:  *width -= left - x
 *   x < left, flip == 0:  out[1] = left - x
 *   x + *width > right, flip != 0: out[1] = x + *width - right
 *   x + *width > right, flip == 0: *width -= x + *width - right
 *   y < top:              out[0] = top - y
 *   y + *height > bottom: *height -= y + *height - bottom
 * The width word is re-read after the left-edge adjustment, so a width
 * pointer that aliases an out word sees that write.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_0FF69(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_0FF69");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov di, word ss:[bp+0x16] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0FF69_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0FF69_000019:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(cpu->ax)); /* mov word es:[si], ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp dx, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_0FF69_00003F;  /* jge 0x003F */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_e(cpu)) goto L_fn_0FF69_00003F;   /* je 0x003F */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA284)); /* mov ax, word ds:[0xA284] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* sub word es:[bx], ax */
// L_fn_0FF69_00003F:;
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp dx, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_0FF69_000055;  /* jge 0x0055 */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_0FF69_000055;  /* jne 0x0055 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA284)); /* mov ax, word ds:[0xA284] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
// L_fn_0FF69_000055:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_0FF69_00007C;  /* jle 0x007C */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_e(cpu)) goto L_fn_0FF69_00007C;   /* je 0x007C */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* add ax, word es:[si] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288))); /* sub ax, word ds:[0xA288] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
// L_fn_0FF69_00007C:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_0FF69_00009A;  /* jle 0x009A */
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_0FF69_00009A;  /* jne 0x009A */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288))); /* sub ax, word ds:[0xA288] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* sub word es:[bx], ax */
// L_fn_0FF69_00009A:;
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0xA282)); /* cmp cx, word ds:[0xA282] */
//     if (cc_ge(cpu)) goto L_fn_0FF69_0000AB;  /* jge 0x00AB */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA282)); /* mov ax, word ds:[0xA282] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
// L_fn_0FF69_0000AB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286)); /* cmp ax, word ds:[0xA286] */
//     if (cc_le(cpu)) goto L_fn_0FF69_0000C5;  /* jle 0x00C5 */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286))); /* sub ax, word ds:[0xA286] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* sub word es:[bx], ax */
// L_fn_0FF69_0000C5:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_OUT_OFF  0x6
#define ARG_X        0xA
#define ARG_Y        0xC
#define ARG_W_OFF    0xE
#define ARG_H_OFF    0x12
#define ARG_FLIP     0x16
#define CLIP_TOP     0xA282
#define CLIP_LEFT    0xA284
#define CLIP_BOTTOM  0xA286
#define CLIP_RIGHT   0xA288

/* les bx, word ss:[bp+off] */
static void les_bx_bp(CPU *cpu, int off)
{
    cpu->bx = bp16(cpu, off);
    cpu->es = bp16(cpu, off + 2);
}

/* or di, di */
static void test_flip(CPU *cpu)
{
    cpu->di = logic16(cpu, cpu->di | cpu->di);
}

/* Linear 0x0FF69. */
void clip_blit_rect(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FF69");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->dx = bp16(cpu, ARG_X);
    cpu->cx = bp16(cpu, ARG_Y);
    cpu->di = bp16(cpu, ARG_FLIP);
    stack_check(cpu, SEG_0F0B);

    les_bx_bp(cpu, ARG_OUT_OFF);
    push16(cpu, cpu->es);
    cpu->si = bp16(cpu, ARG_OUT_OFF);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    mem_write16(cpu, cpu->es, cpu->si, cpu->ax);
    cpu->es = pop16(cpu);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->ax);

    /* Left edge. */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CLIP_LEFT));
    if (cc_l(cpu)) {
        test_flip(cpu);
        if (!cc_e(cpu)) {
            cpu->ax = mem_read16(cpu, cpu->ds, CLIP_LEFT);
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
            les_bx_bp(cpu, ARG_W_OFF);
            mem_write16(cpu, cpu->es, cpu->bx,
                        flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax));
        }
    }
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CLIP_LEFT));
    if (cc_l(cpu)) {
        test_flip(cpu);
        if (cc_e(cpu)) {
            les_bx_bp(cpu, ARG_OUT_OFF);
            cpu->ax = mem_read16(cpu, cpu->ds, CLIP_LEFT);
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->ax);
        }
    }

    /* Right edge. */
    les_bx_bp(cpu, ARG_W_OFF);
    cpu->ax = cpu->dx;
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx));
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CLIP_RIGHT));
    if (cc_g(cpu)) {
        test_flip(cpu);
        if (!cc_e(cpu)) {
            les_bx_bp(cpu, ARG_OUT_OFF);
            push16(cpu, cpu->es);
            cpu->si = bp16(cpu, ARG_W_OFF);
            cpu->es = bp16(cpu, ARG_W_OFF + 2);
            cpu->ax = cpu->dx;
            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si));
            cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CLIP_RIGHT));
            cpu->es = pop16(cpu);
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->ax);
        }
    }
    les_bx_bp(cpu, ARG_W_OFF);
    cpu->ax = cpu->dx;
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx));
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CLIP_RIGHT));
    if (cc_g(cpu)) {
        test_flip(cpu);
        if (cc_e(cpu)) {
            cpu->ax = cpu->dx;
            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx));
            cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CLIP_RIGHT));
            mem_write16(cpu, cpu->es, cpu->bx,
                        flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax));
        }
    }

    /* Top edge. */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, CLIP_TOP));
    if (cc_l(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, CLIP_TOP);
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->cx);
        les_bx_bp(cpu, ARG_OUT_OFF);
        mem_write16(cpu, cpu->es, cpu->bx, cpu->ax);
    }

    /* Bottom edge. */
    les_bx_bp(cpu, ARG_H_OFF);
    cpu->ax = cpu->cx;
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx));
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CLIP_BOTTOM));
    if (cc_g(cpu)) {
        cpu->ax = cpu->cx;
        cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx));
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CLIP_BOTTOM));
        mem_write16(cpu, cpu->es, cpu->bx,
                    flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax));
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0FF69: address shim for existing call sites. */
void fn_0FF69(CPU *cpu) { clip_blit_rect(cpu); }

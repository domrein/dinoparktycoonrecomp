/*
 * draw_shape_and_mark_dirty.c - cleaned body of fn_0C392 (linear 0x0C392).
 *
 * Far, entry 0B29:1102. Arguments: [bp+6] shape index (SI), [bp+0xA] world
 * x (DI), [bp+0xC] y, [bp+0xE] mirror flag. No locals.
 *
 * Draws shape SI in mode 3 at screen x = world x - DG_SCROLL (ds:[0x3DEE])
 * with draw_shape_clipped (fn_10224), then marks the tiles under the shape
 * dirty with mark_dirty_tiles (fn_0C434) at (world x, y), using the width
 * word (+0) and height byte (+2) of the 0x19-byte shape record
 * DG_FONT[SI] (far ds:[0x97F9]).
 *
 * The name draw_shape_and_mark_dirty is inferred from behavior. fn_0C392
 * is a one-line shim.
 *
 * src/recomp/fn_0C392_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_SHAPE     0x6    /* shape index */
#define ARG_X         0xA    /* world x */
#define ARG_Y         0xC
#define ARG_MIRROR    0xE
#define DG_SCROLL     0x3DEE /* word: park view scroll x */
#define DG_SHAPES     0x97F9 /* far pointer: 0x19-byte shape records */
#define SHAPE_SIZE    0x19
#define SHAPE_WIDTH   0x0    /* word */
#define SHAPE_HEIGHT  0x2    /* byte */
#define DRAW_MODE_3   0x3


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C392(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C392");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C392_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C392_000016:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C434(cpu);                           /* call 0x00A2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void draw_shape_and_mark_dirty(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C392");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(bp16(cpu, ARG_SHAPE)); /* mov si, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(bp16(cpu, ARG_X)); /* mov di, word ss:[bp+0xA] */
    stack_check(cpu, SEG_0B29);

    /* draw_shape_clipped(shape, 3, x - DG_SCROLL, y, mirror) */
    push16(cpu, bp16(cpu, ARG_MIRROR)); /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_Y)); /* push word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_SCROLL))); /* sub ax, word ds:[0x3DEE] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(DRAW_MODE_3);       /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_0B29, fn_10224); /* call 0F0B:1174 */
    pop_args(cpu, 0xA); /* add sp, 0xA */

    /* mark_dirty_tiles(x, y, record width, record height) */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(SHAPE_SIZE);        /* mov dx, 0x19 */
    imul16(cpu, cpu->dx); /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, DG_SHAPES); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_SHAPES + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + SHAPE_HEIGHT))); /* mov al, byte es:[bx+0x2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(SHAPE_SIZE);        /* mov dx, 0x19 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SHAPES)); /* mov bx, word ds:[0x97F9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SHAPE_WIDTH))); /* push word es:[bx] */
    push16(cpu, bp16(cpu, ARG_Y)); /* push word ss:[bp+0xC] */
    push16(cpu, cpu->di);                    /* push di */
    /* nop */                                /* nop */
    far_call(cpu, SEG_0B29, fn_0C434); /* push cs / call near 0x00A2 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0C392(CPU *cpu) { draw_shape_and_mark_dirty(cpu); }

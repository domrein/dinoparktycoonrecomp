/*
 * redraw_dirty_tile_world.c - cleaned body of fn_1C1DC (linear 0x1C1DC).
 *
 * Far, entry 1B5D:0C0C. Installed as the tile callback ds:[0x97DF]
 * (0x0C0C stored by 16 functions, e.g. fn_1872E, fn_18B26, fn_26544);
 * fn_0C1F6 calls the slot for each tile with (map select, column, row).
 *
 * Arguments: [bp+6] map select byte, [bp+8] tile column, [bp+0xA] tile row.
 * The dirty byte is ds:[0x91DB + select * 0x208 + row * 40 + column]. If it
 * is 0, return AL = 1. Otherwise clear it; x = column * 16. If x minus the
 * scroll ds:[0x3DEE] is 320 or more (signed), return AL = 0 (the tile is
 * right of the view; the byte stays cleared). Otherwise y = row * 16 and
 * the size is 16x16, the height trimmed to 200 - y when y + 16 > 200, and
 * copy_wide_rect_to_screen(x, y, select, x, y, 16, h) (fn_10176) draws it;
 * return AL = 1.
 *
 * Locals: [bp-2] height, [bp-4] width, [bp-8]/[bp-6] far pointer to the
 * dirty byte (offset, DS). The bytes the lift decodes after the last retf
 * are fn_1C27D, a separate dispatch entry; they are not part of this body.
 *
 * The name redraw_dirty_tile_world is inferred from behavior (no symbols or debug info).
 * fn_1C1DC is a one-line shim.
 *
 * src/recomp/fn_1C1DC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1C1DC(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1C1DC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1C1DC_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1C1DC_000013:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x208);             /* mov dx, 0x208 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->dx = (uint16_t)(0x28);              /* mov dx, 0x28 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)))); /* add dx, word ss:[bp+0x8] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x91DB)); /* add dx, 0x91DB */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C1DC_000099;   /* je 0x0099 */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* sub ax, word ds:[0x3DEE] */
//     flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
//     if (cc_l(cpu)) goto L_fn_1C1DC_00005D;   /* jl 0x005D */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1C1DC_00005D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_1C1DC_000081;  /* jle 0x0081 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_1C1DC_000081:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10176(cpu);                           /* call 0F0B:10C6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
// L_fn_1C1DC_000099:;
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1C1DC_0000AC;   /* ja 0x00AC */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1C1DC_0000AC:;
//     mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(0x0)); /* mov word ds:[0x5919], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x0)); /* mov word ds:[0x5917], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(0x0)); /* mov word ds:[0x5915], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(0x0)); /* mov word ds:[0x5913], 0x0 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A6D(cpu);                           /* call 0693:113D */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* pop di, si; mov sp, bp; pop bp; retf. */
static void leave_frame(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void redraw_dirty_tile_world(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("redraw_dirty_tile_world");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_1B5D);

    /* Dirty byte: 0x91DB + select * 0x208 + row * 40 + column. */
    cpu->al = bp8(cpu, 0x6);
    cpu->ah = 0x0;
    cpu->dx = 0x208;
    imul16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    cpu->ax = bp16(cpu, 0xA);
    cpu->dx = 0x28;
    imul16(cpu, cpu->dx);
    cpu->dx = pop16(cpu);
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
    cpu->dx = flags_add16(cpu, cpu->dx, bp16(cpu, 0x8));
    cpu->dx = flags_add16(cpu, cpu->dx, 0x91DB);
    set_bp16(cpu, -0x6, cpu->ds);
    set_bp16(cpu, -0x8, cpu->dx);
    cpu->bx = bp16(cpu, -0x8);
    cpu->es = bp16(cpu, -0x6);

    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0);
    if (!cc_e(cpu)) {
        mem_write8(cpu, cpu->es, cpu->bx, 0x0);
        cpu->ax = bp16(cpu, 0x8);
        cpu->cl = 0x4;
        cpu->ax = shl16(cpu, cpu->ax, cpu->cl);       /* x = column * 16 */
        cpu->di = cpu->ax;
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE));
        flags_cmp16(cpu, cpu->ax, SCREEN_W);
        if (!cc_l(cpu)) {                             /* right of the view */
            cpu->al = 0x0;
            leave_frame(cpu);
            return;
        }
        cpu->ax = bp16(cpu, 0xA);
        cpu->cl = 0x4;
        cpu->ax = shl16(cpu, cpu->ax, cpu->cl);       /* y = row * 16 */
        cpu->si = cpu->ax;
        cpu->ax = 0x10;
        set_bp16(cpu, -0x4, cpu->ax);                 /* width 16 */
        set_bp16(cpu, -0x2, cpu->ax);                 /* height 16 */
        cpu->ax = cpu->si;
        cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, -0x2));
        flags_cmp16(cpu, cpu->ax, SCREEN_H);
        if (!cc_le(cpu)) {                            /* trim at row 200 */
            cpu->ax = SCREEN_H;
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si);
            set_bp16(cpu, -0x2, cpu->ax);
        }
        /* copy_wide_rect_to_screen(x, y, select, x, y, w, h) */
        push16(cpu, bp16(cpu, -0x2));
        push16(cpu, bp16(cpu, -0x4));
        push16(cpu, cpu->si);
        push16(cpu, cpu->di);
        cpu->al = bp8(cpu, 0x6);
        cpu->ah = 0x0;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->si);
        push16(cpu, cpu->di);
        far_call(cpu, SEG_1B5D, fn_10176);
        pop_args(cpu, 0xE);
    }
    cpu->al = 0x1;
    leave_frame(cpu);
}

void fn_1C1DC(CPU *cpu) { redraw_dirty_tile_world(cpu); }

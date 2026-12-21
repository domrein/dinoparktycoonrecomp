/*
 * release_pen_sprite.c - cleaned body of fn_17198 (linear 0x17198).
 *
 * Far, entry 13C5:3548; reached by near call that pushes CS and 0xFFFF.
 * One word argument: pen slot index ss:[bp+6] (DI). SI and DI are saved;
 * a 0xC-byte frame holds three far pointers (target sprite record at [bp-4],
 * compared sprite record at [bp-8], pen table pointer at [bp-0xC]).
 * Stack check. Called from update_pen_dinos (fn_1446A).
 *
 * Releases the sprite far handle (+0x15/+0x17) in the 0x19-byte sprite entry
 * at ds:0xA4E0[index * 0x19]:
 *   - scans SI = index + 1 .. ds:[0x444C] - 1 (stepping pen entry pointer
 *     from ds:0x4398 + index * 0x14 by 0x14 each iteration);
 *   - if slot flag ds:[SI*2 + 0xA5DA] == 0 and pen[+0xE] != -1 and
 *     ds:0xA4E0[SI] holds the same far handle (+0x15, +0x17), stops scanning
 *     because the handle is still shared;
 *   - if the handle is non-zero and no later slot shared it (SI == ds:[0x444C]),
 *     calls free_handle(lo, hi) (fn_2F28C);
 *   - zeroes +0x17 and +0x15 in ds:0xA4E0[index * 0x19].
 *
 * The name release_pen_sprite is inferred from behavior. fn_17198 is a
 * one-line shim.
 *
 * src/recomp/fn_17198_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_INDEX           0x6
#define LOCAL_REC_SEG       (-0x2)
#define LOCAL_REC_OFF       (-0x4)
#define LOCAL_OTHER_SEG     (-0x6)
#define LOCAL_OTHER_OFF     (-0x8)
#define LOCAL_PEN_SEG       (-0xA)
#define LOCAL_PEN_OFF       (-0xC)
#define SPRITE_TABLE        0xA4E0
#define SPRITE_STRIDE       0x19
#define SPRITE_HANDLE_LO    0x15
#define SPRITE_HANDLE_HI    0x17
#define PEN_TABLE           0x4398
#define PEN_STRIDE          0x14
#define PEN_FIELD_E         0xE
#define SLOT_COUNT          0x444C
#define SLOT_VISIBLE_FLAGS  (-0x5A26) /* word table ds:0xA5DA */


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17198(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17198");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17198_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17198_000016:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4398)); /* add ax, 0x4398 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     goto L_fn_17198_000081;                  /* jmp 0x0081 */
// L_fn_17198_00003D:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26)), 0x0); /* cmp word ds:[bx+-0x5A26], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17198_00007C;  /* jne 0x007C */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_17198_00007C;   /* je 0x007C */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* mov ax, word es:[bx+0x17] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* mov dx, word es:[bx+0x15] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* cmp ax, word es:[bx+0x17] */
//     if (cc_ne(cpu)) goto L_fn_17198_00007C;  /* jne 0x007C */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* cmp dx, word es:[bx+0x15] */
//     if (cc_e(cpu)) goto L_fn_17198_000087;   /* je 0x0087 */
// L_fn_17198_00007C:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x14))); /* add word ss:[bp+-0xC], 0x14 */
// L_fn_17198_000081:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17198_00003D;   /* jl 0x003D */
// L_fn_17198_000087:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* mov ax, word es:[bx+0x15] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x17] */
//     if (cc_e(cpu)) goto L_fn_17198_0000AA;   /* je 0x00AA */
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     if (cc_ne(cpu)) goto L_fn_17198_0000AA;  /* jne 0x00AA */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_17198_0000AA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17), (uint16_t)(0x0)); /* mov word es:[bx+0x17], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15), (uint16_t)(0x0)); /* mov word es:[bx+0x15], 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void release_pen_sprite(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17198");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xC); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_INDEX);          /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_13C5);

    /* Target sprite entry: ds:(0xA4E0 + di * 0x19) */
    cpu->ax = cpu->di;
    cpu->dx = SPRITE_STRIDE;
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, SPRITE_TABLE);
    set_bp16(cpu, LOCAL_REC_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_REC_OFF, cpu->ax);

    /* Start scan at SI = di + 1, pen pointer = ds:(0x4398 + di * 0x14) */
    cpu->ax = cpu->di;
    cpu->ax = inc16(cpu, cpu->ax);
    cpu->si = cpu->ax;
    cpu->ax = cpu->di;
    cpu->dx = PEN_STRIDE;
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, PEN_TABLE);
    set_bp16(cpu, LOCAL_PEN_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_PEN_OFF, cpu->ax);

    /* Scan later slots for a shared sprite handle */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, SLOT_COUNT));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;

        cpu->bx = shl16(cpu, cpu->si, 0x1);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SLOT_VISIBLE_FLAGS)), 0x0);
        if (cc_e(cpu)) {
            cpu->bx = bp16(cpu, LOCAL_PEN_OFF);
            cpu->es = bp16(cpu, LOCAL_PEN_SEG);
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_E)), 0xFFFF);
            if (!cc_e(cpu)) {
                cpu->ax = cpu->si;
                cpu->dx = SPRITE_STRIDE;
                imul16(cpu, cpu->dx);
                cpu->ax = flags_add16(cpu, cpu->ax, SPRITE_TABLE);
                set_bp16(cpu, LOCAL_OTHER_SEG, cpu->ds);
                set_bp16(cpu, LOCAL_OTHER_OFF, cpu->ax);

                cpu->bx = bp16(cpu, LOCAL_OTHER_OFF);
                cpu->es = bp16(cpu, LOCAL_OTHER_SEG);
                cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_HI));
                cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_LO));

                cpu->bx = bp16(cpu, LOCAL_REC_OFF);
                cpu->es = bp16(cpu, LOCAL_REC_SEG);
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_HI)));
                if (cc_e(cpu)) {
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_LO)));
                    if (cc_e(cpu))
                        break;
                }
            }
        }

        cpu->si = inc16(cpu, cpu->si);
        set_bp16(cpu, LOCAL_PEN_OFF, flags_add16(cpu, bp16(cpu, LOCAL_PEN_OFF), PEN_STRIDE));
    }

    /* Free handle if non-null and not shared with any later slot */
    cpu->bx = bp16(cpu, LOCAL_REC_OFF);
    cpu->es = bp16(cpu, LOCAL_REC_SEG);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_LO));
    cpu->ax = or16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_HI)));
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, SLOT_COUNT));
        if (cc_e(cpu)) {
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_HI)));
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_LO)));
            far_call(cpu, SEG_13C5, free_handle);
            pop_args(cpu, 0x4);
        }
    }

    /* Clear target sprite handle */
    cpu->bx = bp16(cpu, LOCAL_REC_OFF);
    cpu->es = bp16(cpu, LOCAL_REC_SEG);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_HI), 0x0);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + SPRITE_HANDLE_LO), 0x0);

    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_17198(CPU *cpu) { release_pen_sprite(cpu); }

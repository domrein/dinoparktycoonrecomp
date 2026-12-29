/*
 * add_bottom_bar_icon (inferred) - linear 0x0BBF0 (0B29:0960).
 *
 * Far call. Arguments: x ss:[bp+0x6], y ss:[bp+0x8], icon id ss:[bp+0xA]
 * (DI). BP, SI and DI are saved; 8 bytes of locals hold two far pointers.
 * Stack check. Called from layout_bottom_icon_bar (fn_0BCB4) as
 * fn_0BBF0(0, 0, w) for each icon in its list, from type6_control_handler
 * and setup_staff_screen.
 *
 *   ds:[0x95F3] == -1 (no bottom-bar icon yet): ds:[0x95F3] = ds:[0x3C54]
 *     (the hotspot count, so the first icon's hotspot index)
 *   search the ds:[0x3D0F] icon definitions (8-byte records at ds:0x3C9F,
 *     id at +0) for the id
 *   not found: nothing else
 *   found, definition at es:bx:
 *     add_hotspot fn_0B977(x, y, x + ds:[0x95F7] - 1, y + ds:[0x95F5] - 1,
 *                          id, def[+4], def[+6])
 *     icon record ds:0x9139 + ds:[0x3C56] * 10:
 *       +4 = 1 (state), +0 = id, +2 = def[+2], +6 = def[+4], +8 = def[+6]
 *     ds:[0x3C56]++, ds:[0x3D11] = 0
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0BBF0(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BBF0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BBF0_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BBF0_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x95F3), 0xFFFF); /* cmp word ds:[0x95F3], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_0BBF0_000023;  /* jne 0x0023 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
//     mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F3], ax */
// L_fn_0BBF0_000023:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x3C9F)); /* mov word ss:[bp+-0x8], 0x3C9F */
//     goto L_fn_0BBF0_00003C;                  /* jmp 0x003C */
// L_fn_0BBF0_00002F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->di); /* cmp word es:[bx], di */
//     if (cc_e(cpu)) goto L_fn_0BBF0_000042;   /* je 0x0042 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x8))); /* add word ss:[bp+-0x8], 0x8 */
// L_fn_0BBF0_00003C:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3D0F)); /* cmp si, word ds:[0x3D0F] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0BBF0_00002F;   /* jl 0x002F */
// L_fn_0BBF0_000042:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3D0F)); /* cmp si, word ds:[0x3D0F] */
//     if (cc_e(cpu)) goto L_fn_0BBF0_0000BE;   /* je 0x00BE */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95F5))); /* add ax, word ds:[0x95F5] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95F7))); /* add ax, word ds:[0x95F7] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B977(cpu);                           /* call 0xFD87 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C56)); /* mov ax, word ds:[0x3C56] */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9139)); /* add ax, 0x9139 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x1)); /* mov word es:[bx+0x4], 0x1 */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C56), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C56] */
//     mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(0x0)); /* mov word ds:[0x3D11], 0x0 */
// L_fn_0BBF0_0000BE:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_X           0x6
#define ARG_Y           0x8
#define ARG_ID          0xA
#define LOCAL_REC_OFF   (-0x4)  /* far pointer to the new icon record */
#define LOCAL_REC_SEG   (-0x2)
#define LOCAL_DEF_OFF   (-0x8)  /* far pointer to the icon definition */
#define LOCAL_DEF_SEG   (-0x6)
#define HOTSPOT_COUNT   0x3C54
#define ICON_COUNT      0x3C56  /* word: icon records at ds:0x9139 */
#define ICON_BAR_FIRST  0x95F3  /* word: first bottom-bar icon hotspot, 0xFFFF none */
#define ICON_WIDTH      0x95F7
#define ICON_HEIGHT     0x95F5
#define DEF_COUNT       0x3D0F  /* word: icon definitions at ds:0x3C9F */
#define DEF_TABLE       0x3C9F  /* 8-byte icon definitions */
#define DEF_STRIDE      0x8
#define ICON_TABLE      0x9139  /* 10-byte icon records */
#define ICON_STRIDE     0xA
#define DG_BAR_SCROLL   0x3D11

/* les bx, ss:[bp+off] */
#define LES_LOCAL(off) do { \
    cpu->bx = bp16(cpu, off); \
    cpu->es = bp16(cpu, (off) + 2); \
} while (0)

/* Linear 0x0BBF0. */
void add_bottom_bar_icon(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BBF0");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_ID);
    stack_check(cpu, SEG_0B29);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ICON_BAR_FIRST), 0xFFFF);
    if (cc_e(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, HOTSPOT_COUNT);
        mem_write16(cpu, cpu->ds, ICON_BAR_FIRST, cpu->ax);
    }

    /* Find the icon definition with this id. */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    set_bp16(cpu, LOCAL_DEF_SEG, cpu->ds);
    set_bp16(cpu, LOCAL_DEF_OFF, DEF_TABLE);
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, DEF_COUNT));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        LES_LOCAL(LOCAL_DEF_OFF);
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->di);
        if (cc_e(cpu))
            break;
        cpu->si = inc16(cpu, cpu->si);
        set_bp16(cpu, LOCAL_DEF_OFF, flags_add16(cpu, bp16(cpu, LOCAL_DEF_OFF), DEF_STRIDE));
    }

    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, DEF_COUNT));
    if (!cc_e(cpu)) {
        /* Hotspot covering the icon. */
        LES_LOCAL(LOCAL_DEF_OFF);
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)));
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)));
        push16(cpu, cpu->di);
        cpu->ax = bp16(cpu, ARG_Y);
        cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ICON_HEIGHT));
        cpu->ax = dec16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        cpu->ax = bp16(cpu, ARG_X);
        cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ICON_WIDTH));
        cpu->ax = dec16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, ARG_Y));
        push16(cpu, bp16(cpu, ARG_X));
        push16(cpu, SEG_0B29);                   /* push cs */
        near_call(cpu, fn_0B977);
        pop_args(cpu, 0xE);

        /* Append the icon record. */
        cpu->ax = mem_read16(cpu, cpu->ds, ICON_COUNT);
        cpu->dx = ICON_STRIDE;
        imul16(cpu, cpu->dx);
        cpu->ax = flags_add16(cpu, cpu->ax, ICON_TABLE);
        set_bp16(cpu, LOCAL_REC_SEG, cpu->ds);
        set_bp16(cpu, LOCAL_REC_OFF, cpu->ax);
        LES_LOCAL(LOCAL_REC_OFF);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), 0x1);
        mem_write16(cpu, cpu->es, cpu->bx, cpu->di);
        LES_LOCAL(LOCAL_DEF_OFF);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
        LES_LOCAL(LOCAL_REC_OFF);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->ax);
        LES_LOCAL(LOCAL_DEF_OFF);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6));
        cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4));
        LES_LOCAL(LOCAL_REC_OFF);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), cpu->ax);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), cpu->dx);
        mem_write16(cpu, cpu->ds, ICON_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, ICON_COUNT)));
        mem_write16(cpu, cpu->ds, DG_BAR_SCROLL, 0x0);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0BBF0: address shim for existing call sites. */
void fn_0BBF0(CPU *cpu) { add_bottom_bar_icon(cpu); }

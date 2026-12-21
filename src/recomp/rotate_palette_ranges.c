/*
 * rotate_palette_ranges.c - cleaned body of fn_0EEDB (linear 0x0EEDB).
 *
 * Far, entry 0D88:165B. Arguments: ss:[bp+6] direction, ss:[bp+8] first
 * palette index, ss:[bp+0xA] last palette index, then further
 * (first, last) pairs, ended by a first index of 0xFFFF. SI and DI
 * saved; 0xC-byte frame.
 *
 * Rotates the colours of each palette range by one entry in the palette
 * ds:0x9DBF (3 bytes per entry), unless byte ds:[0x3DF2] says the
 * palette is faded out:
 *   - direction == 1: save entry last; move entries last-1 .. first up
 *     by one; put the saved entry at first;
 *   - otherwise: save entry first; move entries first+1 .. last down by
 *     one (one fn_04FB8 copy of 3 * (last - first) bytes); put the saved
 *     entry at last;
 *   - after each range: set_palette_range(ds:0x9DBF, first, last)
 *     (fn_101F0).
 * Callers: play_mecc_card (1, 0xB0, 0xE9, -1) and update_pen_dinos
 * (-1, 0xE8, 0xEB, -1) and (-1, 0xEC, 0xEF, -1).
 *
 * The name rotate_palette_ranges is inferred from behavior. fn_0EEDB is
 * a one-line shim.
 *
 * src/recomp/fn_0EEDB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_DIR         0x6    /* 1: rotate up, else rotate down */
#define ARG_FIRST       0x8    /* first palette index of the range */
#define ARG_LAST        0xA    /* last palette index of the range (then rewritten with later pairs) */
#define ARG_MORE        0xC    /* further (first, last) pairs */
#define LOCAL_LIST_SEG  (-0x2) /* far pointer into the argument list */
#define LOCAL_LIST_OFF  (-0x4)
#define LOCAL_SAVED     (-0x8) /* 3-byte saved palette entry (ss:bp-8) */
#define LOCAL_ENTRY_SEG (-0xA) /* far pointer to a palette entry */
#define LOCAL_ENTRY_OFF (-0xC)
#define DG_PALETTE_FADED 0x3DF2 /* byte: set while the palette is faded out */
#define DG_PALETTE      0x9DBF /* current palette, 3 bytes per entry */
#define ENTRY_BYTES     0x3


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0EEDB(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0EEDB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0EEDB_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0EEDB_000016:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0EEDB_000020;   /* je 0x0020 */
//     goto L_fn_0EEDB_00013C;                  /* jmp 0x013C */
// L_fn_0EEDB_000020:;
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xC)); /* lea ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_0EEDB_000134;                  /* jmp 0x0134 */
// L_fn_0EEDB_00002C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp word ss:[bp+0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0EEDB_00009D;  /* jne 0x009D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9DBF)); /* add ax, 0x9DBF */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     goto L_fn_0EEDB_000080;                  /* jmp 0x0080 */
// L_fn_0EEDB_00005F:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x3))); /* sub word ss:[bp+-0xC], 0x3 */
// L_fn_0EEDB_000080:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_0EEDB_00005F;   /* jg 0x005F */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_0EEDB_000105;                  /* jmp 0x0105 */
// L_fn_0EEDB_00009D:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9DBF)); /* add ax, 0x9DBF */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9DBF)); /* add ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_0EEDB_000105:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_101F0(cpu);                           /* call 0F0B:1140 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2))); /* add word ss:[bp+-0x4], 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2))); /* mov di, word es:[bx+-0x2] */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0EEDB_00013C;   /* je 0x013C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2))); /* add word ss:[bp+-0x4], 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2))); /* mov ax, word es:[bx+-0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
// L_fn_0EEDB_000134:;
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0EEDB_00013C;   /* je 0x013C */
//     RECOMP_TICK(cpu);
//     goto L_fn_0EEDB_00002C;                  /* jmp 0x002C */
// L_fn_0EEDB_00013C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void rotate_palette_ranges(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0EEDB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xC); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_FIRST);          /* mov di, word ss:[bp+0x8] */
    stack_check(cpu, SEG_0D88);

    /* Nothing is rotated while the palette is faded out */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_PALETTE_FADED), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
    if (cc_e(cpu)) {                         /* je 0x0020 */
        /* List pointer = ss:bp+0xC (the pairs after the first range) */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + ARG_MORE)); /* lea ax, word ss:[bp+0xC] */
        set_bp16(cpu, LOCAL_LIST_SEG, (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x2], ss */
        set_bp16(cpu, LOCAL_LIST_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */

        /* For each range (DI = first, [bp+0xA] = last) until DI == 0xFFFF */
        while (flags_cmp16(cpu, cpu->di, 0xFFFF), !cc_e(cpu)) { /* cmp di, 0xFFFF; je 0x013C */
            RECOMP_TICK(cpu);
            flags_cmp16(cpu, bp16(cpu, ARG_DIR), 0x1); /* cmp word ss:[bp+0x6], 0x1 */
            if (cc_e(cpu)) {                 /* jne 0x009D */
                /* Direction 1: entry pointer = &palette[last]; save it */
                cpu->ax = bp16(cpu, ARG_LAST); /* mov ax, word ss:[bp+0xA] */
                cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
                cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_LAST)); /* add ax, word ss:[bp+0xA] */
                cpu->ax = flags_add16(cpu, cpu->ax, DG_PALETTE); /* add ax, 0x9DBF */
                set_bp16(cpu, LOCAL_ENTRY_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
                set_bp16(cpu, LOCAL_ENTRY_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
                cpu->ax = (uint16_t)(ENTRY_BYTES); /* mov ax, 0x3 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_SEG)); /* push word ss:[bp+-0xA] */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_OFF)); /* push word ss:[bp+-0xC] */
                push16(cpu, cpu->ss);        /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_SAVED)); /* lea ax, word ss:[bp+-0x8] */
                push16(cpu, cpu->ax);        /* push ax */
                far_call(cpu, SEG_0D88, fn_04FB8); /* call 0000:4FB8 */
                pop_args(cpu, 0xA);          /* add sp, 0xA */

                /* SI = last; while SI > first (signed): entry[SI] = entry[SI-1] */
                cpu->si = bp16(cpu, ARG_LAST); /* mov si, word ss:[bp+0xA] */
                for (;;) {
                    flags_cmp16(cpu, cpu->si, cpu->di); /* cmp si, di */
                    RECOMP_TICK(cpu);
                    if (!cc_g(cpu)) break;   /* jg 0x005F */
                    cpu->ax = (uint16_t)(ENTRY_BYTES); /* mov ax, 0x3 */
                    push16(cpu, cpu->ax);    /* push ax */
                    cpu->ax = bp16(cpu, LOCAL_ENTRY_OFF); /* mov ax, word ss:[bp+-0xC] */
                    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFFD); /* add ax, 0xFFFD */
                    push16(cpu, bp16(cpu, LOCAL_ENTRY_SEG)); /* push word ss:[bp+-0xA] */
                    push16(cpu, cpu->ax);    /* push ax */
                    push16(cpu, bp16(cpu, LOCAL_ENTRY_SEG)); /* push word ss:[bp+-0xA] */
                    push16(cpu, bp16(cpu, LOCAL_ENTRY_OFF)); /* push word ss:[bp+-0xC] */
                    far_call(cpu, SEG_0D88, fn_04FB8); /* call 0000:4FB8 */
                    pop_args(cpu, 0xA);      /* add sp, 0xA */
                    cpu->si = dec16(cpu, cpu->si); /* dec si */
                    set_bp16(cpu, LOCAL_ENTRY_OFF, flags_sub16(cpu, bp16(cpu, LOCAL_ENTRY_OFF), 0x3)); /* sub word ss:[bp+-0xC], 0x3 */
                }

                /* entry[first] = saved entry */
                cpu->ax = (uint16_t)(ENTRY_BYTES); /* mov ax, 0x3 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, cpu->ss);        /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_SAVED)); /* lea ax, word ss:[bp+-0x8] */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_SEG)); /* push word ss:[bp+-0xA] */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_OFF)); /* push word ss:[bp+-0xC] */
                far_call(cpu, SEG_0D88, fn_04FB8); /* call 0000:4FB8 */
                pop_args(cpu, 0xA);          /* add sp, 0xA */
            } else {
                /* Other direction: entry pointer = &palette[first]; save it */
                cpu->ax = (uint16_t)(cpu->di); /* mov ax, di */
                cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
                cpu->ax = flags_add16(cpu, cpu->ax, cpu->di); /* add ax, di */
                cpu->ax = flags_add16(cpu, cpu->ax, DG_PALETTE); /* add ax, 0x9DBF */
                set_bp16(cpu, LOCAL_ENTRY_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
                set_bp16(cpu, LOCAL_ENTRY_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
                cpu->ax = (uint16_t)(ENTRY_BYTES); /* mov ax, 0x3 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_SEG)); /* push word ss:[bp+-0xA] */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_OFF)); /* push word ss:[bp+-0xC] */
                push16(cpu, cpu->ss);        /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_SAVED)); /* lea ax, word ss:[bp+-0x8] */
                push16(cpu, cpu->ax);        /* push ax */
                far_call(cpu, SEG_0D88, fn_04FB8); /* call 0000:4FB8 */
                pop_args(cpu, 0xA);          /* add sp, 0xA */

                /* Move 3 * (last - first) bytes from entry first+1 to entry first */
                cpu->ax = bp16(cpu, ARG_LAST); /* mov ax, word ss:[bp+0xA] */
                cpu->ax = flags_sub16(cpu, cpu->ax, cpu->di); /* sub ax, di */
                cpu->dx = (uint16_t)(cpu->ax); /* mov dx, ax */
                cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
                cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax); /* add dx, ax */
                push16(cpu, cpu->dx);        /* push dx */
                cpu->ax = bp16(cpu, LOCAL_ENTRY_OFF); /* mov ax, word ss:[bp+-0xC] */
                cpu->ax = flags_add16(cpu, cpu->ax, 0x3); /* add ax, 0x3 */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_SEG)); /* push word ss:[bp+-0xA] */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_SEG)); /* push word ss:[bp+-0xA] */
                push16(cpu, bp16(cpu, LOCAL_ENTRY_OFF)); /* push word ss:[bp+-0xC] */
                far_call(cpu, SEG_0D88, fn_04FB8); /* call 0000:4FB8 */
                pop_args(cpu, 0xA);          /* add sp, 0xA */

                /* entry[last] = saved entry */
                cpu->ax = (uint16_t)(ENTRY_BYTES); /* mov ax, 0x3 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, cpu->ss);        /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_SAVED)); /* lea ax, word ss:[bp+-0x8] */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, cpu->ds);        /* push ds */
                cpu->ax = bp16(cpu, ARG_LAST); /* mov ax, word ss:[bp+0xA] */
                cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
                cpu->ax = flags_add16(cpu, cpu->ax, bp16(cpu, ARG_LAST)); /* add ax, word ss:[bp+0xA] */
                cpu->ax = flags_add16(cpu, cpu->ax, DG_PALETTE); /* add ax, 0x9DBF */
                push16(cpu, cpu->ax);        /* push ax */
                far_call(cpu, SEG_0D88, fn_04FB8); /* call 0000:4FB8 */
                pop_args(cpu, 0xA);          /* add sp, 0xA */
            }

            /* Upload the rotated range */
            push16(cpu, bp16(cpu, ARG_LAST)); /* push word ss:[bp+0xA] */
            push16(cpu, cpu->di);            /* push di */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = (uint16_t)(DG_PALETTE); /* mov ax, 0x9DBF */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_0D88, set_palette_range); /* call 0F0B:1140 */
            pop_args(cpu, 0x8);              /* add sp, 0x8 */

            /* Next pair: DI = next first; stop if 0xFFFF, else [bp+0xA] = next last */
            set_bp16(cpu, LOCAL_LIST_OFF, flags_add16(cpu, bp16(cpu, LOCAL_LIST_OFF), 0x2)); /* add word ss:[bp+-0x4], 0x2 */
            { uint16_t _o = bp16(cpu, LOCAL_LIST_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + LOCAL_LIST_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->di = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2)); /* mov di, word es:[bx+-0x2] */
            flags_cmp16(cpu, cpu->di, 0xFFFF); /* cmp di, 0xFFFF */
            if (cc_e(cpu)) break;            /* je 0x013C */
            set_bp16(cpu, LOCAL_LIST_OFF, flags_add16(cpu, bp16(cpu, LOCAL_LIST_OFF), 0x2)); /* add word ss:[bp+-0x4], 0x2 */
            { uint16_t _o = bp16(cpu, LOCAL_LIST_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + LOCAL_LIST_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx - 0x2)); /* mov ax, word es:[bx+-0x2] */
            set_bp16(cpu, ARG_LAST, (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0EEDB(CPU *cpu) { rotate_palette_ranges(cpu); }

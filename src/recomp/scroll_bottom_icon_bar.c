/*
 * scroll_bottom_icon_bar.c - cleaned body of fn_0C029 (linear 0x0C029).
 *
 * Far, entry 0B29:0D99. No arguments. Frame of 8 bytes: the far pointer
 * [bp-4]:[bp-2] to the current object record and the far pointer
 * [bp-8]:[bp-6] to the current item record. SI (scroll delta) and DI
 * (icon index) are saved. Stack check. Called once per frame from
 * run_view_event_loop (fn_0B73A), and from draw_text_lines_panel and
 * enter_theories_screen.
 *
 * Moves the bottom icon bar with the view scroll. If word ds:[0x3C56]
 * (icon count) is 0, nothing happens. Otherwise:
 *   delta = DG_SCROLL (ds:[0x3DEE]) - ds:[0x3D11] (scroll at the last
 *     layout);
 *   for i = 0 .. ds:[0x3C56]-1 (signed): the object record
 *     ds:[0x95F3] + i (16-byte records at ds:0x95FD; ds:[0x95F3] is the
 *     first icon of the bar): when delta != 0, add delta to its left (+0)
 *     and right (+4); draw_park_item (fn_0BDD6)(3, record +8 id,
 *     record +0 x, record +2 y, item record i +4) with item records of
 *     10 bytes at ds:0x9139;
 *   if byte ds:[0x3C68] != 0: fn_0B37E(); add delta to +0 and +4 of the
 *     record at ds:0x95ED + ds:[0x95F3] * 16 (note: added even when
 *     delta is 0);
 *   ds:[0x3D11] = DG_SCROLL.
 * The calls to fn_0BDD6 and fn_0B37E are push cs / near calls within
 * segment 0B29 (written far_call).
 *
 * The lifted body runs on past its retf into copies of the next
 * functions of the segment. The tail cannot run from this entry and is
 * kept verbatim.
 *
 * The name scroll_bottom_icon_bar is inferred from behavior. fn_0C029 is
 * a one-line shim.
 *
 * src/recomp/fn_0C029_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "dgroup.h"

#define OBJ_SEG        (-0x2)  /* far pointer to the object record */
#define OBJ_OFF        (-0x4)
#define ITEM_SEG       (-0x6)  /* far pointer to the item record */
#define ITEM_OFF       (-0x8)
#define ICON_COUNT     0x3C56  /* word */
#define LAST_SCROLL    0x3D11  /* word: DG_SCROLL at the last layout */
#define FIRST_ICON     0x95F3  /* word: object index of the first bar icon */
#define OBJECT_TABLE   0x95FD  /* 16-byte object records */
#define EXTRA_RECORD   0x95ED  /* record of the extra icon (indexed the same way) */
#define ITEM_TABLE     0x9139  /* 10-byte item records */
#define EXTRA_ICON     0x3C68  /* byte */
#define OBJ_LEFT       0x0
#define OBJ_TOP        0x2
#define OBJ_RIGHT      0x4
#define OBJ_ID         0x8
#define ITEM_MODE      0x4

/* les bx, ss:[bp-4] / ss:[bp-8] */
#define LES_LOCAL(off) do { \
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + (off))); \
    cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + (off) + 2)); \
} while (0)
/* AX = ds:[0x95F3] * 16 + base */
#define ICON_RECORD(base) do { \
    cpu->ax = mem_read16(cpu, cpu->ds, FIRST_ICON); \
    cpu->cl = 0x4; \
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl); \
    cpu->ax = flags_add16(cpu, cpu->ax, (base)); \
    set_bp16(cpu, OBJ_SEG, cpu->ds); \
    set_bp16(cpu, OBJ_OFF, cpu->ax); \
} while (0)
// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0C029(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C029");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C029_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C029_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C56), 0x0); /* cmp word ds:[0x3C56], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0C029_00001D;  /* jne 0x001D */
//     goto L_fn_0C029_0000AA;                  /* jmp 0x00AA */
// L_fn_0C029_00001D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3D11))); /* sub ax, word ds:[0x3D11] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x9139)); /* mov word ss:[bp+-0x8], 0x9139 */
//     goto L_fn_0C029_000079;                  /* jmp 0x0079 */
// L_fn_0C029_000042:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_0C029_000050;   /* je 0x0050 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si))); /* add word es:[bx], si */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->si))); /* add word es:[bx+0x4], si */
// L_fn_0C029_000050:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0BDD6(cpu);                           /* call 0xFDAD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x10))); /* add word ss:[bp+-0x4], 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0xA))); /* add word ss:[bp+-0x8], 0xA */
// L_fn_0C029_000079:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x3C56)); /* cmp di, word ds:[0x3C56] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0C029_000042;   /* jl 0x0042 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C68), 0x0); /* cmp byte ds:[0x3C68], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0C029_0000A4;   /* je 0x00A4 */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B37E(cpu);                           /* call 0xF355 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95ED)); /* add ax, 0x95ED */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si))); /* add word es:[bx], si */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->si))); /* add word es:[bx+0x4], si */
// L_fn_0C029_0000A4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D11], ax */
// L_fn_0C029_0000AA:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C029_0000BB;   /* ja 0x00BB */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C029_0000BB:;
//     cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
//     mem_write16(cpu, cpu->ds, 0x8F57, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F57], ax */
//     cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C56)); /* mov ax, word ds:[0x3C56] */
//     mem_write16(cpu, cpu->ds, 0x8F55, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F55], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
//     mem_write16(cpu, cpu->ds, 0x8F53, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F53], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95ED)); /* mov ax, word ds:[0x95ED] */
//     mem_write16(cpu, cpu->ds, 0x8EA1, (uint16_t)(cpu->ax)); /* mov word ds:[0x8EA1], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95EB)); /* mov ax, word ds:[0x95EB] */
//     mem_write16(cpu, cpu->ds, 0x8E9F, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9F], ax */
//     cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
//     mem_write8(cpu, cpu->ds, 0x8E9E, (uint8_t)(cpu->al)); /* mov byte ds:[0x8E9E], al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3D11)); /* mov ax, word ds:[0x3D11] */
//     mem_write16(cpu, cpu->ds, 0x8E9C, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5919)); /* mov ax, word ds:[0x5919] */
//     mem_write16(cpu, cpu->ds, 0x8E9A, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9A], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5917)); /* mov ax, word ds:[0x5917] */
//     mem_write16(cpu, cpu->ds, 0x8E98, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E98], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C029_00013F;   /* ja 0x013F */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C029_00013F:;
//     cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F57)); /* mov ax, word ds:[0x8F57] */
//     mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C54], ax */
//     cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F55)); /* mov ax, word ds:[0x8F55] */
//     mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C56], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F53)); /* mov ax, word ds:[0x8F53] */
//     mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F3], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8EA1)); /* mov ax, word ds:[0x8EA1] */
//     mem_write16(cpu, cpu->ds, 0x95ED, (uint16_t)(cpu->ax)); /* mov word ds:[0x95ED], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9F)); /* mov ax, word ds:[0x8E9F] */
//     mem_write16(cpu, cpu->ds, 0x95EB, (uint16_t)(cpu->ax)); /* mov word ds:[0x95EB], ax */
//     cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x8E9E)); /* mov al, byte ds:[0x8E9E] */
//     mem_write8(cpu, cpu->ds, 0x3C68, (uint8_t)(cpu->al)); /* mov byte ds:[0x3C68], al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9C)); /* mov ax, word ds:[0x8E9C] */
//     mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D11], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9A)); /* mov ax, word ds:[0x8E9A] */
//     mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(cpu->ax)); /* mov word ds:[0x5919], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E98)); /* mov ax, word ds:[0x8E98] */
//     mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(cpu->ax)); /* mov word ds:[0x5917], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C029_0001C3;   /* ja 0x01C3 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C029_0001C3:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x3D15, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D15], ax */
//     mem_write16(cpu, cpu->ds, 0x3D13, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D13], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void scroll_bottom_icon_bar(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C029");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0B29);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ICON_COUNT), 0x0); /* cmp word ds:[0x3C56], 0x0 */
    if (cc_ne(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL); /* mov ax, word ds:[0x3DEE] */
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LAST_SCROLL)); /* sub ax, word ds:[0x3D11] */
        cpu->si = cpu->ax;                   /* mov si, ax */
        ICON_RECORD(OBJECT_TABLE);           /* object record ds:[0x95F3] */
        cpu->di = logic16(cpu, 0);           /* xor di, di */
        set_bp16(cpu, ITEM_SEG, cpu->ds);    /* mov word ss:[bp+-0x6], ds */
        set_bp16(cpu, ITEM_OFF, ITEM_TABLE); /* mov word ss:[bp+-0x8], 0x9139 */

        /* Each bar icon: shift its record and redraw it */
        for (;;) {
            flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, ICON_COUNT)); /* cmp di, word ds:[0x3C56] */
            RECOMP_TICK(cpu);
            if (!cc_l(cpu))
                break;
            flags_logic16(cpu, cpu->si);     /* or si, si */
            if (!cc_e(cpu)) {
                LES_LOCAL(OBJ_OFF);          /* les bx, word ss:[bp+-0x4] */
                mem_write16(cpu, cpu->es, cpu->bx, flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si)); /* add word es:[bx], si */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_RIGHT), flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_RIGHT)), cpu->si)); /* add word es:[bx+0x4], si */
            }
            LES_LOCAL(ITEM_OFF);             /* les bx, word ss:[bp+-0x8] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + ITEM_MODE))); /* push word es:[bx+0x4] */
            LES_LOCAL(OBJ_OFF);              /* les bx, word ss:[bp+-0x4] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_TOP))); /* push word es:[bx+0x2] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_LEFT))); /* push word es:[bx] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_ID))); /* push word es:[bx+0x8] */
            cpu->ax = 0x3;                   /* mov ax, 0x3 */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, SEG_0B29);           /* push cs */
            near_call(cpu, fn_0BDD6);        /* call 0xFDAD */
            pop_args(cpu, 0xA);              /* add sp, 0xA */
            cpu->di = inc16(cpu, cpu->di);   /* inc di */
            set_bp16(cpu, OBJ_OFF, flags_add16(cpu, bp16(cpu, OBJ_OFF), 0x10)); /* add word ss:[bp+-0x4], 0x10 */
            set_bp16(cpu, ITEM_OFF, flags_add16(cpu, bp16(cpu, ITEM_OFF), 0xA)); /* add word ss:[bp+-0x8], 0xA */
        }

        /* Extra icon */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, EXTRA_ICON), 0x0); /* cmp byte ds:[0x3C68], 0x0 */
        if (!cc_e(cpu)) {
            push16(cpu, SEG_0B29);           /* push cs */
            near_call(cpu, fn_0B37E);        /* call 0xF355 */
            ICON_RECORD(EXTRA_RECORD);
            LES_LOCAL(OBJ_OFF);              /* les bx, word ss:[bp+-0x4] */
            mem_write16(cpu, cpu->es, cpu->bx, flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si)); /* add word es:[bx], si */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_RIGHT), flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_RIGHT)), cpu->si)); /* add word es:[bx+0x4], si */
        }
        cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL); /* mov ax, word ds:[0x3DEE] */
        mem_write16(cpu, cpu->ds, LAST_SCROLL, cpu->ax); /* mov word ds:[0x3D11], ax */
    }
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
    return;

    /* Unreachable tail, kept verbatim: copies of the next functions. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C029_0000BB;   /* ja 0x00BB */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C029_0000BB:;
    cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
    mem_write16(cpu, cpu->ds, 0x8F57, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F57], ax */
    cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C56)); /* mov ax, word ds:[0x3C56] */
    mem_write16(cpu, cpu->ds, 0x8F55, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F55], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
    mem_write16(cpu, cpu->ds, 0x8F53, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F53], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95ED)); /* mov ax, word ds:[0x95ED] */
    mem_write16(cpu, cpu->ds, 0x8EA1, (uint16_t)(cpu->ax)); /* mov word ds:[0x8EA1], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95EB)); /* mov ax, word ds:[0x95EB] */
    mem_write16(cpu, cpu->ds, 0x8E9F, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9F], ax */
    cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
    mem_write8(cpu, cpu->ds, 0x8E9E, (uint8_t)(cpu->al)); /* mov byte ds:[0x8E9E], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3D11)); /* mov ax, word ds:[0x3D11] */
    mem_write16(cpu, cpu->ds, 0x8E9C, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5919)); /* mov ax, word ds:[0x5919] */
    mem_write16(cpu, cpu->ds, 0x8E9A, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9A], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5917)); /* mov ax, word ds:[0x5917] */
    mem_write16(cpu, cpu->ds, 0x8E98, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E98], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C029_00013F;   /* ja 0x013F */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C029_00013F:;
    cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F57)); /* mov ax, word ds:[0x8F57] */
    mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C54], ax */
    cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F55)); /* mov ax, word ds:[0x8F55] */
    mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C56], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F53)); /* mov ax, word ds:[0x8F53] */
    mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F3], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8EA1)); /* mov ax, word ds:[0x8EA1] */
    mem_write16(cpu, cpu->ds, 0x95ED, (uint16_t)(cpu->ax)); /* mov word ds:[0x95ED], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9F)); /* mov ax, word ds:[0x8E9F] */
    mem_write16(cpu, cpu->ds, 0x95EB, (uint16_t)(cpu->ax)); /* mov word ds:[0x95EB], ax */
    cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x8E9E)); /* mov al, byte ds:[0x8E9E] */
    mem_write8(cpu, cpu->ds, 0x3C68, (uint8_t)(cpu->al)); /* mov byte ds:[0x3C68], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9C)); /* mov ax, word ds:[0x8E9C] */
    mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D11], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9A)); /* mov ax, word ds:[0x8E9A] */
    mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(cpu->ax)); /* mov word ds:[0x5919], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E98)); /* mov ax, word ds:[0x8E98] */
    mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(cpu->ax)); /* mov word ds:[0x5917], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C029_0001C3;   /* ja 0x01C3 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C029_0001C3:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3D15, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D15], ax */
    mem_write16(cpu, cpu->ds, 0x3D13, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D13], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_0C029(CPU *cpu) { scroll_bottom_icon_bar(cpu); }

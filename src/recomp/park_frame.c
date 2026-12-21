/*
 * park_frame.c - cleaned body of park_frame (fn_1C2A6, linear 0x1C2A6).
 *
 * Far, entry 1B5D:0CD6. Argument ss:[bp+0x6]: the view scroll x (DI).
 * SI and DI are saved. Called once per frame from the park view loop.
 *
 *   - if ds:[0x591F] is set, centre the view on the current object
 *     ds:[0x591B] (index into the 16-byte object table ds:0x95FD, count
 *     ds:[0x3C54]): compute its centre (ds:[0x7BBA], ds:[0x7BBC]); if the
 *     centre is outside the visible window [DI, DI + SCREEN_W], scroll to
 *     the object's left edge, or to centre - 0xF when that still leaves
 *     the centre right of the window; fn_079CB, fn_0761E; clear the flag;
 *   - fn_0BB29 finds the object under the pointer; its id (+8) and index
 *     are kept, or 0 / no object;
 *   - when the hovered id changes, ds:[0x5911] = the object has a
 *     callback (+0xA/+0xC);
 *   - mouse button ds:[0x9AAF]: press starts a drag on the hovered object
 *     (fn_0BBB0, fn_0BF31(.., 2), event 1); release ends it (event 2,
 *     fn_0BEB6 then fn_0BF31(.., 1));
 *   - click event ds:[0x9ABB]: object ds:[0x9ABD]; object 0xF shows the
 *     ordinal message (month ds:[0xCCFE] % 12 + 0x75, number ds:[0x6FCB]
 *     + 1) with the suffix "st"/"nd"/"rd"/"th";
 *   - callback ds:[0x97EB](id, event); if it returns 0, fn_071EF;
 *   - key ds:[0x9AB3]: 0xF (Tab) selects the next selectable object in
 *     view and sets ds:[0x591F]; 0x35 calls ds:[0x97F3]; Escape (1) opens
 *     escape_menu when ds:[0x429E] == 0 and byte ds:[0x3DF2] == 0.
 *
 * The port's settings_seen_park, settings_over_hamburger and
 * settings_menu_requested / settings_menu_taken hooks are kept.
 * Widescreen: the visible right edge is scroll + SCREEN_W (3 sites).
 *
 * The name park_frame was given earlier (ledger).
 *
 * src/recomp/fn_1C2A6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"

#define ARG_SCROLL       0x6
#define LOCAL_TEXT       (-0x42)  /* formatted message */
#define LOCAL_SUFFIX_OFF (-0x10)  /* far pointer to the ordinal suffix */
#define LOCAL_SUFFIX_SEG (-0xE)
#define LOCAL_CENTRE_X   (-0xC)   /* Tab scan: candidate centre x */
#define LOCAL_CB_RESULT  (-0xA)
#define LOCAL_CURSOR     (-0x8)   /* cursor shape: 1 when nothing hovered */
#define LOCAL_EVENT      (-0x6)   /* 1 press, 2 release, 3 click */
#define LOCAL_INDEX      (-0x4)
#define LOCAL_ID         (-0x2)

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void park_frame(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("park_frame");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x42)); /* sub sp, 0x42 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1C2A6_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1C2A6_000016:;
//     { extern void settings_seen_park(void); settings_seen_park(); }
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x591F), 0x0); /* cmp word ds:[0x591F], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_000025;  /* jne 0x0025 */
//     goto L_fn_1C2A6_0000CF;                  /* jmp 0x00CF */
// L_fn_1C2A6_000025:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
//     if (cc_l(cpu)) goto L_fn_1C2A6_000034;   /* jl 0x0034 */
//     mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
// L_fn_1C2A6_000034:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
//     mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov si, word ds:[0x5913] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* add ax, word es:[bx+0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5915)); /* mov es, word ds:[0x5915] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* add ax, word es:[bx+0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di); /* cmp word ds:[0x7BBA], di */
//     if (cc_l(cpu)) goto L_fn_1C2A6_000083;   /* jl 0x0083 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA)); /* cmp ax, word ds:[0x7BBA] */
//     if (cc_ge(cpu)) goto L_fn_1C2A6_0000B0;  /* jge 0x00B0 */
// L_fn_1C2A6_000083:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA)); /* cmp ax, word ds:[0x7BBA] */
//     if (cc_ge(cpu)) goto L_fn_1C2A6_0000B0;  /* jge 0x00B0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF1)); /* add ax, 0xFFF1 */
//     if (cc_ge(cpu)) goto L_fn_1C2A6_0000A4;  /* jge 0x00A4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_1C2A6_0000AA;                  /* jmp 0x00AA */
// L_fn_1C2A6_0000A4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF1)); /* add ax, 0xFFF1 */
// L_fn_1C2A6_0000AA:;
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->di)); /* mov word ds:[0x3C58], di */
// L_fn_1C2A6_0000B0:;
//     mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di))); /* sub word ds:[0x7BBA], di */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_079CB(cpu);                           /* call 0693:109B */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0761E(cpu);                           /* call 0693:0CEE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x591F, (uint16_t)(0x0)); /* mov word ds:[0x591F], 0x0 */
// L_fn_1C2A6_0000CF:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB29(cpu);                           /* call 0B29:0899 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1C2A6_00010C;   /* je 0x010C */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
//     mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(cpu->ax)); /* mov word ds:[0x591B], ax */
//     goto L_fn_1C2A6_000111;                  /* jmp 0x0111 */
// L_fn_1C2A6_00010C:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
// L_fn_1C2A6_000111:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000148;   /* je 0x0148 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591D)); /* mov ax, word ds:[0x591D] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000141;   /* je 0x0141 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ds, 0x591D, (uint16_t)(cpu->ax)); /* mov word ds:[0x591D], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0xC] */
//     if (cc_e(cpu)) goto L_fn_1C2A6_00013B;   /* je 0x013B */
//     mem_write16(cpu, cpu->ds, 0x5911, (uint16_t)(0x1)); /* mov word ds:[0x5911], 0x1 */
//     goto L_fn_1C2A6_000141;                  /* jmp 0x0141 */
// L_fn_1C2A6_00013B:;
//     mem_write16(cpu, cpu->ds, 0x5911, (uint16_t)(0x0)); /* mov word ds:[0x5911], 0x0 */
// L_fn_1C2A6_000141:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     goto L_fn_1C2A6_00015F;                  /* jmp 0x015F */
// L_fn_1C2A6_000148:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x591D, (uint16_t)(0xFFFF)); /* mov word ds:[0x591D], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(0x0)); /* mov word ds:[0x5915], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(0x0)); /* mov word ds:[0x5913], 0x0 */
// L_fn_1C2A6_00015F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0); /* cmp word ds:[0x9AAF], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0001BF;   /* je 0x01BF */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5917), 0x0); /* cmp word ds:[0x5917], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000170;   /* je 0x0170 */
//     goto L_fn_1C2A6_000208;                  /* jmp 0x0208 */
// L_fn_1C2A6_000170:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0001AA;   /* je 0x01AA */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(cpu->ax)); /* mov word ds:[0x5919], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBB0(cpu);                           /* call 0B29:0920 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0001B0;   /* je 0x01B0 */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1C2A6_0001B0;                  /* jmp 0x01B0 */
//     goto L_fn_1C2A6_0001B0;                  /* jmp 0x01B0 */
// L_fn_1C2A6_0001AA:;
//     mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(0x0)); /* mov word ds:[0x5919], 0x0 */
// L_fn_1C2A6_0001B0:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x1)); /* mov word ds:[0x5917], 0x1 */
//     goto L_fn_1C2A6_000208;                  /* jmp 0x0208 */
//     goto L_fn_1C2A6_000208;                  /* jmp 0x0208 */
// L_fn_1C2A6_0001BF:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5917), 0x0); /* cmp word ds:[0x5917], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000208;   /* je 0x0208 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x2)); /* mov word ss:[bp+-0x6], 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBB0(cpu);                           /* call 0B29:0920 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0001FC;   /* je 0x01FC */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BEB6(cpu);                           /* call 0B29:0C26 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0001FC;   /* je 0x01FC */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1C2A6_0001FC:;
//     mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x0)); /* mov word ds:[0x5917], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5919)); /* mov ax, word ds:[0x5919] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_1C2A6_000208:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07793(cpu);                           /* call 0693:0E63 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x0); /* cmp word ds:[0x9ABB], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_000217;  /* jne 0x0217 */
//     goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
// L_fn_1C2A6_000217:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x3)); /* mov word ss:[bp+-0x6], 0x3 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABD), 0xFFFF); /* cmp word ds:[0x9ABD], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_000226;  /* jne 0x0226 */
//     goto L_fn_1C2A6_00031D;                  /* jmp 0x031D */
// L_fn_1C2A6_000226:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9ABD)); /* mov bx, word ds:[0x9ABD] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(0xFFFF)); /* mov word ds:[0x9ABD], 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBB0(cpu);                           /* call 0B29:0920 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000258;   /* je 0x0258 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1C2A6_000258:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xF); /* cmp word ss:[bp+-0x2], 0xF */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000261;   /* je 0x0261 */
//     goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
// L_fn_1C2A6_000261:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FCB)); /* mov ax, word ds:[0x6FCB] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x026D; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x75)); /* add dx, 0x75 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5A16);            /* mov ax, 0x5A16 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0xA); /* cmp word ds:[0x6FCB], 0xA */
//     if (cc_l(cpu)) goto L_fn_1C2A6_0002A7;   /* jl 0x02A7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0x13); /* cmp word ds:[0x6FCB], 0x13 */
//     if (cc_g(cpu)) goto L_fn_1C2A6_0002A7;   /* jg 0x02A7 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A30)); /* mov word ss:[bp+-0x10], 0x5A30 */
//     goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
// L_fn_1C2A6_0002A7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FCB)); /* mov ax, word ds:[0x6FCB] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02AF; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0002C2;   /* je 0x02C2 */
//     flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0002CC;   /* je 0x02CC */
//     flags_cmp16(cpu, cpu->dx, 0x3);          /* cmp dx, 0x3 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0002D6;   /* je 0x02D6 */
//     goto L_fn_1C2A6_0002E0;                  /* jmp 0x02E0 */
// L_fn_1C2A6_0002C2:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A33)); /* mov word ss:[bp+-0x10], 0x5A33 */
//     goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
// L_fn_1C2A6_0002CC:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x59AD)); /* mov word ss:[bp+-0x10], 0x59AD */
//     goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
// L_fn_1C2A6_0002D6:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A36)); /* mov word ss:[bp+-0x10], 0x5A36 */
//     goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
// L_fn_1C2A6_0002E0:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A30)); /* mov word ss:[bp+-0x10], 0x5A30 */
// L_fn_1C2A6_0002E8:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
//     goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
// L_fn_1C2A6_00031D:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
// L_fn_1C2A6_000322:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97EB)); /* mov ax, word ds:[0x97EB] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x97ED); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x97ED] */
//     if (cc_e(cpu)) goto L_fn_1C2A6_00033D;   /* je 0x033D */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     { uint16_t _o=0x97EB; uint16_t _s=cpu->ds; push16(cpu,SEG_1B5D); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97EB] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     goto L_fn_1C2A6_000342;                  /* jmp 0x0342 */
// L_fn_1C2A6_00033D:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
// L_fn_1C2A6_000342:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_000357;  /* jne 0x0357 */
//     { extern int settings_over_hamburger(void);
//       if (settings_over_hamburger())
//           mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); }
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1C2A6_000357:;
//     mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x0)); /* mov word ds:[0x9ABB], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0xF); /* cmp word ds:[0x9AB3], 0xF */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000367;   /* je 0x0367 */
//     goto L_fn_1C2A6_000401;                  /* jmp 0x0401 */
// L_fn_1C2A6_000367:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
//     if (cc_l(cpu)) goto L_fn_1C2A6_000379;   /* jl 0x0379 */
//     mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
// L_fn_1C2A6_000379:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
//     mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
// L_fn_1C2A6_00038A:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x591B), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x591B] */
//     mem_write16(cpu, cpu->ds, 0xB8D3, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xB8D3), 0x10))); /* add word ds:[0xB8D3], 0x10 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
//     if (cc_l(cpu)) goto L_fn_1C2A6_0003AC;   /* jl 0x03AC */
//     mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xB8D5, (uint16_t)(cpu->ds)); /* mov word ds:[0xB8D5], ds */
//     mem_write16(cpu, cpu->ds, 0xB8D3, (uint16_t)(0x95FD)); /* mov word ds:[0xB8D3], 0x95FD */
// L_fn_1C2A6_0003AC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xB8D3); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xB8D3 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xB8D3] */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8D3)); /* mov si, word ds:[0xB8D3] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* add ax, word es:[bx+0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8D5)); /* mov es, word ds:[0xB8D5] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1C2A6_0003DF;   /* je 0x03DF */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), cpu->di); /* cmp word ss:[bp+-0xC], di */
//     if (cc_l(cpu)) goto L_fn_1C2A6_0003DF;   /* jl 0x03DF */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* cmp ax, word ss:[bp+-0xC] */
//     if (cc_ge(cpu)) goto L_fn_1C2A6_0003E7;  /* jge 0x03E7 */
// L_fn_1C2A6_0003DF:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1C2A6_00038A;  /* jne 0x038A */
// L_fn_1C2A6_0003E7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
//     if (cc_e(cpu)) goto L_fn_1C2A6_00044C;   /* je 0x044C */
//     mem_write16(cpu, cpu->ds, 0x591F, (uint16_t)(0x1)); /* mov word ds:[0x591F], 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1C2A6_000401:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x35); /* cmp word ds:[0x9AB3], 0x35 */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_000430;  /* jne 0x0430 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A43(cpu);                           /* call 0693:1113 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1C2A6_000430;   /* je 0x0430 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F3)); /* mov ax, word ds:[0x97F3] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x97F5); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x97F5] */
//     if (cc_e(cpu)) goto L_fn_1C2A6_00044C;   /* je 0x044C */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     { uint16_t _o=0x97F3; uint16_t _s=cpu->ds; push16(cpu,SEG_1B5D); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97F3] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1C2A6_000430:;
//     /* The corner hamburger asks for this same menu. Only swallow the
//      * request when the gates below would let Escape through. */
//     { extern int settings_menu_requested(void);
//       extern void settings_menu_taken(void);
//       if (settings_menu_requested()
//           && mem_read16(cpu, cpu->ds, 0x429E) == 0
//           && mem_read8(cpu, cpu->ds, 0x3DF2) == 0) {
//           settings_menu_taken();
//           mem_write16(cpu, cpu->ds, DG_SCAN, (uint16_t)(0x1));
//       } }
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x1); /* cmp word ds:[0x9AB3], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_00044C;  /* jne 0x044C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0); /* cmp word ds:[0x429E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_00044C;  /* jne 0x044C */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1C2A6_00044C;  /* jne 0x044C */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     escape_menu(cpu);                       /* call 0C6A:0B5E */
// L_fn_1C2A6_00044C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void park_frame(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("park_frame");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x42)); /* sub sp, 0x42 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(bp16(cpu, 0x6)); /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_1B5D);
    { extern void settings_seen_park(void); settings_seen_park(); }
    set_bp16(cpu, -0x6, (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x591F), 0x0); /* cmp word ds:[0x591F], 0x0 */
    if (cc_ne(cpu)) {
        /* a request to centre the view on the current object */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
        if (!cc_l(cpu))
    mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
    mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov si, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* add ax, word es:[bx+0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5915)); /* mov es, word ds:[0x5915] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* add ax, word es:[bx+0x6] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di); /* cmp word ds:[0x7BBA], di */
        {
        int outside = cc_l(cpu);
        if (!outside) {
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA)); /* cmp ax, word ds:[0x7BBA] */
            outside = !cc_ge(cpu);
        }
        if (outside) {
            /* centre x is outside the visible window: scroll to it */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA)); /* cmp ax, word ds:[0x7BBA] */
            if (!cc_ge(cpu)) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF1)); /* add ax, 0xFFF1 */
                if (cc_ge(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF1)); /* add ax, 0xFFF1 */
                } else {
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                }
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->di)); /* mov word ds:[0x3C58], di */
            }
        }
        }
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di))); /* sub word ds:[0x7BBA], di */
    far_call(cpu, SEG_1B5D, fn_079CB); /* call 0693:109B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
    far_call(cpu, SEG_1B5D, fn_0761E); /* call 0693:0CEE */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x591F, (uint16_t)(0x0)); /* mov word ds:[0x591F], 0x0 */
    }

    /* object under the pointer */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0BB29); /* call 0B29:0899 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    set_bp16(cpu, -0x4, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, bp16(cpu, -0x4), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
    if (cc_e(cpu)) {
    set_bp16(cpu, -0x2, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    } else {
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
    mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    set_bp16(cpu, -0x2, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(cpu->ax)); /* mov word ds:[0x591B], ax */
    }
    flags_cmp16(cpu, bp16(cpu, -0x2), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) {
        set_bp16(cpu, -0x8, (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
        mem_write16(cpu, cpu->ds, 0x591D, (uint16_t)(0xFFFF)); /* mov word ds:[0x591D], 0xFFFF */
        mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(0x0)); /* mov word ds:[0x5915], 0x0 */
        mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(0x0)); /* mov word ds:[0x5913], 0x0 */
    } else {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591D)); /* mov ax, word ds:[0x591D] */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, -0x2)); /* cmp ax, word ss:[bp+-0x2] */
        if (!cc_e(cpu)) {
    cpu->ax = (uint16_t)(bp16(cpu, -0x2)); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, 0x591D, (uint16_t)(cpu->ax)); /* mov word ds:[0x591D], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0xC] */
            if (cc_e(cpu))
        mem_write16(cpu, cpu->ds, 0x5911, (uint16_t)(0x0)); /* mov word ds:[0x5911], 0x0 */
            else
    mem_write16(cpu, cpu->ds, 0x5911, (uint16_t)(0x1)); /* mov word ds:[0x5911], 0x1 */
        }
    set_bp16(cpu, -0x8, (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    }

    /* mouse button */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0); /* cmp word ds:[0x9AAF], 0x0 */
    if (!cc_e(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5917), 0x0); /* cmp word ds:[0x5917], 0x0 */
        if (cc_e(cpu)) {
            /* button just pressed */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
            if (cc_e(cpu)) {
    mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(0x0)); /* mov word ds:[0x5919], 0x0 */
            } else {
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(cpu->ax)); /* mov word ds:[0x5919], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0BBB0); /* call 0B29:0920 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
                if (!cc_e(cpu)) {
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
        far_call(cpu, SEG_1B5D, fn_0BF31); /* call 0B29:0CA1 */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
                }
            }
    set_bp16(cpu, -0x6, (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
    mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x1)); /* mov word ds:[0x5917], 0x1 */
        }
    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5917), 0x0); /* cmp word ds:[0x5917], 0x0 */
        if (!cc_e(cpu)) {
            /* button released */
            set_bp16(cpu, -0x6, (uint16_t)(0x2)); /* mov word ss:[bp+-0x6], 0x2 */
            push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
            far_call(cpu, SEG_1B5D, fn_0BBB0); /* call 0B29:0920 */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
            if (!cc_e(cpu)) {
                push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
                far_call(cpu, SEG_1B5D, fn_0BEB6); /* call 0B29:0C26 */
                pop_args(cpu, 0x2); /* add sp, 0x2 */
                { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (!cc_e(cpu)) {
                    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
                    far_call(cpu, SEG_1B5D, fn_0BF31); /* call 0B29:0CA1 */
                    pop_args(cpu, 0x4); /* add sp, 0x4 */
                }
            }
            mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x0)); /* mov word ds:[0x5917], 0x0 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5919)); /* mov ax, word ds:[0x5919] */
            set_bp16(cpu, -0x2, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
        }
    }

    /* keyboard / click event */
    far_call(cpu, SEG_1B5D, fn_07793); /* call 0693:0E63 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x0); /* cmp word ds:[0x9ABB], 0x0 */
    if (cc_ne(cpu)) {
    set_bp16(cpu, -0x6, (uint16_t)(0x3)); /* mov word ss:[bp+-0x6], 0x3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABD), 0xFFFF); /* cmp word ds:[0x9ABD], 0xFFFF */
        if (cc_ne(cpu)) {
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9ABD)); /* mov bx, word ds:[0x9ABD] */
            cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
            { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
            set_bp16(cpu, -0x2, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
            mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(0xFFFF)); /* mov word ds:[0x9ABD], 0xFFFF */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1B5D, fn_0BBB0); /* call 0B29:0920 */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
            if (!cc_e(cpu)) {
                cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, bp16(cpu, -0x2)); /* push word ss:[bp+-0x2] */
                far_call(cpu, SEG_1B5D, fn_0BF31); /* call 0B29:0CA1 */
                pop_args(cpu, 0x4); /* add sp, 0x4 */
            }
            flags_cmp16(cpu, bp16(cpu, -0x2), 0xF); /* cmp word ss:[bp+-0x2], 0xF */
            if (cc_e(cpu)) {
                /* object 0xF: ordinal suffix message */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FCB)); /* mov ax, word ds:[0x6FCB] */
                { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
                cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x026D; recomp_div0("idiv16"); } } /* idiv bx */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x75)); /* add dx, 0x75 */
                push16(cpu, cpu->dx);                    /* push dx */
                far_call(cpu, SEG_1B5D, fn_195ED); /* call 195E:000D */
                pop_args(cpu, 0x2); /* add sp, 0x2 */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(0x5A16);            /* mov ax, 0x5A16 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1B5D, fn_05BE8); /* call 0000:5BE8 */
                pop_args(cpu, 0xE); /* add sp, 0xE */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0xA); /* cmp word ds:[0x6FCB], 0xA */
                {
                int teen = !cc_l(cpu);
                if (teen) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0x13); /* cmp word ds:[0x6FCB], 0x13 */
                    teen = !cc_g(cpu);
                }
                if (!teen) {
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FCB)); /* mov ax, word ds:[0x6FCB] */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
                    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02AF; recomp_div0("idiv16"); } } /* idiv bx */
                    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
                    if (cc_e(cpu)) {
                        set_bp16(cpu, -0xE, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
                        set_bp16(cpu, -0x10, (uint16_t)(0x5A33)); /* mov word ss:[bp+-0x10], 0x5A33 */
                    } else {
                        flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
                        if (cc_e(cpu)) {
                            set_bp16(cpu, -0xE, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
                            set_bp16(cpu, -0x10, (uint16_t)(0x59AD)); /* mov word ss:[bp+-0x10], 0x59AD */
                        } else {
                            flags_cmp16(cpu, cpu->dx, 0x3);          /* cmp dx, 0x3 */
                            if (cc_e(cpu)) {
                                set_bp16(cpu, -0xE, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
                                set_bp16(cpu, -0x10, (uint16_t)(0x5A36)); /* mov word ss:[bp+-0x10], 0x5A36 */
                            } else {
                                set_bp16(cpu, -0xE, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
                                set_bp16(cpu, -0x10, (uint16_t)(0x5A30)); /* mov word ss:[bp+-0x10], 0x5A30 */
                            }
                        }
                    }
                } else {
                    set_bp16(cpu, -0xE, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
                    set_bp16(cpu, -0x10, (uint16_t)(0x5A30)); /* mov word ss:[bp+-0x10], 0x5A30 */
                }
                }
                push16(cpu, bp16(cpu, -0xE)); /* push word ss:[bp+-0xE] */
                push16(cpu, bp16(cpu, -0x10)); /* push word ss:[bp+-0x10] */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1B5D, fn_05DCD); /* call 0000:5DCD */
                pop_args(cpu, 0x8); /* add sp, 0x8 */
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1B5D, fn_13336); /* call 10AE:2856 */
                pop_args(cpu, 0xA); /* add sp, 0xA */
                set_bp16(cpu, -0x6, (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
                set_bp16(cpu, -0x2, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
            }
        } else {
            set_bp16(cpu, -0x2, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
        }
    }

    /* click callback ds:[0x97EB] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97EB)); /* mov ax, word ds:[0x97EB] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x97ED); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x97ED] */
    if (cc_e(cpu)) {
    set_bp16(cpu, -0xA, (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
    } else {
    push16(cpu, bp16(cpu, -0x6)); /* push word ss:[bp+-0x6] */
    push16(cpu, bp16(cpu, -0x2)); /* push word ss:[bp+-0x2] */
    { uint16_t _o=0x97EB; uint16_t _s=cpu->ds; push16(cpu,SEG_1B5D); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97EB] */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    set_bp16(cpu, -0xA, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    }
    flags_cmp16(cpu, bp16(cpu, -0xA), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (!cc_ne(cpu)) {
    { extern int settings_over_hamburger(void);
      if (settings_over_hamburger())
          set_bp16(cpu, -0x8, (uint16_t)(0x0)); }
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(bp8(cpu, -0x8)); /* mov al, byte ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_071EF); /* call 0693:08BF */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    }
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x0)); /* mov word ds:[0x9ABB], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0xF); /* cmp word ds:[0x9AB3], 0xF */
    if (cc_e(cpu)) {
        /* Tab: next selectable object in view */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    set_bp16(cpu, -0x4, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
        if (!cc_l(cpu))
    mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
    mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
        for (;;) {
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x591B), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x591B] */
    mem_write16(cpu, cpu->ds, 0xB8D3, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xB8D3), 0x10))); /* add word ds:[0xB8D3], 0x10 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
        if (!cc_l(cpu)) {
        mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
        mem_write16(cpu, cpu->ds, 0xB8D5, (uint16_t)(cpu->ds)); /* mov word ds:[0xB8D5], ds */
        mem_write16(cpu, cpu->ds, 0xB8D3, (uint16_t)(0x95FD)); /* mov word ds:[0xB8D3], 0x95FD */
        }
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xB8D3); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xB8D3 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xB8D3] */
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8D3)); /* mov si, word ds:[0xB8D3] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* add ax, word es:[bx+0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    set_bp16(cpu, -0xC, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8D5)); /* mov es, word ds:[0xB8D5] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
            {
            int skip = cc_e(cpu);
            if (!skip) {
    flags_cmp16(cpu, bp16(cpu, -0xC), cpu->di); /* cmp word ss:[bp+-0xC], di */
                skip = cc_l(cpu);
                if (!skip) {
                    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
                    flags_cmp16(cpu, cpu->ax, bp16(cpu, -0xC)); /* cmp ax, word ss:[bp+-0xC] */
                    if (cc_ge(cpu))
                        break;
                }
            }
            }
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, -0x4)); /* cmp ax, word ss:[bp+-0x4] */
            RECOMP_TICK(cpu);
            if (cc_ne(cpu))
                continue;
            break;
        }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, -0x4)); /* cmp ax, word ss:[bp+-0x4] */
        if (!cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, 0x591F, (uint16_t)(0x1)); /* mov word ds:[0x591F], 0x1 */
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
    } else {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x35); /* cmp word ds:[0x9AB3], 0x35 */
        int escape_key = cc_ne(cpu);
        if (!escape_key) {
    far_call(cpu, SEG_1B5D, fn_07A43); /* call 0693:1113 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            escape_key = cc_e(cpu);
        }
        if (!escape_key) {
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F3)); /* mov ax, word ds:[0x97F3] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x97F5); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x97F5] */
            if (!cc_e(cpu)) {
            push16(cpu, bp16(cpu, -0x2)); /* push word ss:[bp+-0x2] */
            { uint16_t _o=0x97F3; uint16_t _s=cpu->ds; push16(cpu,SEG_1B5D); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97F3] */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
                return;
            }
        } else {
    /* The corner hamburger asks for this same menu. Only swallow the
     * request when the gates below would let Escape through. */
    { extern int settings_menu_requested(void);
      extern void settings_menu_taken(void);
      if (settings_menu_requested()
          && mem_read16(cpu, cpu->ds, 0x429E) == 0
          && mem_read8(cpu, cpu->ds, 0x3DF2) == 0) {
          settings_menu_taken();
          mem_write16(cpu, cpu->ds, DG_SCAN, (uint16_t)(0x1));
      } }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x1); /* cmp word ds:[0x9AB3], 0x1 */
        if (!cc_ne(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0); /* cmp word ds:[0x429E], 0x0 */
            if (!cc_ne(cpu)) {
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
                cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (!cc_ne(cpu))
                    far_call(cpu, SEG_1B5D, escape_menu); /* call 0C6A:0B5E */
            }
        }
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

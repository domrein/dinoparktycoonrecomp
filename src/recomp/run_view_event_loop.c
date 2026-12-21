/*
 * run_view_event_loop.c - cleaned body of fn_0B73A (linear 0x0B73A).
 *
 * Far, entry 0B29:04AA. Arguments: mode ss:[bp+6] (SI; 0 park view, and the
 * other view modes the start_*_view routines pass), level ss:[bp+8] (index
 * into the word table at ds:0xA204). SI is saved.
 *
 * The event loop every view screen runs (38 callers, e.g. start_park_view,
 * start_period_view, start_view3, enter_theories_screen):
 *   save state ds:[0x3C5C] to ds:[0x97F7], ds:[0x3C5A], ds:[0x3C5E]
 *   ds:[0x3C50] = table[level]; ds:[0x97DD] = ds:[0x3C58] = 0
 *   fn_0B2D4(mode); fn_10032(0, 0, SCREEN_BOTTOM, SCREEN_RIGHT)
 *   if byte ds:[mode + 0x3C8B] != ds:[0x3C89]: fn_087F5(0, 1000)
 *   fn_0F5C8(); state = 0xFFFF; fn_0B666(); fn_07A6D(); ds:[0x3C64] = 0x33
 *   [ds:0x97E7](DG_SCROLL, 0); draw and present page 3; fn_1A39A();
 *   fn_19962(3, 1); [ds:0x97E3](back page); maybe fn_0B40A; present;
 *   fn_06939(); fn_0F6A4(); last tick = timer; DG_SCAN = 0
 *   while state == 0xFFFF:
 *     draw through [ds:0x97E3](back page), maybe fn_0B40A
 *     wait until ds:[0x3C69] timer ticks have passed
 *     fn_19D34(3): if nonzero fn_1A39A(); fn_0C029(); fn_0B5A0()
 *     [ds:0x97E7](DG_SCROLL, 0); present page 3; DG_SCROLL = ds:[0x3C58]
 *     fn_0B4E7()
 *     if fn_0C5D0() == 0: count frames; every ds:[0x3C4C] frames fn_2DC93();
 *       if ds:[0xBFDD] and fn_2CA18() == 0: end_quarter (fn_2D817)
 *     fn_08BDF()
 *   fn_06A12(); while fn_07BA2() != 0;
 *   if DG_SCAN == 1 and mode == 0: state = 0x63 (quit)
 *   ds:[0x3C62] = 0
 *
 * Widescreen: the full-screen rectangle passed to fn_10032 uses the literal
 * right edge 0x13F and bottom edge 0xC7 (SCREEN_RIGHT / SCREEN_BOTTOM).
 *
 * The lifted code has an unreachable duplicate "jmp 0x015D" after the
 * fn_0B40A call in the loop; it is not represented.
 *
 * The name run_view_event_loop is inferred from behavior. fn_0B73A is a
 * one-line shim.
 *
 * src/recomp/fn_0B73A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"

#define ARG_MODE        0x6
#define ARG_LEVEL       0x8
#define LOCAL_PAGE      (-0x1)  /* byte: back page, 1 - (byte ds:[0x4292] != 0) */
#define STATE           0x3C5C  /* game state; 0xFFFF while in this loop */
#define STATE_STAY      0xFFFF
#define STATE_QUIT      0x63
#define SAVED_STATE     0x97F7
#define PREV_STATE      0x3C5A
#define STATE_COPY      0x3C5E
#define LEVEL_TABLE     0xA204  /* word table; the lift writes ds:[bx-0x5DFC] */
#define VIEW_PARAM      0x3C50
#define SCROLL_STEP     0x97DD
#define SCROLL_TARGET   0x3C58
#define PAGE_SELECT     0x4292  /* byte */
#define MODE_MUSIC      0x3C8B  /* byte table indexed by mode */
#define CUR_MUSIC       0x3C89
#define VIEW_FLAGS      0x3C64
#define REDRAW_FLAG     0x3C62
#define CB_DRAW         0x97E3  /* far pointer: view draw callback */
#define CB_SCROLL       0x97E7  /* far pointer: scroll callback */
#define TIMER_LO        0x258   /* BIOS timer tick dword */
#define TIMER_HI        0x25A
#define LAST_TICK_LO    0x8E90
#define LAST_TICK_HI    0x8E92
#define FRAME_TICKS     0x3C69  /* ticks per frame */
#define DAY_FRAMES      0x3C4E
#define DAY_LENGTH      0x3C4C
#define QUARTER_PENDING 0xBFDD

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B73A(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B73A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B73A_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B73A_000015:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
//     mem_write16(cpu, cpu->ds, 0x97F7, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F7], ax */
//     mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5A], ax */
//     mem_write16(cpu, cpu->ds, 0x3C5E, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5E], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC))); /* mov ax, word ds:[bx+-0x5DFC] */
//     mem_write16(cpu, cpu->ds, 0x3C50, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C50], ax */
//     mem_write16(cpu, cpu->ds, 0x97DD, (uint16_t)(0x0)); /* mov word ds:[0x97DD], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(0x0)); /* mov word ds:[0x3C58], 0x0 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B2D4(cpu);                           /* call 0xFB9A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3C8B))); /* mov al, byte ds:[si+0x3C8B] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C89)); /* cmp ax, word ds:[0x3C89] */
//     if (cc_e(cpu)) goto L_fn_0B73A_00007D;   /* je 0x007D */
//     cpu->ax = (uint16_t)(0x3E8);             /* mov ax, 0x3E8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_087F5(cpu);                           /* call 0862:01D5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0B73A_00007D:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C5C], 0xFFFF */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B666(cpu);                           /* call 0xFF2C */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A6D(cpu);                           /* call 0693:113D */
//     mem_write16(cpu, cpu->ds, 0x3C64, (uint16_t)(0x33)); /* mov word ds:[0x3C64], 0x33 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
//     { uint16_t _o=0x97E7; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E7] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C2EF(cpu);                           /* call 0x0BB5 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C1F6(cpu);                           /* call 0x0ABC */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1005A(cpu);                           /* call 0F0B:0FAA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C1F6(cpu);                           /* call 0x0ABC */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A39A(cpu);                           /* call 1984:0B5A */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19962(cpu);                           /* call 1984:0122 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0x97E3; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C62), 0x0); /* cmp word ds:[0x3C62], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B73A_0000EF;   /* je 0x00EF */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B40A(cpu);                           /* call 0xFCD0 */
// L_fn_0B73A_0000EF:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C029(cpu);                           /* call 0x08EF */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1005A(cpu);                           /* call 0F0B:0FAA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F6A4(cpu);                           /* call 0F0B:05F4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     mem_write16(cpu, cpu->ds, 0x8E92, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E92], ax */
//     mem_write16(cpu, cpu->ds, 0x8E90, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E90], dx */
//     mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
// L_fn_0B73A_00011D:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C1F6(cpu);                           /* call 0x0ABC */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0x97E3; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C62), 0x0); /* cmp word ds:[0x3C62], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B73A_00015D;   /* je 0x015D */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B40A(cpu);                           /* call 0xFCD0 */
//     goto L_fn_0B73A_00015D;                  /* jmp 0x015D */
//     goto L_fn_0B73A_00015D;                  /* jmp 0x015D */
// L_fn_0B73A_000158:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
// L_fn_0B73A_00015D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C69)); /* mov ax, word ds:[0x3C69] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov bx, word ds:[0x25A] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov cx, word ds:[0x258] */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x8E90))); /* sub cx, word ds:[0x8E90] */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x8E92), 16)); /* sbb bx, word ds:[0x8E92] */
//     flags_cmp16(cpu, cpu->dx, cpu->bx);      /* cmp dx, bx */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_0B73A_000158;   /* jg 0x0158 */
//     if (cc_ne(cpu)) goto L_fn_0B73A_00017B;  /* jne 0x017B */
//     flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_0B73A_000158;   /* ja 0x0158 */
// L_fn_0B73A_00017B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x25A)); /* mov ax, word ds:[0x25A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x258)); /* mov dx, word ds:[0x258] */
//     mem_write16(cpu, cpu->ds, 0x8E92, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E92], ax */
//     mem_write16(cpu, cpu->ds, 0x8E90, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E90], dx */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19D34(cpu);                           /* call 1984:04F4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0B73A_0001A2;   /* je 0x01A2 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A39A(cpu);                           /* call 1984:0B5A */
// L_fn_0B73A_0001A2:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C029(cpu);                           /* call 0x08EF */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B5A0(cpu);                           /* call 0xFE66 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
//     { uint16_t _o=0x97E7; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E7] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1005A(cpu);                           /* call 0F0B:0FAA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C58)); /* mov ax, word ds:[0x3C58] */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0B4E7(cpu);                           /* call 0xFDAD */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C5D0(cpu);                           /* call 0x0E96 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0B73A_000204;  /* jne 0x0204 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C4E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C4E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C4E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C4E)); /* mov ax, word ds:[0x3C4E] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C4C)); /* cmp ax, word ds:[0x3C4C] */
//     if (cc_l(cpu)) goto L_fn_0B73A_0001EF;   /* jl 0x01EF */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2DC93(cpu);                           /* call 28FF:4CA3 */
//     mem_write16(cpu, cpu->ds, 0x3C4E, (uint16_t)(0x0)); /* mov word ds:[0x3C4E], 0x0 */
// L_fn_0B73A_0001EF:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDD), 0x0); /* cmp word ds:[0xBFDD], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0B73A_000204;   /* je 0x0204 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2CA18(cpu);                           /* call 28FF:3A28 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0B73A_000204;  /* jne 0x0204 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2D817(cpu);                           /* call 28FF:4827 */
// L_fn_0B73A_000204:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08BDF(cpu);                           /* call 0862:05BF */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_0B73A_000213;  /* jne 0x0213 */
//     RECOMP_TICK(cpu);
//     goto L_fn_0B73A_00011D;                  /* jmp 0x011D */
// L_fn_0B73A_000213:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
// L_fn_0B73A_000218:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0B73A_000218;  /* jne 0x0218 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x1); /* cmp word ds:[0x9AB3], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0B73A_000232;  /* jne 0x0232 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_0B73A_000232;  /* jne 0x0232 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
// L_fn_0B73A_000232:;
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x0)); /* mov word ds:[0x3C62], 0x0 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void run_view_event_loop(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B73A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(bp16(cpu, ARG_MODE)); /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_0B29);

    /* remember the state that entered this view, and pick the view's
     * parameter from the word table at ds:0xA204 indexed by the level */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STATE)); /* mov ax, word ds:[0x3C5C] */
    mem_write16(cpu, cpu->ds, SAVED_STATE, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F7], ax */
    mem_write16(cpu, cpu->ds, PREV_STATE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5A], ax */
    mem_write16(cpu, cpu->ds, STATE_COPY, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5E], ax */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_LEVEL)); /* mov bx, word ss:[bp+0x8] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_TABLE))); /* mov ax, word ds:[bx+-0x5DFC] */
    mem_write16(cpu, cpu->ds, VIEW_PARAM, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C50], ax */
    mem_write16(cpu, cpu->ds, SCROLL_STEP, (uint16_t)(0x0)); /* mov word ds:[0x97DD], 0x0 */
    mem_write16(cpu, cpu->ds, SCROLL_TARGET, (uint16_t)(0x0)); /* mov word ds:[0x3C58], 0x0 */
    push16(cpu, cpu->si);                    /* push si */
    far_call(cpu, SEG_0B29, fn_0B2D4); /* push cs / call near 0xFB9A */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    /* full-screen rectangle (0, 0)-(SCREEN_RIGHT, SCREEN_BOTTOM) */
    cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_10032); /* call 0F0B:0F82 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    /* local back page = 1 - (byte ds:[0x4292] != 0) */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, PAGE_SELECT)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    set_bp8(cpu, LOCAL_PAGE, (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    /* a different music track for this mode: start it (0, 1000) */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + MODE_MUSIC))); /* mov al, byte ds:[si+0x3C8B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CUR_MUSIC)); /* cmp ax, word ds:[0x3C89] */
    if (cc_ne(cpu)) {
        cpu->ax = (uint16_t)(0x3E8);             /* mov ax, 0x3E8 */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_0B29, fn_087F5); /* call 0862:01D5 */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
    }

    /* enter the view: state 0xFFFF means "stay in this loop" */
    far_call(cpu, SEG_0B29, fn_0F5C8); /* call 0F0B:0518 */
    mem_write16(cpu, cpu->ds, STATE, (uint16_t)(STATE_STAY)); /* mov word ds:[0x3C5C], 0xFFFF */
    far_call(cpu, SEG_0B29, fn_0B666); /* push cs / call near 0xFF2C */
    far_call(cpu, SEG_0B29, fn_07A6D); /* call 0693:113D */
    mem_write16(cpu, cpu->ds, VIEW_FLAGS, (uint16_t)(0x33)); /* mov word ds:[0x3C64], 0x33 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, DG_SCROLL)); /* push word ds:[0x3DEE] */
    { uint16_t _o=CB_SCROLL; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E7] */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    /* nop */                                /* nop */
    far_call(cpu, SEG_0B29, fn_0C2EF); /* push cs / call near 0x0BB5 */
    /* nop */                                /* nop */
    far_call(cpu, SEG_0B29, fn_0C1F6); /* push cs / call near 0x0ABC */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_1005A); /* call 0F0B:0FAA */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    /* nop */                                /* nop */
    far_call(cpu, SEG_0B29, fn_0C1F6); /* push cs / call near 0x0ABC */
    far_call(cpu, SEG_0B29, fn_1A39A); /* call 1984:0B5A */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_19962); /* call 1984:0122 */
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, PAGE_SELECT)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=CB_DRAW; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REDRAW_FLAG), 0x0); /* cmp word ds:[0x3C62], 0x0 */
    if (cc_ne(cpu))
        far_call(cpu, SEG_0B29, fn_0B40A); /* push cs / call near 0xFCD0 */
    /* nop */                                /* nop */
    far_call(cpu, SEG_0B29, fn_0C029); /* push cs / call near 0x08EF */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_1005A); /* call 0F0B:0FAA */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    far_call(cpu, SEG_0B29, fn_06939); /* call 0693:0009 */
    far_call(cpu, SEG_0B29, fn_0F6A4); /* call 0F0B:05F4 */
    /* last tick = BIOS timer dword ds:[0x258] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_HI)); /* mov ax, word ds:[0x25A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_LO)); /* mov dx, word ds:[0x258] */
    mem_write16(cpu, cpu->ds, LAST_TICK_HI, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E92], ax */
    mem_write16(cpu, cpu->ds, LAST_TICK_LO, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E90], dx */
    mem_write16(cpu, cpu->ds, DG_SCAN, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */

    /* frame loop: runs until a handler sets the state away from 0xFFFF */
    for (;;) {
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, PAGE_SELECT)); /* mov al, byte ds:[0x4292] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
        cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        set_bp8(cpu, LOCAL_PAGE, (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
        far_call(cpu, SEG_0B29, fn_06C43); /* call 0693:0313 */
        /* nop */                                /* nop */
        far_call(cpu, SEG_0B29, fn_0C1F6); /* push cs / call near 0x0ABC */
        far_call(cpu, SEG_0B29, fn_06C43); /* call 0693:0313 */
        cpu->al = (uint8_t)(bp8(cpu, LOCAL_PAGE)); /* mov al, byte ss:[bp+-0x1] */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _o=CB_DRAW; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
        pop_args(cpu, 0x2); /* add sp, 0x2 */
        far_call(cpu, SEG_0B29, fn_06C43); /* call 0693:0313 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REDRAW_FLAG), 0x0); /* cmp word ds:[0x3C62], 0x0 */
        if (cc_ne(cpu))
            far_call(cpu, SEG_0B29, fn_0B40A); /* push cs / call near 0xFCD0 */
        /* (the lifted code has a second, unreachable jmp 0x015D here) */

        /* wait until at least ds:[0x3C69] ticks (signed) have passed since
         * the last tick; the 32-bit compare is signed on the high word and
         * unsigned on the low word, as the lift has it */
        for (;;) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FRAME_TICKS)); /* mov ax, word ds:[0x3C69] */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_HI)); /* mov bx, word ds:[0x25A] */
            cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_LO)); /* mov cx, word ds:[0x258] */
            cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, LAST_TICK_LO))); /* sub cx, word ds:[0x8E90] */
            cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, mem_read16(cpu, cpu->ds, LAST_TICK_HI), 16)); /* sbb bx, word ds:[0x8E92] */
            flags_cmp16(cpu, cpu->dx, cpu->bx);      /* cmp dx, bx */
            RECOMP_TICK(cpu);
            if (cc_g(cpu)) {                         /* jg 0x0158 */
                far_call(cpu, SEG_0B29, fn_06C43); /* call 0693:0313 */
                continue;
            }
            if (cc_ne(cpu)) break;                   /* jne 0x017B */
            flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
            RECOMP_TICK(cpu);
            if (!cc_a(cpu)) break;                   /* ja 0x0158 */
            far_call(cpu, SEG_0B29, fn_06C43); /* call 0693:0313 */
        }
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_HI)); /* mov ax, word ds:[0x25A] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, TIMER_LO)); /* mov dx, word ds:[0x258] */
        mem_write16(cpu, cpu->ds, LAST_TICK_HI, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E92], ax */
        mem_write16(cpu, cpu->ds, LAST_TICK_LO, (uint16_t)(cpu->dx)); /* mov word ds:[0x8E90], dx */
        far_call(cpu, SEG_0B29, fn_06C43); /* call 0693:0313 */

        /* animation step on page 3; stop the sound when it reports done */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_0B29, fn_19D34); /* call 1984:04F4 */
        pop_args(cpu, 0x2); /* add sp, 0x2 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_ne(cpu))
            far_call(cpu, SEG_0B29, fn_1A39A); /* call 1984:0B5A */
        /* nop */                                /* nop */
        far_call(cpu, SEG_0B29, fn_0C029); /* push cs / call near 0x08EF */
        far_call(cpu, SEG_0B29, fn_0B5A0); /* push cs / call near 0xFE66 */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ds, DG_SCROLL)); /* push word ds:[0x3DEE] */
        { uint16_t _o=CB_SCROLL; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E7] */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
        cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_0B29, fn_1005A); /* call 0F0B:0FAA */
        pop_args(cpu, 0x2); /* add sp, 0x2 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_TARGET)); /* mov ax, word ds:[0x3C58] */
        mem_write16(cpu, cpu->ds, DG_SCROLL, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
        far_call(cpu, SEG_0B29, fn_0B4E7); /* push cs / call near 0xFDAD */
        /* nop */                                /* nop */

        /* time passes only while fn_0C5D0() reports 0: count frames in
         * ds:[0x3C4E]; at ds:[0x3C4C] run the daily update, and when
         * ds:[0xBFDD] is set and fn_2CA18() returns 0, end the quarter */
        far_call(cpu, SEG_0B29, fn_0C5D0); /* push cs / call near 0x0E96 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        if (cc_e(cpu)) {
            { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, DAY_FRAMES, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, DAY_FRAMES), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C4E] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DAY_FRAMES)); /* mov ax, word ds:[0x3C4E] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DAY_LENGTH)); /* cmp ax, word ds:[0x3C4C] */
            if (!cc_l(cpu)) {
                far_call(cpu, SEG_0B29, fn_2DC93); /* call 28FF:4CA3 */
                mem_write16(cpu, cpu->ds, DAY_FRAMES, (uint16_t)(0x0)); /* mov word ds:[0x3C4E], 0x0 */
            }
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, QUARTER_PENDING), 0x0); /* cmp word ds:[0xBFDD], 0x0 */
            if (cc_ne(cpu)) {
                far_call(cpu, SEG_0B29, fn_2CA18); /* call 28FF:3A28 */
                { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (cc_e(cpu))
                    far_call(cpu, SEG_0B29, fn_2D817); /* call 28FF:4827 */
            }
        }
        far_call(cpu, SEG_0B29, fn_08BDF); /* call 0862:05BF */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STATE), STATE_STAY); /* cmp word ds:[0x3C5C], 0xFFFF */
        if (cc_ne(cpu)) break;
        RECOMP_TICK(cpu);
    }

    /* leaving the view: restore the cursor, wait for keys to be released */
    far_call(cpu, SEG_0B29, fn_06A12); /* call 0693:00E2 */
    for (;;) {
        far_call(cpu, SEG_0B29, fn_07BA2); /* call 07AC:00E2 */
        { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
        RECOMP_TICK(cpu);
        if (cc_e(cpu)) break;
    }
    /* Escape (DG_SCAN 1) in mode 0 quits the game (state 0x63) */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_SCAN), 0x1); /* cmp word ds:[0x9AB3], 0x1 */
    if (cc_e(cpu)) {
        { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
        if (cc_e(cpu))
            mem_write16(cpu, cpu->ds, STATE, (uint16_t)(STATE_QUIT)); /* mov word ds:[0x3C5C], 0x63 */
    }
    mem_write16(cpu, cpu->ds, REDRAW_FLAG, (uint16_t)(0x0)); /* mov word ds:[0x3C62], 0x0 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0B73A(CPU *cpu) { run_view_event_loop(cpu); }

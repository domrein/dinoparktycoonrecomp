/*
 * draw_mouse_cursor.c - cleaned body of fn_06A8D (linear 0x06A8D).
 *
 * Far. Entry 0693:015D (linear 0x06A8D). No arguments. Names are
 * inferred.
 *
 * The cursor rectangle: top = ds:[0x7BBC] - ds:[0x7BC0] ([bp-4]), height =
 * byte ds:[0x7BC3] ([bp-2]), cut so top + height <= 200. When ds:[0xAF]
 * is zero nothing else happens. Otherwise:
 *
 * 1. fn_079CB() (push cs, near call), then the host hook
 *    settings_paint_under_cursor, as in the lift.
 * 2. left = ds:[0x7BBA] - ds:[0x7BBE], at least 0 (SI); width = byte
 *    ds:[0x7BC2] (DI), cut so left + width <= ds:[0x7BCC].
 * 3. Mode X (ds:[0xA27E] != 0): slot 0xA2C6(window, left, top, width + 3,
 *    height, ds:[0x7B86]) with window = (byte ds:[0x4292] == 0). Linear:
 *    slot 0xA24C(left, top, width, height, far ds:[0x428E], far
 *    ds:[0xA0C3]).
 * 4. fn_072B0(3) (push cs, near call); ds:[0xB1], [0xB3], [0xB5] = left,
 *    top, width.
 *
 * Exit: flags from cmp word ds:[0xAF], 0 (cursor off) or add sp, 2 after
 * fn_072B0. DI, SI, BP popped. All compares are signed.
 *
 * The bytes after the retf are fn_06B67 (restore_cursor_flip), which has
 * its own dispatch entry and cleaned body, so the cleaned body stops at
 * the retf (playbook section 4, case b).
 *
 * Widescreen: 0xC8 is the screen height (200), the bottom clip, named
 * SCREEN_H_200. The right limit is the variable ds:[0x7BCC], not a
 * constant.
 *
 * The name draw_mouse_cursor is inferred from behavior (no symbols or debug info).
 * fn_06A8D is a one-line shim.
 *
 * src/recomp/fn_06A8D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_004.c), kept for review:
//
// void fn_06A8D(CPU *cpu)
// {
//     cpu->cs = SEG_0693;
//     RECOMP_ENTER("fn_06A8D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06A8D_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06A8D_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBC)); /* mov ax, word ds:[0x7BBC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BC0))); /* sub ax, word ds:[0x7BC0] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* add ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06A8D_000039;  /* jle 0x0039 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
// L_fn_06A8D_000039:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06A8D_000043;  /* jne 0x0043 */
//     goto L_fn_06A8D_0000D4;                  /* jmp 0x00D4 */
// L_fn_06A8D_000043:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_079CB(cpu);                           /* call 0x0F3E */
//     { extern void settings_paint_under_cursor(CPU *cpu);
//       settings_paint_under_cursor(cpu); }
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBE))); /* sub ax, word ds:[0x7BBE] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_06A8D_000057;  /* jge 0x0057 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_06A8D_000057:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC2)); /* mov al, byte ds:[0x7BC2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BCC)); /* cmp ax, word ds:[0x7BCC] */
//     if (cc_le(cpu)) goto L_fn_06A8D_00006F;  /* jle 0x006F */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BCC)); /* mov ax, word ds:[0x7BCC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_06A8D_00006F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06A8D_00009B;   /* je 0x009B */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B86)); /* push word ds:[0x7B86] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C6; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C6] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_06A8D_0000BA;                  /* jmp 0x00BA */
// L_fn_06A8D_00009B:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _o=0xA24C; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA24C] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
// L_fn_06A8D_0000BA:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_072B0(cpu);                           /* call 0x0823 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xB1, (uint16_t)(cpu->si)); /* mov word ds:[0xB1], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0xB3, (uint16_t)(cpu->ax)); /* mov word ds:[0xB3], ax */
//     mem_write16(cpu, cpu->ds, 0xB5, (uint16_t)(cpu->di)); /* mov word ds:[0xB5], di */
// L_fn_06A8D_0000D4:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_06A8D_0000E7;   /* ja 0x00E7 */
//     push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_06A8D_0000E7:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_le(cpu)) goto L_fn_06A8D_000101;  /* jle 0x0101 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_06A8D_000101:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06A8D_00010B;  /* jne 0x010B */
//     goto L_fn_06A8D_0001B3;                  /* jmp 0x01B3 */
// L_fn_06A8D_00010B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06A8D_000148;   /* je 0x0148 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B88)); /* mov si, word ds:[0x7B88] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B86)); /* mov ax, word ds:[0x7B86] */
//     mem_write16(cpu, cpu->ds, 0x7B88, (uint16_t)(cpu->ax)); /* mov word ds:[0x7B88], ax */
//     mem_write16(cpu, cpu->ds, 0x7B86, (uint16_t)(cpu->si)); /* mov word ds:[0x7B86], si */
//     goto L_fn_06A8D_000173;                  /* jmp 0x0173 */
// L_fn_06A8D_000148:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4295), 0x0); /* cmp word ds:[0x4295], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_06A8D_000173;  /* jne 0x0173 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
//     { uint16_t _o=0xA244; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA244] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
// L_fn_06A8D_000173:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB1)); /* mov ax, word ds:[0xB1] */
//     mem_write16(cpu, cpu->ds, 0xA9, (uint16_t)(cpu->ax)); /* mov word ds:[0xA9], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB3)); /* mov ax, word ds:[0xB3] */
//     mem_write16(cpu, cpu->ds, 0xAB, (uint16_t)(cpu->ax)); /* mov word ds:[0xAB], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB5)); /* mov ax, word ds:[0xB5] */
//     mem_write16(cpu, cpu->ds, 0xAD, (uint16_t)(cpu->ax)); /* mov word ds:[0xAD], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4295)); /* mov ax, word ds:[0x4295] */
//     mem_write16(cpu, cpu->ds, 0xB7, (uint16_t)(cpu->ax)); /* mov word ds:[0xB7], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
//     if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0693);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_07A43(cpu);                           /* call 0x0FB6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5911), 0x0); /* cmp word ds:[0x5911], 0x0 */
//     if (cc_e(cpu)) goto L_fn_06A8D_0001AD;   /* je 0x01AD */
//     mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x1)); /* mov word ds:[0x4295], 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_06A8D_0001AD:;
//     mem_write16(cpu, cpu->ds, 0x4295, (uint16_t)(0x0)); /* mov word ds:[0x4295], 0x0 */
// L_fn_06A8D_0001B3:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

#include "settings.h"

/* Screen constant (step 3 routes it through screen.h). */
#define SCREEN_H_200 SCREEN_H /* screen height 200: cursor bottom clip */

#define L_HEIGHT 0x2   /* [bp-2] cursor height, cut at the screen bottom */
#define L_TOP    0x4   /* [bp-4] cursor top */

static uint16_t loc(CPU *cpu, uint16_t neg) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg)); }
static void set_loc(CPU *cpu, uint16_t neg, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v); }
static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

/* push cs; near call (the lift pushes cs and 0xFFFF) */
static void near_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* call far word ds:[slot], frame pushed before the slot is read. */
static void call_slot(CPU *cpu, uint16_t slot)
{
    push16(cpu, SEG_0693);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2)), mem_read16(cpu, cpu->ds, slot));
}

void draw_mouse_cursor(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("draw_mouse_cursor");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x4);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_0693);

    cpu->ax = (uint16_t)(dsw(cpu, 0x7BBC) - dsw(cpu, 0x7BC0));
    set_loc(cpu, L_TOP, cpu->ax);
    cpu->ax = mem_read8(cpu, cpu->ds, 0x7BC3);
    set_loc(cpu, L_HEIGHT, cpu->ax);
    cpu->ax = (uint16_t)(loc(cpu, L_TOP) + loc(cpu, L_HEIGHT));
    if ((int16_t)cpu->ax > SCREEN_H_200) {
        cpu->ax = (uint16_t)(SCREEN_H_200 - loc(cpu, L_TOP));
        set_loc(cpu, L_HEIGHT, cpu->ax);
    }

    flags_cmp16(cpu, dsw(cpu, 0xAF), 0);
#ifdef DINO_DYNAMIC_VGA
    if (cc_e(cpu))
        wide_wings_clear_cursor_overlay();
#endif
    if (!cc_e(cpu)) {
        near_call(cpu, fn_079CB);
        settings_paint_under_cursor(cpu);

        cpu->ax = (uint16_t)(dsw(cpu, 0x7BBA) - dsw(cpu, 0x7BBE));
        cpu->si = cpu->ax;                                   /* left */
#ifdef DINO_DYNAMIC_VGA
        if (!wide_wings_active())
#endif
        {
            if ((int16_t)cpu->si < 0)
                cpu->si = 0;
        }
        cpu->ax = mem_read8(cpu, cpu->ds, 0x7BC2);
        cpu->di = cpu->ax;                                   /* width */
        cpu->ax = (uint16_t)(cpu->si + cpu->di);
#ifdef DINO_DYNAMIC_VGA
        if (!wide_wings_active())
#endif
        {
            if ((int16_t)cpu->ax > (int16_t)dsw(cpu, 0x7BCC)) {
                cpu->ax = (uint16_t)(dsw(cpu, 0x7BCC) - cpu->si);
                cpu->di = cpu->ax;
            }
        }

        {
            uint16_t blit_x = cpu->si, blit_w = cpu->di;
            int do_blit = 1;
#ifdef DINO_DYNAMIC_VGA
            do_blit = wide_wings_clip_guest_rect(&blit_x, &blit_w);
#endif
            if (do_blit) {
                if (dsw(cpu, 0xA27E) != 0) {
                    push16(cpu, dsw(cpu, 0x7B86));
                    push16(cpu, loc(cpu, L_HEIGHT));
                    cpu->ax = (uint16_t)(blit_w + 3);
                    push16(cpu, cpu->ax);
                    push16(cpu, loc(cpu, L_TOP));
                    push16(cpu, blit_x);
                    cpu->ax = mem_read8(cpu, cpu->ds, 0x4292) ? 0 : 1;   /* neg/sbb/inc */
                    push16(cpu, cpu->ax);
                    call_slot(cpu, 0xA2C6);
                    cpu->sp = flags_add16(cpu, cpu->sp, 0xC);
                } else {
                    push16(cpu, dsw(cpu, 0xA0C5));
                    push16(cpu, dsw(cpu, 0xA0C3));
                    push16(cpu, dsw(cpu, 0x4290));
                    push16(cpu, dsw(cpu, 0x428E));
                    push16(cpu, loc(cpu, L_HEIGHT));
                    push16(cpu, blit_w);
                    push16(cpu, loc(cpu, L_TOP));
                    push16(cpu, blit_x);
                    call_slot(cpu, 0xA24C);
                    cpu->sp = flags_add16(cpu, cpu->sp, 0x10);
                }
            }
        }

        cpu->ax = 3;
        push16(cpu, cpu->ax);
        near_call(cpu, fn_072B0);
        cpu->sp = flags_add16(cpu, cpu->sp, 2);
        mem_write16(cpu, cpu->ds, 0xB1, cpu->si);
        cpu->ax = loc(cpu, L_TOP);
        mem_write16(cpu, cpu->ds, 0xB3, cpu->ax);
        mem_write16(cpu, cpu->ds, 0xB5, cpu->di);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_06A8D(CPU *cpu) { draw_mouse_cursor(cpu); }

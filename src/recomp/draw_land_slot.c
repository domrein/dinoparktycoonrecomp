/*
 * draw_land_slot.c - cleaned body of fn_1D253 (linear 0x1D253).
 *
 * Far, entry 1D0A:01B3. One argument: ss:[bp+6] slot (0..9). Frame of 0x34
 * bytes: far pointers to the hotspot record (bp-4), the pen record
 * ds:0x4384 + slot*0x14 (bp-8) and the saved pen record ds:0xB91C +
 * slot*0x14 (bp-0xC); inner width/height (bp-0xE/bp-0x10); text x/y/width
 * (bp-0x12/bp-0x14/bp-0x16); text buffer at bp-0x34. SI and DI saved.
 *
 * Redraws one pen slot of the land (real estate) screen:
 *   pen = &PEN_TABLE[slot]; saved = &SAVED_PEN_TABLE[slot]
 *   hotspot = fn_0BACC(5000 + slot); if none, return
 *   SI/DI = hotspot top-left + 1; width/height = hotspot size - 2
 *   set_plane_stride(WORLD_STRIDE); fill the inner rectangle (colour 0xFA)
 *   if pen+0xA != -2 (pen exists): outline the hotspot in 0xF5 (two
 *       horizontal and two vertical lines); input mode ds:0x3C5A == 2 ->
 *       disable the hotspot fn_0BA53(id, -1, -1, 0)
 *   else (under construction): saved+0xA != -2 -> slot frame ds:0xBA76[slot]
 *       = 0x2F; else input mode 8 -> disable the hotspot, frame = land
 *       selection ds:0xBA96 + 0x36
 *   fn_0DC3F(ds:0x9964)
 *   if saved+0xA > -1: fn_1D1A4(SI, DI, w, h, saved+0xA); if saved+0xC:
 *       sprite 3 centred horizontally near the bottom
 *   if saved+0x10 != 0 and saved+0xE != -1: sprite 5 centred at the top;
 *       format "%d " + item name (+ "'S" when count > 1) into the buffer;
 *       centre it and draw it shadowed (0xF9) then in 0xF5
 *   fn_0DC76(); fn_0C33E(SI, DI, w, h); set_plane_stride(SCREEN_STRIDE)
 *
 * Callers: fn_1D591 (redraw all ten slots), assign_slot_item (fn_24ECF),
 * fn_1DFF3 (land screen handler) and dispatch 0x1D253.
 *
 * Widescreen: WORLD_STRIDE / SCREEN_STRIDE macros kept as in the lift.
 * The unreachable tail after the retf (copies of fn_1D591,
 * warn_cart_overspent and confirm_cancel_purchases) is kept verbatim.
 *
 * The name draw_land_slot is inferred from behavior. fn_1D253 is a
 * one-line shim.
 *
 * src/recomp/fn_1D253_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

/* DGROUP globals */
#define PEN_TABLE            0x4384   /* 0x14-byte pen records; +0xA state (-2 = under construction) */
#define SAVED_PEN_TABLE      0xB91C   /* saved copy of the pen records */
#define SLOT_ANIM_FRAME      0xBA76   /* int16[slot] construction animation frame */
#define LAND_SELECTION       0xBA96   /* selected land type, -1 = none */
#define INPUT_MODE           0x3C5A
#define SLOT_FONT            0x9964
#define ITEM_NAME_LO         0x453A   /* far item name pointers, stride 0x1A */
#define ITEM_NAME_HI         0x453C
#define STR_COUNT_FMT        0x5FF6   /* "%d " */
#define STR_PLURAL_SUFFIX    0x5FFA   /* "'S" */
#define PEN_HOTSPOT_ID0      0x1388   /* hotspot id of slot 0 (5000) */

/* Frame slots */
#define ARG_SLOT             0x6
#define HOTSPOT_SEG          (-0x2)
#define HOTSPOT_OFF          (-0x4)
#define PEN_SEG              (-0x6)
#define PEN_OFF              (-0x8)
#define SAVED_SEG            (-0xA)
#define SAVED_OFF            (-0xC)
#define SLOT_W               (-0xE)
#define SLOT_H               (-0x10)
#define TEXT_X               (-0x12)
#define TEXT_Y               (-0x14)
#define TEXT_W               (-0x16)
#define TEXT_BUF             (-0x34)

// Old lifted code, kept for review:
//
// void fn_1D253(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D253");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x34)); /* sub sp, 0x34 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D253_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D253_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4384)); /* add ax, 0x4384 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB91C)); /* add ax, 0xB91C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_ne(cpu)) goto L_fn_1D253_000052;  /* jne 0x0052 */
//     goto L_fn_1D253_000338;                  /* jmp 0x0338 */
// L_fn_1D253_000052:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)))); /* sub ax, word es:[bx+0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(0xFA);               /* mov al, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
//     if (cc_ne(cpu)) goto L_fn_1D253_0000A8;  /* jne 0x00A8 */
//     goto L_fn_1D253_00013B;                  /* jmp 0x013B */
// L_fn_1D253_0000A8:;
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F905(cpu);                           /* call 0F0B:0855 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7E9(cpu);                           /* call 0F0B:0739 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x2); /* cmp word ds:[0x3C5A], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1D253_00017F;  /* jne 0x017F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_1D253_00017F;                  /* jmp 0x017F */
//     goto L_fn_1D253_00017F;                  /* jmp 0x017F */
// L_fn_1D253_00013B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
//     if (cc_e(cpu)) goto L_fn_1D253_000152;   /* je 0x0152 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x458A), (uint16_t)(0x2F)); /* mov word ds:[bx+-0x458A], 0x2F */
//     goto L_fn_1D253_00017F;                  /* jmp 0x017F */
// L_fn_1D253_000152:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x8); /* cmp word ds:[0x3C5A], 0x8 */
//     if (cc_ne(cpu)) goto L_fn_1D253_000170;  /* jne 0x0170 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1D253_000170:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov ax, word ds:[0xBA96] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x458A), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x458A], ax */
// L_fn_1D253_00017F:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9964)); /* push word ds:[0x9964] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFF); /* cmp word es:[bx+0xA], 0xFFFF */
//     if (cc_le(cpu)) goto L_fn_1D253_0001EF;  /* jle 0x01EF */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D1A4(cpu);                           /* call 0xFF51 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x0); /* cmp word es:[bx+0xC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1D253_0001EF;   /* je 0x01EF */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4D))); /* mov al, byte es:[bx+0x4D] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)))); /* add dx, word ss:[bp+-0x10] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFF6)); /* add dx, 0xFFF6 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4B))); /* mov ax, word es:[bx+0x4B] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1D253_0001EF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1D253_0001FC;  /* jne 0x01FC */
//     goto L_fn_1D253_000317;                  /* jmp 0x0317 */
// L_fn_1D253_0001FC:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1D253_000206;  /* jne 0x0206 */
//     goto L_fn_1D253_000317;                  /* jmp 0x0317 */
// L_fn_1D253_000206:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7D))); /* mov ax, word es:[bx+0x7D] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5FF6);            /* mov ax, 0x5FF6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05F02(cpu);                           /* call 0000:5F02 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x1); /* cmp word es:[bx+0x10], 0x1 */
//     if (cc_le(cpu)) goto L_fn_1D253_0002A0;  /* jle 0x02A0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5FFA);            /* mov ax, 0x5FFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05DCD(cpu);                           /* call 0000:5DCD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1D253_0002A0:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7F))); /* mov al, byte es:[bx+0x7F] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x8)); /* add dx, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_1D253_000317:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_1D253_000338:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D253_00034A;   /* ja 0x034A */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D253_00034A:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1D253_000357;                  /* jmp 0x0357 */
// L_fn_1D253_00034E:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D253(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1D253_000357:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1D253_00034E;   /* jl 0x034E */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D253_000369;   /* ja 0x0369 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D253_000369:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
//     if (cc_g(cpu)) goto L_fn_1D253_0003A9;   /* jg 0x03A9 */
//     if (cc_l(cpu)) goto L_fn_1D253_000379;   /* jl 0x0379 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x0); /* cmp word ds:[0xBAD4], 0x0 */
//     if (cc_ae(cpu)) goto L_fn_1D253_0003A9;  /* jae 0x03A9 */
// L_fn_1D253_000379:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
//     if (cc_l(cpu)) goto L_fn_1D253_0003A9;   /* jl 0x03A9 */
//     if (cc_ne(cpu)) goto L_fn_1D253_000389;  /* jne 0x0389 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x0); /* cmp word ds:[0x5C3A], 0x0 */
//     if (cc_b(cpu)) goto L_fn_1D253_0003A9;   /* jb 0x03A9 */
// L_fn_1D253_000389:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x99);              /* mov ax, 0x99 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D253_0003A9:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D253_0003B9;   /* ja 0x03B9 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D253_0003B9:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
//     if (cc_ne(cpu)) goto L_fn_1D253_0003D1;  /* jne 0x03D1 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
//     if (cc_ne(cpu)) goto L_fn_1D253_0003D1;  /* jne 0x03D1 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D253_0003D1:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xD0);              /* mov ax, 0xD0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1D253_0003FD;  /* jne 0x03FD */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     goto L_fn_1D253_0003FF;                  /* jmp 0x03FF */
// L_fn_1D253_0003FD:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_1D253_0003FF:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void draw_land_slot(CPU *cpu)
{
    /* Prologue: frame of 0x34 bytes, SI and DI saved, stack check. */
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D253");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x34)); /* sub sp, 0x34 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);

    /* pen = &ds:PEN_TABLE[slot] (0x14-byte records), saved = &ds:SAVED_PEN_TABLE[slot]. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_SLOT))); /* mov ax, word ss:[bp+ARG_SLOT] */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, PEN_TABLE)); /* add ax, PEN_TABLE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+PEN_SEG], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_OFF), (uint16_t)(cpu->ax)); /* mov word ss:[bp+PEN_OFF], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_SLOT))); /* mov ax, word ss:[bp+ARG_SLOT] */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SAVED_PEN_TABLE)); /* add ax, SAVED_PEN_TABLE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_SEG), (uint16_t)(cpu->ds)); /* mov word ss:[bp+SAVED_SEG], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF), (uint16_t)(cpu->ax)); /* mov word ss:[bp+SAVED_OFF], ax */
    /* Look up the pen's hotspot record (id 5000 + slot); none -> nothing to draw. */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_SLOT))); /* mov ax, word ss:[bp+ARG_SLOT] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, PEN_HOTSPOT_ID0)); /* add ax, PEN_HOTSPOT_ID0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BACC);       /* call 0B29:083C */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_SEG), (uint16_t)(cpu->dx)); /* mov word ss:[bp+HOTSPOT_SEG], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF), (uint16_t)(cpu->ax)); /* mov word ss:[bp+HOTSPOT_OFF], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_SEG)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+HOTSPOT_SEG] */
    if (cc_ne(cpu)) {
        /* Inner rectangle of the hotspot: SI/DI = top-left + 1, width/height - 2. */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + HOTSPOT_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+HOTSPOT_OFF] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
        cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
        cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
        cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_W), (uint16_t)(cpu->ax)); /* mov word ss:[bp+SLOT_W], ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)))); /* sub ax, word es:[bx+0x2] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_H), (uint16_t)(cpu->ax)); /* mov word ss:[bp+SLOT_H], ax */
        cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0B099);       /* call 091D:1EC9 */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        /* Background fill of the inner rectangle. */
        cpu->al = (uint8_t)(0xFA);               /* mov al, 0xFA */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_H))); /* push word ss:[bp+SLOT_H] */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_W))); /* push word ss:[bp+SLOT_W] */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, cpu->si);                    /* push si */
        cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0FA1E);       /* call 0F0B:096E */
        pop_args(cpu, 0xC);                          /* add sp, 0xC */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + PEN_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + PEN_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+PEN_OFF] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
        if (cc_ne(cpu)) {
            /* Pen exists (not under construction): outline the hotspot in colour 0xF5. */
            cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + HOTSPOT_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+HOTSPOT_OFF] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
            cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_0F905);       /* call 0F0B:0855 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
            cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + HOTSPOT_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+HOTSPOT_OFF] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
            cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_0F905);       /* call 0F0B:0855 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
            cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + HOTSPOT_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+HOTSPOT_OFF] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
            cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_0F7E9);       /* call 0F0B:0739 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
            cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + HOTSPOT_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+HOTSPOT_OFF] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
            cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_1D0A, fn_0F7E9);       /* call 0F0B:0739 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, INPUT_MODE), 0x2); /* cmp word ds:[INPUT_MODE], 0x2 */
            if (cc_e(cpu)) {
                /* Input mode 2: disable the hotspot. */
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + HOTSPOT_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+HOTSPOT_OFF] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
                far_call(cpu, SEG_1D0A, fn_0BA53);       /* call 0B29:07C3 */
                pop_args(cpu, 0x8);                          /* add sp, 0x8 */
            }
        } else {
            /* Pen under construction (-2): choose the construction animation frame. */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SAVED_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SAVED_OFF] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
            if (!cc_e(cpu)) {
                /* Saved pen not under construction: frame 0x2F (being removed). */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_SLOT))); /* mov bx, word ss:[bp+ARG_SLOT] */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x458A), (uint16_t)(0x2F)); /* mov word ds:[bx+SLOT_ANIM_FRAME], 0x2F */
            } else {
                /* Saved pen also under construction: frame 0x36 + land selection. */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, INPUT_MODE), 0x8); /* cmp word ds:[INPUT_MODE], 0x8 */
                if (cc_e(cpu)) {
                    /* Input mode 8: disable the hotspot. */
                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + HOTSPOT_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + HOTSPOT_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+HOTSPOT_OFF] */
                    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
                    far_call(cpu, SEG_1D0A, fn_0BA53);       /* call 0B29:07C3 */
                    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                }
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + ARG_SLOT))); /* mov bx, word ss:[bp+ARG_SLOT] */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LAND_SELECTION)); /* mov ax, word ds:[LAND_SELECTION] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x458A), (uint16_t)(cpu->ax)); /* mov word ds:[bx+SLOT_ANIM_FRAME], ax */
            }
        }
        /* Select the font/resource ds:SLOT_FONT for the slot contents. */
        push16(cpu, mem_read16(cpu, cpu->ds, SLOT_FONT)); /* push word ds:[SLOT_FONT] */
        far_call(cpu, SEG_1D0A, fn_0DC3F);       /* call 0D88:03BF */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        /* Saved pen holds a dinosaur (state > -1): draw it, plus a marker if saved +0xC. */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SAVED_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SAVED_OFF] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFF); /* cmp word es:[bx+0xA], 0xFFFF */
        if (!cc_le(cpu)) {
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_H))); /* push word ss:[bp+SLOT_H] */
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_W))); /* push word ss:[bp+SLOT_W] */
            push16(cpu, cpu->di);                    /* push di */
            push16(cpu, cpu->si);                    /* push si */
            push16(cpu, SEG_1D0A);                   /* push cs */
            near_call(cpu, fn_1D1A4);            /* call 0xFF51 */
            pop_args(cpu, 0xA);                          /* add sp, 0xA */
            { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SAVED_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SAVED_OFF] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x0); /* cmp word es:[bx+0xC], 0x0 */
            if (cc_ne(cpu)) {
                /* Marker sprite 3 centred horizontally, near the bottom of the slot. */
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = mem_read16(cpu, cpu->ds, DG_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[DG_FONT] */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4D))); /* mov al, byte es:[bx+0x4D] */
                cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_H)))); /* add dx, word ss:[bp+SLOT_H] */
                cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFF6)); /* add dx, 0xFFF6 */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_W))); /* mov ax, word ss:[bp+SLOT_W] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
                cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4B))); /* mov ax, word es:[bx+0x4B] */
                { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
                cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_10224);       /* call 0F0B:1174 */
                pop_args(cpu, 0xA);                          /* add sp, 0xA */
            }
        }
        /* Saved slot holds an item (+0x10 count != 0, +0xE item != -1): draw its icon and name. */
        { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SAVED_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SAVED_OFF] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
        if (cc_ne(cpu)) {
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
            if (cc_ne(cpu)) {
                /* Item icon 5 centred at the top of the slot. */
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_W))); /* mov ax, word ss:[bp+SLOT_W] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
                cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                { uint16_t _o = mem_read16(cpu, cpu->ds, DG_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[DG_FONT] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7D))); /* mov ax, word es:[bx+0x7D] */
                { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
                cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
                /* Format "count item name" into the local buffer; plural suffix when count > 1. */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_10224);       /* call 0F0B:1174 */
                pop_args(cpu, 0xA);                          /* add sp, 0xA */
                cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_10F17);       /* call 10AE:0437 */
                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SAVED_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SAVED_OFF] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* push word es:[bx+0x10] */
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(STR_COUNT_FMT);            /* mov ax, STR_COUNT_FMT */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_05BE8);       /* call 0000:5BE8 */
                pop_args(cpu, 0xA);                          /* add sp, 0xA */
                cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SAVED_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SAVED_OFF] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
                cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_NAME_HI))); /* push word ds:[bx+ITEM_NAME_HI] */
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_NAME_LO))); /* push word ds:[bx+ITEM_NAME_LO] */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_05F02);       /* call 0000:5F02 */
                pop_args(cpu, 0xA);                          /* add sp, 0xA */
                { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SAVED_OFF)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + SAVED_OFF) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+SAVED_OFF] */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x1); /* cmp word es:[bx+0x10], 0x1 */
                if (!cc_le(cpu)) {
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(STR_PLURAL_SUFFIX);            /* mov ax, STR_PLURAL_SUFFIX */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_1D0A, fn_05DCD);       /* call 0000:5DCD */
                    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
                }
                /* Centre the text and draw it with a shadow (0xF9) then in 0xF5. */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_10FD9);       /* call 10AE:04F9 */
                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_W), (uint16_t)(cpu->ax)); /* mov word ss:[bp+TEXT_W], ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_W))); /* mov ax, word ss:[bp+SLOT_W] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
                cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_W))); /* mov ax, word ss:[bp+TEXT_W] */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
                cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
                cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_X), (uint16_t)(cpu->dx)); /* mov word ss:[bp+TEXT_X], dx */
                { uint16_t _o = mem_read16(cpu, cpu->ds, DG_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[DG_FONT] */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7F))); /* mov al, byte es:[bx+0x7F] */
                cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x8)); /* add dx, 0x8 */
                mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_Y), (uint16_t)(cpu->dx)); /* mov word ss:[bp+TEXT_Y], dx */
                cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_Y))); /* mov ax, word ss:[bp+TEXT_Y] */
                cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_X))); /* mov ax, word ss:[bp+TEXT_X] */
                cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_1101A);       /* call 10AE:053A */
                pop_args(cpu, 0xC);                          /* add sp, 0xC */
                cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_Y))); /* push word ss:[bp+TEXT_Y] */
                push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + TEXT_X))); /* push word ss:[bp+TEXT_X] */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + TEXT_BUF)); /* lea ax, word ss:[bp+TEXT_BUF] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_1D0A, fn_1101A);       /* call 10AE:053A */
                pop_args(cpu, 0xC);                          /* add sp, 0xC */
            }
        }
        /* Restore, mark the slot rectangle dirty and reset the stride. */
        far_call(cpu, SEG_1D0A, fn_0DC76);       /* call 0D88:03F6 */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_H))); /* push word ss:[bp+SLOT_H] */
        push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + SLOT_W))); /* push word ss:[bp+SLOT_W] */
        push16(cpu, cpu->di);                    /* push di */
        push16(cpu, cpu->si);                    /* push si */
        far_call(cpu, SEG_1D0A, fn_0C33E);       /* call 0B29:10AE */
        pop_args(cpu, 0x8);                          /* add sp, 0x8 */
        cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0B099);       /* call 091D:1EC9 */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    }
    /* Epilogue. */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (copies of fn_1D591, warn_cart_overspent and confirm_cancel_purchases), kept verbatim. */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D253_00034A;   /* ja 0x034A */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D253_00034A:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1D253_000357;                  /* jmp 0x0357 */
L_fn_1D253_00034E:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1D253(cpu);                           /* call 0x0000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1D253_000357:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1D253_00034E;   /* jl 0x034E */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D253_000369;   /* ja 0x0369 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D253_000369:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
    if (cc_g(cpu)) goto L_fn_1D253_0003A9;   /* jg 0x03A9 */
    if (cc_l(cpu)) goto L_fn_1D253_000379;   /* jl 0x0379 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x0); /* cmp word ds:[0xBAD4], 0x0 */
    if (cc_ae(cpu)) goto L_fn_1D253_0003A9;  /* jae 0x03A9 */
L_fn_1D253_000379:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
    if (cc_l(cpu)) goto L_fn_1D253_0003A9;   /* jl 0x03A9 */
    if (cc_ne(cpu)) goto L_fn_1D253_000389;  /* jne 0x0389 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x0); /* cmp word ds:[0x5C3A], 0x0 */
    if (cc_b(cpu)) goto L_fn_1D253_0003A9;   /* jb 0x03A9 */
L_fn_1D253_000389:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x99);              /* mov ax, 0x99 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1D253_0003A9:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1D253_0003B9;   /* ja 0x03B9 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1D253_0003B9:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
    if (cc_ne(cpu)) goto L_fn_1D253_0003D1;  /* jne 0x03D1 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
    if (cc_ne(cpu)) goto L_fn_1D253_0003D1;  /* jne 0x03D1 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1D253_0003D1:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0xD0);              /* mov ax, 0xD0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
    if (cc_ne(cpu)) goto L_fn_1D253_0003FD;  /* jne 0x03FD */
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_1D253_0003FF;                  /* jmp 0x03FF */
L_fn_1D253_0003FD:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_1D253_0003FF:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_1D253(CPU *cpu) { draw_land_slot(cpu); }

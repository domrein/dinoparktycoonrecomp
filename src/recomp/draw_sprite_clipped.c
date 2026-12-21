/*
 * draw_sprite_clipped.c - cleaned body of fn_10606 (linear 0x10606).
 *
 * Far. Entry 0F0B:1526 (linear 0x10606). Arguments: [bp+6]/[bp+8] far
 * pointer to a sprite record, [bp+0xA] page, [bp+0xC] x, [bp+0xE] y,
 * [bp+0x10] flip flag. Names of the record fields and arguments are
 * inferred.
 *
 * Sprite record (es:bx): +0 width word, +2 row-count byte, +3 and +5 left
 * and right offset words, +8 height byte, +9..+0x10 two far pointers
 * filled from fn_2F498, +0x11 offset added to the second one, +0x15/+0x17
 * a handle passed to fn_2F498 (lock, returns DX:AX) and fn_2F5A7 (unlock).
 *
 * Clip rect words: ds:[0xA282] top, [0xA284] left, [0xA286] bottom,
 * [0xA288] right (signed compares). The sprite is dropped when it lies
 * entirely outside it vertically, or (page != 2) horizontally. A partial
 * overlap sets the clipped flag [bp-0x14] and the skip/size words. The
 * flip flag mirrors the horizontal arithmetic. Page 2 skips the
 * horizontal test.
 *
 * Then the handle is locked, and:
 * - ds:[0xA27E] != 0 (Mode X): driver mode word = byte ds:[0x4292] for
 *   page 0, 2 for page 2 (after fn_0B099(0x280)), else (byte == 0). Slot
 *   0xA29A (clipped) or 0xA25C is called with 11 words; page 2 then calls
 *   fn_0B099(0x140).
 * - otherwise (linear): a far buffer 0:0 for page 0, ds:[0xA0BF] for
 *   page 2 (after fn_0B099(0x280), not restored), ds:[0xA0C3] else.
 *   Slot 0xA2B6 (clipped) or 0xA260 is called with 12 words.
 * Finally the handle is unlocked.
 *
 * Exit: flags from the rejecting compare, or from add sp, 4 after
 * fn_2F5A7. DI, SI, BP popped.
 *
 * Widescreen: 0x280 and 0x140 are the stride-setter arguments (640-wide
 * map page 2, 320-wide screen). The clip rect is global, not a constant.
 *
 * The name draw_sprite_clipped is inferred from behavior (no symbols or debug info).
 * fn_10606 is a one-line shim.
 *
 * src/recomp/fn_10606_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10606(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_10606");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov si, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10606_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10606_000016:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov di, word es:[bx] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x0)); /* mov word ss:[bp+-0x14], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov al, byte es:[bx+0x8] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov dx, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA282)); /* cmp ax, word ds:[0xA282] */
//     if (cc_ge(cpu)) goto L_fn_10606_000054;  /* jge 0x0054 */
//     goto L_fn_10606_0002F7;                  /* jmp 0x02F7 */
// L_fn_10606_000054:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286)); /* cmp ax, word ds:[0xA286] */
//     if (cc_le(cpu)) goto L_fn_10606_000060;  /* jle 0x0060 */
//     goto L_fn_10606_0002F7;                  /* jmp 0x02F7 */
// L_fn_10606_000060:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA282)); /* cmp ax, word ds:[0xA282] */
//     if (cc_ge(cpu)) goto L_fn_10606_000077;  /* jge 0x0077 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x1)); /* mov word ss:[bp+-0x14], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA282)); /* mov ax, word ds:[0xA282] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* sub ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
// L_fn_10606_000077:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286)); /* cmp ax, word ds:[0xA286] */
//     if (cc_le(cpu)) goto L_fn_10606_00008E;  /* jle 0x008E */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x1)); /* mov word ss:[bp+-0x14], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA286)); /* mov ax, word ds:[0xA286] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* sub ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
// L_fn_10606_00008E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0x0); /* cmp word ss:[bp+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10606_0000F7;  /* jne 0x00F7 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)))); /* add ax, word es:[bx+0x3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5)))); /* add ax, word es:[bx+0x5] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x2); /* cmp word ss:[bp+0xA], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_10606_0000B2;  /* jne 0x00B2 */
//     goto L_fn_10606_00015F;                  /* jmp 0x015F */
// L_fn_10606_0000B2:;
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10606_0000BB;  /* jge 0x00BB */
//     goto L_fn_10606_0002F7;                  /* jmp 0x02F7 */
// L_fn_10606_0000BB:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_10606_0000C7;  /* jle 0x00C7 */
//     goto L_fn_10606_0002F7;                  /* jmp 0x02F7 */
// L_fn_10606_0000C7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10606_0000DD;  /* jge 0x00DD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x1)); /* mov word ss:[bp+-0x14], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA284)); /* mov ax, word ds:[0xA284] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
// L_fn_10606_0000DD:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_10606_00015F;  /* jle 0x015F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x1)); /* mov word ss:[bp+-0x14], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA288)); /* mov ax, word ds:[0xA288] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_10606_00015F;                  /* jmp 0x015F */
//     goto L_fn_10606_00015F;                  /* jmp 0x015F */
// L_fn_10606_0000F7:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5)))); /* sub ax, word es:[bx+0x5] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)))); /* sub ax, word es:[bx+0x3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x2); /* cmp word ss:[bp+0xA], 0x2 */
//     if (cc_e(cpu)) goto L_fn_10606_00015F;   /* je 0x015F */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10606_000121;  /* jge 0x0121 */
//     goto L_fn_10606_0002F7;                  /* jmp 0x02F7 */
// L_fn_10606_000121:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_10606_00012D;  /* jle 0x012D */
//     goto L_fn_10606_0002F7;                  /* jmp 0x02F7 */
// L_fn_10606_00012D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_10606_000147;  /* jle 0x0147 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x1)); /* mov word ss:[bp+-0x14], 0x1 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288))); /* sub ax, word ds:[0xA288] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
// L_fn_10606_000147:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10606_00015F;  /* jge 0x015F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x1)); /* mov word ss:[bp+-0x14], 0x1 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284))); /* sub ax, word ds:[0xA284] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_10606_00015F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xF], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xD], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xB], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11))); /* mov ax, word es:[bx+0x11] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)), cpu->ax))); /* add word es:[bx+0xD], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10606_000197;  /* jne 0x0197 */
//     goto L_fn_10606_00024E;                  /* jmp 0x024E */
// L_fn_10606_000197:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_10606_0001AA;   /* je 0x01AA */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_10606_0001C3;   /* je 0x01C3 */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_10606_0001B4;   /* je 0x01B4 */
//     goto L_fn_10606_0001D6;                  /* jmp 0x01D6 */
// L_fn_10606_0001AA:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     goto L_fn_10606_0001E3;                  /* jmp 0x01E3 */
// L_fn_10606_0001B4:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     goto L_fn_10606_0001E3;                  /* jmp 0x01E3 */
// L_fn_10606_0001C3:;
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x2)); /* mov word ss:[bp+-0x16], 0x2 */
//     goto L_fn_10606_0001E3;                  /* jmp 0x01E3 */
// L_fn_10606_0001D6:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
// L_fn_10606_0001E3:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x0); /* cmp word ss:[bp+-0x14], 0x0 */
//     if (cc_e(cpu)) goto L_fn_10606_00020F;   /* je 0x020F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* push word ss:[bp+-0x16] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA29A; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA29A] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x16)); /* add sp, 0x16 */
//     goto L_fn_10606_000233;                  /* jmp 0x0233 */
// L_fn_10606_00020F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* push word ss:[bp+-0x16] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA25C; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA25C] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x16)); /* add sp, 0x16 */
// L_fn_10606_000233:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x2); /* cmp word ss:[bp+0xA], 0x2 */
//     if (cc_e(cpu)) goto L_fn_10606_00023C;   /* je 0x023C */
//     goto L_fn_10606_0002E4;                  /* jmp 0x02E4 */
// L_fn_10606_00023C:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_10606_0002E4;                  /* jmp 0x02E4 */
//     goto L_fn_10606_0002E4;                  /* jmp 0x02E4 */
// L_fn_10606_00024E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x0); /* cmp word ss:[bp+0xA], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10606_000260;  /* jne 0x0260 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_10606_00028E;                  /* jmp 0x028E */
// L_fn_10606_000260:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x2); /* cmp word ss:[bp+0xA], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_10606_000281;  /* jne 0x0281 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C1)); /* mov ax, word ds:[0xA0C1] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov dx, word ds:[0xA0BF] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_10606_00028E;                  /* jmp 0x028E */
// L_fn_10606_000281:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C5)); /* mov ax, word ds:[0xA0C5] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C3)); /* mov dx, word ds:[0xA0C3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_10606_00028E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x0); /* cmp word ss:[bp+-0x14], 0x0 */
//     if (cc_e(cpu)) goto L_fn_10606_0002BD;   /* je 0x02BD */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA2B6; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2B6] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
//     goto L_fn_10606_0002E4;                  /* jmp 0x02E4 */
// L_fn_10606_0002BD:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o=0xA260; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA260] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
// L_fn_10606_0002E4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_10606_0002F7:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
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

#define A_X        0xC   /* [bp+0xC] x (inferred) */
#define A_Y        0xE   /* [bp+0xE] y (inferred) */
#define A_PAGE     0xA   /* [bp+0xA] page: 0, 2, 3 or other (inferred) */
#define A_FLIP     0x10  /* [bp+0x10] nonzero mirrors x (inferred) */
#define L_BUF_SEG  0x2   /* [bp-0x2]  linear path: destination buffer, high word */
#define L_BUF_OFF  0x4   /* [bp-0x4]  linear path: destination buffer, low word */
#define L_SKIP_X   0x6   /* [bp-0x6]  columns clipped off */
#define L_SKIP_Y   0x8   /* [bp-0x8]  rows clipped off the top */
#define L_ROWS     0xA   /* [bp-0xA]  row count (byte +2, or clip bottom - y) */
#define L_LEFT     0xC   /* [bp-0xC]  left edge */
#define L_RIGHT    0xE   /* [bp-0xE]  right edge */
#define L_TOP      0x10  /* [bp-0x10] top = y */
#define L_BOTTOM   0x12  /* [bp-0x12] bottom = y + byte +8 */
#define L_CLIPPED  0x14  /* [bp-0x14] nonzero when any edge was clipped */
#define L_DRV_MODE 0x16  /* [bp-0x16] Mode X path: driver mode word */
#define CLIP_TOP    0xA282
#define CLIP_LEFT   0xA284
#define CLIP_BOTTOM 0xA286
#define CLIP_RIGHT  0xA288

static uint16_t arg(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static uint16_t loc(CPU *cpu, uint16_t neg) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg)); }
static void set_loc(CPU *cpu, uint16_t neg, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v); }
static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

/* les bx, [bp+6]: the sprite record. */
static void load_sprite(CPU *cpu)
{
    cpu->bx = arg(cpu, 0x6);
    cpu->es = arg(cpu, 0x8);
}

static void far_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* call far word ds:[slot], frame pushed before the slot is read. */
static void call_slot(CPU *cpu, uint16_t slot)
{
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2)), mem_read16(cpu, cpu->ds, slot));
}

/* mov ax, w; push ax; call fn_0B099; add sp, 2 */
static void set_stride(CPU *cpu, uint16_t w)
{
    cpu->ax = w;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B099);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);
}

/* push the sprite handle (+0x17, +0x15) and call fn */
static void call_with_handle(CPU *cpu, void (*fn)(CPU *))
{
    load_sprite(cpu);
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17)));
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15)));
    far_call(cpu, fn);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
}

/* The driver arguments, pushed last to first. linear adds the buffer
 * far pointer, Mode X the driver mode word. AX is 0 (xor ax, ax). */
static void push_draw_args(CPU *cpu, int linear)
{
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, arg(cpu, A_FLIP));
    push16(cpu, loc(cpu, L_ROWS));
    push16(cpu, loc(cpu, L_SKIP_Y));
    push16(cpu, cpu->di);
    push16(cpu, loc(cpu, L_SKIP_X));
    push16(cpu, arg(cpu, A_Y));
    push16(cpu, cpu->si);
    if (linear) {
        push16(cpu, loc(cpu, L_BUF_SEG));
        push16(cpu, loc(cpu, L_BUF_OFF));
    } else {
        push16(cpu, loc(cpu, L_DRV_MODE));
    }
    push16(cpu, arg(cpu, 0x8));
    push16(cpu, arg(cpu, 0x6));
}

#ifdef DINO_DYNAMIC_VGA
static void draw_sprite_wings_locked(CPU *cpu, int wing_page)
{
    if (wing_page != 0 && wing_page != 1) return;
    load_sprite(cpu);
    wide_wings_draw_rle_sprite(cpu, wing_page,
        mem_read16(cpu, cpu->es, cpu->bx),
        mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB)),
        mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9)),
        mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF)),
        mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)),
        (int16_t)cpu->si, (int16_t)arg(cpu, A_Y), arg(cpu, A_FLIP) != 0,
        (int16_t)dsw(cpu, CLIP_LEFT), (int16_t)dsw(cpu, CLIP_RIGHT),
        (int16_t)dsw(cpu, CLIP_TOP), (int16_t)dsw(cpu, CLIP_BOTTOM));
}

static void maybe_draw_sprite_wings_only(CPU *cpu)
{
    if (!wide_wings_active() || arg(cpu, A_PAGE) == 2 || dsw(cpu, 0xA27E) == 0)
        return;
    int16_t x0 = (int16_t)loc(cpu, L_LEFT);
    int16_t x1 = (int16_t)loc(cpu, L_RIGHT);
    if (x1 < -WIDE_WING_W || x0 >= VGA_MIN_W + WIDE_WING_W) return;
    int sel = mem_read8(cpu, cpu->ds, 0x4292) != 0 ? 1 : 0;
    int wing_page = (arg(cpu, A_PAGE) == 0) ? sel : (sel ^ 1);
    load_sprite(cpu);
    uint16_t width = mem_read16(cpu, cpu->es, cpu->bx);
    uint16_t pix_delta = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11));
    call_with_handle(cpu, fn_2F498);
    uint16_t cmd_seg = cpu->dx;
    uint16_t cmd_off = cpu->ax;
    wide_wings_draw_rle_sprite(cpu, wing_page, width,
        cmd_seg, cmd_off, cmd_seg, (uint16_t)(cmd_off + pix_delta),
        (int16_t)cpu->si, (int16_t)arg(cpu, A_Y), arg(cpu, A_FLIP) != 0,
        (int16_t)dsw(cpu, CLIP_LEFT), (int16_t)dsw(cpu, CLIP_RIGHT),
        (int16_t)dsw(cpu, CLIP_TOP), (int16_t)dsw(cpu, CLIP_BOTTOM));
    call_with_handle(cpu, fn_2F5A7);
}
#endif

void draw_sprite_clipped(CPU *cpu)
{
    int clipped;
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("draw_sprite_clipped");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x16);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = arg(cpu, A_X);
    stack_check(cpu, SEG_0F0B);

    load_sprite(cpu);
    cpu->di = mem_read16(cpu, cpu->es, cpu->bx);                         /* width */
    cpu->ax = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 2));
    set_loc(cpu, L_ROWS, cpu->ax);
    set_loc(cpu, L_SKIP_X, 0);
    set_loc(cpu, L_SKIP_Y, 0);
    set_loc(cpu, L_CLIPPED, 0);
    cpu->ax = arg(cpu, A_Y);
    set_loc(cpu, L_TOP, cpu->ax);
    cpu->ax = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 8));
    cpu->dx = (uint16_t)(arg(cpu, A_Y) + cpu->ax);
    set_loc(cpu, L_BOTTOM, cpu->dx);

    /* Vertical clip. */
    cpu->ax = loc(cpu, L_BOTTOM);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_TOP));
    if (!cc_ge(cpu)) goto done;
    cpu->ax = loc(cpu, L_TOP);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_BOTTOM));
    if (!cc_le(cpu)) goto done;
    cpu->ax = loc(cpu, L_TOP);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_TOP));
    if (!cc_ge(cpu)) {
        set_loc(cpu, L_CLIPPED, 1);
        cpu->ax = (uint16_t)(dsw(cpu, CLIP_TOP) - arg(cpu, A_Y));
        set_loc(cpu, L_SKIP_Y, cpu->ax);
    }
    cpu->ax = loc(cpu, L_BOTTOM);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_BOTTOM));
    if (!cc_le(cpu)) {
        set_loc(cpu, L_CLIPPED, 1);
        cpu->ax = (uint16_t)(dsw(cpu, CLIP_BOTTOM) - arg(cpu, A_Y));
        set_loc(cpu, L_ROWS, cpu->ax);
    }

    /* Horizontal clip (skipped for page 2). */
    if (arg(cpu, A_FLIP) == 0) {
        load_sprite(cpu);
        cpu->ax = (uint16_t)(cpu->si + mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 3)));
        set_loc(cpu, L_LEFT, cpu->ax);
        cpu->ax = (uint16_t)(cpu->si + mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 5)));
        set_loc(cpu, L_RIGHT, cpu->ax);
        if (arg(cpu, A_PAGE) != 2) {
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_LEFT));
            if (!cc_ge(cpu)) {
#ifdef DINO_DYNAMIC_VGA
                maybe_draw_sprite_wings_only(cpu);
#endif
                goto done;
            }
            cpu->ax = loc(cpu, L_LEFT);
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_RIGHT));
            if (!cc_le(cpu)) {
#ifdef DINO_DYNAMIC_VGA
                maybe_draw_sprite_wings_only(cpu);
#endif
                goto done;
            }
            cpu->ax = loc(cpu, L_LEFT);
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_LEFT));
            if (!cc_ge(cpu)) {
                set_loc(cpu, L_CLIPPED, 1);
                cpu->ax = (uint16_t)(dsw(cpu, CLIP_LEFT) - cpu->si);
                set_loc(cpu, L_SKIP_X, cpu->ax);
            }
            cpu->ax = loc(cpu, L_RIGHT);
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_RIGHT));
            if (!cc_le(cpu)) {
                set_loc(cpu, L_CLIPPED, 1);
                cpu->ax = (uint16_t)(dsw(cpu, CLIP_RIGHT) - cpu->si + 1);
                cpu->di = cpu->ax;
            }
        }
    } else {
        cpu->ax = (uint16_t)(cpu->si + cpu->di - 1);
        load_sprite(cpu);
        cpu->ax = (uint16_t)(cpu->ax - mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 5)));
        set_loc(cpu, L_LEFT, cpu->ax);
        cpu->ax = (uint16_t)(cpu->si + cpu->di - 1 - mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 3)));
        set_loc(cpu, L_RIGHT, cpu->ax);
        if (arg(cpu, A_PAGE) != 2) {
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_LEFT));
            if (!cc_ge(cpu)) {
#ifdef DINO_DYNAMIC_VGA
                maybe_draw_sprite_wings_only(cpu);
#endif
                goto done;
            }
            cpu->ax = loc(cpu, L_LEFT);
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_RIGHT));
            if (!cc_le(cpu)) {
#ifdef DINO_DYNAMIC_VGA
                maybe_draw_sprite_wings_only(cpu);
#endif
                goto done;
            }
            cpu->ax = loc(cpu, L_RIGHT);
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_RIGHT));
            if (!cc_le(cpu)) {
                set_loc(cpu, L_CLIPPED, 1);
                cpu->ax = (uint16_t)(cpu->si + cpu->di - dsw(cpu, CLIP_RIGHT) - 1);
                set_loc(cpu, L_SKIP_X, cpu->ax);
            }
            cpu->ax = loc(cpu, L_LEFT);
            flags_cmp16(cpu, cpu->ax, dsw(cpu, CLIP_LEFT));
            if (!cc_ge(cpu)) {
                set_loc(cpu, L_CLIPPED, 1);
                cpu->ax = (uint16_t)(cpu->si + cpu->di - dsw(cpu, CLIP_LEFT));
                cpu->di = cpu->ax;
            }
        }
    }

    /* Lock the sprite data; DX:AX goes to +0xB and +0xF, plus +0x11 at +0xD. */
    call_with_handle(cpu, fn_2F498);
    load_sprite(cpu);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), cpu->dx);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), cpu->ax);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB), cpu->dx);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9), cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11));
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD),
                (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)) + cpu->ax));

    if (dsw(cpu, 0xA27E) != 0) {
        /* Mode X driver. */
        cpu->ax = arg(cpu, A_PAGE);
        switch (cpu->ax) {
        case 0:
            cpu->ax = mem_read8(cpu, cpu->ds, 0x4292);
            set_loc(cpu, L_DRV_MODE, cpu->ax);
            break;
        case 2:
            set_stride(cpu, WORLD_STRIDE);
            set_loc(cpu, L_DRV_MODE, 2);
            break;
        default:   /* page 3 and every other page: the lift has this code twice */
            cpu->ax = mem_read8(cpu, cpu->ds, 0x4292) ? 0 : 1;
            set_loc(cpu, L_DRV_MODE, cpu->ax);
            break;
        }
        clipped = loc(cpu, L_CLIPPED) != 0;
        push_draw_args(cpu, 0);
        call_slot(cpu, clipped ? 0xA29A : 0xA25C);
        cpu->sp = flags_add16(cpu, cpu->sp, 0x16);
#ifdef DINO_DYNAMIC_VGA
        if (wide_wings_active() && arg(cpu, A_PAGE) != 2
            && ((int16_t)loc(cpu, L_LEFT) < 0 || (int16_t)loc(cpu, L_RIGHT) >= VGA_MIN_W))
            draw_sprite_wings_locked(cpu, (int)loc(cpu, L_DRV_MODE));
#endif
        if (arg(cpu, A_PAGE) == 2)
            set_stride(cpu, SCREEN_STRIDE);
    } else {
        /* Linear driver with a destination buffer. */
        if (arg(cpu, A_PAGE) == 0) {
            set_loc(cpu, L_BUF_SEG, 0);
            set_loc(cpu, L_BUF_OFF, 0);
        } else if (arg(cpu, A_PAGE) == 2) {
            set_stride(cpu, WORLD_STRIDE);
            cpu->ax = dsw(cpu, 0xA0C1);
            cpu->dx = dsw(cpu, 0xA0BF);
            set_loc(cpu, L_BUF_SEG, cpu->ax);
            set_loc(cpu, L_BUF_OFF, cpu->dx);
        } else {
            cpu->ax = dsw(cpu, 0xA0C5);
            cpu->dx = dsw(cpu, 0xA0C3);
            set_loc(cpu, L_BUF_SEG, cpu->ax);
            set_loc(cpu, L_BUF_OFF, cpu->dx);
        }
        clipped = loc(cpu, L_CLIPPED) != 0;
        push_draw_args(cpu, 1);
        call_slot(cpu, clipped ? 0xA2B6 : 0xA260);
        cpu->sp = flags_add16(cpu, cpu->sp, 0x18);
    }

    /* Unlock. */
    call_with_handle(cpu, fn_2F5A7);

done:
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_10606(CPU *cpu) { draw_sprite_clipped(cpu); }

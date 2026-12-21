/*
 * load_picture.c - cleaned body of fn_0E7F5 (linear 0x0E7F5).
 *
 * Far, C convention. Entry 0D88:0F75. Arguments: [bp+6]:[bp+8] far file
 * name, [bp+0xA]:[bp+0xC] far destination (may be null), [bp+0xE] keep-width
 * byte, [bp+0x10] palette byte, [bp+0x12] picture index.
 *
 * The file is opened (fn_196CF with the mode string at ds:[0x3FBD]); a
 * 4-byte tag is read into [bp-0x12] (NUL at [bp-0xE]); the file seeks to
 * index * 4 + 4, reads a 4-byte offset into [bp-0x16] and seeks there. Tag
 * equal to the string at ds:[0x410D]: nothing more is read. Tag equal to
 * ds:[0x4112]: a 4-byte size goes to [bp-0x1A] and size bytes are read to
 * ds:[0xA240] far + 0xFDEC - size (the end of the work buffer), which becomes
 * the read pointer [bp-8]. Any other tag: an error text is formatted with
 * the format at ds:[0x4117] and passed to fn_0F4FE. The file is closed.
 *
 * From the read pointer: width (SI, [bp-0xA]) and height (DI); a 0x300-byte
 * palette follows, handed to fn_0EC2D when the palette byte is set; width is
 * rounded up to even. fn_0E7C8 writes a header into the work buffer (width,
 * or 0xFFFF when keep-width is set, and height); fn_0EA3E decodes the data
 * (length word, then the stream) into work buffer + 4. With a non-null
 * destination, fn_0E7C8 writes the destination header and fn_04FB8 copies
 * width * height bytes there. Finally, without the Mode X driver, height is
 * compared with 0xC8 (200, screen height); only the flags of that compare
 * reach the caller.
 *
 * The name load_picture is inferred from behavior (no symbols or debug info).
 * fn_0E7F5 is a one-line shim.
 *
 * src/recomp/fn_0E7F5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0E7F5(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0E7F5");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6A)); /* sub sp, 0x6A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0E7F5_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0E7F5_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 0x0); /* cmp word ds:[0x3F60], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0E7F5_00001F;   /* je 0x001F */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C4EE(cpu);                           /* call 0B29:125E */
// L_fn_0E7F5_00001F:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x0); /* cmp byte ss:[bp+0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0E7F5_00002F;   /* je 0x002F */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov si, word es:[bx] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov di, word es:[bx+0x2] */
// L_fn_0E7F5_00002F:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FBD);            /* mov ax, 0x3FBD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint8_t)(0x0)); /* mov byte ss:[bp+-0xE], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19801(cpu);                           /* call 195E:0221 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* push word ss:[bp+-0x16] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19801(cpu);                           /* call 195E:0221 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x410D);            /* mov ax, 0x410D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0E7F5_0000CD;  /* jne 0x00CD */
//     goto L_fn_0E7F5_000157;                  /* jmp 0x0157 */
// L_fn_0E7F5_0000CD:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4112);            /* mov ax, 0x4112 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0E7F5_00012D;  /* jne 0x012D */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0xFDEC);            /* mov ax, 0xFDEC */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)))); /* sub ax, word ss:[bp+-0x1A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov dx, word ds:[0xA242] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov bx, word ds:[0xA240] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* push word ss:[bp+-0x1A] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_0E7F5_000157;                  /* jmp 0x0157 */
// L_fn_0E7F5_00012D:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4117);            /* mov ax, 0x4117 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6A)); /* lea ax, word ss:[bp+-0x6A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6A)); /* lea ax, word ss:[bp+-0x6A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0E7F5_000157:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x2))); /* add word ss:[bp+-0x8], 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov di, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x2))); /* add word ss:[bp+-0x8], 0x2 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0x0); /* cmp byte ss:[bp+0x10], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0E7F5_000192;   /* je 0x0192 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0EC2D(cpu);                           /* call 0x0438 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0E7F5_000192:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x300))); /* add word ss:[bp+-0x8], 0x300 */
//     flags_logic16(cpu, cpu->si & 0x1);       /* test si, 0x1 */
//     if (cc_e(cpu)) goto L_fn_0E7F5_00019E;   /* je 0x019E */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0E7F5_00019E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0E7F5_0001BC;  /* jne 0x01BC */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0E7C8(cpu);                           /* call 0xFFD3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_0E7F5_0001D0;                  /* jmp 0x01D0 */
// L_fn_0E7F5_0001BC:;
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0E7C8(cpu);                           /* call 0xFFD3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_0E7F5_0001D0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x2))); /* add word ss:[bp+-0x8], 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov ax, word ds:[0xA240] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0EA3E(cpu);                           /* call 0x0249 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xC] */
//     if (cc_e(cpu)) goto L_fn_0E7F5_000238;   /* je 0x0238 */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0E7C8(cpu);                           /* call 0xFFD3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->di; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul di */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov ax, word ds:[0xA240] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_0E7F5_000238:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0E7F5_000243;  /* jne 0x0243 */
//     flags_cmp16(cpu, cpu->di, 0xC8);         /* cmp di, 0xC8 */
// L_fn_0E7F5_000243:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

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

#define DG_MODEX_DRIVER  0xA27E
#define DG_WORK_BUF      0xA240   /* far: picture work buffer */
#define WORK_BUF_END     0xFDEC   /* offset where the raw data is placed from the end */
#define PALETTE_BYTES    0x300    /* 256 * 3 */
#define SCREEN_HEIGHT    SCREEN_H /* 200: screen height */

static uint16_t local16(CPU *cpu, uint16_t neg)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg));
}

static void set_local16(CPU *cpu, uint16_t neg, uint16_t v)
{
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v);
}

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_0D88);
    push16(cpu, 0xFFFF);
    fn(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

/* push ss; lea ax, [bp-neg]; push ax */
static void push_local_addr(CPU *cpu, uint16_t neg)
{
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - neg);
    push16(cpu, cpu->ax);
}

static void push_file(CPU *cpu)
{
    push16(cpu, local16(cpu, 0x2));
    push16(cpu, local16(cpu, 0x4));
}

/* fn_19767(local, a, b, file): the read. */
static void read_local(CPU *cpu, uint16_t neg, uint16_t a, uint16_t b)
{
    push_file(cpu);
    cpu->ax = b;
    push16(cpu, cpu->ax);
    cpu->ax = a;
    push16(cpu, cpu->ax);
    push_local_addr(cpu, neg);
    far_call(cpu, fn_19767, 0xC);
}

/* fn_05E49(tag, ds:str): the compare; AX tested. */
static void compare_tag(CPU *cpu, uint16_t str)
{
    push16(cpu, cpu->ds);
    cpu->ax = str;
    push16(cpu, cpu->ax);
    push_local_addr(cpu, 0x12);
    far_call(cpu, fn_05E49, 8);
    flags_logic16(cpu, cpu->ax);
}

/* les bx, [bp-8]; read a word; [bp-8] += 2 */
static uint16_t next_word(CPU *cpu)
{
    cpu->bx = local16(cpu, 0x8);
    cpu->es = local16(cpu, 0x6);
    cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
    return cpu->ax;
}

static void advance(CPU *cpu, uint16_t by)
{
    set_local16(cpu, 0x8, flags_add16(cpu, local16(cpu, 0x8), by));
}

/* fn_0E7C8(buf far, width, height) via push cs / call near. */
static void write_header(CPU *cpu, uint16_t seg, uint16_t off, uint16_t width)
{
    push16(cpu, cpu->di);
    push16(cpu, width);
    push16(cpu, seg);
    push16(cpu, off);
    push16(cpu, SEG_0D88);
    push16(cpu, 0xFFFF);
    fn_0E7C8(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 8);
}

void load_picture(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("load_picture");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6A);  /* [bp-0x6A] message buffer, locals */
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_0D88);

    flags_cmp16(cpu, dsw(cpu, 0x3F60), 0);
    if (dsw(cpu, 0x3F60) != 0)
        far_call(cpu, fn_0C4EE, 0);

    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0);
    if (mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)) != 0) {
        /* Dead loads in the image (SI and DI are reloaded below). */
        cpu->bx = arg16(cpu, 0xA);
        cpu->es = arg16(cpu, 0xC);
        cpu->si = mem_read16(cpu, cpu->es, cpu->bx);
        cpu->di = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2));
    }

    /* Open; [bp-4]:[bp-2] is the file. */
    push16(cpu, cpu->ds);
    cpu->ax = 0x3FBD;
    push16(cpu, cpu->ax);
    push16(cpu, arg16(cpu, 0x8));
    push16(cpu, arg16(cpu, 0x6));
    far_call(cpu, fn_196CF, 8);
    set_local16(cpu, 0x2, cpu->dx);
    set_local16(cpu, 0x4, cpu->ax);

    /* Tag, then the index table entry. */
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    cpu->ax = 4;
    push16(cpu, cpu->ax);
    cpu->ax = 1;
    push16(cpu, cpu->ax);
    push_local_addr(cpu, 0x12);
    far_call(cpu, fn_19767, 0xC);
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), 0);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    cpu->cl = 2;
    cpu->ax = shl16(cpu, arg16(cpu, 0x12), cpu->cl);
    cpu->ax = flags_add16(cpu, cpu->ax, 4);
    cpu->dx = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    push_file(cpu);
    far_call(cpu, fn_19801, 0xA);
    read_local(cpu, 0x16, 4, 1);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, local16(cpu, 0x14));
    push16(cpu, local16(cpu, 0x16));
    push_file(cpu);
    far_call(cpu, fn_19801, 0xA);

    compare_tag(cpu, 0x410D);
    if (cpu->ax != 0) {
        compare_tag(cpu, 0x4112);
        if (cpu->ax == 0) {
            /* Raw data at the end of the work buffer. */
            read_local(cpu, 0x1A, 4, 1);
            cpu->ax = flags_sub16(cpu, WORK_BUF_END, local16(cpu, 0x1A));
            cpu->dx = dsw(cpu, DG_WORK_BUF + 2);
            cpu->bx = dsw(cpu, DG_WORK_BUF);
            cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
            set_local16(cpu, 0x6, cpu->dx);
            set_local16(cpu, 0x8, cpu->bx);
            push_file(cpu);
            cpu->ax = 1;
            push16(cpu, cpu->ax);
            push16(cpu, local16(cpu, 0x1A));
            push16(cpu, cpu->dx);
            push16(cpu, cpu->bx);
            far_call(cpu, fn_19767, 0xC);
        } else {
            /* Unknown tag: format a message and report it. */
            push16(cpu, arg16(cpu, 0x8));
            push16(cpu, arg16(cpu, 0x6));
            push_local_addr(cpu, 0x12);
            push16(cpu, cpu->ds);
            cpu->ax = 0x4117;
            push16(cpu, cpu->ax);
            push_local_addr(cpu, 0x6A);
            far_call(cpu, fn_05BE8, 0x10);
            push_local_addr(cpu, 0x6A);
            far_call(cpu, fn_0F4FE, 4);
        }
    }

    push_file(cpu);
    far_call(cpu, fn_1972E, 4);

    /* Width and height, then the palette. */
    cpu->si = next_word(cpu);
    set_local16(cpu, 0xA, cpu->ax);
    advance(cpu, 2);
    cpu->bx = local16(cpu, 0x8);
    cpu->es = local16(cpu, 0x6);
    cpu->di = mem_read16(cpu, cpu->es, cpu->bx);    /* AX untouched */
    advance(cpu, 2);
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0);
    if (mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)) != 0) {
        push16(cpu, local16(cpu, 0x6));
        push16(cpu, local16(cpu, 0x8));
        push16(cpu, SEG_0D88);                  /* push cs / call near */
        push16(cpu, 0xFFFF);
        fn_0EC2D(cpu);
        cpu->sp = flags_add16(cpu, cpu->sp, 4);
    }
    advance(cpu, PALETTE_BYTES);
    flags_logic16(cpu, cpu->si & 1);
    if (cpu->si & 1)
        cpu->si = inc16(cpu, cpu->si);          /* even width */

    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    cpu->ah = 0;
    flags_logic16(cpu, cpu->ax);
    if (cpu->ax == 0) {
        write_header(cpu, dsw(cpu, DG_WORK_BUF + 2), dsw(cpu, DG_WORK_BUF), local16(cpu, 0xA));
    } else {
        cpu->ax = 0xFFFF;
        write_header(cpu, dsw(cpu, DG_WORK_BUF + 2), dsw(cpu, DG_WORK_BUF), cpu->ax);
    }

    /* Decode: length word, then the stream, into work buffer + 4. */
    (void)next_word(cpu);
    set_local16(cpu, 0xC, cpu->ax);
    advance(cpu, 2);
    push16(cpu, cpu->si);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, local16(cpu, 0xC));
    cpu->ax = flags_add16(cpu, dsw(cpu, DG_WORK_BUF), 4);
    push16(cpu, dsw(cpu, DG_WORK_BUF + 2));
    push16(cpu, cpu->ax);
    push16(cpu, local16(cpu, 0x6));
    push16(cpu, local16(cpu, 0x8));
    push16(cpu, SEG_0D88);
    push16(cpu, 0xFFFF);
    fn_0EA3E(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 0xE);

#ifdef DINO_DYNAMIC_VGA
    if (arg16(cpu, 0xA) == 0 && arg16(cpu, 0xC) == 0
        && local16(cpu, 0xA) == 320 && cpu->di == 200) {
        char pic_name[64];
        uint16_t ns = arg16(cpu, 0x8), no = arg16(cpu, 0x6);
        size_t ni = 0;
        while (ni + 1 < sizeof(pic_name)) {
            uint8_t ch = mem_read8(cpu, ns, (uint16_t)(no + ni));
            pic_name[ni] = (char)ch;
            if (!ch) break;
            ni++;
        }
        pic_name[sizeof(pic_name) - 1] = 0;
        wide_wings_on_picture(pic_name, arg16(cpu, 0x12));
    }
#endif

    /* Optional copy to the destination. */
    cpu->ax = or16(cpu, arg16(cpu, 0xA), arg16(cpu, 0xC));
    if (cpu->ax != 0) {
        write_header(cpu, arg16(cpu, 0xC), arg16(cpu, 0xA), local16(cpu, 0xA));
        cpu->ax = cpu->si;
        {
            int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->di;   /* imul di */
            cpu->ax = (uint16_t)r;
            cpu->dx = (uint16_t)((uint32_t)r >> 16);
            cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
                ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? (FLAG_CF | FLAG_OF) : 0));
        }
        push16(cpu, cpu->ax);
        cpu->ax = flags_add16(cpu, dsw(cpu, DG_WORK_BUF), 4);
        push16(cpu, dsw(cpu, DG_WORK_BUF + 2));
        push16(cpu, cpu->ax);
        cpu->ax = flags_add16(cpu, arg16(cpu, 0xA), 4);
        push16(cpu, arg16(cpu, 0xC));
        push16(cpu, cpu->ax);
        far_call(cpu, fn_04FB8, 0xA);
    }

    /* The image leaves the flags of this compare for the caller. */
    flags_cmp16(cpu, dsw(cpu, DG_MODEX_DRIVER), 0);
    if (dsw(cpu, DG_MODEX_DRIVER) == 0)
        flags_cmp16(cpu, cpu->di, SCREEN_HEIGHT);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0E7F5(CPU *cpu) { load_picture(cpu); }

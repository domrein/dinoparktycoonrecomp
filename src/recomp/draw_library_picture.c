/*
 * draw_library_picture.c - cleaned body of fn_0EC68 (linear 0x0EC68).
 *
 * Far, entry 0D88:13E8. Arguments: [bp+6]/[bp+8] far file name, [bp+0xA]
 * picture index n, [bp+0xC] x, [bp+0xE] y. 19 direct callers (recomp_009,
 * 011, 012, 013), all with add sp, 0xA after.
 *
 * The 195E helpers look like the C runtime file calls: fn_196CF fopen,
 * fn_19767 fread(buf, size, count, f), fn_19801 fseek(f, long, 0),
 * fn_1972E fclose; fn_05E49 strcmp, fn_05BE8 sprintf, fn_017DD the long
 * shift left by CL (DX:AX).
 *
 *   f = fopen(name, ds:0x3FBD)                       [bp-4]/[bp-2]
 *   fread(tag [bp-0x16], 1, 4, f); tag[4] = 0
 *   fread(&count [bp-0x22], 1, 4, f); count = (count << 2) - 1
 *   if (long)n >= count (unsigned compare): return, file left open
 *   fseek(f, n * 4 + 4, 0); fread(&off [bp-0x1A], 4, 1, f); fseek(f, off, 0)
 *   if strcmp(tag, ds:0x4112) == 0:
 *       fread(&size [bp-0x1E], 4, 1, f)
 *       dest = ds:[0xA242]:(ds:[0xA240] + 0xFA00 + 4 - size)   [bp-8]/[bp-6]
 *       fread(dest, size, 1, f)
 *   else:
 *       sprintf(msg [bp-0x78], ds:0x4256, tag, name); fn_0F4FE(msg)
 *   fclose(f)
 *   p = [bp-8]/[bp-6] (uninitialised on the error path, as in the lift)
 *   w = p[0] rounded up to even (SI), [bp-0xE] = p[0]; h = p[1] (DI);
 *   [bp-0x10] = p[0x182] (after a 0x300-byte palette)
 *   fn_0EA3E(p + 0x306, buf + 4, [bp-0x10], 0, w)   (near, same segment)
 *   fn_0E7C8(buf, w, h)                              (near, same segment)
 *   set_plane_stride(0x280)
 *   ds:[0xA27E] ? fn_09729(buf, 0, 0, x, y, [bp-0xE], h, 2)
 *               : fn_0B198(buf, 0, 0, far ds:[0xA0BF], x, y, w, h)
 *   set_plane_stride(0x140)
 *
 * The name draw_library_picture is inferred from behavior (no symbols or debug info).
 * fn_0EC68 is a one-line shim.
 *
 * src/recomp/fn_0EC68_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0EC68(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0EC68");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x78)); /* sub sp, 0x78 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0EC68_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0EC68_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(0x0)); /* mov word ss:[bp+-0x26], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28), (uint16_t)(0xA410)); /* mov word ss:[bp+-0x28], 0xA410 */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x12], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x24], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22)); /* lea ax, word ss:[bp+-0x22] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* mov dx, word ss:[bp+-0x20] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* mov ax, word ss:[bp+-0x22] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_017DD(cpu);                           /* call 0000:17DD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x20], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x22], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)), 0x1))); /* sub word ss:[bp+-0x22], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20)), 0x0, 16))); /* sbb word ss:[bp+-0x20], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* mov ax, word ss:[bp+-0x24] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* cmp dx, word ss:[bp+-0x20] */
//     if (cc_b(cpu)) goto L_fn_0EC68_0000A3;   /* jb 0x00A3 */
//     if (cc_e(cpu)) goto L_fn_0EC68_00009B;   /* je 0x009B */
//     goto L_fn_0EC68_00026D;                  /* jmp 0x026D */
// L_fn_0EC68_00009B:;
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* cmp ax, word ss:[bp+-0x22] */
//     if (cc_b(cpu)) goto L_fn_0EC68_0000A3;   /* jb 0x00A3 */
//     goto L_fn_0EC68_00026D;                  /* jmp 0x026D */
// L_fn_0EC68_0000A3:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* mov ax, word ss:[bp+-0x24] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* push word ss:[bp+-0x18] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* push word ss:[bp+-0x1A] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19801(cpu);                           /* call 195E:0221 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4112);            /* mov ax, 0x4112 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_0EC68_000160;  /* jne 0x0160 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1E)); /* lea ax, word ss:[bp+-0x1E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(0x0)); /* mov word ss:[bp+-0x26], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28), (uint16_t)(0xFA00)); /* mov word ss:[bp+-0x28], 0xFA00 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28)))); /* add dx, word ss:[bp+-0x28] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)))); /* sub dx, word ss:[bp+-0x1E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* push word ss:[bp+-0x1E] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_0EC68_00018A;                  /* jmp 0x018A */
// L_fn_0EC68_000160:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4256);            /* mov ax, 0x4256 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F4FE(cpu);                           /* call 0F0B:044E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_0EC68_00018A:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xC], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     flags_logic16(cpu, cpu->si & 0x1);       /* test si, 0x1 */
//     if (cc_e(cpu)) goto L_fn_0EC68_0001B6;   /* je 0x01B6 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0EC68_0001B6:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x2))); /* add word ss:[bp+-0xC], 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov di, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x2))); /* add word ss:[bp+-0xC], 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x300))); /* add word ss:[bp+-0xC], 0x300 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x2))); /* add word ss:[bp+-0xC], 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov ax, word ds:[0xA240] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0EA3E(cpu);                           /* call 0xFDD6 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0E7C8(cpu);                           /* call 0xFB60 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0EC68_00023D;   /* je 0x023D */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09729(cpu);                           /* call 091D:0559 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     goto L_fn_0EC68_000261;                  /* jmp 0x0261 */
// L_fn_0EC68_00023D:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B198(cpu);                           /* call 091D:1FC8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
// L_fn_0EC68_000261:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_0EC68_00026D:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* fread(ss:[bp+local], size, count, f) as the lift pushes it. */
static void read_local(CPU *cpu, int local, uint16_t a, uint16_t b)
{
    push16(cpu, bp16(cpu, -0x2));
    push16(cpu, bp16(cpu, -0x4));
    cpu->ax = a;
    push16(cpu, cpu->ax);
    cpu->ax = b;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + local);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0D88, fn_19767);
    pop_args(cpu, 0xC);
}

/* add word ss:[bp-0xC], n: advance the picture pointer. */
static void advance_ptr(CPU *cpu, uint16_t n)
{
    set_bp16(cpu, -0xC, flags_add16(cpu, bp16(cpu, -0xC), n));
}

/* les bx, ss:[bp-0xC]; mov ax/di, es:[bx]. */
static uint16_t read_ptr_word(CPU *cpu)
{
    cpu->bx = bp16(cpu, -0xC);
    cpu->es = bp16(cpu, -0xA);
    return mem_read16(cpu, cpu->es, cpu->bx);
}

void draw_library_picture(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("draw_library_picture");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x78);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_0D88);

    set_bp16(cpu, -0x26, 0x0);
    set_bp16(cpu, -0x28, 0xA410);
    push16(cpu, cpu->ds);                           /* f = fopen(name, ds:0x3FBD) */
    cpu->ax = 0x3FBD;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, 0x8));
    push16(cpu, bp16(cpu, 0x6));
    far_call(cpu, SEG_0D88, fn_196CF);
    pop_args(cpu, 0x8);
    set_bp16(cpu, -0x2, cpu->dx);
    set_bp16(cpu, -0x4, cpu->ax);

    push16(cpu, cpu->dx);                           /* fread(tag, 1, 4, f) */
    push16(cpu, cpu->ax);
    cpu->ax = 0x4;
    push16(cpu, cpu->ax);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x16);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0D88, fn_19767);
    pop_args(cpu, 0xC);
    set_bp8(cpu, -0x12, 0x0);                       /* tag[4] = 0 */
    cpu->ax = bp16(cpu, 0xA);
    set_bp16(cpu, -0x24, cpu->ax);                  /* n */
    read_local(cpu, -0x22, 0x4, 0x1);               /* fread(&count, 1, 4, f) */

    cpu->cl = 0x2;                                  /* count = (count << 2) - 1 */
    cpu->dx = bp16(cpu, -0x20);
    cpu->ax = bp16(cpu, -0x22);
    far_call(cpu, SEG_0D88, fn_017DD);
    set_bp16(cpu, -0x20, cpu->dx);
    set_bp16(cpu, -0x22, cpu->ax);
    set_bp16(cpu, -0x22, flags_sub16(cpu, bp16(cpu, -0x22), 0x1));
    set_bp16(cpu, -0x20, flags_sbb(cpu, bp16(cpu, -0x20), 0x0, 16));

    cpu->ax = bp16(cpu, -0x24);                     /* (long)n < count, unsigned */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, bp16(cpu, -0x20));
    int in_range = cc_b(cpu);
    if (!in_range && cc_e(cpu)) {
        flags_cmp16(cpu, cpu->ax, bp16(cpu, -0x22));
        in_range = cc_b(cpu);
    }
    if (in_range) {
        cpu->ax = logic16(cpu, 0);                  /* fseek(f, n * 4 + 4, 0) */
        push16(cpu, cpu->ax);
        cpu->ax = bp16(cpu, -0x24);
        cpu->cl = 0x2;
        cpu->ax = shl16(cpu, cpu->ax, cpu->cl);
        cpu->ax = flags_add16(cpu, cpu->ax, 0x4);
        cpu->dx = logic16(cpu, 0);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, -0x2));
        push16(cpu, bp16(cpu, -0x4));
        far_call(cpu, SEG_0D88, fn_19801);
        pop_args(cpu, 0xA);
        read_local(cpu, -0x1A, 0x1, 0x4);           /* fread(&off, 4, 1, f) */
        cpu->ax = logic16(cpu, 0);                  /* fseek(f, off, 0) */
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, -0x18));
        push16(cpu, bp16(cpu, -0x1A));
        push16(cpu, bp16(cpu, -0x2));
        push16(cpu, bp16(cpu, -0x4));
        far_call(cpu, SEG_0D88, fn_19801);
        pop_args(cpu, 0xA);

        push16(cpu, cpu->ds);                       /* strcmp(tag, ds:0x4112) */
        cpu->ax = 0x4112;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp - 0x16);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_0D88, fn_05E49);
        pop_args(cpu, 0x8);
        cpu->ax = logic16(cpu, cpu->ax);            /* or ax, ax */
        if (cc_e(cpu)) {
            read_local(cpu, -0x1E, 0x1, 0x4);       /* fread(&size, 4, 1, f) */
            set_bp16(cpu, -0x26, 0x0);
            set_bp16(cpu, -0x28, 0xFA00);                   /* fixed 64,000-byte .PIC scratch buffer at ds:[0xA240] */
            cpu->ax = mem_read16(cpu, cpu->ds, 0xA242);   /* dest = end of buffer - size */
            cpu->dx = mem_read16(cpu, cpu->ds, 0xA240);
            cpu->dx = flags_add16(cpu, cpu->dx, bp16(cpu, -0x28));
            cpu->dx = flags_add16(cpu, cpu->dx, 0x4);
            cpu->dx = flags_sub16(cpu, cpu->dx, bp16(cpu, -0x1E));
            set_bp16(cpu, -0x6, cpu->ax);
            set_bp16(cpu, -0x8, cpu->dx);
            push16(cpu, bp16(cpu, -0x2));           /* fread(dest, size, 1, f) */
            push16(cpu, bp16(cpu, -0x4));
            cpu->ax = 0x1;
            push16(cpu, cpu->ax);
            push16(cpu, bp16(cpu, -0x1E));
            push16(cpu, bp16(cpu, -0x6));
            push16(cpu, cpu->dx);
            far_call(cpu, SEG_0D88, fn_19767);
            pop_args(cpu, 0xC);
        } else {
            push16(cpu, bp16(cpu, 0x8));            /* sprintf(msg, ds:0x4256, tag, name) */
            push16(cpu, bp16(cpu, 0x6));
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x16);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ds);
            cpu->ax = 0x4256;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ss);
            cpu->ax = (uint16_t)(cpu->bp - 0x78);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_0D88, fn_05BE8);
            pop_args(cpu, 0x10);
            push16(cpu, cpu->ss);                   /* fn_0F4FE(msg) */
            cpu->ax = (uint16_t)(cpu->bp - 0x78);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_0D88, fn_0F4FE);
            pop_args(cpu, 0x4);
        }
        push16(cpu, bp16(cpu, -0x2));               /* fclose(f) */
        push16(cpu, bp16(cpu, -0x4));
        far_call(cpu, SEG_0D88, fn_1972E);
        pop_args(cpu, 0x4);

        cpu->ax = bp16(cpu, -0x6);                  /* p = dest */
        cpu->dx = bp16(cpu, -0x8);
        set_bp16(cpu, -0xA, cpu->ax);
        set_bp16(cpu, -0xC, cpu->dx);
        cpu->ax = read_ptr_word(cpu);               /* width */
        cpu->si = cpu->ax;
        set_bp16(cpu, -0xE, cpu->ax);
        flags_logic16(cpu, cpu->si & 0x1);          /* test si, 1 */
        if (!cc_e(cpu))
            cpu->si = inc16(cpu, cpu->si);          /* round up to even */
        advance_ptr(cpu, 0x2);
        cpu->di = read_ptr_word(cpu);               /* height */
        advance_ptr(cpu, 0x2);
        advance_ptr(cpu, 0x300);                    /* skip the palette */
        cpu->ax = read_ptr_word(cpu);
        set_bp16(cpu, -0x10, cpu->ax);
        advance_ptr(cpu, 0x2);

        push16(cpu, cpu->si);                       /* fn_0EA3E(p, buf + 4, [bp-0x10], 0, w) */
        cpu->ax = logic16(cpu, 0);
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, -0x10));
        cpu->ax = mem_read16(cpu, cpu->ds, 0xA240);
        cpu->ax = flags_add16(cpu, cpu->ax, 0x4);
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA242));
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, -0xA));
        push16(cpu, bp16(cpu, -0xC));
        far_call(cpu, SEG_0D88, fn_0EA3E);          /* push cs / call near */
        pop_args(cpu, 0xE);
        push16(cpu, cpu->di);                       /* fn_0E7C8(buf, w, h) */
        push16(cpu, cpu->si);
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA242));
        push16(cpu, mem_read16(cpu, cpu->ds, 0xA240));
        far_call(cpu, SEG_0D88, fn_0E7C8);          /* push cs / call near */
        pop_args(cpu, 0x8);

        cpu->ax = WORLD_W;                             /* screen: WORLD_W 640 stride */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_0D88, fn_0B099);          /* set_plane_stride(640) */
        pop_args(cpu, 0x2);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0);
        if (!cc_e(cpu)) {
            cpu->ax = 0x2;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->di);
            push16(cpu, bp16(cpu, -0xE));
            push16(cpu, bp16(cpu, 0xE));
            push16(cpu, bp16(cpu, 0xC));
            cpu->ax = logic16(cpu, 0);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ax);
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA242));
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA240));
            far_call(cpu, SEG_0D88, fn_09729);      /* blit_transparent_to_mode_x */
            pop_args(cpu, 0x12);
        } else {
            push16(cpu, cpu->di);
            push16(cpu, cpu->si);
            push16(cpu, bp16(cpu, 0xE));
            push16(cpu, bp16(cpu, 0xC));
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1));
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF));
            cpu->ax = logic16(cpu, 0);
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ax);
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA242));
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA240));
            far_call(cpu, SEG_0D88, fn_0B198);      /* clipped transparent bitmap blit */
            pop_args(cpu, 0x14);
        }
        cpu->ax = SCREEN_W;                             /* screen: SCREEN_W 320 stride reset */
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_0D88, fn_0B099);          /* set_plane_stride(320) */
        pop_args(cpu, 0x2);
#ifdef DINO_DYNAMIC_VGA
        if (bp16(cpu, -0xE) == 320 && cpu->di == 200) {
            char pic_name[64];
            uint16_t ns = bp16(cpu, 0x8), no = bp16(cpu, 0x6);
            size_t ni = 0;
            while (ni + 1 < sizeof(pic_name)) {
                uint8_t ch = mem_read8(cpu, ns, (uint16_t)(no + ni));
                pic_name[ni] = (char)ch;
                if (!ch) break;
                ni++;
            }
            pic_name[sizeof(pic_name) - 1] = 0;
            wide_wings_on_picture(pic_name, bp16(cpu, 0xA));
        }
#endif
    }
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0EC68(CPU *cpu) { draw_library_picture(cpu); }

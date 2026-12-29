/*
 * load_unc_level_entries.c - cleaned body of fn_0E4CB (linear 0x0E4CB).
 *
 * Far, entry 0D88:0C4B; reached by a near call from load_view_level
 * (fn_0D885) that pushes CS and 0xFFFF, when the level's 4-byte tag is
 * "UNC" (ds:0x407C) rather than "LZST" or "LZSP". Argument: file handle
 * ss:[bp+6]:[bp+8] (far). BP, SI, DI saved; 8 bytes of locals: entry index
 * [bp-2], record cursor [bp-6]:[bp-4] (far), record length [bp-8]. Stack
 * check.
 *
 * The uncompressed counterpart of load_level_entries (fn_0DD23):
 *   - for [bp-2] = ds:[0xA0E2] while [bp-2] <= ds:[0xA0E0] (signed):
 *       load_sprite_control(handle, ds:0x57C + [bp-2] * 0x19) (fn_0E359,
 *       near); [bp-2]++;
 *   - if the level's word ds:0xA1C8[count ds:[0x3F60]] (object data size)
 *     is not 0:
 *       ds:0xA1AA[count] = ds:[0x580C];
 *       handle = alloc_handle(size + 0x10, 0x20, 0, 0) (fn_2EF2B), stored
 *         in ds:0xA0E4 + count*4;
 *       pointer = lock_handle(handle) (fn_2F498), stored in
 *         ds:0xA120 + count*4;
 *       read_file(pointer, 1, size, file) (fn_19767);
 *       cursor = the locked pointer again (re-read);
 *       for DI = 0 while ds:0xA1E6[count] > DI (signed):
 *         length = little-endian word at the cursor; cursor += 2;
 *         object record (DI + ds:0xA1AA[count]) * 0xEA:
 *           far pointer at ds:0xA8F8 = cursor, word at ds:0xA995 = count;
 *         cursor += length; ds:[0x580C]++; ds:0xA16E[count]++; DI++;
 *       ds:0xA18C[count] = ds:[0x580C] - 1.
 *
 * The name load_unc_level_entries is inferred from behavior. fn_0E4CB is
 * a one-line shim.
 *
 * src/recomp/fn_0E4CB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0E4CB(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0E4CB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0E4CB_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0E4CB_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E2)); /* mov ax, word ds:[0xA0E2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     goto L_fn_0E4CB_000038;                  /* jmp 0x0038 */
// L_fn_0E4CB_00001B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x57C)); /* add ax, 0x57C */
//     push16(cpu, cpu->ds);                    /* push ds */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0E359(cpu);                           /* call 0xFE8E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
// L_fn_0E4CB_000038:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA0E0)); /* cmp ax, word ds:[0xA0E0] */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_0E4CB_00001B;  /* jle 0x001B */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38)), 0x0); /* cmp word ds:[bx+-0x5E38], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0E4CB_000051;  /* jne 0x0051 */
//     goto L_fn_0E4CB_000188;                  /* jmp 0x0188 */
// L_fn_0E4CB_000051:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5E56], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38))); /* mov ax, word ds:[bx+-0x5E38] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
//     cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1A), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5F1A], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1C), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5F1C], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1A))); /* push word ds:[bx+-0x5F1A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1C))); /* push word ds:[bx+-0x5F1C] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5EDE], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5EE0], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38))); /* push word ds:[bx+-0x5E38] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE))); /* push word ds:[bx+-0x5EDE] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0))); /* push word ds:[bx+-0x5EE0] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE))); /* mov ax, word ds:[bx+-0x5EDE] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0))); /* mov dx, word ds:[bx+-0x5EE0] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_0E4CB_00016E;                  /* jmp 0x016E */
// L_fn_0E4CB_0000FD:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56)))); /* add ax, word ds:[bx+-0x5E56] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5706), (uint16_t)(cpu->dx)); /* mov word ds:[si+-0x5706], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5708), (uint16_t)(cpu->bx)); /* mov word ds:[si+-0x5708], bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56)))); /* add ax, word ds:[bx+-0x5E56] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov dx, word ds:[0x3F60] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x566B), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x566B], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->ax))); /* add word ss:[bp+-0x6], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x580C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x580C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x580C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x5E92] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0E4CB_00016E:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E1A)), cpu->di); /* cmp word ds:[bx+-0x5E1A], di */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_0E4CB_0000FD;   /* jg 0x00FD */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5E74], ax */
// L_fn_0E4CB_000188:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_FH_OFF      0x6    /* file handle (far) */
#define ARG_FH_SEG      0x8
#define LOCAL_INDEX     (-0x2) /* entry index */
#define LOCAL_CUR_SEG   (-0x4) /* record cursor segment */
#define LOCAL_CUR_OFF   (-0x6) /* record cursor offset */
#define LOCAL_LEN       (-0x8) /* record length */
#define FRAME_LOCALS    0x8
#define LEVEL_COUNT     0x3F60 /* word: current level count */
#define FIRST_ENTRY     0xA0E2 /* word: first entry of the level */
#define LAST_ENTRY      0xA0E0 /* word: last entry of the level */
#define NEXT_OBJECT     0x580C /* word: next object record index */

/* Level tables indexed by LEVEL_COUNT * 2 (or * 4 for far pointers). */
#define LVL_OBJECT_SIZE(bx)   ((uint16_t)((bx) - 0x5E38)) /* ds:0xA1C8 */
#define LVL_FIRST_OBJECT(bx)  ((uint16_t)((bx) - 0x5E56)) /* ds:0xA1AA */
#define LVL_OBJECT_COUNT(bx)  ((uint16_t)((bx) - 0x5E1A)) /* ds:0xA1E6 */
#define LVL_LOADED(bx)        ((uint16_t)((bx) - 0x5E92)) /* ds:0xA16E */
#define LVL_LAST_OBJECT(bx)   ((uint16_t)((bx) - 0x5E74)) /* ds:0xA18C */
#define LVL_HANDLE_OFF(bx)    ((uint16_t)((bx) - 0x5F1C)) /* ds:0xA0E4 */
#define LVL_HANDLE_SEG(bx)    ((uint16_t)((bx) - 0x5F1A)) /* ds:0xA0E6 */
#define LVL_PTR_OFF(bx)       ((uint16_t)((bx) - 0x5EE0)) /* ds:0xA120 */
#define LVL_PTR_SEG(bx)       ((uint16_t)((bx) - 0x5EDE)) /* ds:0xA122 */

/* BX = LEVEL_COUNT * 2, as shl bx, 1. */
#define LEVEL_BX2() do { \
    cpu->bx = mem_read16(cpu, cpu->ds, LEVEL_COUNT); \
    cpu->bx = shl16(cpu, cpu->bx, 0x1); \
} while (0)

/* BX = LEVEL_COUNT * 4, as shl bx, cl with CL = 2. */
#define LEVEL_BX4() do { \
    cpu->bx = mem_read16(cpu, cpu->ds, LEVEL_COUNT); \
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl); \
} while (0)

void load_unc_level_entries(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E4CB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0D88);

    /* Sprite control records of the level's entries. */
    cpu->ax = mem_read16(cpu, cpu->ds, FIRST_ENTRY); /* mov ax, word ds:[0xA0E2] */
    set_bp16(cpu, LOCAL_INDEX, cpu->ax);     /* mov word ss:[bp+-0x2], ax */
    for (;;) {
        cpu->ax = bp16(cpu, LOCAL_INDEX);    /* mov ax, word ss:[bp+-0x2] */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LAST_ENTRY)); /* cmp ax, word ds:[0xA0E0] */
        RECOMP_TICK(cpu);
        if (!cc_le(cpu))                     /* jle 0x001B */
            break;
        cpu->ax = bp16(cpu, LOCAL_INDEX);    /* mov ax, word ss:[bp+-0x2] */
        cpu->dx = 0x19;                      /* mov dx, 0x19 */
        imul16(cpu, cpu->dx);                /* imul dx */
        cpu->ax = flags_add16(cpu, cpu->ax, 0x57C); /* add ax, 0x57C */
        push16(cpu, cpu->ds);                /* push ds */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, bp16(cpu, ARG_FH_SEG));  /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_FH_OFF));  /* push word ss:[bp+0x6] */
        push16(cpu, SEG_0D88);               /* push cs */
        near_call(cpu, fn_0E359);            /* call 0xFE8E */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */
        set_bp16(cpu, LOCAL_INDEX, inc16(cpu, bp16(cpu, LOCAL_INDEX))); /* inc word ss:[bp+-0x2] */
    }

    LEVEL_BX2();
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LVL_OBJECT_SIZE(cpu->bx)), 0x0); /* cmp word ds:[bx+-0x5E38], 0x0 */
    if (cc_ne(cpu)) {
        /* Object data of the level. */
        LEVEL_BX2();
        cpu->ax = mem_read16(cpu, cpu->ds, NEXT_OBJECT); /* mov ax, word ds:[0x580C] */
        mem_write16(cpu, cpu->ds, LVL_FIRST_OBJECT(cpu->bx), cpu->ax); /* mov word ds:[bx+-0x5E56], ax */
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
        cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->dx);                /* push dx */
        cpu->ax = 0x20;                      /* mov ax, 0x20 */
        push16(cpu, cpu->ax);                /* push ax */
        LEVEL_BX2();
        cpu->ax = mem_read16(cpu, cpu->ds, LVL_OBJECT_SIZE(cpu->bx)); /* mov ax, word ds:[bx+-0x5E38] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = flags_add16(cpu, cpu->ax, 0x10); /* add ax, 0x10 */
        cpu->dx = (uint16_t)flags_adc(cpu, cpu->dx, 0x0, 16); /* adc dx, 0x0 */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_0D88, fn_2EF2B);    /* call 2EE1:011B */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        cpu->cl = 0x2;                       /* mov cl, 0x2 */
        LEVEL_BX4();
        mem_write16(cpu, cpu->ds, LVL_HANDLE_SEG(cpu->bx), cpu->dx); /* mov word ds:[bx+-0x5F1A], dx */
        mem_write16(cpu, cpu->ds, LVL_HANDLE_OFF(cpu->bx), cpu->ax); /* mov word ds:[bx+-0x5F1C], ax */
        LEVEL_BX4();
        push16(cpu, mem_read16(cpu, cpu->ds, LVL_HANDLE_SEG(cpu->bx))); /* push word ds:[bx+-0x5F1A] */
        push16(cpu, mem_read16(cpu, cpu->ds, LVL_HANDLE_OFF(cpu->bx))); /* push word ds:[bx+-0x5F1C] */
        far_call(cpu, SEG_0D88, fn_2F498);    /* call 2EE1:0688 */
        pop_args(cpu, 0x4);                  /* add sp, 0x4 */
        cpu->cl = 0x2;                       /* mov cl, 0x2 */
        LEVEL_BX4();
        mem_write16(cpu, cpu->ds, LVL_PTR_SEG(cpu->bx), cpu->dx); /* mov word ds:[bx+-0x5EDE], dx */
        mem_write16(cpu, cpu->ds, LVL_PTR_OFF(cpu->bx), cpu->ax); /* mov word ds:[bx+-0x5EE0], ax */
        push16(cpu, bp16(cpu, ARG_FH_SEG));  /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_FH_OFF));  /* push word ss:[bp+0x6] */
        LEVEL_BX2();
        push16(cpu, mem_read16(cpu, cpu->ds, LVL_OBJECT_SIZE(cpu->bx))); /* push word ds:[bx+-0x5E38] */
        cpu->ax = 0x1;                       /* mov ax, 0x1 */
        push16(cpu, cpu->ax);                /* push ax */
        LEVEL_BX4();
        push16(cpu, mem_read16(cpu, cpu->ds, LVL_PTR_SEG(cpu->bx))); /* push word ds:[bx+-0x5EDE] */
        push16(cpu, mem_read16(cpu, cpu->ds, LVL_PTR_OFF(cpu->bx))); /* push word ds:[bx+-0x5EE0] */
        far_call(cpu, SEG_0D88, fn_19767);    /* call 195E:0187 */
        pop_args(cpu, 0xC);                  /* add sp, 0xC */
        cpu->cl = 0x2;                       /* mov cl, 0x2 */
        LEVEL_BX4();
        cpu->ax = mem_read16(cpu, cpu->ds, LVL_PTR_SEG(cpu->bx)); /* mov ax, word ds:[bx+-0x5EDE] */
        cpu->dx = mem_read16(cpu, cpu->ds, LVL_PTR_OFF(cpu->bx)); /* mov dx, word ds:[bx+-0x5EE0] */
        set_bp16(cpu, LOCAL_CUR_SEG, cpu->ax); /* mov word ss:[bp+-0x4], ax */
        set_bp16(cpu, LOCAL_CUR_OFF, cpu->dx); /* mov word ss:[bp+-0x6], dx */
        cpu->di = logic16(cpu, cpu->di ^ cpu->di); /* xor di, di */

        for (;;) {
            LEVEL_BX2();
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LVL_OBJECT_COUNT(cpu->bx)), cpu->di); /* cmp word ds:[bx+-0x5E1A], di */
            RECOMP_TICK(cpu);
            if (!cc_g(cpu))                  /* jg 0x00FD */
                break;
            /* Little-endian length word. */
            cpu->bx = bp16(cpu, LOCAL_CUR_OFF); /* les bx, word ss:[bp+-0x6] */
            cpu->es = bp16(cpu, LOCAL_CUR_SEG);
            cpu->al = mem_read8(cpu, cpu->es, cpu->bx); /* mov al, byte es:[bx] */
            cpu->ah = 0x0;                   /* mov ah, 0x0 */
            set_bp16(cpu, LOCAL_LEN, cpu->ax); /* mov word ss:[bp+-0x8], ax */
            set_bp16(cpu, LOCAL_CUR_OFF, inc16(cpu, bp16(cpu, LOCAL_CUR_OFF))); /* inc word ss:[bp+-0x6] */
            cpu->bx = bp16(cpu, LOCAL_CUR_OFF); /* les bx, word ss:[bp+-0x6] */
            cpu->es = bp16(cpu, LOCAL_CUR_SEG);
            cpu->al = mem_read8(cpu, cpu->es, cpu->bx); /* mov al, byte es:[bx] */
            cpu->ah = 0x0;                   /* mov ah, 0x0 */
            cpu->cl = 0x8;                   /* mov cl, 0x8 */
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
            set_bp16(cpu, LOCAL_LEN, flags_add16(cpu, bp16(cpu, LOCAL_LEN), cpu->ax)); /* add word ss:[bp+-0x8], ax */
            set_bp16(cpu, LOCAL_CUR_OFF, inc16(cpu, bp16(cpu, LOCAL_CUR_OFF))); /* inc word ss:[bp+-0x6] */

            /* Object record: pointer to the record data, then the level. */
            LEVEL_BX2();
            cpu->ax = cpu->di;               /* mov ax, di */
            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LVL_FIRST_OBJECT(cpu->bx))); /* add ax, word ds:[bx+-0x5E56] */
            cpu->dx = 0xEA;                  /* mov dx, 0xEA */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dx = bp16(cpu, LOCAL_CUR_SEG); /* mov dx, word ss:[bp+-0x4] */
            cpu->bx = bp16(cpu, LOCAL_CUR_OFF); /* mov bx, word ss:[bp+-0x6] */
            cpu->si = cpu->ax;               /* mov si, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5706), cpu->dx); /* mov word ds:[si+-0x5706], dx */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5708), cpu->bx); /* mov word ds:[si+-0x5708], bx */
            LEVEL_BX2();
            cpu->ax = cpu->di;               /* mov ax, di */
            cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LVL_FIRST_OBJECT(cpu->bx))); /* add ax, word ds:[bx+-0x5E56] */
            cpu->dx = 0xEA;                  /* mov dx, 0xEA */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dx = mem_read16(cpu, cpu->ds, LEVEL_COUNT); /* mov dx, word ds:[0x3F60] */
            cpu->bx = cpu->ax;               /* mov bx, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x566B), cpu->dx); /* mov word ds:[bx+-0x566B], dx */

            cpu->ax = bp16(cpu, LOCAL_LEN);  /* mov ax, word ss:[bp+-0x8] */
            set_bp16(cpu, LOCAL_CUR_OFF, flags_add16(cpu, bp16(cpu, LOCAL_CUR_OFF), cpu->ax)); /* add word ss:[bp+-0x6], ax */
            mem_write16(cpu, cpu->ds, NEXT_OBJECT, inc16(cpu, mem_read16(cpu, cpu->ds, NEXT_OBJECT))); /* inc word ds:[0x580C] */
            LEVEL_BX2();
            mem_write16(cpu, cpu->ds, LVL_LOADED(cpu->bx), inc16(cpu, mem_read16(cpu, cpu->ds, LVL_LOADED(cpu->bx)))); /* inc word ds:[bx+-0x5E92] */
            cpu->di = inc16(cpu, cpu->di);   /* inc di */
        }
        LEVEL_BX2();
        cpu->ax = mem_read16(cpu, cpu->ds, NEXT_OBJECT); /* mov ax, word ds:[0x580C] */
        cpu->ax = dec16(cpu, cpu->ax);       /* dec ax */
        mem_write16(cpu, cpu->ds, LVL_LAST_OBJECT(cpu->bx), cpu->ax); /* mov word ds:[bx+-0x5E74], ax */
    }

    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0E4CB: address shim for existing call sites. */
void fn_0E4CB(CPU *cpu) { load_unc_level_entries(cpu); }

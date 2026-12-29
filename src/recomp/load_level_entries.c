/*
 * load_level_entries.c - cleaned body of fn_0DD23 (linear 0x0DD23).
 *
 * Far, entry 0D88:04A3; reached by near calls from load_view_level
 * (fn_0D885) that push CS and 0xFFFF. Arguments: file handle
 * [bp+6]:[bp+8] and file name [bp+0xA]:[bp+0xC]. BP, SI, DI saved; 0x62
 * bytes of locals: message buffer [bp-0x62], and the read cursor and
 * remaining byte count of the buffered reader. Stack check.
 *
 * Loads the 0x19-byte font / shape entries (and the level's object
 * records) of a view level through the buffered reader fn_083BA, which
 * reads into the offscreen buffer ds:[0xA242]:ds:[0xA240] and returns
 * the bytes left in it (DX:AX):
 *   - cursor [bp-2]:[bp-4] = the buffer pointer, remaining [bp-6]:[bp-8]
 *     = 0; first read fn_083BA(handle, 0, 0, buffer, 0);
 *   - for DI = ds:[0xA0E2] while DI <= ds:[0xA0E0] (signed):
 *       if remaining < 0x10 (unsigned 32-bit): move the remaining bytes
 *         to the start of the buffer (fn_05071) and read more after them;
 *       copy 0x10 header bytes to ds:0xA15C (fn_04FB8); advance the
 *         cursor by 0x10 and subtract 0x10 from remaining;
 *       copy the header into entry DI (ds:0x57C + DI*0x19): +0 word,
 *         +2 byte, +3 word, +5 word, +7 byte, +8 byte, +0x11 word
 *         (ds:[0xA168]), +0x13 word (ds:[0xA16A]);
 *       [bp-0xA] = ds:[0xA168] + ds:[0xA16A];
 *       if remaining < [bp-0xA] + 8 (signed compare of the sum + 8):
 *         compact the buffer and read more;
 *       fn_05BE8(buffer, ds:0x40AA, DI, name) formats a message;
 *       entry handle +0x15 = alloc_handle([bp-0xA], 0, 0x20, 0, 0);
 *       pointer = lock_handle(handle); entry +0xD and +9 = pointer;
 *       entry +0xD += ds:[0xA168];
 *       copy ds:[0xA168] bytes from the cursor to entry +9, then
 *         ds:[0xA16A] bytes to entry +0xD, advancing the cursor and
 *         reducing remaining;
 *       if byte ds:[0x3C4A] (video mode) == 2: entry +0x13 = [bp-0xA];
 *       unlock_handle(entry handle);
 *   - if remaining < the level's word ds:0xA1C8[count ds:[0x3F60]]
 *     (signed): compact and read more;
 *   - if that word is not 0: ds:0xA1AA[count] = ds:[0x580C]; allocate
 *     word + 0x10 bytes, lock it into ds:0xA120 + count*4; copy the word
 *     bytes there; for each of ds:0xA1E6[count] records (signed): read a
 *     little-endian length word, store the pointer to the record data in
 *     object record ds:0xA8F8[i + ds:0xA1AA[count]] +0, store the level
 *     count in its word +0x95, skip the length, ds:[0x580C]++ and
 *     ds:0xA16E[count]++; then ds:0xA18C[count] = ds:[0x580C] - 1.
 *
 * The name load_level_entries is inferred from behavior. fn_0DD23 is a
 * one-line shim.
 *
 * src/recomp/fn_0DD23_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0DD23(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0DD23");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x62)); /* sub sp, 0x62 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0DD23_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0DD23_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_083BA(cpu);                           /* call 07D2:069A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E2)); /* mov di, word ds:[0xA0E2] */
//     goto L_fn_0DD23_0002F4;                  /* jmp 0x02F4 */
// L_fn_0DD23_000051:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
//     if (cc_a(cpu)) goto L_fn_0DD23_0000B4;   /* ja 0x00B4 */
//     if (cc_b(cpu)) goto L_fn_0DD23_00005F;   /* jb 0x005F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x10); /* cmp word ss:[bp+-0x8], 0x10 */
//     if (cc_ae(cpu)) goto L_fn_0DD23_0000B4;  /* jae 0x00B4 */
// L_fn_0DD23_00005F:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05071(cpu);                           /* call 0000:5071 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* add dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_083BA(cpu);                           /* call 07D2:069A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_0DD23_0000B4:;
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA15C);            /* mov ax, 0xA15C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x10))); /* add word ss:[bp+-0x4], 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x10))); /* sub word ss:[bp+-0x8], 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0, 16))); /* sbb word ss:[bp+-0x6], 0x0 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA15C)); /* mov dx, word ds:[0xA15C] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57C), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x57C], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA15E)); /* mov dl, byte ds:[0xA15E] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57E), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+0x57E], dl */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA160)); /* mov dx, word ds:[0xA160] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x57F), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x57F], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA162)); /* mov dx, word ds:[0xA162] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x581), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x581], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA164)); /* mov dl, byte ds:[0xA164] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x583), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+0x583], dl */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA166)); /* mov dl, byte ds:[0xA166] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x584), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+0x584], dl */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov dx, word ds:[0xA168] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58D), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x58D], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov dx, word ds:[0xA16A] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58F), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x58F], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp dx, word ss:[bp+-0x6] */
//     if (cc_b(cpu)) goto L_fn_0DD23_0001CD;   /* jb 0x01CD */
//     if (cc_a(cpu)) goto L_fn_0DD23_000180;   /* ja 0x0180 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
//     if (cc_be(cpu)) goto L_fn_0DD23_0001CD;  /* jbe 0x01CD */
// L_fn_0DD23_000180:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05071(cpu);                           /* call 0000:5071 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* add ax, word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_083BA(cpu);                           /* call 07D2:069A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
// L_fn_0DD23_0001CD:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x40AA);            /* mov ax, 0x40AA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x62)); /* lea ax, word ss:[bp+-0x62] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x593], ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x591], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593))); /* push word ds:[bx+0x593] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591))); /* push word ds:[bx+0x591] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58B), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x58B], ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x589], dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x587), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x587], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x585), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x585], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589)), cpu->ax))); /* add word ds:[bx+0x589], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x587))); /* push word ds:[bx+0x587] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x585))); /* push word ds:[bx+0x585] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* sub word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* sbb word ss:[bp+-0x6], dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA16A)); /* push word ds:[0xA16A] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58B))); /* push word ds:[bx+0x58B] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589))); /* push word ds:[bx+0x589] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov ax, word ds:[0xA16A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* sub word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* sbb word ss:[bp+-0x6], dx */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_0DD23_0002DA;  /* jne 0x02DA */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58F), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x58F], dx */
// L_fn_0DD23_0002DA:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593))); /* push word ds:[bx+0x593] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591))); /* push word ds:[bx+0x591] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0DD23_0002F4:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0xA0E0)); /* cmp di, word ds:[0xA0E0] */
//     if (cc_g(cpu)) goto L_fn_0DD23_0002FD;   /* jg 0x02FD */
//     RECOMP_TICK(cpu);
//     goto L_fn_0DD23_000051;                  /* jmp 0x0051 */
// L_fn_0DD23_0002FD:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38))); /* mov ax, word ds:[bx+-0x5E38] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp dx, word ss:[bp+-0x6] */
//     if (cc_b(cpu)) goto L_fn_0DD23_00035C;   /* jb 0x035C */
//     if (cc_a(cpu)) goto L_fn_0DD23_000314;   /* ja 0x0314 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
//     if (cc_be(cpu)) goto L_fn_0DD23_00035C;  /* jbe 0x035C */
// L_fn_0DD23_000314:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05071(cpu);                           /* call 0000:5071 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* add dx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_083BA(cpu);                           /* call 07D2:069A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
// L_fn_0DD23_00035C:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38)), 0x0); /* cmp word ds:[bx+-0x5E38], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0DD23_00036C;  /* jne 0x036C */
//     goto L_fn_0DD23_0004AC;                  /* jmp 0x04AC */
// L_fn_0DD23_00036C:;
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
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38))); /* push word ds:[bx+-0x5E38] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE))); /* push word ds:[bx+-0x5EDE] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0))); /* push word ds:[bx+-0x5EE0] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE))); /* mov ax, word ds:[bx+-0x5EDE] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0))); /* mov dx, word ds:[bx+-0x5EE0] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
//     goto L_fn_0DD23_00048C;                  /* jmp 0x048C */
// L_fn_0DD23_000417:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), cpu->ax))); /* add word ss:[bp+-0x12], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56)))); /* add ax, word ds:[bx+-0x5E56] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov bx, word ss:[bp+-0xE] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5706), (uint16_t)(cpu->dx)); /* mov word ds:[si+-0x5706], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x5708), (uint16_t)(cpu->bx)); /* mov word ds:[si+-0x5708], bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56)))); /* add ax, word ds:[bx+-0x5E56] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov dx, word ds:[0x3F60] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x566B), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x566B], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), cpu->ax))); /* add word ss:[bp+-0xE], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x580C, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x580C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x580C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x5E92] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
// L_fn_0DD23_00048C:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E1A))); /* mov ax, word ds:[bx+-0x5E1A] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
//     if (cc_le(cpu)) goto L_fn_0DD23_00049E;  /* jle 0x049E */
//     RECOMP_TICK(cpu);
//     goto L_fn_0DD23_000417;                  /* jmp 0x0417 */
// L_fn_0DD23_00049E:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5E74], ax */
// L_fn_0DD23_0004AC:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void load_level_entries(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DD23");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x62)); /* sub sp, 0x62 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0D88);
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
    set_bp16(cpu, - 0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    set_bp16(cpu, - 0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
    set_bp16(cpu, - 0x6, 0x0); /* mov word ss:[bp+-0x6], 0x0 */
    set_bp16(cpu, - 0x8, 0x0); /* mov word ss:[bp+-0x8], 0x0 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, bp16(cpu, + 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, + 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_0D88, fn_083BA);                           /* call 07D2:069A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    set_bp16(cpu, - 0x6, cpu->dx); /* mov word ss:[bp+-0x6], dx */
    set_bp16(cpu, - 0x8, cpu->ax); /* mov word ss:[bp+-0x8], ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E2)); /* mov di, word ds:[0xA0E2] */
    for (;;) {
        flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0xA0E0)); /* cmp di, word ds:[0xA0E0] */
        if (cc_g(cpu))                       /* jg 0x02FD */
            break;
        RECOMP_TICK(cpu);
        flags_cmp16(cpu, bp16(cpu, - 0x6), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (!cc_a(cpu)) {                        /* ja 0x00B4: remaining > 0xFFFF */
        int refill = 0;
        if (cc_b(cpu))                       /* jb 0x005F: never, high word < 0 */
            refill = 1;
        else {
            flags_cmp16(cpu, bp16(cpu, - 0x8), 0x10); /* cmp word ss:[bp+-0x8], 0x10 */
        refill = !cc_ae(cpu);            /* jae 0x00B4 */
        }
        if (refill) {
            push16(cpu, bp16(cpu, - 0x8)); /* push word ss:[bp+-0x8] */
            push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
            push16(cpu, bp16(cpu, - 0x4)); /* push word ss:[bp+-0x4] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
            far_call(cpu, SEG_0D88, fn_05071);                           /* call 0000:5071 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
            cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, bp16(cpu, - 0x8))); /* add dx, word ss:[bp+-0x8] */
            set_bp16(cpu, - 0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
            set_bp16(cpu, - 0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
            push16(cpu, bp16(cpu, - 0x8)); /* push word ss:[bp+-0x8] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
            cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, bp16(cpu, + 0x8)); /* push word ss:[bp+0x8] */
            push16(cpu, bp16(cpu, + 0x6)); /* push word ss:[bp+0x6] */
            far_call(cpu, SEG_0D88, fn_083BA);                           /* call 07D2:069A */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
            set_bp16(cpu, - 0x6, cpu->dx); /* mov word ss:[bp+-0x6], dx */
            set_bp16(cpu, - 0x8, cpu->ax); /* mov word ss:[bp+-0x8], ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
            set_bp16(cpu, - 0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
            set_bp16(cpu, - 0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
        }
    }
    cpu->ax = 0x10;              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, - 0x4)); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = 0xA15C;            /* mov ax, 0xA15C */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_04FB8);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    set_bp16(cpu, - 0x4, (uint16_t)(flags_add16(cpu, bp16(cpu, - 0x4), 0x10))); /* add word ss:[bp+-0x4], 0x10 */
    set_bp16(cpu, - 0x8, (uint16_t)(flags_sub16(cpu, bp16(cpu, - 0x8), 0x10))); /* sub word ss:[bp+-0x8], 0x10 */
    set_bp16(cpu, - 0x6, (uint16_t)(flags_sbb(cpu, bp16(cpu, - 0x6), 0x0, 16))); /* sbb word ss:[bp+-0x6], 0x0 */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA15C)); /* mov dx, word ds:[0xA15C] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x57C, cpu->dx); /* mov word ds:[bx+0x57C], dx */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA15E)); /* mov dl, byte ds:[0xA15E] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, cpu->bx + 0x57E, cpu->dl); /* mov byte ds:[bx+0x57E], dl */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA160)); /* mov dx, word ds:[0xA160] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x57F, cpu->dx); /* mov word ds:[bx+0x57F], dx */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA162)); /* mov dx, word ds:[0xA162] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x581, cpu->dx); /* mov word ds:[bx+0x581], dx */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA164)); /* mov dl, byte ds:[0xA164] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, cpu->bx + 0x583, cpu->dl); /* mov byte ds:[bx+0x583], dl */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xA166)); /* mov dl, byte ds:[0xA166] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write8(cpu, cpu->ds, cpu->bx + 0x584, cpu->dl); /* mov byte ds:[bx+0x584], dl */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov dx, word ds:[0xA168] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x58D, cpu->dx); /* mov word ds:[bx+0x58D], dx */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov dx, word ds:[0xA16A] */
    cpu->bx = cpu->ax;           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x58F, cpu->dx); /* mov word ds:[bx+0x58F], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
    set_bp16(cpu, - 0xA, cpu->ax); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16A))); /* add ax, word ds:[0xA16A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, bp16(cpu, - 0x6)); /* cmp dx, word ss:[bp+-0x6] */
    if (!cc_b(cpu)) {                        /* jb 0x01CD */
        int refill;
        if (cc_a(cpu))                       /* ja 0x0180 */
            refill = 1;
        else {
            flags_cmp16(cpu, cpu->ax, bp16(cpu, - 0x8)); /* cmp ax, word ss:[bp+-0x8] */
            refill = !cc_be(cpu);            /* jbe 0x01CD */
        }
        if (refill) {
            push16(cpu, bp16(cpu, - 0x8)); /* push word ss:[bp+-0x8] */
            push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
            push16(cpu, bp16(cpu, - 0x4)); /* push word ss:[bp+-0x4] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
            far_call(cpu, SEG_0D88, fn_05071);                           /* call 0000:5071 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
            set_bp16(cpu, - 0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
            set_bp16(cpu, - 0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
            push16(cpu, bp16(cpu, - 0x8)); /* push word ss:[bp+-0x8] */
            cpu->ax = (uint16_t)(bp16(cpu, - 0x4)); /* mov ax, word ss:[bp+-0x4] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, - 0x8))); /* add ax, word ss:[bp+-0x8] */
            push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
            cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, bp16(cpu, + 0x8)); /* push word ss:[bp+0x8] */
            push16(cpu, bp16(cpu, + 0x6)); /* push word ss:[bp+0x6] */
            far_call(cpu, SEG_0D88, fn_083BA);                           /* call 07D2:069A */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
            set_bp16(cpu, - 0x6, cpu->dx); /* mov word ss:[bp+-0x6], dx */
            set_bp16(cpu, - 0x8, cpu->ax); /* mov word ss:[bp+-0x8], ax */
        }
    }
    push16(cpu, bp16(cpu, + 0xC)); /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, + 0xA)); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = 0x40AA;            /* mov ax, 0x40AA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x62)); /* lea ax, word ss:[bp+-0x62] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_05BE8);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = 0x20;              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, - 0xA)); /* push word ss:[bp+-0xA] */
    far_call(cpu, SEG_0D88, fn_2EF2B);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->bx = 0x19;              /* mov bx, 0x19 */
    push16(cpu, cpu->dx);                    /* push dx */
    imul16(cpu, cpu->bx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x593, cpu->ax); /* mov word ds:[bx+0x593], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x591, cpu->ax); /* mov word ds:[bx+0x591], ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x593)); /* push word ds:[bx+0x593] */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x591)); /* push word ds:[bx+0x591] */
    far_call(cpu, SEG_0D88, fn_2F498);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->bx = 0x19;              /* mov bx, 0x19 */
    push16(cpu, cpu->dx);                    /* push dx */
    imul16(cpu, cpu->bx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x58B, cpu->ax); /* mov word ds:[bx+0x58B], ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x589, cpu->dx); /* mov word ds:[bx+0x589], dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->bx = 0x19;              /* mov bx, 0x19 */
    push16(cpu, cpu->dx);                    /* push dx */
    imul16(cpu, cpu->bx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x587, cpu->dx); /* mov word ds:[bx+0x587], dx */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x585, cpu->ax); /* mov word ds:[bx+0x585], ax */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    mem_write16(cpu, cpu->ds, cpu->bx + 0x589, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x589), cpu->ax))); /* add word ds:[bx+0x589], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, - 0x4)); /* push word ss:[bp+-0x4] */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x587)); /* push word ds:[bx+0x587] */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x585)); /* push word ds:[bx+0x585] */
    far_call(cpu, SEG_0D88, fn_04FB8);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA168)); /* mov ax, word ds:[0xA168] */
    set_bp16(cpu, - 0x4, (uint16_t)(flags_add16(cpu, bp16(cpu, - 0x4), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    set_bp16(cpu, - 0x8, (uint16_t)(flags_sub16(cpu, bp16(cpu, - 0x8), cpu->ax))); /* sub word ss:[bp+-0x8], ax */
    set_bp16(cpu, - 0x6, (uint16_t)(flags_sbb(cpu, bp16(cpu, - 0x6), cpu->dx, 16))); /* sbb word ss:[bp+-0x6], dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA16A)); /* push word ds:[0xA16A] */
    push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, - 0x4)); /* push word ss:[bp+-0x4] */
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x58B)); /* push word ds:[bx+0x58B] */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x589)); /* push word ds:[bx+0x589] */
    far_call(cpu, SEG_0D88, fn_04FB8);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16A)); /* mov ax, word ds:[0xA16A] */
    set_bp16(cpu, - 0x4, (uint16_t)(flags_add16(cpu, bp16(cpu, - 0x4), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    set_bp16(cpu, - 0x8, (uint16_t)(flags_sub16(cpu, bp16(cpu, - 0x8), cpu->ax))); /* sub word ss:[bp+-0x8], ax */
    set_bp16(cpu, - 0x6, (uint16_t)(flags_sbb(cpu, bp16(cpu, - 0x6), cpu->dx, 16))); /* sbb word ss:[bp+-0x6], dx */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_e(cpu)) {                         /* jne 0x02DA */
        cpu->ax = cpu->di;           /* mov ax, di */
        cpu->dx = 0x19;              /* mov dx, 0x19 */
        imul16(cpu, cpu->dx);
        cpu->dx = (uint16_t)(bp16(cpu, - 0xA)); /* mov dx, word ss:[bp+-0xA] */
        cpu->bx = cpu->ax;           /* mov bx, ax */
        mem_write16(cpu, cpu->ds, cpu->bx + 0x58F, cpu->dx); /* mov word ds:[bx+0x58F], dx */
    }
    cpu->ax = cpu->di;           /* mov ax, di */
    cpu->dx = 0x19;              /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x593)); /* push word ds:[bx+0x593] */
    push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx + 0x591)); /* push word ds:[bx+0x591] */
    far_call(cpu, SEG_0D88, fn_2F5A7);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->di = inc16(cpu, cpu->di); /* inc di */
    }
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx - 0x5E38)); /* mov ax, word ds:[bx+-0x5E38] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    flags_cmp16(cpu, cpu->dx, bp16(cpu, - 0x6)); /* cmp dx, word ss:[bp+-0x6] */
    if (!cc_b(cpu)) {                        /* jb 0x035C */
        int refill;
        if (cc_a(cpu))                       /* ja 0x0314 */
            refill = 1;
        else {
            flags_cmp16(cpu, cpu->ax, bp16(cpu, - 0x8)); /* cmp ax, word ss:[bp+-0x8] */
            refill = !cc_be(cpu);            /* jbe 0x035C */
        }
        if (refill) {
            push16(cpu, bp16(cpu, - 0x8)); /* push word ss:[bp+-0x8] */
            push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
            push16(cpu, bp16(cpu, - 0x4)); /* push word ss:[bp+-0x4] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
            push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
            far_call(cpu, SEG_0D88, fn_05071);                           /* call 0000:5071 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA242)); /* mov ax, word ds:[0xA242] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA240)); /* mov dx, word ds:[0xA240] */
            cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, bp16(cpu, - 0x8))); /* add dx, word ss:[bp+-0x8] */
            set_bp16(cpu, - 0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
            set_bp16(cpu, - 0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
            push16(cpu, bp16(cpu, - 0x8)); /* push word ss:[bp+-0x8] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
            cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, bp16(cpu, + 0x8)); /* push word ss:[bp+0x8] */
            push16(cpu, bp16(cpu, + 0x6)); /* push word ss:[bp+0x6] */
            far_call(cpu, SEG_0D88, fn_083BA);                           /* call 07D2:069A */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
            set_bp16(cpu, - 0x6, cpu->dx); /* mov word ss:[bp+-0x6], dx */
            set_bp16(cpu, - 0x8, cpu->ax); /* mov word ss:[bp+-0x8], ax */
        }
    }
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, cpu->bx - 0x5E38), 0x0); /* cmp word ds:[bx+-0x5E38], 0x0 */
    if (cc_ne(cpu)) {                        /* jne 0x036C; else jmp 0x04AC */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
        mem_write16(cpu, cpu->ds, cpu->bx - 0x5E56, cpu->ax); /* mov word ds:[bx+-0x5E56], ax */
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
        cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = 0x20;              /* mov ax, 0x20 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx - 0x5E38)); /* mov ax, word ds:[bx+-0x5E38] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
        cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_0D88, fn_2EF2B);                           /* call 2EE1:011B */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->cl = 0x2;                /* mov cl, 0x2 */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
        mem_write16(cpu, cpu->ds, cpu->bx - 0x5F1A, cpu->dx); /* mov word ds:[bx+-0x5F1A], dx */
        mem_write16(cpu, cpu->ds, cpu->bx - 0x5F1C, cpu->ax); /* mov word ds:[bx+-0x5F1C], ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx - 0x5F1A)); /* push word ds:[bx+-0x5F1A] */
        push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx - 0x5F1C)); /* push word ds:[bx+-0x5F1C] */
        far_call(cpu, SEG_0D88, fn_2F498);                           /* call 2EE1:0688 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->cl = 0x2;                /* mov cl, 0x2 */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
        mem_write16(cpu, cpu->ds, cpu->bx - 0x5EDE, cpu->dx); /* mov word ds:[bx+-0x5EDE], dx */
        mem_write16(cpu, cpu->ds, cpu->bx - 0x5EE0, cpu->ax); /* mov word ds:[bx+-0x5EE0], ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx - 0x5E38)); /* push word ds:[bx+-0x5E38] */
        push16(cpu, bp16(cpu, - 0x2)); /* push word ss:[bp+-0x2] */
        push16(cpu, bp16(cpu, - 0x4)); /* push word ss:[bp+-0x4] */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx - 0x5EDE)); /* push word ds:[bx+-0x5EDE] */
        push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx - 0x5EE0)); /* push word ds:[bx+-0x5EE0] */
        far_call(cpu, SEG_0D88, fn_04FB8);                           /* call 0000:4FB8 */
        cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->cl = 0x2;                /* mov cl, 0x2 */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx - 0x5EDE)); /* mov ax, word ds:[bx+-0x5EDE] */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx - 0x5EE0)); /* mov dx, word ds:[bx+-0x5EE0] */
        set_bp16(cpu, - 0xC, cpu->ax); /* mov word ss:[bp+-0xC], ax */
        set_bp16(cpu, - 0xE, cpu->dx); /* mov word ss:[bp+-0xE], dx */
        set_bp16(cpu, - 0x10, 0x0); /* mov word ss:[bp+-0x10], 0x0 */
        for (;;) {
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx - 0x5E1A)); /* mov ax, word ds:[bx+-0x5E1A] */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, - 0x10)); /* cmp ax, word ss:[bp+-0x10] */
            if (cc_le(cpu))                  /* jle 0x049E */
                break;
            RECOMP_TICK(cpu);
            cpu->bx = bp16(cpu, - 0xE); cpu->es = bp16(cpu, (- 0xE) + 2); /* les bx, word ss:[bp+-0xE] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
            cpu->ah = 0x0;                /* mov ah, 0x0 */
            set_bp16(cpu, - 0x12, cpu->ax); /* mov word ss:[bp+-0x12], ax */
            set_bp16(cpu, - 0xE, inc16(cpu, mem_read16(cpu, cpu->ss, cpu->bp - 0xE))); /* inc word ss:[bp+-0xE] */
            cpu->bx = bp16(cpu, - 0xE); cpu->es = bp16(cpu, (- 0xE) + 2); /* les bx, word ss:[bp+-0xE] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
            cpu->ah = 0x0;                /* mov ah, 0x0 */
            cpu->cl = 0x8;                /* mov cl, 0x8 */
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
            set_bp16(cpu, - 0x12, (uint16_t)(flags_add16(cpu, bp16(cpu, - 0x12), cpu->ax))); /* add word ss:[bp+-0x12], ax */
            set_bp16(cpu, - 0xE, inc16(cpu, mem_read16(cpu, cpu->ss, cpu->bp - 0xE))); /* inc word ss:[bp+-0xE] */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)(bp16(cpu, - 0x10)); /* mov ax, word ss:[bp+-0x10] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, cpu->bx - 0x5E56))); /* add ax, word ds:[bx+-0x5E56] */
            cpu->dx = 0xEA;              /* mov dx, 0xEA */
            imul16(cpu, cpu->dx);
            cpu->dx = (uint16_t)(bp16(cpu, - 0xC)); /* mov dx, word ss:[bp+-0xC] */
            cpu->bx = (uint16_t)(bp16(cpu, - 0xE)); /* mov bx, word ss:[bp+-0xE] */
            cpu->si = cpu->ax;           /* mov si, ax */
            mem_write16(cpu, cpu->ds, cpu->si - 0x5706, cpu->dx); /* mov word ds:[si+-0x5706], dx */
            mem_write16(cpu, cpu->ds, cpu->si - 0x5708, cpu->bx); /* mov word ds:[si+-0x5708], bx */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)(bp16(cpu, - 0x10)); /* mov ax, word ss:[bp+-0x10] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, cpu->bx - 0x5E56))); /* add ax, word ds:[bx+-0x5E56] */
            cpu->dx = 0xEA;              /* mov dx, 0xEA */
            imul16(cpu, cpu->dx);
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov dx, word ds:[0x3F60] */
            cpu->bx = cpu->ax;           /* mov bx, ax */
            mem_write16(cpu, cpu->ds, cpu->bx - 0x566B, cpu->dx); /* mov word ds:[bx+-0x566B], dx */
            cpu->ax = (uint16_t)(bp16(cpu, - 0x12)); /* mov ax, word ss:[bp+-0x12] */
            set_bp16(cpu, - 0xE, (uint16_t)(flags_add16(cpu, bp16(cpu, - 0xE), cpu->ax))); /* add word ss:[bp+-0xE], ax */
            mem_write16(cpu, cpu->ds, 0x580C, inc16(cpu, mem_read16(cpu, cpu->ds, 0x580C))); /* inc word ds:[0x580C] */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            mem_write16(cpu, cpu->ds, cpu->bx - 0x5E92, inc16(cpu, mem_read16(cpu, cpu->ds, cpu->bx - 0x5E92))); /* inc word ds:[bx+-0x5E92] */
            set_bp16(cpu, - 0x10, inc16(cpu, mem_read16(cpu, cpu->ss, cpu->bp - 0x10))); /* inc word ss:[bp+-0x10] */
        }
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580C)); /* mov ax, word ds:[0x580C] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        mem_write16(cpu, cpu->ds, cpu->bx - 0x5E74, cpu->ax); /* mov word ds:[bx+-0x5E74], ax */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = cpu->bp;           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu); /* retf */
}

/* 0x0DD23: address shim for existing call sites. */
void fn_0DD23(CPU *cpu) { load_level_entries(cpu); }

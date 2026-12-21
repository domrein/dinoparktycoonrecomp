/*
 * animate_level_actors.c - cleaned body of fn_19962 (linear 0x19962).
 *
 * Far, entry 1984:0122. Two word arguments: ss:[bp+6] (page, passed on to
 * fn_0C392 as byte 3 in AL) and ss:[bp+8] (byte: nonzero skips advancing
 * the animation frames). BP, SI, DI saved; 0x26 bytes of locals: a
 * 0x11-byte list of object indices at [bp-0x26], count [bp-0x10], ...
 * Stack check. Called from run_view_event_loop and the view screens.
 *
 *   - fn_05000(list, 0xFF, 0x11) fills the list;
 *   - end = ds:0xA1AA[cur] + ds:0xA16E[cur] (cur = ds:[0x3F62]);
 *   - for priority 0..15: for i = ds:0xA1AA[cur] .. end-1: if the 0xEA-byte
 *     object ds:0xA8F8[i] has byte +0xE9 == 0 and byte +0xCD == priority,
 *     append i to the list;
 *   - for each listed object (far pointer [bp-4] = ds:0xA8F8 + i*0xEA):
 *     if byte +0xCF == 0 or byte +0xE9 != 0: skip;
 *     x [bp-0xA] = +0x89, y [bp-0xC] = +0x8B;
 *     if the object's sprite (far pointer at ds:0xA8F8 + i*0xEA) starts
 *     with byte 3: byte +0xAB = 0;
 *     if the flag argument is 0 and the object's next-frame time
 *     (+0xA7/+0xA9 dword) <= BIOS timer ds:[0x258]/[0x25A] (signed high,
 *     unsigned low) and dword +0xD1/+0xD3 == 0 and byte +0xAB != 0:
 *       choose the next frame [bp-0xE] from the command byte +0xAB and
 *       the current frame +0xAC:
 *         5: frame + 1, or 0 if >= (signed byte +0x99) - 1
 *         6: frame - 1, or count - 1 if < 0
 *         7, 0xF2: frame + 1, or 0 if frame table [+0xAD + next] == 0xFF
 *         0xF3: frame + (table[frame + 1] != 0xFF)
 *         0xF4: frame - 1; if < 0, last frame before the 0xFF terminator
 *         0xF5: frame - (frame != 0); if < 0, last frame
 *         0xF6: count frames to the 0xFF terminator, then
 *               fn_0172F(fn_0163F(count, fn_01B4D(0x8000, 0)))
 *         other: frame unchanged
 *       next time = timer + 2 * word +0xA5; +0xAC = frame;
 *       +0x9A = table[+0xAD + frame];
 *     sprite = (signed byte +0x9A) + byte +0x88;
 *     fn_0C392(sprite, 3, x, y, word +0xA3) (near, CS pushed); fn_06C43().
 * Returns AX = 0.
 *
 * The #ifdef DINO_DYNAMIC_VGA hook that centres the Manley card actors is
 * kept as in the lifted body.
 *
 * The name animate_level_actors is inferred from behavior. fn_19962 is a
 * one-line shim.
 *
 * src/recomp/fn_19962_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

#define ARG_PAGE      0x6
#define ARG_NO_STEP   0x8
#define LOC_LIST      (-0x26)
#define LOC_SPRITE    (-0x14)
#define LOC_END       (-0x12)
#define LOC_COUNT     (-0x10)
#define LOC_FRAME     (-0xE)
#define LOC_Y         (-0xC)
#define LOC_X         (-0xA)
#define LOC_I         (-0x8)
#define LOC_PRIO      (-0x6)
#define LOC_OBJ_OFF   (-0x4)
#define LOC_OBJ_SEG   (-0x2)
#define CUR_LEVEL     0x3F62
#define LVL_FIRST     0xA1AA  /* [bx-0x5E56] */
#define LVL_EXTRA     0xA16E  /* [bx-0x5E92] */
#define OBJECTS       0xA8F8
#define OBJ_SIZE      0xEA
#define OBJ_INACTIVE  0xE9    /* [bx-0x561F] */
#define OBJ_PRIORITY  0xCD    /* [bx-0x563B] */
#define TIMER_LO      0x258
#define TIMER_HI      0x25A

#define LEA_LOCAL(off) (cpu->ax = (uint16_t)(cpu->bp + (off)))
/* les bx, ss:[bp-4] */
#define LES_OBJ() do { \
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOC_OBJ_OFF)); \
    cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOC_OBJ_OFF + 2)); \
} while (0)
/* BX = current level * 2 */
#define CUR_BX() do { \
    cpu->bx = mem_read16(cpu, cpu->ds, CUR_LEVEL); \
    cpu->bx = shl16(cpu, cpu->bx, 0x1); \
} while (0)
/* AX = sign-extended byte */
#define SBYTE_AX() (cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al)

// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_19962(CPU *cpu)
// {
//     cpu->cs = SEG_1984;
//     RECOMP_ENTER("fn_19962");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x26)); /* sub sp, 0x26 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19962_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19962_000013:;
//     cpu->ax = (uint16_t)(0x11);              /* mov ax, 0x11 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)))); /* add ax, word ds:[bx+-0x5E92] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     goto L_fn_19962_0000A0;                  /* jmp 0x00A0 */
// L_fn_19962_00004B:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_19962_000095;                  /* jmp 0x0095 */
// L_fn_19962_00005A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F))); /* mov al, byte ds:[bx+-0x561F] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_19962_000092;  /* jne 0x0092 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x563B))); /* mov al, byte ds:[bx+-0x563B] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_ne(cpu)) goto L_fn_19962_000092;  /* jne 0x0092 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov bx, word ss:[bp+-0x10] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
//     mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(cpu->al)); /* mov byte ss:[bx], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
// L_fn_19962_000092:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
// L_fn_19962_000095:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* cmp ax, word ss:[bp+-0x12] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_19962_00005A;   /* jl 0x005A */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
// L_fn_19962_0000A0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x10); /* cmp word ss:[bp+-0x6], 0x10 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_19962_00004B;   /* jl 0x004B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     goto L_fn_19962_0003BF;                  /* jmp 0x03BF */
// L_fn_19962_0000AE:;
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF))); /* mov al, byte es:[bx+0xCF] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_19962_0000D9;  /* jne 0x00D9 */
//     goto L_fn_19962_0003BC;                  /* jmp 0x03BC */
// L_fn_19962_0000D9:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE9)), 0x0); /* cmp byte es:[bx+0xE9], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19962_0000E4;   /* je 0x00E4 */
//     goto L_fn_19962_0003BC;                  /* jmp 0x03BC */
// L_fn_19962_0000E4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x5708) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[bx+-0x5708] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3); /* cmp byte es:[bx], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_19962_00011E;  /* jne 0x011E */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), (uint8_t)(0x0)); /* mov byte es:[bx+0xAB], 0x0 */
// L_fn_19962_00011E:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp byte ss:[bp+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_19962_000127;   /* je 0x0127 */
//     goto L_fn_19962_000389;                  /* jmp 0x0389 */
// L_fn_19962_000127:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9))); /* mov ax, word es:[bx+0xA9] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7))); /* mov dx, word es:[bx+0xA7] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
//     if (cc_le(cpu)) goto L_fn_19962_00013D;  /* jle 0x013D */
//     goto L_fn_19962_000389;                  /* jmp 0x0389 */
// L_fn_19962_00013D:;
//     if (cc_ne(cpu)) goto L_fn_19962_000148;  /* jne 0x0148 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
//     if (cc_be(cpu)) goto L_fn_19962_000148;  /* jbe 0x0148 */
//     goto L_fn_19962_000389;                  /* jmp 0x0389 */
// L_fn_19962_000148:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov ax, word es:[bx+0xD1] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0xD3] */
//     if (cc_e(cpu)) goto L_fn_19962_00015A;   /* je 0x015A */
//     goto L_fn_19962_000389;                  /* jmp 0x0389 */
// L_fn_19962_00015A:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB)), 0x0); /* cmp byte es:[bx+0xAB], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_19962_000165;  /* jne 0x0165 */
//     goto L_fn_19962_000389;                  /* jmp 0x0389 */
// L_fn_19962_000165:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB))); /* mov al, byte es:[bx+0xAB] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_cmp16(cpu, cpu->ax, 0xF3);         /* cmp ax, 0xF3 */
//     if (cc_ne(cpu)) goto L_fn_19962_000174;  /* jne 0x0174 */
//     goto L_fn_19962_0002D3;                  /* jmp 0x02D3 */
// L_fn_19962_000174:;
//     if (cc_g(cpu)) goto L_fn_19962_000198;   /* jg 0x0198 */
//     flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
//     if (cc_ne(cpu)) goto L_fn_19962_00017E;  /* jne 0x017E */
//     goto L_fn_19962_00020A;                  /* jmp 0x020A */
// L_fn_19962_00017E:;
//     if (cc_g(cpu)) goto L_fn_19962_00018D;   /* jg 0x018D */
//     flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
//     if (cc_e(cpu)) goto L_fn_19962_0001B3;   /* je 0x01B3 */
//     flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
//     if (cc_e(cpu)) goto L_fn_19962_0001DF;   /* je 0x01DF */
//     goto L_fn_19962_00033D;                  /* jmp 0x033D */
// L_fn_19962_00018D:;
//     flags_cmp16(cpu, cpu->ax, 0xF2);         /* cmp ax, 0xF2 */
//     if (cc_ne(cpu)) goto L_fn_19962_000195;  /* jne 0x0195 */
//     goto L_fn_19962_000235;                  /* jmp 0x0235 */
// L_fn_19962_000195:;
//     goto L_fn_19962_00033D;                  /* jmp 0x033D */
// L_fn_19962_000198:;
//     flags_cmp16(cpu, cpu->ax, 0xF4);         /* cmp ax, 0xF4 */
//     if (cc_ne(cpu)) goto L_fn_19962_0001A0;  /* jne 0x01A0 */
//     goto L_fn_19962_000260;                  /* jmp 0x0260 */
// L_fn_19962_0001A0:;
//     flags_cmp16(cpu, cpu->ax, 0xF5);         /* cmp ax, 0xF5 */
//     if (cc_ne(cpu)) goto L_fn_19962_0001A8;  /* jne 0x01A8 */
//     goto L_fn_19962_0002FF;                  /* jmp 0x02FF */
// L_fn_19962_0001A8:;
//     flags_cmp16(cpu, cpu->ax, 0xF6);         /* cmp ax, 0xF6 */
//     if (cc_ne(cpu)) goto L_fn_19962_0001B0;  /* jne 0x01B0 */
//     goto L_fn_19962_000293;                  /* jmp 0x0293 */
// L_fn_19962_0001B0:;
//     goto L_fn_19962_00033D;                  /* jmp 0x033D */
// L_fn_19962_0001B3:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* cmp ax, word ss:[bp+-0xE] */
//     if (cc_l(cpu)) goto L_fn_19962_0001D4;   /* jl 0x01D4 */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_0001D4:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_0001DF:;
//     cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
//     if (cc_l(cpu)) goto L_fn_19962_0001FA;   /* jl 0x01FA */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_0001FA:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_00020A:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add bx, word ss:[bp+-0xE] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
//     if (cc_e(cpu)) goto L_fn_19962_00022A;   /* je 0x022A */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_00022A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_000235:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add bx, word ss:[bp+-0xE] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
//     if (cc_e(cpu)) goto L_fn_19962_000255;   /* je 0x0255 */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_000255:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_000260:;
//     cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
//     if (cc_l(cpu)) goto L_fn_19962_00027B;   /* jl 0x027B */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_00027B:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_19962_000283;                  /* jmp 0x0283 */
// L_fn_19962_00027F:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0xE], si */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_19962_000283:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_19962_00027F;  /* jne 0x027F */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_000293:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     goto L_fn_19962_00029D;                  /* jmp 0x029D */
// L_fn_19962_00029A:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
// L_fn_19962_00029D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add bx, word ss:[bp+-0xE] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_19962_00029A;  /* jne 0x029A */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x8000);            /* mov dx, 0x8000 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0xE], di */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_0002D3:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE)), 0xFF); /* cmp byte es:[bx+0xAE], 0xFF */
//     if (cc_ne(cpu)) goto L_fn_19962_0002EB;  /* jne 0x02EB */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_19962_0002EE;                  /* jmp 0x02EE */
// L_fn_19962_0002EB:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
// L_fn_19962_0002EE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_0002FF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)), 0x0); /* cmp byte es:[bx+0xAC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_19962_00030E;  /* jne 0x030E */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_19962_000311;                  /* jmp 0x0311 */
// L_fn_19962_00030E:;
//     cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
// L_fn_19962_000311:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_19962_00034E;  /* jge 0x034E */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_19962_00032E;                  /* jmp 0x032E */
// L_fn_19962_00032A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0xE], si */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_19962_00032E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_19962_00032A;  /* jne 0x032A */
//     goto L_fn_19962_00034E;                  /* jmp 0x034E */
// L_fn_19962_00033D:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
// L_fn_19962_00034E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA5))); /* mov ax, word es:[bx+0xA5] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x258))); /* add ax, word ds:[0x258] */
//     cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x25A), 16)); /* adc dx, word ds:[0x25A] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA9], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA7], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov al, byte ss:[bp+-0xE] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xAC], al */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD))); /* mov al, byte es:[bx+0xAD] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x9A], al */
// L_fn_19962_000389:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88))); /* mov dl, byte es:[bx+0x88] */
//     cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3))); /* push word es:[bx+0xA3] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
// #ifdef DINO_DYNAMIC_VGA
//     /* Widescreen Manley card: centre the ACT actors' 320-based x. */
//     { extern int g_intro_card_wide;
//       uint16_t _x = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA));
//       if (g_intro_card_wide) _x = (uint16_t)(_x + (SCREEN_W - 320) / 2);
//       push16(cpu, _x); }
// #else
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
// #endif
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06C43(cpu);                           /* call 0693:0313 */
// L_fn_19962_0003BC:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
// L_fn_19962_0003BF:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
//     if (cc_ge(cpu)) goto L_fn_19962_0003CA;  /* jge 0x03CA */
//     RECOMP_TICK(cpu);
//     goto L_fn_19962_0000AE;                  /* jmp 0x00AE */
// L_fn_19962_0003CA:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
/* AX = object index i * 0xEA (IMUL DX) */
static void object_offset(CPU *cpu, uint16_t i)
{
    cpu->ax = i;
    cpu->dx = OBJ_SIZE;                      /* mov dx, 0xEA */
    imul16(cpu, cpu->dx);                    /* imul dx */
}

/* AX = zero-extended list[k] * 0xEA, BX = AX */
static void listed_object_offset(CPU *cpu, int k_local)
{
    LEA_LOCAL(LOC_LIST);                     /* lea ax, [bp-0x26] */
    cpu->bx = bp16(cpu, k_local);            /* mov bx, [bp+k] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    cpu->al = mem_read8(cpu, cpu->ss, cpu->bx); /* mov al, ss:[bx] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    cpu->dx = OBJ_SIZE;                      /* mov dx, 0xEA */
    imul16(cpu, cpu->dx);                    /* imul dx */
}

/* [bp-0xE] = (byte es:[bx+0xAC]) + DI */
static void frame_plus_di(CPU *cpu)
{
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)); /* mov al, es:[bx+0xAC] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->di); /* add ax, di */
    set_bp16(cpu, LOC_FRAME, cpu->ax);       /* mov [bp-0xE], ax */
}

/* while (byte es:[bx + SI + 0xAD] != 0xFF) { [bp-0xE] = SI; SI++; } */
static void find_last_frame_si(CPU *cpu)
{
    for (;;) {
        LES_OBJ();                           /* les bx, [bp-0x4] */
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->si); /* add bx, si */
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
        RECOMP_TICK(cpu);
        if (cc_e(cpu))
            break;
        set_bp16(cpu, LOC_FRAME, cpu->si);   /* mov [bp-0xE], si */
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }
}

/* Commands 7 and 0xF2: frame + 1, or 0 if the next table byte is 0xFF. */
static void next_frame_until_end(CPU *cpu)
{
    cpu->di = 0x1;                           /* mov di, 0x1 */
    LES_OBJ();                               /* les bx, [bp-0x4] */
    frame_plus_di(cpu);
    cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOC_FRAME)); /* add bx, [bp-0xE] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
    if (cc_e(cpu))
        set_bp16(cpu, LOC_FRAME, 0x0);       /* mov word [bp-0xE], 0x0 */
}

/* Pick the next frame [bp-0xE] from command byte +0xAB. */
static void choose_next_frame(CPU *cpu)
{
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB)); /* mov al, es:[bx+0xAB] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, 0xF3);         /* cmp ax, 0xF3 */
    if (cc_e(cpu)) {
        /* 0xF3: frame + (table[frame + 1] != 0xFF) */
        LES_OBJ();                           /* les bx, [bp-0x4] */
        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)); /* mov al, es:[bx+0xAC] */
        cpu->ah = 0x0;                       /* mov ah, 0x0 */
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE)), 0xFF); /* cmp byte es:[bx+0xAE], 0xFF */
        if (cc_ne(cpu))
            cpu->di = 0x1;                   /* mov di, 0x1 */
        else
            cpu->di = logic16(cpu, 0);       /* xor di, di */
        LES_OBJ();                           /* les bx, [bp-0x4] */
        frame_plus_di(cpu);
        return;
    }
    if (!cc_g(cpu)) {
        flags_cmp16(cpu, cpu->ax, 0x7);      /* cmp ax, 0x7 */
        if (cc_e(cpu)) {
            next_frame_until_end(cpu);
            return;
        }
        if (!cc_g(cpu)) {
            flags_cmp16(cpu, cpu->ax, 0x5);  /* cmp ax, 0x5 */
            if (cc_e(cpu)) {
                /* 5: frame + 1, wrap to 0 past the count */
                cpu->di = 0x1;               /* mov di, 0x1 */
                LES_OBJ();                   /* les bx, [bp-0x4] */
                frame_plus_di(cpu);
                cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99)); /* mov al, es:[bx+0x99] */
                SBYTE_AX();                  /* cbw */
                cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
                flags_cmp16(cpu, cpu->ax, bp16(cpu, LOC_FRAME)); /* cmp ax, [bp-0xE] */
                if (cc_l(cpu))
                    set_bp16(cpu, LOC_FRAME, 0x0); /* mov word [bp-0xE], 0x0 */
                return;
            }
            flags_cmp16(cpu, cpu->ax, 0x6);  /* cmp ax, 0x6 */
            if (cc_e(cpu)) {
                /* 6: frame - 1, wrap to count - 1 below 0 */
                cpu->di = 0xFFFF;            /* mov di, 0xFFFF */
                LES_OBJ();                   /* les bx, [bp-0x4] */
                frame_plus_di(cpu);
                flags_cmp16(cpu, bp16(cpu, LOC_FRAME), 0x0); /* cmp word [bp-0xE], 0x0 */
                if (cc_l(cpu)) {
                    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99)); /* mov al, es:[bx+0x99] */
                    SBYTE_AX();              /* cbw */
                    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
                    set_bp16(cpu, LOC_FRAME, cpu->ax); /* mov [bp-0xE], ax */
                }
                return;
            }
        } else {
            flags_cmp16(cpu, cpu->ax, 0xF2); /* cmp ax, 0xF2 */
            if (cc_e(cpu)) {
                next_frame_until_end(cpu);
                return;
            }
        }
    } else {
        flags_cmp16(cpu, cpu->ax, 0xF4);     /* cmp ax, 0xF4 */
        if (cc_e(cpu)) {
            /* 0xF4: frame - 1; below 0, the last frame */
            cpu->di = 0xFFFF;                /* mov di, 0xFFFF */
            LES_OBJ();                       /* les bx, [bp-0x4] */
            frame_plus_di(cpu);
            flags_cmp16(cpu, bp16(cpu, LOC_FRAME), 0x0); /* cmp word [bp-0xE], 0x0 */
            if (cc_l(cpu)) {
                cpu->si = logic16(cpu, 0);   /* xor si, si */
                find_last_frame_si(cpu);
            }
            return;
        }
        flags_cmp16(cpu, cpu->ax, 0xF5);     /* cmp ax, 0xF5 */
        if (cc_e(cpu)) {
            /* 0xF5: frame - 1 unless frame is 0; below 0, the last frame */
            LES_OBJ();                       /* les bx, [bp-0x4] */
            flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)), 0x0); /* cmp byte es:[bx+0xAC], 0x0 */
            if (cc_ne(cpu))
                cpu->di = 0xFFFF;            /* mov di, 0xFFFF */
            else
                cpu->di = logic16(cpu, 0);   /* xor di, di */
            LES_OBJ();                       /* les bx, [bp-0x4] */
            frame_plus_di(cpu);
            flags_cmp16(cpu, bp16(cpu, LOC_FRAME), 0x0); /* cmp word [bp-0xE], 0x0 */
            if (cc_l(cpu)) {
                cpu->si = logic16(cpu, 0);   /* xor si, si */
                find_last_frame_si(cpu);
            }
            return;
        }
        flags_cmp16(cpu, cpu->ax, 0xF6);     /* cmp ax, 0xF6 */
        if (cc_e(cpu)) {
            /* 0xF6: random frame in 0 .. count-1 */
            set_bp16(cpu, LOC_FRAME, 0x0);   /* mov word [bp-0xE], 0x0 */
            for (;;) {
                LES_OBJ();                   /* les bx, [bp-0x4] */
                cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOC_FRAME)); /* add bx, [bp-0xE] */
                flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
                RECOMP_TICK(cpu);
                if (cc_e(cpu))
                    break;
                set_bp16(cpu, LOC_FRAME, inc16(cpu, bp16(cpu, LOC_FRAME))); /* inc word [bp-0xE] */
            }
            cpu->ax = logic16(cpu, 0);       /* xor ax, ax */
            cpu->dx = 0x8000;                /* mov dx, 0x8000 */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->dx);            /* push dx */
            far_call(cpu, SEG_1984, fn_01B4D); /* call 0000:1B4D */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = bp16(cpu, LOC_FRAME);  /* mov ax, [bp-0xE] */
            push16(cpu, cpu->dx);            /* push dx */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            cpu->cx = pop16(cpu);            /* pop cx */
            cpu->bx = pop16(cpu);            /* pop bx */
            far_call(cpu, SEG_1984, fn_0163F); /* call 0000:163F */
            push16(cpu, cpu->dx);            /* push dx */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1984, fn_0172F); /* call 0000:172F */
            cpu->di = cpu->ax;               /* mov di, ax */
            set_bp16(cpu, LOC_FRAME, cpu->di); /* mov [bp-0xE], di */
            return;
        }
    }
    /* Other commands: keep the current frame */
    cpu->di = logic16(cpu, 0);               /* xor di, di */
    LES_OBJ();                               /* les bx, [bp-0x4] */
    frame_plus_di(cpu);
}

void animate_level_actors(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_19962");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x26); /* sub sp, 0x26 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1984);

    /* Fill the index list with 0xFF */
    cpu->ax = 0x11;                          /* mov ax, 0x11 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0xFF;                          /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    LEA_LOCAL(LOC_LIST);                     /* lea ax, [bp-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1984, fn_05000);       /* call 0000:5000 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    set_bp16(cpu, LOC_COUNT, 0x0);           /* mov word [bp-0x10], 0x0 */
    CUR_BX();
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_FIRST)); /* mov ax, [bx-0x5E56] */
    CUR_BX();
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_EXTRA))); /* add ax, [bx-0x5E92] */
    set_bp16(cpu, LOC_END, cpu->ax);         /* mov [bp-0x12], ax */

    /* Collect active objects by priority */
    set_bp16(cpu, LOC_PRIO, 0x0);            /* mov word [bp-0x6], 0x0 */
    for (;;) {
        flags_cmp16(cpu, bp16(cpu, LOC_PRIO), 0x10); /* cmp word [bp-0x6], 0x10 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        CUR_BX();
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LVL_FIRST)); /* mov ax, [bx-0x5E56] */
        set_bp16(cpu, LOC_I, cpu->ax);       /* mov [bp-0x8], ax */
        for (;;) {
            cpu->ax = bp16(cpu, LOC_I);      /* mov ax, [bp-0x8] */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, LOC_END)); /* cmp ax, [bp-0x12] */
            RECOMP_TICK(cpu);
            if (!cc_l(cpu))
                break;
            object_offset(cpu, bp16(cpu, LOC_I));
            cpu->bx = cpu->ax;               /* mov bx, ax */
            cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJECTS + OBJ_INACTIVE)); /* mov al, [bx-0x561F] */
            SBYTE_AX();                      /* cbw */
            flags_logic16(cpu, cpu->ax);     /* or ax, ax */
            if (cc_e(cpu)) {
                object_offset(cpu, bp16(cpu, LOC_I));
                cpu->bx = cpu->ax;           /* mov bx, ax */
                cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJECTS + OBJ_PRIORITY)); /* mov al, [bx-0x563B] */
                SBYTE_AX();                  /* cbw */
                flags_cmp16(cpu, cpu->ax, bp16(cpu, LOC_PRIO)); /* cmp ax, [bp-0x6] */
                if (cc_e(cpu)) {
                    LEA_LOCAL(LOC_LIST);     /* lea ax, [bp-0x26] */
                    cpu->bx = bp16(cpu, LOC_COUNT); /* mov bx, [bp-0x10] */
                    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
                    cpu->al = bp8(cpu, LOC_I); /* mov al, byte [bp-0x8] */
                    mem_write8(cpu, cpu->ss, cpu->bx, cpu->al); /* mov ss:[bx], al */
                    set_bp16(cpu, LOC_COUNT, inc16(cpu, bp16(cpu, LOC_COUNT))); /* inc word [bp-0x10] */
                }
            }
            set_bp16(cpu, LOC_I, inc16(cpu, bp16(cpu, LOC_I))); /* inc word [bp-0x8] */
        }
        set_bp16(cpu, LOC_PRIO, inc16(cpu, bp16(cpu, LOC_PRIO))); /* inc word [bp-0x6] */
    }

    /* Draw each listed object */
    set_bp16(cpu, LOC_PRIO, 0x0);               /* mov word [bp-0x6], 0x0 */
    for (;;) {
        cpu->ax = bp16(cpu, LOC_PRIO);          /* mov ax, [bp-0x6] */
        flags_cmp16(cpu, cpu->ax, bp16(cpu, LOC_COUNT)); /* cmp ax, [bp-0x10] */
        if (!cc_l(cpu))
            break;
        RECOMP_TICK(cpu);
        listed_object_offset(cpu, LOC_PRIO);
        cpu->ax = flags_add16(cpu, cpu->ax, OBJECTS); /* add ax, 0xA8F8 */
        set_bp16(cpu, LOC_OBJ_SEG, cpu->ds); /* mov [bp-0x2], ds */
        set_bp16(cpu, LOC_OBJ_OFF, cpu->ax); /* mov [bp-0x4], ax */
        LES_OBJ();                           /* les bx, [bp-0x4] */
        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF)); /* mov al, es:[bx+0xCF] */
        SBYTE_AX();                          /* cbw */
        flags_logic16(cpu, cpu->ax);         /* or ax, ax */
        if (cc_ne(cpu)) {
            flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE9)), 0x0); /* cmp byte es:[bx+0xE9], 0x0 */
            if (cc_e(cpu)) {
                LES_OBJ();                   /* les bx, [bp-0x4] */
                cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)); /* mov ax, es:[bx+0x89] */
                set_bp16(cpu, LOC_X, cpu->ax); /* mov [bp-0xA], ax */
                cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)); /* mov ax, es:[bx+0x8B] */
                set_bp16(cpu, LOC_Y, cpu->ax); /* mov [bp-0xC], ax */
                listed_object_offset(cpu, LOC_PRIO);
                cpu->bx = cpu->ax;           /* mov bx, ax */
                {                            /* les bx, word ds:[bx-0x5708] */
                    uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJECTS));
                    uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + OBJECTS + 2));
                    cpu->bx = _o; cpu->es = _s;
                }
                flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3); /* cmp byte es:[bx], 0x3 */
                if (cc_e(cpu)) {
                    LES_OBJ();               /* les bx, [bp-0x4] */
                    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), 0x0); /* mov byte es:[bx+0xAB], 0x0 */
                }
                flags_cmp8(cpu, bp8(cpu, ARG_NO_STEP), 0x0); /* cmp byte [bp+0x8], 0x0 */
                if (cc_e(cpu)) {
                    int due;
                    LES_OBJ();               /* les bx, [bp-0x4] */
                    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9)); /* mov ax, es:[bx+0xA9] */
                    cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7)); /* mov dx, es:[bx+0xA7] */
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, TIMER_HI)); /* cmp ax, word ds:[0x25A] */
                    due = cc_l(cpu);         /* high word smaller (signed) */
                    if (cc_le(cpu)) {
                        if (cc_e(cpu)) {
                            flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, TIMER_LO)); /* cmp dx, word ds:[0x258] */
                            due = cc_be(cpu); /* same high word: low word <= (unsigned) */
                        }
                        if (due) {
                            LES_OBJ();       /* les bx, [bp-0x4] */
                            cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1)); /* mov ax, es:[bx+0xD1] */
                            cpu->ax = logic16(cpu, cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3))); /* or ax, es:[bx+0xD3] */
                            due = cc_e(cpu);
                            if (due) {
                                flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB)), 0x0); /* cmp byte es:[bx+0xAB], 0x0 */
                                due = cc_ne(cpu);
                            }
                        }
                    }
                    if (due) {
                        choose_next_frame(cpu);
                        LES_OBJ();           /* les bx, [bp-0x4] */
                        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA5)); /* mov ax, es:[bx+0xA5] */
                        cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, TIMER_LO)); /* add ax, ds:[0x258] */
                        cpu->dx = flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, TIMER_HI), 16); /* adc dx, ds:[0x25A] */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9), cpu->dx); /* mov es:[bx+0xA9], dx */
                        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7), cpu->ax); /* mov es:[bx+0xA7], ax */
                        cpu->al = bp8(cpu, LOC_FRAME); /* mov al, byte [bp-0xE] */
                        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), cpu->al); /* mov es:[bx+0xAC], al */
                        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)); /* mov al, es:[bx+0xAC] */
                        cpu->ah = 0x0;       /* mov ah, 0x0 */
                        cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
                        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)); /* mov al, es:[bx+0xAD] */
                        cpu->bx = bp16(cpu, LOC_OBJ_OFF); /* mov bx, [bp-0x4] */
                        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), cpu->al); /* mov es:[bx+0x9A], al */
                    }
                }
                LES_OBJ();                   /* les bx, [bp-0x4] */
                cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A)); /* mov al, es:[bx+0x9A] */
                SBYTE_AX();                  /* cbw */
                cpu->dl = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88)); /* mov dl, es:[bx+0x88] */
                cpu->dh = 0x0;               /* mov dh, 0x0 */
                cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
                set_bp16(cpu, LOC_SPRITE, cpu->ax); /* mov [bp-0x14], ax */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3))); /* push word es:[bx+0xA3] */
                push16(cpu, bp16(cpu, LOC_Y)); /* push word [bp-0xC] */
#ifdef DINO_DYNAMIC_VGA
                /* Widescreen Manley card: centre the ACT actors' 320-based x. */
                { extern int g_intro_card_wide;
                  uint16_t _x = bp16(cpu, LOC_X);
                  if (g_intro_card_wide) _x = (uint16_t)(_x + (SCREEN_W - 320) / 2);
                  push16(cpu, _x); }
#else
                push16(cpu, bp16(cpu, LOC_X)); /* push word ss:[bp+-0xA] */
#endif
                cpu->al = 0x3;               /* mov al, 0x3 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, bp16(cpu, LOC_SPRITE)); /* push word [bp-0x14] */
                far_call(cpu, SEG_1984, fn_0C392); /* call 0B29:1102 */
                pop_args(cpu, 0xA);          /* add sp, 0xA */
                far_call(cpu, SEG_1984, fn_06C43); /* call 0693:0313 */
            }
        }
        set_bp16(cpu, LOC_PRIO, inc16(cpu, bp16(cpu, LOC_PRIO))); /* inc word [bp-0x6] */
    }
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_19962(CPU *cpu) { animate_level_actors(cpu); }

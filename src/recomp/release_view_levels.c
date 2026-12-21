/*
 * release_view_levels.c - cleaned body of fn_0E659 (linear 0x0E659).
 *
 * Far, entry 0D88:0DD9. Argument: level [bp+6]. SI and DI are saved.
 *
 * Releases the view levels above and including the argument level, called
 * with ds:[0x3F60] - 1 after a scene's event loop ends (run_mall_scene,
 * start_period_view, run_picker_screen). ds:[0x3F60] is the level count,
 * ds:[0x3F62] the current level. For di = count - 1 down to the argument
 * (signed):
 *   - entries: for si = ds:[0xA16C] - 1 down while si >= level table
 *     ds:0xA204[di], if the 0x19-byte entry's handle (ds:0x591 + si*0x19,
 *     far) is set, free_handle it, clear it and decrement ds:[0xA16C];
 *   - items: if ds:0xA16E[si] != 0 (si as left by the entry loop), clear
 *     the 0xEA-byte item records ds:0xA8F8[si] with fn_05000 (memset) for
 *     si = ds:0xA1AA[di] .. ds:0xA18C[di];
 *   - if the level handle (dword ds:0xA120 + di*4) is set, free_handle the
 *     handle at ds:0xA0E4 + di*4 and clear ds:0xA120 + di*4;
 *   - count--, ds:[0x3F62] = min(count - 1, ds:[0x3F62]);
 *   - ds:[0x580C] -= ds:0xA16E[di]; clear the level's words in ds:0xA1E6,
 *     ds:0xA222, ds:0xA204, ds:0xA1C8, ds:0xA1AA and ds:0xA18C.
 * Finally ds:[0x3F62] = count - 1 and DG_FONT (far ds:[0x97F9]) =
 * ds:0x57C + ds:0xA204[count - 1] * 0x19.
 *
 * The name release_view_levels is inferred from behavior. fn_0E659 is a
 * one-line shim.
 *
 * src/recomp/fn_0E659_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_LEVEL         0x6
#define LEVEL_COUNT       0x3F60
#define CUR_LEVEL         0x3F62
#define ENTRY_COUNT       0xA16C
#define ENTRIES           0x057C    /* 0x19-byte entries; handle at +0x15 */
#define ENTRY_SIZE        0x19
#define ENT_HANDLE_OFF    0x15
#define ENT_HANDLE_SEG    0x17
#define LEVEL_FIRST_ENTRY 0xA204    /* lift: ds:[bx-0x5DFC] */
#define LEVEL_ITEM_COUNT  0xA16E    /* lift: ds:[bx-0x5E92] */
#define LEVEL_LAST_ITEM   0xA18C    /* lift: ds:[bx-0x5E74] */
#define LEVEL_FIRST_ITEM  0xA1AA    /* lift: ds:[bx-0x5E56] */
#define LEVEL_T_A1C8      0xA1C8    /* lift: ds:[bx-0x5E38] */
#define LEVEL_T_A1E6      0xA1E6    /* lift: ds:[bx-0x5E1A] */
#define LEVEL_T_A222      0xA222    /* lift: ds:[bx-0x5DDE] */
#define LEVEL_HANDLE_OFF  0xA120    /* dword table; lift: ds:[bx-0x5EE0] */
#define LEVEL_HANDLE_SEG  0xA122    /* lift: ds:[bx-0x5EDE] */
#define LEVEL_FREE_OFF    0xA0E4    /* dword table; lift: ds:[bx-0x5F1C] */
#define LEVEL_FREE_SEG    0xA0E6    /* lift: ds:[bx-0x5F1A] */
#define ITEMS             0xA8F8    /* 0xEA-byte item records */
#define ITEM_SIZE         0xEA
#define ITEM_TOTAL        0x580C
#define SHAPE_TABLE       0x057C
#define DG_FONT_OFF       0x97F9
#define DG_FONT_SEG       0x97FB

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0E659(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0E659");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0E659_000010;   /* ja 0x0010 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0E659_000010:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_0E659_000145;                  /* jmp 0x0145 */
// L_fn_0E659_000019:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov ax, word ds:[0xA16C] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_0E659_000067;                  /* jmp 0x0067 */
// L_fn_0E659_000021:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591))); /* mov ax, word ds:[bx+0x591] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[bx+0x593] */
//     if (cc_e(cpu)) goto L_fn_0E659_000066;   /* je 0x0066 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593))); /* push word ds:[bx+0x593] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591))); /* push word ds:[bx+0x591] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593), (uint16_t)(0x0)); /* mov word ds:[bx+0x593], 0x0 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591), (uint16_t)(0x0)); /* mov word ds:[bx+0x591], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xA16C, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA16C), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xA16C] */
// L_fn_0E659_000066:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
// L_fn_0E659_000067:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC)), cpu->si); /* cmp word ds:[bx+-0x5DFC], si */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_0E659_000021;  /* jle 0x0021 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)), 0x0); /* cmp word ds:[bx+-0x5E92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0E659_0000AC;   /* je 0x00AC */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov si, word ds:[bx+-0x5E56] */
//     goto L_fn_0E659_0000A2;                  /* jmp 0x00A2 */
// L_fn_0E659_000086:;
//     cpu->ax = (uint16_t)(0xEA);              /* mov ax, 0xEA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0E659_0000A2:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74)), cpu->si); /* cmp word ds:[bx+-0x5E74], si */
//     RECOMP_TICK(cpu);
//     if (cc_ge(cpu)) goto L_fn_0E659_000086;  /* jge 0x0086 */
// L_fn_0E659_0000AC:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0))); /* mov ax, word ds:[bx+-0x5EE0] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[bx+-0x5EDE] */
//     if (cc_e(cpu)) goto L_fn_0E659_0000E2;   /* je 0x00E2 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1A))); /* push word ds:[bx+-0x5F1A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5F1C))); /* push word ds:[bx+-0x5F1C] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EDE), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5EDE], 0x0 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5EE0), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5EE0], 0x0 */
// L_fn_0E659_0000E2:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F60, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3F60] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3F62)); /* cmp ax, word ds:[0x3F62] */
//     if (cc_ge(cpu)) goto L_fn_0E659_0000F6;  /* jge 0x00F6 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     goto L_fn_0E659_0000F9;                  /* jmp 0x00F9 */
// L_fn_0E659_0000F6:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov ax, word ds:[0x3F62] */
// L_fn_0E659_0000F9:;
//     mem_write16(cpu, cpu->ds, 0x3F62, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F62], ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92))); /* mov ax, word ds:[bx+-0x5E92] */
//     mem_write16(cpu, cpu->ds, 0x580C, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x580C), cpu->ax))); /* sub word ds:[0x580C], ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E1A), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E1A], 0x0 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DDE), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5DDE], 0x0 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5DFC], 0x0 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E38), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E38], 0x0 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E56], 0x0 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E74], 0x0 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
// L_fn_0E659_000145:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp di, word ss:[bp+0x6] */
//     if (cc_l(cpu)) goto L_fn_0E659_00014D;   /* jl 0x014D */
//     RECOMP_TICK(cpu);
//     goto L_fn_0E659_000019;                  /* jmp 0x0019 */
// L_fn_0E659_00014D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0x3F62, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F62], ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC))); /* mov ax, word ds:[bx+-0x5DFC] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x57C)); /* add ax, 0x57C */
//     mem_write16(cpu, cpu->ds, 0x97FB, (uint16_t)(cpu->ds)); /* mov word ds:[0x97FB], ds */
//     mem_write16(cpu, cpu->ds, 0x97F9, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F9], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void release_view_levels(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E659");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_0D88);

    /* For each level di from the top (count - 1) down to the argument */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LEVEL_COUNT)); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    for (;;) {
        flags_cmp16(cpu, cpu->di, bp16(cpu, ARG_LEVEL)); /* cmp di, word ss:[bp+0x6] */
        if (cc_l(cpu)) break;   /* jl 0x014D */
        RECOMP_TICK(cpu);

        /* Free the sprite handles of the entries from the global entry
         * count - 1 down to this level's first entry (level table A204) */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ENTRY_COUNT)); /* mov ax, word ds:[0xA16C] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
        for (;;) {
            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ENTRY)), cpu->si); /* cmp word ds:[bx+-0x5DFC], si */
            RECOMP_TICK(cpu);
            if (cc_g(cpu)) break;   /* jle 0x0021 (loop while <=) */
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->dx = (uint16_t)(ENTRY_SIZE);        /* mov dx, 0x19 */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRIES + ENT_HANDLE_OFF))); /* mov ax, word ds:[bx+0x591] */
            { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRIES + ENT_HANDLE_SEG)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[bx+0x593] */
            if (cc_ne(cpu)) {
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->dx = (uint16_t)(ENTRY_SIZE);        /* mov dx, 0x19 */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRIES + ENT_HANDLE_SEG))); /* push word ds:[bx+0x593] */
                push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRIES + ENT_HANDLE_OFF))); /* push word ds:[bx+0x591] */
                far_call(cpu, SEG_0D88, fn_2F28C);        /* call 2EE1:047C */
                pop_args(cpu, 0x4); /* add sp, 0x4 */
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->dx = (uint16_t)(ENTRY_SIZE);        /* mov dx, 0x19 */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRIES + ENT_HANDLE_SEG), (uint16_t)(0x0)); /* mov word ds:[bx+0x593], 0x0 */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRIES + ENT_HANDLE_OFF), (uint16_t)(0x0)); /* mov word ds:[bx+0x591], 0x0 */
                mem_write16(cpu, cpu->ds, ENTRY_COUNT, dec16(cpu, mem_read16(cpu, cpu->ds, ENTRY_COUNT))); /* dec word ds:[0xA16C] */
            }
            cpu->si = dec16(cpu, cpu->si); /* dec si */
        }

        /* If the level has items (table A16E), clear its 0xEA-byte item
         * records in ds:0xA8F8 from its first (A1AA) to its last (A18C) */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_ITEM_COUNT)), 0x0); /* cmp word ds:[bx+-0x5E92], 0x0 */
        if (cc_ne(cpu)) {
            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ITEM))); /* mov si, word ds:[bx+-0x5E56] */
            for (;;) {
                cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_LAST_ITEM)), cpu->si); /* cmp word ds:[bx+-0x5E74], si */
                RECOMP_TICK(cpu);
                if (cc_l(cpu)) break;   /* jge 0x0086 (loop while >=) */
                cpu->ax = (uint16_t)(ITEM_SIZE);         /* mov ax, 0xEA */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->dx = (uint16_t)(ITEM_SIZE);         /* mov dx, 0xEA */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, ITEMS)); /* add ax, 0xA8F8 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_0D88, fn_05000);        /* call 0000:5000 */
                pop_args(cpu, 0x8); /* add sp, 0x8 */
                cpu->si = inc16(cpu, cpu->si); /* inc si */
            }
        }

        /* Free the level's own handle (dword table A120) if set */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_HANDLE_OFF))); /* mov ax, word ds:[bx+-0x5EE0] */
        { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_HANDLE_SEG)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[bx+-0x5EDE] */
        if (cc_ne(cpu)) {
            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
            cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FREE_SEG))); /* push word ds:[bx+-0x5F1A] */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FREE_OFF))); /* push word ds:[bx+-0x5F1C] */
            far_call(cpu, SEG_0D88, fn_2F28C);        /* call 2EE1:047C */
            pop_args(cpu, 0x4); /* add sp, 0x4 */
            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
            cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_HANDLE_SEG), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5EDE], 0x0 */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_HANDLE_OFF), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5EE0], 0x0 */
        }

        /* Drop the level: count--, current level = min(count - 1, current) */
        mem_write16(cpu, cpu->ds, LEVEL_COUNT, dec16(cpu, mem_read16(cpu, cpu->ds, LEVEL_COUNT))); /* dec word ds:[0x3F60] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LEVEL_COUNT)); /* mov ax, word ds:[0x3F60] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CUR_LEVEL)); /* cmp ax, word ds:[0x3F62] */
        if (cc_l(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LEVEL_COUNT)); /* mov ax, word ds:[0x3F60] */
            cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        } else {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, CUR_LEVEL)); /* mov ax, word ds:[0x3F62] */
        }
        mem_write16(cpu, cpu->ds, CUR_LEVEL, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F62], ax */

        /* Take the level's items out of the total and clear its tables */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_ITEM_COUNT))); /* mov ax, word ds:[bx+-0x5E92] */
        mem_write16(cpu, cpu->ds, ITEM_TOTAL, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, ITEM_TOTAL), cpu->ax))); /* sub word ds:[0x580C], ax */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_T_A1E6), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E1A], 0x0 */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_T_A222), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5DDE], 0x0 */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ENTRY), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5DFC], 0x0 */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_T_A1C8), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E38], 0x0 */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ITEM), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E56], 0x0 */
        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
        cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_LAST_ITEM), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E74], 0x0 */
        cpu->di = dec16(cpu, cpu->di); /* dec di */
    }

    /* Current level = top; DG_FONT = shape table ds:0x57C entry of the
     * top level's first entry */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LEVEL_COUNT)); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    mem_write16(cpu, cpu->ds, CUR_LEVEL, (uint16_t)(cpu->ax)); /* mov word ds:[0x3F62], ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_FIRST_ENTRY))); /* mov ax, word ds:[bx+-0x5DFC] */
    cpu->dx = (uint16_t)(ENTRY_SIZE);        /* mov dx, 0x19 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SHAPE_TABLE)); /* add ax, 0x57C */
    mem_write16(cpu, cpu->ds, DG_FONT_SEG, (uint16_t)(cpu->ds)); /* mov word ds:[0x97FB], ds */
    mem_write16(cpu, cpu->ds, DG_FONT_OFF, (uint16_t)(cpu->ax)); /* mov word ds:[0x97F9], ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0E659(CPU *cpu) { release_view_levels(cpu); }

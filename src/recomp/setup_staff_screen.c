/*
 * setup_staff_screen.c - cleaned body of fn_1EFD9 (linear 0x1EFD9).
 *
 * Far, entry 1D0A:22CF. No arguments. Frame of 4 bytes: a hotspot far
 * pointer at ss:[bp-0x4]. SI and DI are saved. Returns 0.
 *
 *   ds:0x3C69 = 3; fn_0BB0B
 *   register ds:0x5C28 hotspots from the table ds:0x5A74 (stride 0x10, 7 words)
 *   fn_0BA53(100, -1, -1, 0); fn_0BA53(0x65, -1, -1, 0)
 *   y = 0x4D - font height
 *   for si = 0 .. 5:
 *       hotspot (0x151, y, 0x1F6, y + 0xE, id si + 0x69); draw_staff_tab(si)
 *       y += 0xE
 *   layout_bottom_icon_bar(1, 4, 2, -1)
 *   hotspot 100 -> control 0xD; hotspot 0x65 -> control 0xE
 *   for si = 0 .. ds:0x5E63 - 1 (staff records, stride 0x36):
 *       +6 = 0; +0xA = 0; +8 = (si == 2) ? 0 : rand() % 50
 *   for si = 0 .. 7:
 *       ds:0xBA98[ds:0x5E65[si]] = fn_08DB7(far name at ds:0x5E67[si])
 *   if current staff ds:0x6F88 equals saved staff ds:0xB9F6: fn_0BF31(2, 0)
 *   draw_staff_hire_summary fn_1E74D
 *
 * The name setup_staff_screen is inferred from behavior. fn_1EFD9 is a
 * one-line shim.
 *
 * src/recomp/fn_1EFD9_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define SCREEN_KIND     0x3C69
#define HOTSPOT_COUNT   0x5C28
#define HOTSPOT_TABLE   0x5A74   /* hotspot records, stride 0x10 */
#define STAFF_TYPES     0x5E63
#define STAFF_FIELD_6   0x5D4F   /* staff record +6 (stride 0x36) */
#define STAFF_FIELD_8   0x5D51   /* staff record +8 */
#define STAFF_FIELD_A   0x5D53   /* staff record +0xA */
#define STAFF_PIC_INDEX 0x5E65   /* table of 6-byte entries: +0 index */
#define STAFF_PIC_OFF   0x5E67   /* +2 far name offset */
#define STAFF_PIC_SEG   0x5E69   /* +4 far name segment */
#define STAFF_PIC_OFFS  (-0x4568) /* far pointer array ds:0xBA98 */
#define STAFF_PIC_SEGS  (-0x4566) /* ds:0xBA9A */
#define STAFF_COUNT     0x6F88
#define SAVED_STAFF     0xB9F6
#define HOTSPOT_SEG     (-0x2)
#define HOTSPOT_OFF     (-0x4)

// Old lifted code, kept for review:
//
// void fn_1EFD9(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1EFD9");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1EFD9_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1EFD9_000013:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1EFD9_000061;                  /* jmp 0x0061 */
// L_fn_1EFD9_000022:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A80))); /* push word ds:[bx+0x5A80] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A7E))); /* push word ds:[bx+0x5A7E] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A7C))); /* push word ds:[bx+0x5A7C] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A7A))); /* push word ds:[bx+0x5A7A] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A78))); /* push word ds:[bx+0x5A78] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A76))); /* push word ds:[bx+0x5A76] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A74))); /* push word ds:[bx+0x5A74] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1EFD9_000061:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5C28)); /* cmp si, word ds:[0x5C28] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1EFD9_000022;   /* jl 0x0022 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->dx = (uint16_t)(0x4D);              /* mov dx, 0x4D */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1EFD9_0000CE;                  /* jmp 0x00CE */
// L_fn_1EFD9_00009F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x69)); /* add ax, 0x69 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xE)); /* add ax, 0xE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1F6);             /* mov ax, 0x1F6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0x151);             /* mov ax, 0x151 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E5D8(cpu);                           /* call 0xF5FF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xE)); /* add di, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1EFD9_0000CE:;
//     flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1EFD9_00009F;   /* jl 0x009F */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBF0(cpu);                           /* call 0B29:0960 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BBF0(cpu);                           /* call 0B29:0960 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1EFD9_00018E;                  /* jmp 0x018E */
// L_fn_1EFD9_00013F:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4F), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D4F], 0x0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D53), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
//     flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
//     if (cc_e(cpu)) goto L_fn_1EFD9_00017E;   /* je 0x017E */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x016B; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x36);              /* mov bx, 0x36 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D51), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x5D51], ax */
//     goto L_fn_1EFD9_00018D;                  /* jmp 0x018D */
// L_fn_1EFD9_00017E:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D51), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D51], 0x0 */
// L_fn_1EFD9_00018D:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1EFD9_00018E:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1EFD9_00013F;   /* jl 0x013F */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1EFD9_0001CF;                  /* jmp 0x01CF */
// L_fn_1EFD9_000198:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E69))); /* push word ds:[bx+0x5E69] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E67))); /* push word ds:[bx+0x5E67] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x6);               /* mov bx, 0x6 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5E65))); /* mov bx, word ds:[bx+0x5E65] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4566), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4566], ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4568), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4568], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1EFD9_0001CF:;
//     flags_cmp16(cpu, cpu->si, 0x8);          /* cmp si, 0x8 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1EFD9_000198;   /* jl 0x0198 */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1EFD9_0001FD;  /* jne 0x01FD */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1EFD9_0001FD:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E74D(cpu);                           /* call 0xF774 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void setup_staff_screen(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1EFD9");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);
    /* screen kind ds:0x3C69 = 3 (staff screen) */
    mem_write16(cpu, cpu->ds, SCREEN_KIND, (uint16_t)(0x3)); /* mov word ds:[0x3C69], 0x3 */
    /* reset the hotspot list (inferred) */
    far_call(cpu, SEG_1D0A, fn_0BB0B);           /* call 0B29:087B */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* register the ds:0x5C28 hotspots from the table at ds:0x5A74 (7 words each, stride 0x10) */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* cmp si, word ds:[0x5C28] */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE+0xC))); /* push word ds:[bx+0x5A80] */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE+0xA))); /* push word ds:[bx+0x5A7E] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE+8))); /* push word ds:[bx+0x5A7C] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE+6))); /* push word ds:[bx+0x5A7A] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE+4))); /* push word ds:[bx+0x5A78] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE+2))); /* push word ds:[bx+0x5A76] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE))); /* push word ds:[bx+0x5A74] */
        far_call(cpu, SEG_1D0A, fn_0B977);           /* call 0B29:06E7 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* add controls 100 and 0x65: fn_0BA53(id, -1, -1, 0) */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53);           /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BA53);           /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    far_call(cpu, SEG_1D0A, fn_10F4A);           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x4D);              /* mov dx, 0x4D */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    /* y = 0x4D - font height */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* six staff rows: hotspot (0x151, y, 0x1F6, y + 0xE, id 0x69 + si) and draw_staff_tab(si) */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x6);          /* cmp si, 0x6 */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x69)); /* add ax, 0x69 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xE)); /* add ax, 0xE */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x1F6);             /* mov ax, 0x1F6 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->di);                    /* push di */
        cpu->ax = (uint16_t)(0x151);             /* mov ax, 0x151 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0B977);           /* call 0B29:06E7 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        push16(cpu, cpu->si);                    /* push si */
        push16(cpu, SEG_1D0A);                       /* push cs */
        near_call(cpu, fn_1E5D8);                    /* call 0xF5FF */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xE)); /* add di, 0xE */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* layout_bottom_icon_bar(1, 4, 2, -1) */
    far_call(cpu, SEG_1D0A, fn_0BCB4);           /* call 0B29:0A24 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    /* hotspot 100 gets control id 0xD, hotspot 0x65 gets 0xE */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BACC);           /* call 0B29:083C */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    set_bp16(cpu, HOTSPOT_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, HOTSPOT_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = bp16(cpu, HOTSPOT_OFF); uint16_t _s = bp16(cpu, HOTSPOT_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    far_call(cpu, SEG_1D0A, fn_0BBF0);           /* call 0B29:0960 */
    pop_args(cpu, 0x6);                          /* add sp, 0x6 */
    cpu->ax = (uint16_t)(0x65);              /* mov ax, 0x65 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BACC);           /* call 0B29:083C */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    set_bp16(cpu, HOTSPOT_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, HOTSPOT_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = bp16(cpu, HOTSPOT_OFF); uint16_t _s = bp16(cpu, HOTSPOT_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    far_call(cpu, SEG_1D0A, fn_0BBF0);           /* call 0B29:0960 */
    pop_args(cpu, 0x6);                          /* add sp, 0x6 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* staff records (stride 0x36): +6 = 0, +0xA = 0; +8 = 0 for type 2, else rand() % 50 */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp si, word ds:[0x5E63] */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_FIELD_6), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D4F], 0x0 */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_FIELD_A), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D53], 0x0 */
        flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
        if (cc_ne(cpu)) {   /* cmp si, 0x2; je 0x017E: type 2 keeps 0 */
            far_call(cpu, SEG_1D0A, fn_01B4D);           /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x016B; recomp_div0("idiv16"); } } /* idiv bx */
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->bx = (uint16_t)(0x36);              /* mov bx, 0x36 */
            push16(cpu, cpu->dx);                    /* push dx */
            imul16(cpu, cpu->bx); /* imul bx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_FIELD_8), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x5D51], ax */
        } else {
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_FIELD_8), (uint16_t)(0x0)); /* mov word ds:[bx+0x5D51], 0x0 */
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* eight staff pictures: load the far pointer named by ds:0x5E67[si] (fn_08DB7) into ds:0xBA98[index], index = ds:0x5E65[si] */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x8);          /* cmp si, 0x8 */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_PIC_SEG))); /* push word ds:[bx+0x5E69] */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_PIC_OFF))); /* push word ds:[bx+0x5E67] */
        far_call(cpu, SEG_1D0A, fn_08DB7);           /* call 0862:0797 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->bx = (uint16_t)(0x6);               /* mov bx, 0x6 */
        push16(cpu, cpu->dx);                    /* push dx */
        imul16(cpu, cpu->bx); /* imul bx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_PIC_INDEX))); /* mov bx, word ds:[bx+0x5E65] */
        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
        mem_write16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + STAFF_PIC_SEGS)), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4566], ax */
        cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
        mem_write16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + STAFF_PIC_OFFS)), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4568], ax */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVED_STAFF;            /* mov ax, 0xB9F6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STAFF_COUNT;            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* compare current staff ds:0x6F88 with saved staff ds:0xB9F6 (12 bytes) */
    far_call(cpu, SEG_1D0A, fn_04F90);           /* call 0000:4F90 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, cpu->ax); /* or ax, ax */
    /* unchanged: disable control 2 */
    if (cc_e(cpu)) {
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_0BF31);           /* call 0B29:0CA1 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    }
    /* draw_staff_hire_summary */
    push16(cpu, SEG_1D0A);                       /* push cs */
    near_call(cpu, fn_1E74D);                    /* call 0xF774 */
    /* return 0 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1EFD9(CPU *cpu) { setup_staff_screen(cpu); }

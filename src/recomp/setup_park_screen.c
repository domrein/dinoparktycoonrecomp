/*
 * setup_park_screen.c - cleaned body of fn_17777 (linear 0x17777).
 *
 * Far, entry 13C5:3B27, no arguments. Callers: recomp_009.c:7753, 7953
 * and 8045 (push cs / near calls) and recomp_013.c:12871 and 13297 (far
 * calls), plus the dispatch table; the test compares everything.
 *
 * Sets up the park screen's UI:
 *   fn_0BB0B(); fn_13F21(); fn_17751(); layout_bottom_icon_bar(2, -1)
 *   for each of the 10 entries of the 20-byte table at ds:0x4384:
 *     if +0xE != -1: fn_13F47(i, +0xE); n++; the next 0x40-byte record
 *                    from ds:0xA5FA gets +0x28 = n * 100
 *     if +0xC != 0:  fn_176EC(i)
 *   fn_0B977(0x25F, 0x91, WORLD_RIGHT, 0xAF, 100, ds:0x5620)
 *                   (a hotspot rectangle at the right edge of the 640-wide
 *                    world, id 100)
 *   if ds:[0x6FB6] == 0: fn_0BA53(100, -1, -1, 0)
 *   if ds:[0xBA92] == 0: the 10 11-byte records from ds:0xA422 get
 *                    +0x6 = -1; ds:[0xA5F6] = 0; fn_1555C()
 *
 * Widescreen: 0x27F is the right edge (639) of the 640-wide world, the
 * hotspot's x2; its x1 0x25F is 32 px to the left of it. Named
 * WORLD_RIGHT below, value unchanged. The hotspot sits in world
 * coordinates (hit tests add DG_SCROLL; see update_cursor).
 *
 * The lifted body runs past its retf into two more routines (0x17874 and
 * 0x17951 in the survey's caller list), separate dispatch entries; they
 * stay separate (playbook section 4, case b).
 *
 * src/recomp/fn_17777_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed.
 *
 * The name setup_park_screen is inferred from behavior. fn_17777 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17777(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17777");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17777_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17777_000013:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_13F21(cpu);                           /* call 0xC7AA */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17751(cpu);                           /* call 0xFFDA */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0xA5FA)); /* mov word ss:[bp+-0xC], 0xA5FA */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x4384)); /* mov word ss:[bp+-0x4], 0x4384 */
//     goto L_fn_17777_000086;                  /* jmp 0x0086 */
// L_fn_17777_000046:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_17777_00006F;   /* je 0x006F */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* push word es:[bx+0xE] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_13F47(cpu);                           /* call 0xC7D0 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x28], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x40))); /* add word ss:[bp+-0xC], 0x40 */
// L_fn_17777_00006F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x0); /* cmp word es:[bx+0xC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17777_000081;   /* je 0x0081 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_176EC(cpu);                           /* call 0xFF75 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_17777_000081:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x14))); /* add word ss:[bp+-0x4], 0x14 */
// L_fn_17777_000086:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17777_000046;   /* jl 0x0046 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5620);            /* mov ax, 0x5620 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xAF);              /* mov ax, 0xAF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x27F);             /* mov ax, 0x27F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x91);              /* mov ax, 0x91 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x25F);             /* mov ax, 0x25F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17777_0000C7;  /* jne 0x00C7 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_17777_0000C7:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17777_0000F7;  /* jne 0x00F7 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xA422)); /* mov word ss:[bp+-0x8], 0xA422 */
//     goto L_fn_17777_0000E8;                  /* jmp 0x00E8 */
// L_fn_17777_0000DA:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x6], 0xFFFF */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0xB))); /* add word ss:[bp+-0x8], 0xB */
// L_fn_17777_0000E8:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17777_0000DA;   /* jl 0x00DA */
//     mem_write16(cpu, cpu->ds, 0xA5F6, (uint16_t)(0x0)); /* mov word ds:[0xA5F6], 0x0 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1555C(cpu);                           /* call 0xDDE5 */
// L_fn_17777_0000F7:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17777_00010A;   /* ja 0x010A */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17777_00010A:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_17777_0001CF;                  /* jmp 0x01CF */
// L_fn_17777_00010F:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_17777_000122;  /* jne 0x0122 */
//     goto L_fn_17777_0001B9;                  /* jmp 0x01B9 */
// L_fn_17777_000122:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26)), 0x0); /* cmp word ds:[bx+-0x5A26], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17777_000130;   /* je 0x0130 */
//     goto L_fn_17777_0001B9;                  /* jmp 0x01B9 */
// L_fn_17777_000130:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_17777_000187;                  /* jmp 0x0187 */
// L_fn_17777_000137:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* cmp ax, word ds:[bx+0x4392] */
//     if (cc_ne(cpu)) goto L_fn_17777_000186;  /* jne 0x0186 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5A26)), 0x0); /* cmp word ds:[bx+-0x5A26], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_17777_000186;  /* jne 0x0186 */
//     cpu->ax = (uint16_t)(0x19);              /* mov ax, 0x19 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_17777_00018B;                  /* jmp 0x018B */
// L_fn_17777_000186:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
// L_fn_17777_000187:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     RECOMP_TICK(cpu);
//     if (cc_ge(cpu)) goto L_fn_17777_000137;  /* jge 0x0137 */
// L_fn_17777_00018B:;
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ge(cpu)) goto L_fn_17777_0001CE;  /* jge 0x01CE */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA4E0)); /* add ax, 0xA4E0 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* push word ds:[bx+0x4392] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x562F);            /* mov ax, 0x562F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E281(cpu);                           /* call 0D88:0A01 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_17777_0001CE;                  /* jmp 0x01CE */
//     goto L_fn_17777_0001CE;                  /* jmp 0x01CE */
// L_fn_17777_0001B9:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B09), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5B09], 0x0 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B0B), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5B0B], 0x0 */
// L_fn_17777_0001CE:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_17777_0001CF:;
//     flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
//     if (cc_ge(cpu)) goto L_fn_17777_0001D7;  /* jge 0x01D7 */
//     RECOMP_TICK(cpu);
//     goto L_fn_17777_00010F;                  /* jmp 0x010F */
// L_fn_17777_0001D7:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17777_0001E5;   /* ja 0x01E5 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17777_0001E5:;
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA5DA);            /* mov ax, 0xA5DA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17874(cpu);                           /* call 0x00FD */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x960);             /* mov dx, 0x960 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA496, (uint16_t)(cpu->dx)); /* mov word ds:[0xA496], dx */
//     mem_write16(cpu, cpu->ds, 0xA494, (uint16_t)(cpu->ax)); /* mov word ds:[0xA494], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA492, (uint16_t)(cpu->dx)); /* mov word ds:[0xA492], dx */
//     mem_write16(cpu, cpu->ds, 0xA490, (uint16_t)(cpu->ax)); /* mov word ds:[0xA490], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x600);             /* mov dx, 0x600 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA5F4, (uint16_t)(cpu->dx)); /* mov word ds:[0xA5F4], dx */
//     mem_write16(cpu, cpu->ds, 0xA5F2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA5F2], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA5F0, (uint16_t)(cpu->dx)); /* mov word ds:[0xA5F0], dx */
//     mem_write16(cpu, cpu->ds, 0xA5EE, (uint16_t)(cpu->ax)); /* mov word ds:[0xA5EE], ax */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17777(cpu);                           /* call 0x0000 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17257(cpu);                           /* call 0xFAE0 */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x1)); /* mov word ds:[0xBA92], 0x1 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x027C; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA90], dx */
//     mem_write16(cpu, cpu->ds, 0x452A, (uint16_t)(0x0)); /* mov word ds:[0x452A], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xA4DE, (uint16_t)(0xFFFF)); /* mov word ds:[0xA4DE], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xA4DA, (uint16_t)(0xFF9C)); /* mov word ds:[0xA4DA], 0xFF9C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4530)); /* mov ax, word ds:[0x4530] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    WORLD_RIGHT = 0x27F,    /* 639 = 640-wide world - 1: hotspot right edge (step 3: screen.h WORLD_W - 1) */
    HOT_LEFT = 0x25F,       /* WORLD_RIGHT - 32 */
    HOT_TOP = 0x91, HOT_BOTTOM = 0xAF, HOT_ID = 0x64, HOT_NAME = 0x5620,

    TABLE = 0x4384, ENTRY = 0x14, ENTRIES = 0xA,
    REC = 0xA5FA, REC_SIZE = 0x40,
    SLOTS = 0xA422, SLOT_SIZE = 0xB,
    FLAG_6FB6 = 0x6FB6, FLAG_BA92 = 0xBA92, CLEAR_A5F6 = 0xA5F6,
    STACK_LIMIT = 0x3DE4,

    ENTRY_PTR = -0x4, SLOT_PTR = -0x8, REC_PTR = -0xC   /* far pointers (offset, ds) */
};

static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

static uint16_t step_up(CPU *cpu, uint16_t v)
{
    int carry = cf(cpu);
    v = flags_add16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void les_local(CPU *cpu, int off)
{
    cpu->bx = local(cpu, off);
    cpu->es = local(cpu, off + 2);
}

static uint16_t at(CPU *cpu, uint16_t f) { return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + f)); }

static void call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_13C5);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void push_imm(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

static void walk_table(CPU *cpu)
{
    flags_logic16(cpu, 0);                      /* xor di, di */
    cpu->di = 0;
    set_local(cpu, REC_PTR + 2, cpu->ds);
    set_local(cpu, REC_PTR, REC);
    flags_logic16(cpu, 0);                      /* xor si, si */
    cpu->si = 0;
    set_local(cpu, ENTRY_PTR + 2, cpu->ds);
    set_local(cpu, ENTRY_PTR, TABLE);

    for (;;) {
        flags_cmp16(cpu, cpu->si, ENTRIES);
        if (!cc_l(cpu))
            break;
        les_local(cpu, ENTRY_PTR);
        flags_cmp16(cpu, at(cpu, 0xE), 0xFFFF);
        if (!zf(cpu)) {
            push16(cpu, at(cpu, 0xE));
            push16(cpu, cpu->si);
            call(cpu, fn_13F47, 0x4);           /* push cs + near call */
            cpu->di = step_up(cpu, cpu->di);
            {
                int32_t r = (int32_t)(int16_t)cpu->di * 0x64;
                cpu->ax = (uint16_t)r;
                cpu->dx = (uint16_t)((uint32_t)r >> 16);
                cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? FLAG_CF | FLAG_OF : 0);
            }
            les_local(cpu, REC_PTR);
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28), cpu->ax);
            set_local(cpu, REC_PTR, flags_add16(cpu, local(cpu, REC_PTR), REC_SIZE));
        }
        les_local(cpu, ENTRY_PTR);
        flags_cmp16(cpu, at(cpu, 0xC), 0);
        if (!zf(cpu)) {
            push16(cpu, cpu->si);
            call(cpu, fn_176EC, 0x2);           /* push cs + near call */
        }
        cpu->si = step_up(cpu, cpu->si);
        set_local(cpu, ENTRY_PTR, flags_add16(cpu, local(cpu, ENTRY_PTR), ENTRY));
    }
}

void setup_park_screen(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("setup_park_screen");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xC);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu))
        call(cpu, fn_031FF, 0);

    call(cpu, fn_0BB0B, 0);
    call(cpu, fn_13F21, 0);                     /* push cs + near call */
    call(cpu, fn_17751, 0);                     /* push cs + near call */
    push_imm(cpu, 0xFFFF);
    push_imm(cpu, 0x2);
    call(cpu, fn_0BCB4, 0x4);                   /* layout_bottom_icon_bar */

    walk_table(cpu);

    push16(cpu, cpu->ds);
    push_imm(cpu, HOT_NAME);
    push_imm(cpu, HOT_ID);
    push_imm(cpu, HOT_BOTTOM);
    push_imm(cpu, WORLD_RIGHT);                 /* x2: world right edge 639 */
    push_imm(cpu, HOT_TOP);
    push_imm(cpu, HOT_LEFT);
    call(cpu, fn_0B977, 0xE);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FLAG_6FB6), 0);
    if (zf(cpu)) {
        flags_logic16(cpu, 0);                  /* xor ax, ax */
        cpu->ax = 0;
        push16(cpu, cpu->ax);
        cpu->ax = 0xFFFF;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push_imm(cpu, HOT_ID);
        call(cpu, fn_0BA53, 0x8);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FLAG_BA92), 0);
    if (zf(cpu)) {
        flags_logic16(cpu, 0);                  /* xor si, si */
        cpu->si = 0;
        set_local(cpu, SLOT_PTR + 2, cpu->ds);
        set_local(cpu, SLOT_PTR, SLOTS);
        for (;;) {
            flags_cmp16(cpu, cpu->si, ENTRIES);
            if (!cc_l(cpu))
                break;
            les_local(cpu, SLOT_PTR);
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), 0xFFFF);
            cpu->si = step_up(cpu, cpu->si);
            set_local(cpu, SLOT_PTR, flags_add16(cpu, local(cpu, SLOT_PTR), SLOT_SIZE));
        }
        mem_write16(cpu, cpu->ds, CLEAR_A5F6, 0);
        call(cpu, fn_1555C, 0);                 /* push cs + near call */
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_17777(CPU *cpu) { setup_park_screen(cpu); }

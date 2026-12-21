/*
 * show_store_tab.c - cleaned body of fn_23936 (linear 0x23936).
 *
 * Far, entry 202C:3676. One word argument: ss:[bp+6] (store tab).
 * No locals. SI and DI (tab) saved. Called from store_screen_handler
 * (controls 0x64..0xC8 pass control - 0x64) and from the routine after
 * its own retf.
 *
 *   reset_object_tables()
 *   for i = 0; i < ds:0x6852[tab] (signed); i++:
 *     add_hotspot(record i of the tab's table at far ds:0x683E[tab * 4])
 *   for i = 0..9:
 *     add_hotspot(ds:0x5B04[i] record, id 5000 + i)
 *     if pen ds:0x438E[i * 0x14] == -2: update_hotspot(5000 + i, -1, -1, 0)
 *   layout_bottom_icon_bar(1, 9, 4, 2, -1)
 *   draw_library_picture("store.pic" (ds:0x68DE), tab + 1, 0x1B, 0x30)
 *   mark_all_dirty_tiles()
 *   if ds:[0xA27E] == 0: refresh_back_window()
 *   ds:[0x685C] = tab
 *   refresh_store_tab()
 *
 * The routine after the first retf (stack check, ds:[0x3C69] = 2, clears
 * ds:[0x686E]/[0x686C], copies ds:0x6895 to ds:0x689D, calls
 * show_store_tab(ds:[0x685C]), ...) is unreachable from this entry and is
 * kept only in the commented lift.
 *
 * Name inferred from behavior. fn_23936 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_23936(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_23936");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23936_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23936_000013:;
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_23936_0000AD;                  /* jmp 0x00AD */
// L_fn_23936_00001D:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x683E)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + 0x683E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[bx+0x683E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* push word es:[bx+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x683E))); /* mov bx, word ds:[bx+0x683E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x683E))); /* mov bx, word ds:[bx+0x683E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x683E))); /* mov bx, word ds:[bx+0x683E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x683E))); /* mov bx, word ds:[bx+0x683E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x683E))); /* mov bx, word ds:[bx+0x683E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_23936_0000AD:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6852)), cpu->si); /* cmp word ds:[bx+0x6852], si */
//     if (cc_le(cpu)) goto L_fn_23936_0000BA;  /* jle 0x00BA */
//     RECOMP_TICK(cpu);
//     goto L_fn_23936_00001D;                  /* jmp 0x001D */
// L_fn_23936_0000BA:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_23936_000121;                  /* jmp 0x0121 */
// L_fn_23936_0000BE:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B10))); /* push word ds:[bx+0x5B10] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0E))); /* push word ds:[bx+0x5B0E] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0A))); /* push word ds:[bx+0x5B0A] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B08))); /* push word ds:[bx+0x5B08] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B06))); /* push word ds:[bx+0x5B06] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B04))); /* push word ds:[bx+0x5B04] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_ne(cpu)) goto L_fn_23936_000120;  /* jne 0x0120 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_23936_000120:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_23936_000121:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_23936_0000BE;   /* jl 0x00BE */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1B);              /* mov ax, 0x1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68DE);            /* mov ax, 0x68DE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23936_00016C;  /* jne 0x016C */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
// L_fn_23936_00016C:;
//     mem_write16(cpu, cpu->ds, 0x685C, (uint16_t)(cpu->di)); /* mov word ds:[0x685C], di */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_236F5(cpu);                           /* call 0xFDBF */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23936_000183;   /* ja 0x0183 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23936_000183:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     mem_write16(cpu, cpu->ds, 0x686E, (uint16_t)(0x0)); /* mov word ds:[0x686E], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x686C, (uint16_t)(0x0)); /* mov word ds:[0x686C], 0x0 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6895);            /* mov ax, 0x6895 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x685C)); /* push word ds:[0x685C] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_23936(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D591(cpu);                           /* call 1D0A:04F1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_TAB          0x6
#define TAB_HOTSPOTS     0x683E   /* far pointer[tab] to 16-byte hotspot records */
#define TAB_HOTSPOT_COUNT 0x6852 /* int16[tab] */
#define PEN_HOTSPOTS     0x5B04   /* 16-byte records of the 10 pen hotspots (inferred) */
#define PENS             0x438E   /* pen records, 0x14 bytes; first word -2 = empty (inferred) */
#define STORE_PIC        0x68DE   /* "store.pic" */
#define STORE_BUSY       0xA27E
#define STORE_TAB        0x685C
#define PEN_HOTSPOT_ID   0x1388   /* 5000 */

/* les bx, ds:[bx + TAB_HOTSPOTS] after bx = tab * 4 */
#define TAB_PTR_BX \
    cpu->bx = cpu->di; cpu->bx = shl16(cpu, cpu->bx, cpu->cl)
#define LES_TAB { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + TAB_HOTSPOTS)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx + TAB_HOTSPOTS) + 2)); cpu->bx = _o; cpu->es = _s; }
/* bx = tab record base + i * 16 */
#define TAB_RECORD_BX \
    cpu->cl = 0x2; TAB_PTR_BX; LES_TAB; \
    cpu->ax = cpu->si; cpu->cl = 0x4; cpu->ax = shl16(cpu, cpu->ax, cpu->cl); \
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax)
#define TAB_RECORD_OFF_BX \
    cpu->cl = 0x2; TAB_PTR_BX; \
    cpu->bx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + TAB_HOTSPOTS)); \
    cpu->ax = cpu->si; cpu->cl = 0x4; cpu->ax = shl16(cpu, cpu->ax, cpu->cl); \
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax)
#define PEN_BX_16 cpu->bx = cpu->si; cpu->cl = 0x4; cpu->bx = shl16(cpu, cpu->bx, cpu->cl)

/* Linear 0x23936. */
void show_store_tab(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_23936");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_TAB);
    stack_check(cpu, SEG_202C);

    far_call(cpu, SEG_202C, fn_0BB0B);        /* reset_object_tables */

    /* Hotspots of this tab. */
    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    while (1) {
        cpu->bx = cpu->di;
        cpu->bx = shl16(cpu, cpu->bx, 0x1);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + TAB_HOTSPOT_COUNT)), cpu->si);
        if (cc_le(cpu))
            break;
        RECOMP_TICK(cpu);
        TAB_RECORD_BX;
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)));
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)));
        TAB_RECORD_OFF_BX;
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)));
        TAB_RECORD_OFF_BX;
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)));
        TAB_RECORD_OFF_BX;
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)));
        TAB_RECORD_OFF_BX;
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
        TAB_RECORD_OFF_BX;
        push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
        far_call(cpu, SEG_202C, fn_0B977);    /* add_hotspot */
        pop_args(cpu, 0xE);
        cpu->si = inc16(cpu, cpu->si);
    }

    /* The 10 pen hotspots, ids 5000..5009; empty pens are disabled. */
    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    while (1) {
        flags_cmp16(cpu, cpu->si, 0xA);
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        PEN_BX_16;
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_HOTSPOTS + 0xC)));
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_HOTSPOTS + 0xA)));
        cpu->ax = cpu->si;
        cpu->ax = flags_add16(cpu, cpu->ax, PEN_HOTSPOT_ID);
        push16(cpu, cpu->ax);
        PEN_BX_16;
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_HOTSPOTS + 0x6)));
        PEN_BX_16;
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_HOTSPOTS + 0x4)));
        PEN_BX_16;
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_HOTSPOTS + 0x2)));
        PEN_BX_16;
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_HOTSPOTS)));
        far_call(cpu, SEG_202C, fn_0B977);    /* add_hotspot */
        pop_args(cpu, 0xE);
        cpu->ax = cpu->si;
        cpu->dx = 0x14;
        imul16(cpu, cpu->dx);
        cpu->bx = cpu->ax;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PENS)), 0xFFFE);
        if (cc_e(cpu)) {
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
            push16(cpu, cpu->ax);
            cpu->ax = 0xFFFF;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ax);
            cpu->ax = cpu->si;
            cpu->ax = flags_add16(cpu, cpu->ax, PEN_HOTSPOT_ID);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_202C, fn_0BA53);    /* update_hotspot(id, -1, -1, 0) */
            pop_args(cpu, 0x8);
        }
        cpu->si = inc16(cpu, cpu->si);
    }

    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    cpu->ax = 0x4;
    push16(cpu, cpu->ax);
    cpu->ax = 0x9;
    push16(cpu, cpu->ax);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0BCB4);        /* layout_bottom_icon_bar */
    pop_args(cpu, 0xA);
    cpu->ax = 0x30;
    push16(cpu, cpu->ax);
    cpu->ax = 0x1B;
    push16(cpu, cpu->ax);
    cpu->ax = cpu->di;
    cpu->ax = inc16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = STORE_PIC;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0EC68);        /* draw_library_picture */
    pop_args(cpu, 0xA);
    far_call(cpu, SEG_202C, fn_0C2EF);        /* mark_all_dirty_tiles */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0);
    if (cc_e(cpu))
        far_call(cpu, SEG_202C, fn_0C1F6);    /* refresh_back_window */
    mem_write16(cpu, cpu->ds, STORE_TAB, cpu->di);
    push16(cpu, SEG_202C);
    near_call(cpu, fn_236F5);                 /* refresh_store_tab */

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x23936: address shim for existing call sites. */
void fn_23936(CPU *cpu) { show_store_tab(cpu); }

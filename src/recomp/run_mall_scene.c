/*
 * run_mall_scene.c - cleaned body of fn_1B793 (linear 0x1B793).
 *
 * Far, entry 1B5D:01C3. No arguments. Frame of 4 bytes: ss:[bp-0x2]:ss:[bp-0x4]
 * handle of the temporary allocation. SI (loop index) is saved. Game state 1
 * handler in run_game_state_machine. Returns 1.
 *
 *   load "mall.act"; fn_0C2C3(ds:0x4292); fn_0C2C3(ds:0x4292 == 0)
 *   load_picture("mall.pic", ...)
 *   set_plane_stride(WORLD_STRIDE); blit_rect_to_window(ds:0xA240, 0,0,0,0,
 *       PIC_W, SCREEN_H, 2); set_plane_stride(SCREEN_STRIDE)
 *   install the scene handlers ds:0x97DF..0x97F5; ds:0x3DEE = 0; fn_0BB0B()
 *   for si = 0 .. ds:0x590C - 1: hotspot record ds:0x589C + si*0x10 -> fn_0B977
 *   fn_0BA53(0x6A, -1, -1, 0); byte es:ds:0x91D1 + 0x561 = 0
 *   layout_bottom_icon_bar(1, 3, 0xB, -1)
 *   copy 3 bytes into ds:0xB911, ds:0xB90E, ds:0xB90B; fn_0C2EF()
 *   ds:0xB8E7 = fn_0E1D5(1)
 *   for si = 0 .. 9: ds:0xB8E9[si] = rand() % 1000; ds:0xB8E9[ds:0xB8E7] = 1
 *   allocate 0xB94 bytes (handle at ss:[bp-0x4]); lock it into ds:0xB8E1
 *   fn_0ABE8(ds:0xB8E1, 0x172, 8); fn_08F75()
 *   load brushes "biplane.abt" and "rooster.abt" into ds:0xBA98, ds:0xBA9C
 *   if bit 1 of ds:0xBFBA: while fn_0C5D0() != 0: fn_0C5AC()
 *   working cash ds:0xBAD4 = committed cash ds:0x5C3A
 *   fn_0172F(scroll, committed cash > 1 ? cash : 1); if result > 0 save the
 *       scroll position
 *   fn_0B73A(1, ds:0x3F60 - 1); free the allocation; fn_0E659(ds:0x3F60 - 1)
 *
 * The stride / width / height immediates keep their screen.h names
 * (WORLD_STRIDE, SCREEN_STRIDE, PIC_W, SCREEN_H). The name run_mall_scene is
 * inferred from behavior. fn_1B793 is a one-line shim.
 *
 * src/recomp/fn_1B793_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

/* DGROUP globals */
#define DIRTY_MAP_SELECT     0x4292   /* byte */
#define PIC_PTR_LO           0xA240
#define PIC_PTR_HI           0xA242
#define SCROLL_TARGET        0x3DEE
#define HANDLER_97DF         0x97DF
#define HANDLER_97E1         0x97E1
#define HANDLER_97E3         0x97E3
#define HANDLER_97E5         0x97E5
#define HANDLER_97E7         0x97E7
#define HANDLER_97E9         0x97E9
#define HANDLER_97EB         0x97EB
#define HANDLER_97ED         0x97ED
#define HANDLER_97EF         0x97EF
#define HANDLER_97F1         0x97F1
#define HANDLER_97F3         0x97F3
#define HANDLER_97F5         0x97F5
#define MALL_HOTSPOTS        0x589C   /* 16-byte hotspot records (inferred) */
#define MALL_HOTSPOT_COUNT   0x590C
#define OBJECT_TABLE_PTR     0x91D1   /* far pointer */
#define SAVED_B911           0xB911
#define SAVED_B90E           0xB90E
#define SAVED_B90B           0xB90B
#define SRC_9B52             0x9B52
#define SRC_9B4F             0x9B4F
#define SRC_9D4D             0x9D4D
#define MALL_CHOICE          0xB8E7
#define MALL_TIMERS_NEG      0x4717   /* subtracted from bx: timers at ds:0xB8E9 */
#define MALL_BUF_LO          0xB8E1
#define MALL_BUF_HI          0xB8E3
#define BRUSH_BA98           0xBA98
#define BRUSH_BA9A           0xBA9A
#define BRUSH_BA9C           0xBA9C
#define BRUSH_BA9E           0xBA9E
#define EVENT_FLAGS          0xBFBA   /* byte */
#define COMMITTED_CASH_LO    0x5C3A
#define COMMITTED_CASH_HI    0x5C3C
#define WORKING_CASH_LO      0xBAD4
#define WORKING_CASH_HI      0xBAD6
#define SCROLL_5858          0x5858
#define SCROLL_POS_LO        0x585A
#define SCROLL_POS_HI        0x585C
#define SCROLL_SAVED_5852    0x5852
#define SCROLL_SAVED_LO      0x5854
#define SCROLL_SAVED_HI      0x5856
#define SCENE_COUNT          0x3F60

/* strings */
#define STR_MALL_ACT         0x59DE   /* "mall.act" */
#define STR_MALL_PIC         0x59E7   /* "mall.pic" */
#define STR_BIPLANE_ABT      0x59F0   /* "biplane.abt" */
#define STR_ROOSTER_ABT      0x59FC   /* "rooster.abt" */

/* frame slots */
#define LOCAL_HANDLE_HI      (-0x2)
#define LOCAL_HANDLE_LO      (-0x4)

// Old lifted code, kept for review:
//
// void fn_1B793(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1B793");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1B793_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1B793_000012:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x59DE);            /* mov ax, 0x59DE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x59E7);            /* mov ax, 0x59E7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E7F5(cpu);                           /* call 0D88:0F75 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(PIC_W);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FB30(cpu);                           /* call 0F0B:0A80 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
//     cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E5], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x7D2)); /* mov word ds:[0x97E3], 0x7D2 */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x1B5D)); /* mov word ds:[0x97ED], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1128)); /* mov word ds:[0x97EB], 0x1128 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97F1], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x4BF)); /* mov word ds:[0x97EF], 0x4BF */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x1B5D)); /* mov word ds:[0x97F5], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x1)); /* mov word ds:[0x97F3], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1B793_00012B;                  /* jmp 0x012B */
// L_fn_1B793_0000EC:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58A8))); /* push word ds:[bx+0x58A8] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58A6))); /* push word ds:[bx+0x58A6] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58A4))); /* push word ds:[bx+0x58A4] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58A2))); /* push word ds:[bx+0x58A2] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58A0))); /* push word ds:[bx+0x58A0] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589E))); /* push word ds:[bx+0x589E] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589C))); /* push word ds:[bx+0x589C] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1B793_00012B:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x590C)); /* cmp si, word ds:[0x590C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1B793_0000EC;   /* jl 0x00EC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x561), (uint8_t)(0x0)); /* mov byte es:[bx+0x561], 0x0 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9B52);            /* mov ax, 0x9B52 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB911);            /* mov ax, 0xB911 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9B4F);            /* mov ax, 0x9B4F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB90E);            /* mov ax, 0xB90E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9D4D);            /* mov ax, 0x9D4D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB90B);            /* mov ax, 0xB90B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E1D5(cpu);                           /* call 0D88:0955 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xB8E7, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8E7], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1B793_0001D5;                  /* jmp 0x01D5 */
// L_fn_1B793_0001C1:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3E8);             /* mov bx, 0x3E8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x01CA; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4717], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1B793_0001D5:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1B793_0001C1;   /* jl 0x01C1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E7)); /* mov bx, word ds:[0xB8E7] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717), (uint16_t)(0x1)); /* mov word ds:[bx+-0x4717], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0xB94);             /* mov dx, 0xB94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xB8E3, (uint16_t)(cpu->dx)); /* mov word ds:[0xB8E3], dx */
//     mem_write16(cpu, cpu->ds, 0xB8E1, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8E1], ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x172);             /* mov ax, 0x172 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E1)); /* push word ds:[0xB8E1] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0ABE8(cpu);                           /* call 091D:1A18 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x59F0);            /* mov ax, 0x59F0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x59FC);            /* mov ax, 0x59FC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
//     mem_write16(cpu, cpu->ds, 0xBA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
//     flags_logic8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA) & 0x2); /* test byte ds:[0xBFBA], 0x2 */
//     if (cc_e(cpu)) goto L_fn_1B793_00026F;   /* je 0x026F */
//     goto L_fn_1B793_000266;                  /* jmp 0x0266 */
// L_fn_1B793_000261:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
// L_fn_1B793_000266:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5D0(cpu);                           /* call 0B29:1340 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_1B793_000261;  /* jne 0x0261 */
// L_fn_1B793_00026F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
//     if (cc_l(cpu)) goto L_fn_1B793_000296;   /* jl 0x0296 */
//     if (cc_g(cpu)) goto L_fn_1B793_00028D;   /* jg 0x028D */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x1); /* cmp word ds:[0x5C3A], 0x1 */
//     if (cc_be(cpu)) goto L_fn_1B793_000296;  /* jbe 0x0296 */
// L_fn_1B793_00028D:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov dx, word ds:[0x5C3C] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
//     goto L_fn_1B793_00029B;                  /* jmp 0x029B */
// L_fn_1B793_000296:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_1B793_00029B:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x585C)); /* push word ds:[0x585C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x585A)); /* push word ds:[0x585A] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_l(cpu)) goto L_fn_1B793_0002C8;   /* jl 0x02C8 */
//     if (cc_g(cpu)) goto L_fn_1B793_0002B4;   /* jg 0x02B4 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_be(cpu)) goto L_fn_1B793_0002C8;  /* jbe 0x02C8 */
// L_fn_1B793_0002B4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5858)); /* mov ax, word ds:[0x5858] */
//     mem_write16(cpu, cpu->ds, 0x5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
//     mem_write16(cpu, cpu->ds, 0x5856, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
//     mem_write16(cpu, cpu->ds, 0x5854, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
// L_fn_1B793_0002C8:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void run_mall_scene(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1B793");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1B5D);
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_MALL_ACT);            /* mov ax, 0x59DE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0D885);       /* call 0D88:0005 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DIRTY_MAP_SELECT)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0C2C3);       /* call 0B29:1033 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DIRTY_MAP_SELECT)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0C2C3);       /* call 0B29:1033 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_MALL_PIC);            /* mov ax, 0x59E7 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0E7F5);       /* call 0D88:0F75 */
    pop_args(cpu, 0xE);                          /* add sp, 0xE */
    cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0B099);       /* call 091D:1EC9 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(PIC_W);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, PIC_PTR_HI)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, PIC_PTR_LO)); /* push word ds:[0xA240] */
    far_call(cpu, SEG_1B5D, fn_0FB30);       /* call 0F0B:0A80 */
    pop_args(cpu, 0x12);                          /* add sp, 0x12 */
    cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0B099);       /* call 091D:1EC9 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, HANDLER_97E5, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E5], 0x1B5D */
    mem_write16(cpu, cpu->ds, HANDLER_97E3, (uint16_t)(0x7D2)); /* mov word ds:[0x97E3], 0x7D2 */
    mem_write16(cpu, cpu->ds, HANDLER_97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, HANDLER_97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, HANDLER_97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, HANDLER_97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, HANDLER_97ED, (uint16_t)(0x1B5D)); /* mov word ds:[0x97ED], 0x1B5D */
    mem_write16(cpu, cpu->ds, HANDLER_97EB, (uint16_t)(0x1128)); /* mov word ds:[0x97EB], 0x1128 */
    mem_write16(cpu, cpu->ds, HANDLER_97F1, (uint16_t)(0x1B5D)); /* mov word ds:[0x97F1], 0x1B5D */
    mem_write16(cpu, cpu->ds, HANDLER_97EF, (uint16_t)(0x4BF)); /* mov word ds:[0x97EF], 0x4BF */
    mem_write16(cpu, cpu->ds, HANDLER_97F5, (uint16_t)(0x1B5D)); /* mov word ds:[0x97F5], 0x1B5D */
    mem_write16(cpu, cpu->ds, HANDLER_97F3, (uint16_t)(0x1)); /* mov word ds:[0x97F3], 0x1 */
    mem_write16(cpu, cpu->ds, SCROLL_TARGET, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
    far_call(cpu, SEG_1B5D, fn_0BB0B);       /* call 0B29:087B */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Mall hotspots: ds:0x590C records of 16 bytes at ds:0x589C. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, MALL_HOTSPOT_COUNT)); /* cmp si, word ds:[0x590C] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MALL_HOTSPOTS + 0xC))); /* push word ds:[bx+0x58A8] */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MALL_HOTSPOTS + 0xA))); /* push word ds:[bx+0x58A6] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MALL_HOTSPOTS + 8))); /* push word ds:[bx+0x58A4] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MALL_HOTSPOTS + 6))); /* push word ds:[bx+0x58A2] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MALL_HOTSPOTS + 4))); /* push word ds:[bx+0x58A0] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MALL_HOTSPOTS + 2))); /* push word ds:[bx+0x589E] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + MALL_HOTSPOTS))); /* push word ds:[bx+0x589C] */
        far_call(cpu, SEG_1B5D, fn_0B977);       /* call 0B29:06E7 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0BA53);       /* call 0B29:07C3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, OBJECT_TABLE_PTR); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(OBJECT_TABLE_PTR + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x561), (uint8_t)(0x0)); /* mov byte es:[bx+0x561], 0x0 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0BCB4);       /* call 0B29:0A24 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SRC_9B52);            /* mov ax, 0x9B52 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SAVED_B911);            /* mov ax, 0xB911 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SRC_9B4F);            /* mov ax, 0x9B4F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SAVED_B90E);            /* mov ax, 0xB90E */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SRC_9D4D);            /* mov ax, 0x9D4D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(SAVED_B90B);            /* mov ax, 0xB90B */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_04FB8);       /* call 0000:4FB8 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    far_call(cpu, SEG_1B5D, fn_0C2EF);       /* call 0B29:105F */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0E1D5);       /* call 0D88:0955 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, MALL_CHOICE, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8E7], ax */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Ten random timers 0..999; the chosen one ds:0xB8E7 starts at 1. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        far_call(cpu, SEG_1B5D, fn_01B4D);       /* call 0000:1B4D */
        cpu->bx = (uint16_t)(0x3E8);             /* mov bx, 0x3E8 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x01CA; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - MALL_TIMERS_NEG), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4717], dx */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MALL_CHOICE)); /* mov bx, word ds:[0xB8E7] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - MALL_TIMERS_NEG), (uint16_t)(0x1)); /* mov word ds:[bx+-0x4717], 0x1 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->dx = (uint16_t)(0xB94);             /* mov dx, 0xB94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    far_call(cpu, SEG_1B5D, fn_2EF2B);       /* call 2EE1:011B */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    set_bp16(cpu, LOCAL_HANDLE_HI, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_HANDLE_LO, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_2F498);       /* call 2EE1:0688 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, MALL_BUF_HI, (uint16_t)(cpu->dx)); /* mov word ds:[0xB8E3], dx */
    mem_write16(cpu, cpu->ds, MALL_BUF_LO, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8E1], ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x172);             /* mov ax, 0x172 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, MALL_BUF_LO)); /* push word ds:[0xB8E1] */
    far_call(cpu, SEG_1B5D, fn_0ABE8);       /* call 091D:1A18 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    far_call(cpu, SEG_1B5D, fn_08F75);       /* call 0862:0955 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_BIPLANE_ABT);            /* mov ax, 0x59F0 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, BRUSH_BA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, BRUSH_BA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(STR_ROOSTER_ABT);            /* mov ax, 0x59FC */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, BRUSH_BA9E, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9E], dx */
    mem_write16(cpu, cpu->ds, BRUSH_BA9C, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA9C], ax */
    flags_logic8(cpu, mem_read8(cpu, cpu->ds, EVENT_FLAGS) & 0x2); /* test byte ds:[0xBFBA], 0x2 */
    /* Drain pending events while bit 1 of ds:0xBFBA is set. */
    if (!cc_e(cpu)) {
        for (;;) {
            far_call(cpu, SEG_1B5D, fn_0C5D0);       /* call 0B29:1340 */
            { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            RECOMP_TICK(cpu);
            if (!cc_ne(cpu)) {
                break;
            }
            far_call(cpu, SEG_1B5D, fn_0C5AC);       /* call 0B29:131C */
        }
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, WORKING_CASH_HI, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, WORKING_CASH_LO, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
    /* DX:AX = committed cash ds:0x5C3A if it is > 1 (signed), else 1. */
    if (cc_l(cpu)) {
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    } else if (cc_g(cpu)) {
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov dx, word ds:[0x5C3C] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov ax, word ds:[0x5C3A] */
    } else {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), 0x1); /* cmp word ds:[0x5C3A], 0x1 */
        if (cc_be(cpu)) {
            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
            cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
        } else {
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* mov dx, word ds:[0x5C3C] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* mov ax, word ds:[0x5C3A] */
        }
    }
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, SCROLL_POS_HI)); /* push word ds:[0x585C] */
    push16(cpu, mem_read16(cpu, cpu->ds, SCROLL_POS_LO)); /* push word ds:[0x585A] */
    far_call(cpu, SEG_1B5D, fn_0172F);       /* call 0000:172F */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    /* If the 32-bit result is > 0, remember the scroll position. */
    if (!cc_l(cpu)) {
        if (cc_g(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_5858)); /* mov ax, word ds:[0x5858] */
            mem_write16(cpu, cpu->ds, SCROLL_SAVED_5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_HI)); /* mov ax, word ds:[0x585C] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_LO)); /* mov dx, word ds:[0x585A] */
            mem_write16(cpu, cpu->ds, SCROLL_SAVED_HI, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
            mem_write16(cpu, cpu->ds, SCROLL_SAVED_LO, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
        } else {
            { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
            if (!cc_be(cpu)) {
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_5858)); /* mov ax, word ds:[0x5858] */
                mem_write16(cpu, cpu->ds, SCROLL_SAVED_5852, (uint16_t)(cpu->ax)); /* mov word ds:[0x5852], ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_HI)); /* mov ax, word ds:[0x585C] */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, SCROLL_POS_LO)); /* mov dx, word ds:[0x585A] */
                mem_write16(cpu, cpu->ds, SCROLL_SAVED_HI, (uint16_t)(cpu->ax)); /* mov word ds:[0x5856], ax */
                mem_write16(cpu, cpu->ds, SCROLL_SAVED_LO, (uint16_t)(cpu->dx)); /* mov word ds:[0x5854], dx */
            }
        }
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCENE_COUNT)); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0B73A);       /* call 0B29:04AA */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    push16(cpu, bp16(cpu, LOCAL_HANDLE_HI)); /* push word ss:[bp+-0x2] */
    push16(cpu, bp16(cpu, LOCAL_HANDLE_LO)); /* push word ss:[bp+-0x4] */
    far_call(cpu, SEG_1B5D, fn_2F28C);       /* call 2EE1:047C */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SCENE_COUNT)); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1B5D, fn_0E659);       /* call 0D88:0DD9 */
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1B793(CPU *cpu) { run_mall_scene(cpu); }



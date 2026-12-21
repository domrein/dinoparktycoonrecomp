/*
 * setup_dinomart_screen.c - cleaned body of fn_2508C (linear 0x2508C).
 *
 * Far, entry 234B:1C41. No arguments. Frame of 8 bytes:
 *   ss:[bp-0x2]  top y (0x3B)
 *   ss:[bp-0x4]  column width (0x3B)
 *   ss:[bp-0x6]  row height (0x25)
 *   ss:[bp-0x8]  next hotspot id (starts at 100)
 * SI (column / item) and DI (column x, starts at 2) are saved. Returns 0.
 *
 *   (widescreen build: wide screen on, ds:0xBB22 centering offset)
 *   ds:0x3C69 = 1; load "dinomart.pic" (ds:0x68FF); fn_0BB0B
 *   ds:0xBB1A = -1; ds:0x685E = 0
 *   for si = 0 .. 9: two hotspots per column (upper and lower row), ids
 *       from 100 upward; x += 0x40
 *   scroll ds:0x3C58 = ds:0x3DEE = ds:0x6870 (clamped to SCROLL_MAX when wide)
 *   for si = 0 .. 0x12: if byte ds:0xBB24[si] == 0: fn_247FA(si)
 *   if byte ds:0x6872 != 0: fn_24781
 *   layout_bottom_icon_bar(1, 5, 9, 2, -1); fn_0BF31(9, 0); fn_0BF31(5, 1)
 *   ds:0x452A = 0; fn_24896; fn_1A4A6(-1, 0)
 *
 * The routine after the retf is kept verbatim. The name
 * setup_dinomart_screen is inferred from behavior. fn_2508C is a one-line
 * shim.
 *
 * src/recomp/fn_2508C_test.c runs a verbatim lifted copy beside this body.
 */
#include "screen.h"
#include "gen/recomp_all.h"
#include "clean_ops.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
#endif

#define SCREEN_KIND      0x3C69
#define STR_DINOMART_PIC 0x68FF   /* "dinomart.pic" */
#define SELECTED_ITEM    0xBB1A
#define SHOP_FLAG        0x685E
#define SHOP_SCROLL      0x6870
#define SCROLL_TARGET    0x3C58
#define SCROLL_X         0x3DEE
#define ITEM_FLAGS       (-0x44DC) /* byte[19] ds:0xBB24 */
#define REFUND_PENDING   0x6872
#define PARK_FLAG        0x452A
#define TOP_Y            (-0x2)
#define COL_W            (-0x4)
#define ROW_H            (-0x6)
#define NEXT_ID          (-0x8)

// Old lifted code, kept for review:
//
// void fn_2508C(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_2508C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2508C_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2508C_000013:;
// #ifdef DINO_DYNAMIC_VGA
//     vga_set_wide_screen(cpu, 1);
//     {
//         uint16_t _bx = mem_read16(cpu, cpu->ds, 0x97F9);
//         uint16_t _es = mem_read16(cpu, cpu->ds, 0x97FB);
//         uint16_t _w  = mem_read16(cpu, _es, (uint16_t)(_bx + 0x258));
//         mem_write16(cpu, cpu->ds, 0xBB22, (uint16_t)((uint16_t)(SCREEN_W - _w) >> 1));
//     }
// #endif
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68FF);            /* mov ax, 0x68FF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x3B)); /* mov word ss:[bp+-0x2], 0x3B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x3B)); /* mov word ss:[bp+-0x4], 0x3B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x25)); /* mov word ss:[bp+-0x6], 0x25 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x64)); /* mov word ss:[bp+-0x8], 0x64 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2508C_0000B1;                  /* jmp 0x00B1 */
// L_fn_2508C_000057:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)))); /* add ax, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add ax, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x37)); /* add ax, 0x37 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x40)); /* add di, 0x40 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2508C_0000B1:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2508C_000057;   /* jl 0x0057 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6870)); /* mov ax, word ds:[0x6870] */
// #ifdef DINO_DYNAMIC_VGA
//     if ((int16_t)cpu->ax > (int16_t)SCROLL_MAX) cpu->ax = SCROLL_MAX;
// #endif
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2508C_0000D6;                  /* jmp 0x00D6 */
// L_fn_2508C_0000C3:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x44DC))); /* mov al, byte ds:[si+-0x44DC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2508C_0000D5;  /* jne 0x00D5 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_247FA(cpu);                           /* call 0xF76E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2508C_0000D5:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2508C_0000D6:;
//     flags_cmp16(cpu, cpu->si, 0x13);         /* cmp si, 0x13 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2508C_0000C3;   /* jl 0x00C3 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x6872), 0x0); /* cmp byte ds:[0x6872], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2508C_0000E6;   /* je 0x00E6 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24781(cpu);                           /* call 0xF6F5 */
// L_fn_2508C_0000E6:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x452A, (uint16_t)(0x0)); /* mov word ds:[0x452A], 0x0 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24896(cpu);                           /* call 0xF80A */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4A6(cpu);                           /* call 1984:0C66 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2508C_00014D;   /* ja 0x014D */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2508C_00014D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, (uint16_t)(SCREEN_W + 1))); /* add ax, 0x141 */
//     mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB14], ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB18], ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_2508C_000189;  /* jne 0x0189 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24781(cpu);                           /* call 0xF6F5 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
// L_fn_2508C_000189:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void setup_dinomart_screen(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_2508C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_234B);
#ifdef DINO_DYNAMIC_VGA
    vga_set_wide_screen(cpu, 1);
    {
        uint16_t _bx = mem_read16(cpu, cpu->ds, 0x97F9);
        uint16_t _es = mem_read16(cpu, cpu->ds, 0x97FB);
        uint16_t _w  = mem_read16(cpu, _es, (uint16_t)(_bx + 0x258));
        mem_write16(cpu, cpu->ds, 0xBB22, (uint16_t)((uint16_t)(SCREEN_W - _w) >> 1));
    }
#endif
    /* screen kind ds:0x3C69 = 1; load "dinomart.pic" */
    mem_write16(cpu, cpu->ds, SCREEN_KIND, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STR_DINOMART_PIC;            /* mov ax, 0x68FF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0F033);           /* call 0D88:17B3 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    /* no item selected; ds:0x685E = 0 */
    mem_write16(cpu, cpu->ds, SELECTED_ITEM, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
    mem_write16(cpu, cpu->ds, SHOP_FLAG, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
    cpu->di = (uint16_t)(0x2);               /* mov di, 0x2 */
    /* column geometry: top y 0x3B, width 0x3B, row height 0x25; ids start at 100; x = 2 */
    set_bp16(cpu, TOP_Y, (uint16_t)(0x3B)); /* mov word ss:[bp+-0x2], 0x3B */
    set_bp16(cpu, COL_W, (uint16_t)(0x3B)); /* mov word ss:[bp+-0x4], 0x3B */
    set_bp16(cpu, ROW_H, (uint16_t)(0x25)); /* mov word ss:[bp+-0x6], 0x25 */
    set_bp16(cpu, NEXT_ID, (uint16_t)(0x64)); /* mov word ss:[bp+-0x8], 0x64 */
    far_call(cpu, SEG_234B, fn_0BB0B);           /* call 0B29:087B */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* ten columns: upper hotspot (x, top, x + w - 1, top + h - 1) and lower hotspot (x, top + 0x37, x + w - 1, top + h + 0x36) */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(bp16(cpu, NEXT_ID)); /* mov ax, word ss:[bp+-0x8] */
        { int _cf = cf(cpu); set_bp16(cpu, NEXT_ID, (uint16_t)(flags_add16(cpu, bp16(cpu, NEXT_ID), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(bp16(cpu, TOP_Y)); /* mov ax, word ss:[bp+-0x2] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, ROW_H))); /* add ax, word ss:[bp+-0x6] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, COL_W))); /* add ax, word ss:[bp+-0x4] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, TOP_Y)); /* push word ss:[bp+-0x2] */
        push16(cpu, cpu->di);                    /* push di */
        far_call(cpu, SEG_234B, fn_0B977);           /* call 0B29:06E7 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(bp16(cpu, NEXT_ID)); /* mov ax, word ss:[bp+-0x8] */
        { int _cf = cf(cpu); set_bp16(cpu, NEXT_ID, (uint16_t)(flags_add16(cpu, bp16(cpu, NEXT_ID), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(bp16(cpu, TOP_Y)); /* mov ax, word ss:[bp+-0x2] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, ROW_H))); /* add ax, word ss:[bp+-0x6] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, COL_W))); /* add ax, word ss:[bp+-0x4] */
        cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(bp16(cpu, TOP_Y)); /* mov ax, word ss:[bp+-0x2] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x37)); /* add ax, 0x37 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->di);                    /* push di */
        far_call(cpu, SEG_234B, fn_0B977);           /* call 0B29:06E7 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x40)); /* add di, 0x40 */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, SHOP_SCROLL)); /* mov ax, word ds:[0x6870] */
#ifdef DINO_DYNAMIC_VGA
    if ((int16_t)cpu->ax > (int16_t)SCROLL_MAX) cpu->ax = SCROLL_MAX;
#endif
    /* scroll = ds:0x6870 (clamped to SCROLL_MAX in the widescreen build) */
    mem_write16(cpu, cpu->ds, SCROLL_TARGET, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, SCROLL_X, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* 19 shop items: draw each one whose flag byte ds:0xBB24[si] is 0 */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x13);         /* cmp si, 0x13 */
        RECOMP_TICK(cpu);
        if (cc_ge(cpu)) break;
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->si + ITEM_FLAGS)))); /* mov al, byte ds:[si+-0x44DC] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->ax = logic16(cpu, cpu->ax); /* or ax, ax */
        if (cc_e(cpu)) {
            push16(cpu, cpu->si);                    /* push si */
            push16(cpu, SEG_234B);                       /* push cs */
            near_call(cpu, fn_247FA);                    /* call 0xF76E */
            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, REFUND_PENDING), 0x0); /* cmp byte ds:[0x6872], 0x0 */
    /* refund pending: fn_24781 */
    if (cc_ne(cpu)) {
        push16(cpu, SEG_234B);                       /* push cs */
        near_call(cpu, fn_24781);                    /* call 0xF6F5 */
    }
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* layout_bottom_icon_bar(1, 5, 9, 2, -1); disable control 9; enable control 5 */
    far_call(cpu, SEG_234B, fn_0BCB4);           /* call 0B29:0A24 */
    pop_args(cpu, 0xA);                          /* add sp, 0xA */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);           /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0BF31);           /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    /* ds:0x452A = 0; draw the shop; fn_1A4A6(-1, 0) */
    mem_write16(cpu, cpu->ds, PARK_FLAG, (uint16_t)(0x0)); /* mov word ds:[0x452A], 0x0 */
    push16(cpu, SEG_234B);                       /* push cs */
    near_call(cpu, fn_24896);                    /* call 0xF80A */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_1A4A6);           /* call 1984:0C66 */
    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    /* return 0 */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;

    /* Unreachable tail, kept verbatim: a second routine decoded after the
     * retf (refund of the selected item, inferred). */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2508C_00014D;   /* ja 0x014D */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2508C_00014D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, (uint16_t)(SCREEN_W + 1))); /* add ax, 0x141 */
    mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB14], ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB18], ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
    if (cc_ne(cpu)) goto L_fn_2508C_000189;  /* jne 0x0189 */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24781(cpu);                           /* call 0xF6F5 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
L_fn_2508C_000189:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2508C(CPU *cpu) { setup_dinomart_screen(cpu); }

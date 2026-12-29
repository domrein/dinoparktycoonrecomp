#include "recomp_all.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
#endif
#include "screen.h"

/* draw_cash_caption (fn_20319), linear 0x20319, is cleaned in draw_cash_caption.c. */

/* draw_park_status_summary (fn_20345), linear 0x20345, is in draw_park_status_summary.c. */

/* update_coin_counter (fn_205B0), linear 0x205B0, is in update_coin_counter.c. */


/* Screen per-frame 202C:04CE. The lifter left it after a retf, so the far call missed. */
/* picture_view_click_handler (fn_2078E), linear 0x2078E, is cleaned in picture_view_click_handler.c. */

/* Screen enter 202C:0557. The lifter left it after a retf, so the far call missed. */
/* enter_picture_view_screen (fn_20817), linear 0x20817, is cleaned in enter_picture_view_screen.c. */


/* draw_report_year_button, linear 0x20ADE, is cleaned in draw_report_year_button.c. */

/* draw_report_year_buttons (fn_20BF0), linear 0x20BF0, is cleaned in draw_report_year_buttons.c. */

/* compute_month_ledger_totals, linear 0x20C80, is cleaned in compute_month_ledger_totals.c. */

/* draw_triple_line (fn_20E28), linear 0x20E28, is cleaned in draw_triple_line.c. */

void fn_20E95(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_20E95");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x204)); /* sub sp, 0x204 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_20E95_000014;   /* ja 0x0014 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_20E95_000014:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x4); /* cmp word ds:[0xCCFC], 0x4 */
    if (cc_ge(cpu)) goto L_fn_20E95_00002B;  /* jge 0x002B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
    goto L_fn_20E95_00002E;                  /* jmp 0x002E */
L_fn_20E95_00002B:;
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
L_fn_20E95_00002E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x3); /* cmp word ss:[bp+0x6], 0x3 */
    if (cc_ne(cpu)) goto L_fn_20E95_000042;  /* jne 0x0042 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x8], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0xCBF3)); /* mov word ss:[bp+-0xA], 0xCBF3 */
    goto L_fn_20E95_000136;                  /* jmp 0x0136 */
L_fn_20E95_000042:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x4); /* cmp word ss:[bp+0x6], 0x4 */
    if (cc_ne(cpu)) goto L_fn_20E95_0000BB;  /* jne 0x00BB */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    goto L_fn_20E95_0000B3;                  /* jmp 0x00B3 */
L_fn_20E95_00004F:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_20E95_0000AB;                  /* jmp 0x00AB */
L_fn_20E95_000053:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3753))); /* mov ax, word ds:[bx+-0x3753] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3755))); /* mov dx, word ds:[bx+-0x3755] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(0x30);              /* mov bx, 0x30 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3935)))); /* sub ax, word ds:[bx+-0x3935] */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3933)), 16)); /* sbb dx, word ds:[bx+-0x3933] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(0x30);              /* mov bx, 0x30 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x204)); /* lea dx, word ss:[bp+-0x204] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_20E95_0000AB:;
    flags_cmp16(cpu, cpu->si, 0xC);          /* cmp si, 0xC */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_20E95_000053;   /* jl 0x0053 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
L_fn_20E95_0000B3:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x5); /* cmp word ss:[bp+-0x6], 0x5 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_20E95_00004F;   /* jl 0x004F */
    goto L_fn_20E95_00012C;                  /* jmp 0x012C */
L_fn_20E95_0000BB:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    goto L_fn_20E95_000126;                  /* jmp 0x0126 */
L_fn_20E95_0000C2:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_20E95_00011E;                  /* jmp 0x011E */
L_fn_20E95_0000C6:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3843))); /* mov ax, word ds:[bx+-0x3843] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3845))); /* mov dx, word ds:[bx+-0x3845] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(0x30);              /* mov bx, 0x30 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A25)))); /* sub ax, word ds:[bx+-0x3A25] */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3A23)), 16)); /* sbb dx, word ds:[bx+-0x3A23] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(0x30);              /* mov bx, 0x30 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x204)); /* lea dx, word ss:[bp+-0x204] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bx+0x2], ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ss:[bx], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_20E95_00011E:;
    flags_cmp16(cpu, cpu->si, 0xC);          /* cmp si, 0xC */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_20E95_0000C6;   /* jl 0x00C6 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
L_fn_20E95_000126:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x5); /* cmp word ss:[bp+-0x6], 0x5 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_20E95_0000C2;   /* jl 0x00C2 */
L_fn_20E95_00012C:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x204)); /* lea ax, word ss:[bp+-0x204] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x8], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
L_fn_20E95_000136:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6254), 0x8); /* cmp word ds:[0x6254], 0x8 */
    if (cc_e(cpu)) goto L_fn_20E95_000145;   /* je 0x0145 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6254)); /* mov ax, word ds:[0x6254] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x68), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x68], ax */
    goto L_fn_20E95_00014A;                  /* jmp 0x014A */
L_fn_20E95_000145:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x68), (uint16_t)(0x7)); /* mov word ss:[bp+-0x68], 0x7 */
L_fn_20E95_00014A:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x68))); /* mov bx, word ss:[bp+-0x68] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4514))); /* mov ax, word ds:[bx+-0x4514] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x5A], ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x16], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x7); /* cmp word ss:[bp+0x6], 0x7 */
    if (cc_ge(cpu)) goto L_fn_20E95_0001D1;  /* jge 0x01D1 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_20E95_0001BF;                  /* jmp 0x01BF */
L_fn_20E95_000170:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
    if (cc_g(cpu)) goto L_fn_20E95_0001A0;   /* jg 0x01A0 */
    if (cc_l(cpu)) goto L_fn_20E95_000194;   /* jl 0x0194 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* cmp dx, word ss:[bp+-0x12] */
    if (cc_ae(cpu)) goto L_fn_20E95_0001A0;  /* jae 0x01A0 */
L_fn_20E95_000194:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov dx, word ss:[bp+-0xE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
L_fn_20E95_0001A0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov dx, word ss:[bp+-0xE] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* cmp ax, word ss:[bp+-0x14] */
    if (cc_l(cpu)) goto L_fn_20E95_0001BE;   /* jl 0x01BE */
    if (cc_g(cpu)) goto L_fn_20E95_0001B2;   /* jg 0x01B2 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* cmp dx, word ss:[bp+-0x16] */
    if (cc_be(cpu)) goto L_fn_20E95_0001BE;  /* jbe 0x01BE */
L_fn_20E95_0001B2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov dx, word ss:[bp+-0xE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x16], dx */
L_fn_20E95_0001BE:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_20E95_0001BF:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC)); /* add ax, 0xC */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_20E95_000170;   /* jg 0x0170 */
    goto L_fn_20E95_0004DA;                  /* jmp 0x04DA */
L_fn_20E95_0001D1:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5A))); /* mov ax, word ss:[bp+-0x5A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_20E95_0001EB;                  /* jmp 0x01EB */
L_fn_20E95_0001DE:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)) & 0x1); /* test word ss:[bp+-0x4], 0x1 */
    if (cc_ne(cpu)) goto L_fn_20E95_0001F1;  /* jne 0x01F1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
    { int16_t _v = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)((uint16_t)_r)); } } /* sar word ss:[bp+-0x4], 0x1 */
L_fn_20E95_0001EB:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x5); /* cmp word ss:[bp+-0x6], 0x5 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_20E95_0001DE;   /* jl 0x01DE */
L_fn_20E95_0001F1:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, 0xBAF0, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAF0], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAF0))); /* sub ax, word ds:[0xBAF0] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->di = (uint16_t)(0x235);             /* mov di, 0x235 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x8); /* cmp word ss:[bp+0x6], 0x8 */
    if (cc_ne(cpu)) goto L_fn_20E95_00021E;  /* jne 0x021E */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0xA)); /* add di, 0xA */
L_fn_20E95_00021E:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x20], dx */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F5E(cpu);                           /* call 10AE:047E */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x28], ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x24], ax */
    cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* push word ss:[bp+-0x24] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28))); /* push word ss:[bp+-0x28] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* push word ss:[bp+-0x24] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x28))); /* push word ss:[bp+-0x28] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x8); /* cmp word ss:[bp+0x6], 0x8 */
    if (cc_ne(cpu)) goto L_fn_20E95_00028B;  /* jne 0x028B */
    goto L_fn_20E95_000ADF;                  /* jmp 0x0ADF */
L_fn_20E95_00028B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_20E95_000299;  /* jne 0x0299 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x40], ax */
    goto L_fn_20E95_00029E;                  /* jmp 0x029E */
L_fn_20E95_000299:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40), (uint16_t)(0xC)); /* mov word ss:[bp+-0x40], 0xC */
L_fn_20E95_00029E:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAC)); /* lea ax, word ss:[bp+-0xAC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5C), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x5C], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x5E], ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0)); /* lea ax, word ss:[bp+-0xE0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x60), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x60], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x62], ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x114)); /* lea ax, word ss:[bp+-0x114] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x64), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x64], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x66], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x0); /* cmp word ds:[0xCCFC], 0x0 */
    if (cc_e(cpu)) goto L_fn_20E95_000326;   /* je 0x0326 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x4); /* cmp word ss:[bp+-0x6], 0x4 */
    if (cc_ge(cpu)) goto L_fn_20E95_000326;  /* jge 0x0326 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x58)); /* lea ax, word ss:[bp+-0x58] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4C)); /* lea ax, word ss:[bp+-0x4C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50)); /* lea ax, word ss:[bp+-0x50] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20C80(cpu);                           /* call 0xFDEB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4A))); /* mov ax, word ss:[bp+-0x4A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4C))); /* mov dx, word ss:[bp+-0x4C] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)), 0x4))); /* add word ss:[bp+-0x5E], 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4E))); /* mov ax, word ss:[bp+-0x4E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x50))); /* mov dx, word ss:[bp+-0x50] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)), 0x4))); /* add word ss:[bp+-0x62], 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x56))); /* mov ax, word ss:[bp+-0x56] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x58))); /* mov dx, word ss:[bp+-0x58] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)), 0x4))); /* add word ss:[bp+-0x66], 0x4 */
    goto L_fn_20E95_000354;                  /* jmp 0x0354 */
L_fn_20E95_000326:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)), 0x4))); /* add word ss:[bp+-0x66], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)), 0x4))); /* add word ss:[bp+-0x62], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)), 0x4))); /* add word ss:[bp+-0x5E], 0x4 */
L_fn_20E95_000354:;
    cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
    goto L_fn_20E95_0003B3;                  /* jmp 0x03B3 */
L_fn_20E95_000359:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x58)); /* lea ax, word ss:[bp+-0x58] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4C)); /* lea ax, word ss:[bp+-0x4C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50)); /* lea ax, word ss:[bp+-0x50] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20C80(cpu);                           /* call 0xFDEB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4A))); /* mov ax, word ss:[bp+-0x4A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4C))); /* mov dx, word ss:[bp+-0x4C] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)), 0x4))); /* add word ss:[bp+-0x5E], 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4E))); /* mov ax, word ss:[bp+-0x4E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x50))); /* mov dx, word ss:[bp+-0x50] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)), 0x4))); /* add word ss:[bp+-0x62], 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x56))); /* mov ax, word ss:[bp+-0x56] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x58))); /* mov dx, word ss:[bp+-0x58] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)), 0x4))); /* add word ss:[bp+-0x66], 0x4 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_20E95_0003B3:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40))); /* cmp si, word ss:[bp+-0x40] */
    RECOMP_TICK(cpu);
    if (cc_le(cpu)) goto L_fn_20E95_000359;  /* jle 0x0359 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAC)); /* lea ax, word ss:[bp+-0xAC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5C), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x5C], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x5E], ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0)); /* lea ax, word ss:[bp+-0xE0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x60), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x60], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x62], ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x114)); /* lea ax, word ss:[bp+-0x114] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x64), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x64], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x66], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_20E95_0004D2;                  /* jmp 0x04D2 */
L_fn_20E95_0003DB:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
    if (cc_g(cpu)) goto L_fn_20E95_000403;   /* jg 0x0403 */
    if (cc_l(cpu)) goto L_fn_20E95_0003F1;   /* jl 0x03F1 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* cmp dx, word ss:[bp+-0x12] */
    if (cc_ae(cpu)) goto L_fn_20E95_000403;  /* jae 0x0403 */
L_fn_20E95_0003F1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
    goto L_fn_20E95_000429;                  /* jmp 0x0429 */
L_fn_20E95_000403:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* cmp ax, word ss:[bp+-0x14] */
    if (cc_l(cpu)) goto L_fn_20E95_000429;   /* jl 0x0429 */
    if (cc_g(cpu)) goto L_fn_20E95_000419;   /* jg 0x0419 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* cmp dx, word ss:[bp+-0x16] */
    if (cc_be(cpu)) goto L_fn_20E95_000429;  /* jbe 0x0429 */
L_fn_20E95_000419:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x16], dx */
L_fn_20E95_000429:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
    if (cc_g(cpu)) goto L_fn_20E95_000451;   /* jg 0x0451 */
    if (cc_l(cpu)) goto L_fn_20E95_00043F;   /* jl 0x043F */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* cmp dx, word ss:[bp+-0x12] */
    if (cc_ae(cpu)) goto L_fn_20E95_000451;  /* jae 0x0451 */
L_fn_20E95_00043F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
    goto L_fn_20E95_000477;                  /* jmp 0x0477 */
L_fn_20E95_000451:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* cmp ax, word ss:[bp+-0x14] */
    if (cc_l(cpu)) goto L_fn_20E95_000477;   /* jl 0x0477 */
    if (cc_g(cpu)) goto L_fn_20E95_000467;   /* jg 0x0467 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* cmp dx, word ss:[bp+-0x16] */
    if (cc_be(cpu)) goto L_fn_20E95_000477;  /* jbe 0x0477 */
L_fn_20E95_000467:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x16], dx */
L_fn_20E95_000477:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
    if (cc_g(cpu)) goto L_fn_20E95_00049F;   /* jg 0x049F */
    if (cc_l(cpu)) goto L_fn_20E95_00048D;   /* jl 0x048D */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* cmp dx, word ss:[bp+-0x12] */
    if (cc_ae(cpu)) goto L_fn_20E95_00049F;  /* jae 0x049F */
L_fn_20E95_00048D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
    goto L_fn_20E95_0004C5;                  /* jmp 0x04C5 */
L_fn_20E95_00049F:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* cmp ax, word ss:[bp+-0x14] */
    if (cc_l(cpu)) goto L_fn_20E95_0004C5;   /* jl 0x04C5 */
    if (cc_g(cpu)) goto L_fn_20E95_0004B5;   /* jg 0x04B5 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* cmp dx, word ss:[bp+-0x16] */
    if (cc_be(cpu)) goto L_fn_20E95_0004C5;  /* jbe 0x04C5 */
L_fn_20E95_0004B5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x16], dx */
L_fn_20E95_0004C5:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)), 0x4))); /* add word ss:[bp+-0x5E], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)), 0x4))); /* add word ss:[bp+-0x62], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)), 0x4))); /* add word ss:[bp+-0x66], 0x4 */
L_fn_20E95_0004D2:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40))); /* cmp si, word ss:[bp+-0x40] */
    if (cc_g(cpu)) goto L_fn_20E95_0004DA;   /* jg 0x04DA */
    RECOMP_TICK(cpu);
    goto L_fn_20E95_0003DB;                  /* jmp 0x03DB */
L_fn_20E95_0004DA:;
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x1C], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x1E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x1E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x42], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x44], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x46], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x48], ax */
    cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov ax, word ss:[bp+-0x48] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44)))); /* sub ax, word ss:[bp+-0x44] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46))); /* mov ax, word ss:[bp+-0x46] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42)))); /* sub ax, word ss:[bp+-0x42] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* push word ss:[bp+-0x44] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* push word ss:[bp+-0x42] */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov ax, word ss:[bp+-0x48] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44)))); /* sub ax, word ss:[bp+-0x44] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov ax, word ss:[bp+-0x42] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFEB0)); /* add ax, 0xFEB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* push word ss:[bp+-0x44] */
    cpu->ax = (uint16_t)(0x14F);             /* mov ax, 0x14F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46))); /* mov ax, word ss:[bp+-0x46] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42)))); /* sub ax, word ss:[bp+-0x42] */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_202C; cpu->ip = 0x055F; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x22], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* mov ax, word ss:[bp+-0x44] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48)))); /* sub ax, word ss:[bp+-0x48] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x24], ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov cx, word ss:[bp+-0x14] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov bx, word ss:[bp+-0x16] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)))); /* sub bx, word ss:[bp+-0x12] */
    cpu->cx = (uint16_t)(flags_sbb(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 16)); /* sbb cx, word ss:[bp+-0x10] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x36], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x38], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* mov ax, word ss:[bp+-0x24] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* push word ss:[bp+-0x36] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* push word ss:[bp+-0x38] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2A], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x24))); /* mov ax, word ss:[bp+-0x24] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x36))); /* push word ss:[bp+-0x36] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x38))); /* push word ss:[bp+-0x38] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0173E(cpu);                           /* call 0000:173E */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_e(cpu)) goto L_fn_20E95_0005D2;   /* je 0x05D2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)), 0x0); /* cmp word ss:[bp+-0x2A], 0x0 */
    if (cc_l(cpu)) goto L_fn_20E95_0005C8;   /* jl 0x05C8 */
    if (cc_g(cpu)) goto L_fn_20E95_0005C3;   /* jg 0x05C3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C)), 0x0); /* cmp word ss:[bp+-0x2C], 0x0 */
    if (cc_be(cpu)) goto L_fn_20E95_0005C8;  /* jbe 0x05C8 */
L_fn_20E95_0005C3:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_20E95_0005CB;                  /* jmp 0x05CB */
L_fn_20E95_0005C8:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
L_fn_20E95_0005CB:;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C)), cpu->ax))); /* add word ss:[bp+-0x2C], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)), cpu->dx, 16))); /* adc word ss:[bp+-0x2A], dx */
L_fn_20E95_0005D2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x10] */
    if (cc_ne(cpu)) goto L_fn_20E95_0005E2;  /* jne 0x05E2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov ax, word ss:[bp+-0x48] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x20], ax */
    goto L_fn_20E95_000617;                  /* jmp 0x0617 */
L_fn_20E95_0005E2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2A] */
    if (cc_e(cpu)) goto L_fn_20E95_000611;   /* je 0x0611 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov cx, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov bx, word ss:[bp+-0x12] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov dx, word ss:[bp+-0x48] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x20], dx */
    goto L_fn_20E95_000617;                  /* jmp 0x0617 */
L_fn_20E95_000611:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov ax, word ss:[bp+-0x48] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x20], ax */
L_fn_20E95_000617:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* mov ax, word ss:[bp+-0x20] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x26], ax */
    cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x46))); /* push word ss:[bp+-0x46] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* push word ss:[bp+-0x42] */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10942(cpu);                           /* call 0F0B:1892 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1092C(cpu);                           /* call 0F0B:187C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x1)); /* mov word ss:[bp+-0x4], 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    goto L_fn_20E95_00090D;                  /* jmp 0x090D */
L_fn_20E95_000651:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5A)) & cpu->ax); /* test word ss:[bp+-0x5A], ax */
    if (cc_ne(cpu)) goto L_fn_20E95_00065C;  /* jne 0x065C */
    goto L_fn_20E95_000907;                  /* jmp 0x0907 */
L_fn_20E95_00065C:;
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov di, word ss:[bp+-0x42] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x633C))); /* mov ax, word ds:[bx+0x633C] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3A], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x1A], bx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_20E95_00068F;  /* jne 0x068F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x40], ax */
    goto L_fn_20E95_000694;                  /* jmp 0x0694 */
L_fn_20E95_00068F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40), (uint16_t)(0xC)); /* mov word ss:[bp+-0x40], 0xC */
L_fn_20E95_000694:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6254), 0x7); /* cmp word ds:[0x6254], 0x7 */
    if (cc_l(cpu)) goto L_fn_20E95_00069E;   /* jl 0x069E */
    goto L_fn_20E95_00075E;                  /* jmp 0x075E */
L_fn_20E95_00069E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2A] */
    if (cc_e(cpu)) goto L_fn_20E95_0006E7;   /* je 0x06E7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 0x0); /* cmp word ds:[0xCCFC], 0x0 */
    if (cc_e(cpu)) goto L_fn_20E95_0006E7;   /* je 0x06E7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x4); /* cmp word ss:[bp+-0x6], 0x4 */
    if (cc_ge(cpu)) goto L_fn_20E95_0006E7;  /* jge 0x06E7 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov es, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* add ax, word ss:[bp+-0xA] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5E))); /* mov cx, word es:[bx+0x5E] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5C))); /* mov bx, word es:[bx+0x5C] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3C], ax */
    goto L_fn_20E95_0006EC;                  /* jmp 0x06EC */
L_fn_20E95_0006E7:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x3C], 0x0 */
L_fn_20E95_0006EC:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_20E95_000756;                  /* jmp 0x0756 */
L_fn_20E95_0006F0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2A] */
    if (cc_e(cpu)) goto L_fn_20E95_000722;   /* je 0x0722 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x1A) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x1A] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word es:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3E], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 0x4))); /* add word ss:[bp+-0x1A], 0x4 */
    goto L_fn_20E95_000727;                  /* jmp 0x0727 */
L_fn_20E95_000722:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E), (uint16_t)(0x0)); /* mov word ss:[bp+-0x3E], 0x0 */
L_fn_20E95_000727:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3A))); /* push word ss:[bp+-0x3A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov ax, word ss:[bp+-0x26] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E)))); /* add ax, word ss:[bp+-0x3E] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)))); /* add ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov ax, word ss:[bp+-0x26] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C)))); /* add ax, word ss:[bp+-0x3C] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10942(cpu);                           /* call 0F0B:1892 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3E))); /* mov ax, word ss:[bp+-0x3E] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x3C], ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)))); /* add di, word ss:[bp+-0x22] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_20E95_000756:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40))); /* cmp si, word ss:[bp+-0x40] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_20E95_0006F0;   /* jl 0x06F0 */
    goto L_fn_20E95_000907;                  /* jmp 0x0907 */
L_fn_20E95_00075E:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAC)); /* lea ax, word ss:[bp+-0xAC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5C), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x5C], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x5E], ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE0)); /* lea ax, word ss:[bp+-0xE0] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x60), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x60], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x62], ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x114)); /* lea ax, word ss:[bp+-0x114] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x64), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0x64], ss */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x66], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2A] */
    if (cc_ne(cpu)) goto L_fn_20E95_000787;  /* jne 0x0787 */
    goto L_fn_20E95_0008DB;                  /* jmp 0x08DB */
L_fn_20E95_000787:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_20E95_0008D1;                  /* jmp 0x08D1 */
L_fn_20E95_00078C:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x633C)); /* push word ds:[0x633C] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov cx, word es:[bx+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov dx, word ss:[bp+-0x26] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)))); /* add ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x5E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x5E] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word es:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov dx, word ss:[bp+-0x26] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10942(cpu);                           /* call 0F0B:1892 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x633E)); /* push word ds:[0x633E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov cx, word es:[bx+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov dx, word ss:[bp+-0x26] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)))); /* add ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x62) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x62] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word es:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov dx, word ss:[bp+-0x26] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10942(cpu);                           /* call 0F0B:1892 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6340)); /* push word ds:[0x6340] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov cx, word es:[bx+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov bx, word es:[bx+0x4] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov dx, word ss:[bp+-0x26] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)))); /* add ax, word ss:[bp+-0x22] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x66) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x66] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov cx, word es:[bx+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov dx, word ss:[bp+-0x26] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10942(cpu);                           /* call 0F0B:1892 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5E)), 0x4))); /* add word ss:[bp+-0x5E], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62)), 0x4))); /* add word ss:[bp+-0x62], 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x66)), 0x4))); /* add word ss:[bp+-0x66], 0x4 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)))); /* add di, word ss:[bp+-0x22] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_20E95_0008D1:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x40))); /* cmp si, word ss:[bp+-0x40] */
    if (cc_ge(cpu)) goto L_fn_20E95_0008D9;  /* jge 0x08D9 */
    RECOMP_TICK(cpu);
    goto L_fn_20E95_00078C;                  /* jmp 0x078C */
L_fn_20E95_0008D9:;
    goto L_fn_20E95_000907;                  /* jmp 0x0907 */
L_fn_20E95_0008DB:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x0); /* cmp word ds:[0xCCFE], 0x0 */
    if (cc_e(cpu)) goto L_fn_20E95_000907;   /* je 0x0907 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6340)); /* push word ds:[0x6340] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov ax, word ss:[bp+-0x48] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x22] */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov ax, word ss:[bp+-0x48] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10942(cpu);                           /* call 0F0B:1892 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_20E95_000907:;
    { uint16_t _v = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(_r)); } } /* shl word ss:[bp+-0x4], 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
L_fn_20E95_00090D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x5); /* cmp word ss:[bp+-0x6], 0x5 */
    if (cc_ge(cpu)) goto L_fn_20E95_000916;  /* jge 0x0916 */
    RECOMP_TICK(cpu);
    goto L_fn_20E95_000651;                  /* jmp 0x0651 */
L_fn_20E95_000916:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1092C(cpu);                           /* call 0F0B:187C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov di, word ss:[bp+-0x42] */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_20E95_00094D;                  /* jmp 0x094D */
L_fn_20E95_000929:;
    cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov ax, word ss:[bp+-0x48] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* push word ss:[bp+-0x44] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10942(cpu);                           /* call 0F0B:1892 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22))); /* mov ax, word ss:[bp+-0x22] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)))); /* add ax, word ss:[bp+-0x22] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
L_fn_20E95_00094D:;
    flags_cmp16(cpu, cpu->si, 0x5);          /* cmp si, 0x5 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_20E95_000929;   /* jl 0x0929 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x92);              /* mov ax, 0x92 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x18B);             /* mov ax, 0x18B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA2);              /* mov ax, 0xA2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov dx, word ss:[bp+-0x12] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2E], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x30], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x52), (uint16_t)(0x0)); /* mov word ss:[bp+-0x52], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x54), (uint16_t)(0x1)); /* mov word ss:[bp+-0x54], 0x1 */
L_fn_20E95_00098D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* mov dx, word ss:[bp+-0x16] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)))); /* sub dx, word ss:[bp+-0x12] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 16)); /* sbb ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x32], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x34], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x52))); /* push word ss:[bp+-0x52] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x54))); /* push word ss:[bp+-0x54] */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x32], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x34], ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov cx, word ss:[bp+-0x32] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov bx, word ss:[bp+-0x34] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x52))); /* mov dx, word ss:[bp+-0x52] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x54))); /* mov ax, word ss:[bp+-0x54] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x32], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x34], ax */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x52))); /* mov dx, word ss:[bp+-0x52] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x54))); /* mov ax, word ss:[bp+-0x54] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x52), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x52], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x54), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x54], ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x52))); /* push word ss:[bp+-0x52] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* push word ss:[bp+-0x32] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* push word ss:[bp+-0x34] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_20E95_00098D;   /* ja 0x098D */
    if (cc_ne(cpu)) goto L_fn_20E95_000A07;  /* jne 0x0A07 */
    flags_cmp16(cpu, cpu->ax, 0xA);          /* cmp ax, 0xA */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_20E95_00098D;   /* ja 0x098D */
L_fn_20E95_000A07:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2A] */
    if (cc_e(cpu)) goto L_fn_20E95_000A32;   /* je 0x0A32 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* push word ss:[bp+-0x2A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* push word ss:[bp+-0x2C] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov cx, word ss:[bp+-0x32] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov bx, word ss:[bp+-0x34] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2A], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2C], ax */
L_fn_20E95_000A32:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x42))); /* mov ax, word ss:[bp+-0x42] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x48))); /* mov dx, word ss:[bp+-0x48] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x20], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov dx, word ss:[bp+-0x12] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* cmp ax, word ss:[bp+-0x32] */
    if (cc_g(cpu)) goto L_fn_20E95_000AD2;   /* jg 0x0AD2 */
    if (cc_l(cpu)) goto L_fn_20E95_000A5E;   /* jl 0x0A5E */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* cmp dx, word ss:[bp+-0x34] */
    if (cc_ae(cpu)) goto L_fn_20E95_000AD2;  /* jae 0x0AD2 */
L_fn_20E95_000A5E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x26))); /* mov ax, word ss:[bp+-0x26] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x20], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2E], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(0x0)); /* mov word ss:[bp+-0x30], 0x0 */
    goto L_fn_20E95_000AD2;                  /* jmp 0x0AD2 */
    goto L_fn_20E95_000AD2;                  /* jmp 0x0AD2 */
L_fn_20E95_000A72:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E))); /* push word ss:[bp+-0x2E] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30))); /* push word ss:[bp+-0x30] */
    /* nop */                                /* nop */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21D62(cpu);                           /* call 0x0ECD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* push word ss:[bp+-0x20] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10FD9(cpu);                           /* call 10AE:04F9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x78)); /* lea ax, word ss:[bp+-0x78] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov ax, word ss:[bp+-0x34] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x32] */
    if (cc_e(cpu)) goto L_fn_20E95_000ADA;   /* je 0x0ADA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x32))); /* mov ax, word ss:[bp+-0x32] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x34))); /* mov dx, word ss:[bp+-0x34] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x30)), cpu->dx))); /* add word ss:[bp+-0x30], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2E)), cpu->ax, 16))); /* adc word ss:[bp+-0x2E], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2C))); /* mov ax, word ss:[bp+-0x2C] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20)), cpu->ax))); /* add word ss:[bp+-0x20], ax */
L_fn_20E95_000AD2:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20))); /* mov ax, word ss:[bp+-0x20] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x44))); /* cmp ax, word ss:[bp+-0x44] */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_20E95_000A72;   /* jg 0x0A72 */
L_fn_20E95_000ADA:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1E1(cpu);                           /* call 0B29:0F51 */
L_fn_20E95_000ADF:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* draw_admission_prices (fn_2197A), linear 0x2197A, is in draw_admission_prices.c. */

/* draw_quarterly_admission_columns (fn_21A8F), linear 0x21A8F, is cleaned in draw_quarterly_admission_columns.c. */

/* draw_pen_selection_marker (fn_21CAC), linear 0x21CAC, is cleaned in draw_pen_selection_marker.c. */

/* format_money, linear 0x21D62, is cleaned in format_money.c. */

/* sum_year_ledger, linear 0x21E45, is cleaned in sum_year_ledger.c. */

/* draw_money_value, linear 0x21EB6, is cleaned in draw_money_value.c. */

void fn_21F3B(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_21F3B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_21F3B_000013;   /* ja 0x0013 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_21F3B_000013:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0), 0x0); /* cmp word ds:[0xBAF0], 0x0 */
    if (cc_ne(cpu)) goto L_fn_21F3B_000032;  /* jne 0x0032 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    goto L_fn_21F3B_000037;                  /* jmp 0x0037 */
L_fn_21F3B_000032:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0xC)); /* mov word ss:[bp+-0xE], 0xC */
L_fn_21F3B_000037:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_21F3B_00009F;                  /* jmp 0x009F */
L_fn_21F3B_000045:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAF0)); /* mov ax, word ds:[0xBAF0] */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340B))); /* mov cx, word ds:[bx+-0x340B] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340D))); /* mov bx, word ds:[bx+-0x340D] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAF0)); /* mov ax, word ds:[0xBAF0] */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x34FB))); /* mov dx, word ds:[si+-0x34FB] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si - 0x34FD))); /* mov ax, word ds:[si+-0x34FD] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov cx, word ss:[bp+-0xC] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0xA], bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0xC], cx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_21F3B_00009F:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* cmp di, word ss:[bp+-0xE] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_21F3B_000045;   /* jl 0x0045 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* add word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax, 16))); /* adc word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(0x3D);              /* mov ax, 0x3D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1D3);             /* mov ax, 0x1D3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    cpu->ax = (uint16_t)(0x49);              /* mov ax, 0x49 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1D3);             /* mov ax, 0x1D3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    cpu->ax = (uint16_t)(0x55);              /* mov ax, 0x55 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1D3);             /* mov ax, 0x1D3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    cpu->ax = (uint16_t)(0x61);              /* mov ax, 0x61 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1D3);             /* mov ax, 0x1D3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* adc word ss:[bp+-0x6], dx */
    cpu->ax = (uint16_t)(0x3D);              /* mov ax, 0x3D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->bx = (uint16_t)(flags_adc(cpu, cpu->bx, cpu->dx, 16)); /* adc bx, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0xA], bx */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->cx)); /* mov word ss:[bp+-0xC], cx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->dx))); /* add word ss:[bp+-0x8], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->ax, 16))); /* adc word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(0x49);              /* mov ax, 0x49 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* adc word ss:[bp+-0x6], dx */
    cpu->ax = (uint16_t)(0x55);              /* mov ax, 0x55 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* adc word ss:[bp+-0x6], dx */
    cpu->ax = (uint16_t)(0x61);              /* mov ax, 0x61 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* adc word ss:[bp+-0x6], dx */
    cpu->ax = (uint16_t)(0x6D);              /* mov ax, 0x6D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAF0)); /* push word ds:[0xBAF0] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21E45(cpu);                           /* call 0xFF0A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->dx, 16))); /* adc word ss:[bp+-0x6], dx */
    cpu->ax = (uint16_t)(0x79);              /* mov ax, 0x79 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x93);              /* mov ax, 0x93 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1D3);             /* mov ax, 0x1D3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x93);              /* mov ax, 0x93 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x267);             /* mov ax, 0x267 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* sub dx, word ss:[bp+-0x8] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 16)); /* sbb ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21EB6(cpu);                           /* call 0xFF7B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* office_screen_handler (fn_2220C), linear 0x2220C, is in office_screen_handler.c. */

/* enter_office_screen (fn_228FB), linear 0x228FB, is cleaned in enter_office_screen.c. */

/* office_help_key_handler (fn_22964), linear 0x22964, is cleaned in office_help_key_handler.c. */

/* office_screen_draw_hook (fn_229E8), linear 0x229E8, is cleaned in office_screen_draw_hook.c. */

/* plural_suffix (fn_22A4B), linear 0x22A4B, is cleaned in plural_suffix.c. */

/* office_report_handler (fn_22A6D), linear 0x22A6D, is in office_report_handler.c. */


/* update_buy_icon_state, linear 0x234B8, is cleaned in update_buy_icon_state.c. */

/* store_help_key_handler (fn_23514), linear 0x23514, is cleaned in store_help_key_handler.c. */

/* draw_store_building_counts, linear 0x235BF, is cleaned in draw_store_building_counts.c. */

/* refresh_store_ad_flags (fn_2366D), linear 0x2366D, is in refresh_store_ad_flags.c. */


/* show_store_tab, linear 0x23936, is cleaned in show_store_tab.c. */


/* Screen enter 234B:05FE. The lifter left it after a retf, so the far call missed. */
/* enter_store_screen (fn_23AAE), linear 0x23AAE, is cleaned in enter_store_screen.c. */
/* store_screen_handler (fn_23B05), linear 0x23B05, is in store_screen_handler.c. */


/* Screen tick 234B:0EFE. The lifter left it after a retf, so the far call missed. */
/* blink_store_selection (fn_243AE), linear 0x243AE, is in blink_store_selection.c. */
/* setup_store_screen (fn_24532), linear 0x24532, is cleaned in setup_store_screen.c. */

/* reload_blueprint_picture (fn_24626), linear 0x24626, is cleaned in reload_blueprint_picture.c. */


/* show_dinomart_refund_icon, linear 0x24781, is cleaned in show_dinomart_refund_icon.c. */

/* draw_dinomart_species_picture (fn_247FA), linear 0x247FA, is cleaned in draw_dinomart_species_picture.c. */

/* position_dinocity_banner (fn_24896), linear 0x24896, is cleaned in position_dinocity_banner.c. */

/* animate_dinomart_scene (fn_248B2), linear 0x248B2, is in animate_dinomart_scene.c. */

/* tick_clear_message_panel, linear 0x24D83, is cleaned in tick_clear_message_panel.c. */



/* species_has_pen_space (fn_25019), linear 0x25019, is cleaned in species_has_pen_space.c. */

/* setup_dinomart_screen (fn_2508C), linear 0x2508C, is in setup_dinomart_screen.c. */

/* refund_vegasaurus_selection (fn_251CE), linear 0x251CE, is in refund_vegasaurus_selection.c. */

/* dinomart_screen_handler (fn_25216), linear 0x25216, is in dinomart_screen_handler.c. */


/* bank_credit_offer (fn_25852), linear 0x25852, is in bank_credit_offer.c. */

/* draw_centered_money_box (fn_258BB), linear 0x258BB, is cleaned in draw_centered_money_box.c. */

/* draw_bank_figures (fn_2597F), linear 0x2597F, is in draw_bank_figures.c. */



/* Screen enter 234B:26C9. The lifter left it after a retf, so the far call missed. */
/* setup_bank_screen (fn_25B79), linear 0x25B79, is in setup_bank_screen.c. */

/* bank_loan_buttons (fn_25E11), linear 0x25E11, is in bank_loan_buttons.c. */

void fn_25FE2(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25FE2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25FE2_000012;   /* ja 0x0012 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25FE2_000012:;
    mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(0xA)); /* mov word ds:[0x452C], 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x452C)); /* mov ax, word ds:[0x452C] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xBB0C, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB0C], dx */
    mem_write16(cpu, cpu->ds, 0xBB0A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB0A], ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6981);            /* mov ax, 0x6981 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0D885(cpu);                           /* call 0D88:0005 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_25FE2_0000C0;                  /* jmp 0x00C0 */
L_fn_25FE2_00005B:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0064; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_25FE2_000087;   /* je 0x0087 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xC8);              /* mov bx, 0xC8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0073; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBB0A); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBB0A + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBB0A] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xE], dx */
    goto L_fn_25FE2_0000BF;                  /* jmp 0x00BF */
L_fn_25FE2_000087:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_25AAD(cpu);                           /* call 0xFACB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBB0A); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBB0A + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBB0A] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0x0)); /* mov word es:[bx+0xE], 0x0 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xC3);              /* mov bx, 0xC3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x00AA; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x6E)); /* add dx, 0x6E */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBB0A); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBB0A + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBB0A] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x4], dx */
L_fn_25FE2_0000BF:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_25FE2_0000C0:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x452C)); /* cmp si, word ds:[0x452C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_25FE2_00005B;   /* jl 0x005B */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA)); /* mov al, byte ds:[0xBFBA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x234B)); /* mov word ds:[0x97E5], 0x234B */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2775)); /* mov word ds:[0x97E3], 0x2775 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x234B)); /* mov word ds:[0x97ED], 0x234B */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x2961)); /* mov word ds:[0x97EB], 0x2961 */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x234B)); /* mov word ds:[0x97F1], 0x234B */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x26C9)); /* mov word ds:[0x97EF], 0x26C9 */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xA);               /* mov ax, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x698A);            /* mov ax, 0x698A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F033(cpu);                           /* call 0D88:17B3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F17(cpu);                           /* call 10AE:0437 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0x0); /* cmp byte ds:[0x3E02], 0x0 */
    if (cc_e(cpu)) goto L_fn_25FE2_00017D;   /* je 0x017D */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
L_fn_25FE2_00017D:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E659(cpu);                           /* call 0D88:0DD9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_25FE2_0001B0;   /* je 0x01B0 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3E02), 0x0); /* cmp byte ds:[0x3E02], 0x0 */
    if (cc_e(cpu)) goto L_fn_25FE2_0001B0;   /* je 0x01B0 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
L_fn_25FE2_0001B0:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25FE2_0001C0;   /* ja 0x01C0 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25FE2_0001C0:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    mem_write16(cpu, cpu->ds, 0xA8BA, (uint16_t)(0x1)); /* mov word ds:[0xA8BA], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


/* Screen enter 2619:0007. The lifter left it after a retf, so the far call missed. */
/* enter_picture_text_screen (fn_26197), linear 0x26197, is cleaned in enter_picture_text_screen.c. */
/* picture_screen_click_handler (fn_261C0), linear 0x261C0, is cleaned in picture_screen_click_handler.c. */

/* picture_text_draw_hook_noop (fn_26290), linear 0x26290, is cleaned in picture_text_draw_hook_noop.c. */

/* unreferenced_noop_hook (fn_262A0), linear 0x262A0, is cleaned in unreferenced_noop_hook.c. */

/* redraw_picture_block, linear 0x262B0, is cleaned in redraw_picture_block.c. */

/* picture_text_help_key_handler (fn_26319), linear 0x26319, is cleaned in picture_text_help_key_handler.c. */


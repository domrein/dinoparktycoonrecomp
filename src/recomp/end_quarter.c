/*
 * end_quarter.c - cleaned body of fn_2D817 (linear 0x2D817).
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define PENS                 0x4384   /* pen records, stride 0x14 */
#define MANAGERS             0x6F92   /* manager count */
#define REPORT_PENDING       0x6FB6   /* set to 0xE when a report is pending (inferred) */
#define REDRAW               0x6FC8   /* byte: redraw flag (inferred) */
#define REPORT_FLAGS         0xBFBA   /* byte: report flags (inferred) */
#define YEAR_END_FLAG        0xBFDB   /* set at year end (inferred) */
#define PERIOD_COUNTER       0xBFDD   /* cleared each quarter (inferred) */
#define SCREEN_ID            0x3C5A   /* current screen (inferred) */
#define NEXT_SCREEN          0x3C5C   /* screen to switch to (inferred) */
#define FLAG_6872            0x6872   /* byte flag (unknown) */
#define FLAG_BB37            0xBB37   /* byte flag (unknown) */
#define SELECTION            0x6BFE   /* selection, -1 = none (inferred) */
#define SELECTION_MODE       0xBF24   /* set to 4 (unknown) */
#define ADS_BOUGHT           0x689D   /* int16[4] ads bought for next quarter (inferred) */
#define REVENUE_LO_NEG       0x340D   /* subtracted from bx: monthly revenue ds:0xCBF3, low */
#define REVENUE_HI_NEG       0x340B   /* subtracted from bx: monthly revenue ds:0xCBF3, high */
#define ADS_ACTIVE_NEG       0x40B2   /* subtracted from bx: active ads ds:0xBF4E */
#define SAVED_STAFF_NEG      0x460A   /* subtracted from bx: saved staff counts ds:0xB9F6 */
#define STAFF_NAME_LO        0x5D4B   /* staff record (stride 0x36) +2: far ptr name, low */
#define STAFF_NAME_HI        0x5D4D   /* staff record +2: far ptr name, high */
#define VARS                 0xBFC7   /* far pointer to the VARS.DAT table (91 int32) */
#define VARS_SEG_OFF         0x2      /* offset of the VARS pointer segment */
#define MONTH                0xCCFE   /* month 0..11 */
#define QUARTER              0xCCFA   /* quarter 0..3 */
#define YEAR                 0xCCFC   /* year, 0 = first year */
#define STAFF_COUNT          0x6F88   /* int16[] staff counts */
#define STAFF_TYPES          0x5E63   /* number of staff types */
#define ESCAPED              0x6FB0   /* escaped dino count (inferred) */
#define PERIOD_DAY           0xBF61   /* day within the quarter (inferred) */
#define PERIODS              0xBF63   /* quarter counter, gates events (inferred) */
#define EVENTS_DONE          0xBF5A   /* event bits already used */
#define DAILY_EVENTS_DONE    0xBF5C   /* daily event bits already used (byte) */
#define ARRAY_BB24           0xBB24   /* array ds:0xBB24 (unknown) */
#define ARRAY_BEFC           0xBEFC   /* array ds:0xBEFC (unknown) */

/* pen record fields (offset from the pen pointer) */
#define PF_SPECIES           0xE   /* pen +0x0E: species (with a pen base in bx) */
#define PF_DINOS             0x10   /* pen +0x10: dino count (with a pen base in bx) */
#define PF_FENCE            0xA   /* pen +0x0A: fence state, -2 = none (inferred) */
#define PF_AUCTION          0x12   /* pen +0x12: nonzero when put up for auction (inferred) */


/* VARS.DAT entries (offset from the VARS pointer) */
#define VAR_MANAGER_REVENUE  0x124   /* VARS 73: revenue each manager can handle */
#define VAR_MANAGER_REVENUE_HI 0x126

/* strings, message ids and addresses loaded as immediates */
#define STR_REPORT           0x709E   /* report file/name string ds:0x709E */
#define STR_HAVE             0x7087   /* " have" (inferred) */
#define STR_HAS              0x708D   /* " has" (inferred) */
#define MSG_MANAGER_QUIT     0x20   /* string 0x20 */
#define MSG_AUCTION_REMOVED  0xB3   /* string 0xB3 */

/* frame slots */
#define LOCAL_INDEX          (-0x2)   /* month index / random staff type */
#define LOCAL_REMOVED        (-0x4)   /* dinos removed from auction */
#define LOCAL_TOTAL_HI       (-0x6)   /* quarter revenue total, high */
#define LOCAL_TOTAL_LO       (-0x8)   /* quarter revenue total, low */
#define LOCAL_DIALOG_HI      (-0xA)   /* report dialog, high */
#define LOCAL_DIALOG_LO      (-0xC)   /* report dialog, low */
#define LOCAL_PEN_SEG        (-0xE)   /* far pointer to the current pen, segment */
#define LOCAL_PEN_OFF        (-0x10)   /* far pointer to the current pen, offset */
#define LOCAL_YOUNG_PENS     (-0x12)   /* pens counted for the report (inferred) */
#define LOCAL_BUFFER         0x76   /* message buffer */

// Old lifted code, kept for review:
//
// void fn_2D817(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D817");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x76)); /* sub sp, 0x76 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D817_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D817_000013:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF63] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     goto L_fn_2D817_000052;                  /* jmp 0x0052 */
// L_fn_2D817_000034:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov bx, word ss:[bp+-0x2] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340D)))); /* add dx, word ds:[bx+-0x340D] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340B)), 16)); /* adc ax, word ds:[bx+-0x340B] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2D817_000052:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2D817_000034;   /* jl 0x0034 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFA), 0x3); /* cmp word ds:[0xCCFA], 0x3 */
//     if (cc_e(cpu)) goto L_fn_2D817_0000C4;   /* je 0x00C4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov ax, word ds:[0xCCFA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1C)); /* add ax, 0x1C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x76)); /* lea ax, word ss:[bp+-0x76] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x709E);            /* mov ax, 0x709E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x76)); /* lea ax, word ss:[bp+-0x76] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_2D817_0000AD:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_09054(cpu);                           /* call 0862:0A34 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2D817_0000AD;  /* jne 0x00AD */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08D01(cpu);                           /* call 0862:06E1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_2D817_0000C4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x6); /* cmp word ds:[0xBF63], 0x6 */
//     if (cc_ge(cpu)) goto L_fn_2D817_0000CE;  /* jge 0x00CE */
//     goto L_fn_2D817_00018C;                  /* jmp 0x018C */
// L_fn_2D817_0000CE:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F92)); /* mov ax, word ds:[0x6F92] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x126))); /* mov dx, word es:[bx+0x126] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x124))); /* mov ax, word es:[bx+0x124] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp dx, word ss:[bp+-0x6] */
//     if (cc_le(cpu)) goto L_fn_2D817_0000F1;  /* jle 0x00F1 */
//     goto L_fn_2D817_00018C;                  /* jmp 0x018C */
// L_fn_2D817_0000F1:;
//     if (cc_l(cpu)) goto L_fn_2D817_0000FB;   /* jl 0x00FB */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
//     if (cc_b(cpu)) goto L_fn_2D817_0000FB;   /* jb 0x00FB */
//     goto L_fn_2D817_00018C;                  /* jmp 0x018C */
// L_fn_2D817_0000FB:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5E63)); /* mov bx, word ds:[0x5E63] */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0106; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov di, word ss:[bp+-0x2] */
//     goto L_fn_2D817_000186;                  /* jmp 0x0186 */
// L_fn_2D817_000112:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5E63)); /* mov ax, word ds:[0x5E63] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_g(cpu)) goto L_fn_2D817_00011C;   /* jg 0x011C */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
// L_fn_2D817_00011C:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D817_000184;   /* je 0x0184 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6F88] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D817_000142;   /* je 0x0142 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x460A] */
// L_fn_2D817_000142:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4D))); /* push word ds:[bx+0x5D4D] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4B))); /* push word ds:[bx+0x5D4B] */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x76)); /* lea ax, word ss:[bp+-0x76] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x76)); /* lea ax, word ss:[bp+-0x76] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_2D817_00018C;                  /* jmp 0x018C */
// L_fn_2D817_000184:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2D817_000186:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2D817_000112;   /* jl 0x0112 */
// L_fn_2D817_00018C:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2D817_0001AB;                  /* jmp 0x01AB */
// L_fn_2D817_000190:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x689D))); /* mov ax, word ds:[bx+0x689D] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40B2), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x40B2], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x689D), (uint16_t)(0x0)); /* mov word ds:[bx+0x689D], 0x0 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2D817_0001AB:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2D817_000190;   /* jl 0x0190 */
//     mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF24, (uint16_t)(0x4)); /* mov word ds:[0xBF24], 0x4 */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBEFC);            /* mov ax, 0xBEFC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_27B4F(cpu);                           /* call 27B0:004F */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x4384)); /* mov word ss:[bp+-0x10], 0x4384 */
//     goto L_fn_2D817_000233;                  /* jmp 0x0233 */
// L_fn_2D817_0001E9:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x0); /* cmp word es:[bx+0x12], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D817_00021A;   /* je 0x021A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2D817_00021A;   /* je 0x021A */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* push word es:[bx+0xE] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_27C6A(cpu);                           /* call 27B0:016A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C75E(cpu);                           /* call 0xEF47 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_2D817_00021A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
//     if (cc_e(cpu)) goto L_fn_2D817_00022E;   /* je 0x022E */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x2); /* cmp word es:[bx+0x10], 0x2 */
//     if (cc_ge(cpu)) goto L_fn_2D817_00022E;  /* jge 0x022E */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x12] */
// L_fn_2D817_00022E:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 0x14))); /* add word ss:[bp+-0x10], 0x14 */
// L_fn_2D817_000233:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2D817_0001E9;   /* jl 0x01E9 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D817_000288;   /* je 0x0288 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x1); /* cmp word ss:[bp+-0x4], 0x1 */
//     if (cc_e(cpu)) goto L_fn_2D817_00024B;   /* je 0x024B */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x7087);            /* mov ax, 0x7087 */
//     goto L_fn_2D817_000250;                  /* jmp 0x0250 */
// L_fn_2D817_00024B:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x708D);            /* mov ax, 0x708D */
// L_fn_2D817_000250:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0xB3);              /* mov ax, 0xB3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x76)); /* lea ax, word ss:[bp+-0x76] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x76)); /* lea ax, word ss:[bp+-0x76] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CD14(cpu);                           /* call 0xF4FD */
// L_fn_2D817_000288:;
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x6872), 0x0); /* cmp byte ds:[0x6872], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D817_0002A9;   /* je 0x02A9 */
//     mem_write8(cpu, cpu->ds, 0xBB37, (uint8_t)(0x0)); /* mov byte ds:[0xBB37], 0x0 */
// L_fn_2D817_0002A9:;
//     mem_write16(cpu, cpu->ds, 0xBFDD, (uint16_t)(0x0)); /* mov word ds:[0xBFDD], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCCFA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCCFA), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCCFA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0xC); /* cmp word ds:[0xCCFE], 0xC */
//     if (cc_ne(cpu)) goto L_fn_2D817_0002E9;  /* jne 0x02E9 */
//     mem_write16(cpu, cpu->ds, 0xCCFE, (uint16_t)(0x0)); /* mov word ds:[0xCCFE], 0x0 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C849(cpu);                           /* call 0xF032 */
//     mem_write16(cpu, cpu->ds, 0xCCFA, (uint16_t)(0x0)); /* mov word ds:[0xCCFA], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCCFC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCCFC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCCFC] */
//     mem_write16(cpu, cpu->ds, 0xBFDB, (uint16_t)(0x1)); /* mov word ds:[0xBFDB], 0x1 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C621(cpu);                           /* call 0xEE0A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x6); /* cmp word ds:[0x3C5A], 0x6 */
//     if (cc_e(cpu)) goto L_fn_2D817_0002EE;   /* je 0x02EE */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
//     goto L_fn_2D817_0002EE;                  /* jmp 0x02EE */
//     goto L_fn_2D817_0002EE;                  /* jmp 0x02EE */
// L_fn_2D817_0002E9:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C5AC(cpu);                           /* call 0B29:131C */
// L_fn_2D817_0002EE:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA)); /* mov al, byte ds:[0xBFBA] */
//     { uint8_t _r = cpu->al | 0x2; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x2 */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_e(cpu)) goto L_fn_2D817_000308;   /* je 0x0308 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), 0x0); /* cmp word ss:[bp+-0x12], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D817_000308;   /* je 0x0308 */
//     mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(0xE)); /* mov word ds:[0x6FB6], 0xE */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_27B0F(cpu);                           /* call 27B0:000F */
// L_fn_2D817_000308:;
//     mem_write16(cpu, cpu->ds, 0xBF61, (uint16_t)(0x0)); /* mov word ds:[0xBF61], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FB0, (uint16_t)(0x0)); /* mov word ds:[0x6FB0], 0x0 */
//     mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(0x0)); /* mov byte ds:[0xBF5C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBF5A, (uint16_t)(0x0)); /* mov word ds:[0xBF5A], 0x0 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void end_quarter(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D817");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x76)); /* sub sp, 0x76 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    mem_write16(cpu, cpu->ds, PERIODS, (uint16_t)(inc16(cpu, mem_read16(cpu, cpu->ds, PERIODS)))); /* inc word ds:[0xBF63] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov ax, word ds:[0xCCFE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0021; recomp_div0("idiv16"); } } /* idiv bx */
    set_bp16(cpu, LOCAL_INDEX, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x2], dx */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    set_bp16(cpu, LOCAL_TOTAL_HI, (uint16_t)(0x0)); /* mov word ss:[bp-0x6], 0x0 */
    set_bp16(cpu, LOCAL_TOTAL_LO, (uint16_t)(0x0)); /* mov word ss:[bp-0x8], 0x0 */
    /* Sum three months of revenue for the quarter. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        cpu->bx = (uint16_t)(bp16(cpu, LOCAL_INDEX)); /* mov bx, word ss:[bp-0x2] */
        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
        cpu->ax = (uint16_t)(bp16(cpu, LOCAL_TOTAL_HI)); /* mov ax, word ss:[bp-0x6] */
        cpu->dx = (uint16_t)(bp16(cpu, LOCAL_TOTAL_LO)); /* mov dx, word ss:[bp-0x8] */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - REVENUE_LO_NEG)))); /* add dx, word ds:[bx+-0x340D] */
        cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - REVENUE_HI_NEG)), 16)); /* adc ax, word ds:[bx+-0x340B] */
        set_bp16(cpu, LOCAL_TOTAL_HI, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x6], ax */
        set_bp16(cpu, LOCAL_TOTAL_LO, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x8], dx */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, QUARTER), 0x3); /* cmp word ds:[0xCCFA], 0x3 */
    if (!cc_e(cpu)) {
        /* Show the quarter-end report and wait for it to be dismissed. */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, QUARTER)); /* mov ax, word ds:[0xCCFA] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1C)); /* add ax, 0x1C */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x76] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_05E79);          /* call 0000:5E79 */
        pop_args(cpu, 0x8);                          /* add sp, 0x8 */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(STR_REPORT);            /* mov ax, 0x709E */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_08DB7);          /* call 0862:0797 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        set_bp16(cpu, LOCAL_DIALOG_HI, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0xA], dx */
        set_bp16(cpu, LOCAL_DIALOG_LO, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0xC], ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_08AB8);          /* call 0862:0498 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x76] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
        pop_args(cpu, 0xA);                          /* add sp, 0xA */
        do {
            far_call(cpu, SEG_28FF, fn_09054);          /* call 0862:0A34 */
            cpu->ax = logic16(cpu, cpu->ax); /* or ax, ax */
            RECOMP_TICK(cpu);
        } while (cc_ne(cpu));
        push16(cpu, bp16(cpu, LOCAL_DIALOG_HI)); /* push word ss:[bp-0xA] */
        push16(cpu, bp16(cpu, LOCAL_DIALOG_LO)); /* push word ss:[bp-0xC] */
        far_call(cpu, SEG_28FF, fn_08D01);          /* call 0862:06E1 */
        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x6); /* cmp word ds:[0xBF63], 0x6 */
    if (cc_ge(cpu)) {
        /* Managers: check whether managers x VARS 73 < the quarter total. */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MANAGERS)); /* mov ax, word ds:[0x6F92] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_MANAGER_REVENUE_HI))); /* mov dx, word es:[bx+0x126] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_MANAGER_REVENUE))); /* mov ax, word es:[bx+0x124] */
        cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
        cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
        far_call(cpu, SEG_28FF, fn_0163F);          /* call 0000:163F */
        flags_cmp16(cpu, cpu->dx, bp16(cpu, LOCAL_TOTAL_HI)); /* cmp dx, word ss:[bp-0x6] */
        if (cc_le(cpu)) {
            if (!cc_l(cpu)) {
                flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_TOTAL_LO)); /* cmp ax, word ss:[bp-0x8] */
            }
            if (cc_l(cpu) || cc_b(cpu)) {
                /* A manager quits: find a staff type with staff, starting from a random one. */
                far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* mov bx, word ds:[0x5E63] */
                cpu->bx = dec16(cpu, cpu->bx); /* dec bx */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0106; recomp_div0("idiv16"); } } /* idiv bx */
                set_bp16(cpu, LOCAL_INDEX, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x2], dx */
                cpu->si = logic16(cpu, 0); /* xor si, si */
                cpu->di = (uint16_t)(bp16(cpu, LOCAL_INDEX)); /* mov di, word ss:[bp-0x2] */
                for (;;) {
                    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp si, word ds:[0x5E63] */
                    RECOMP_TICK(cpu);
                    if (!cc_l(cpu)) {
                        break;
                    }
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* mov ax, word ds:[0x5E63] */
                    cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
                    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
                    if (!cc_g(cpu)) {
                        cpu->di = logic16(cpu, 0); /* xor di, di */
                    }
                    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
                    if (cc_e(cpu)) {
                        cpu->si = inc16(cpu, cpu->si); /* inc si */
                        cpu->di = inc16(cpu, cpu->di); /* inc di */
                    } else {
                        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT), (uint16_t)(dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))))); /* dec word ds:[bx+0x6F88] */
                        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
                        if (!cc_e(cpu)) {
                            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG), (uint16_t)(dec16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - SAVED_STAFF_NEG))))); /* dec word ds:[bx+-0x460A] */
                        }
                        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                        cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
                        imul16(cpu, cpu->dx); /* imul dx */
                        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_NAME_HI))); /* push word ds:[bx+0x5D4D] */
                        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_NAME_LO))); /* push word ds:[bx+0x5D4B] */
                        cpu->ax = (uint16_t)(MSG_MANAGER_QUIT);              /* mov ax, 0x20 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                        push16(cpu, cpu->dx);                    /* push dx */
                        push16(cpu, cpu->ax);                    /* push ax */
                        push16(cpu, cpu->ss);                    /* push ss */
                        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x76] */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                        pop_args(cpu, 0xC);                          /* add sp, 0xC */
                        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                        push16(cpu, cpu->ax);                    /* push ax */
                        push16(cpu, cpu->dx);                    /* push dx */
                        push16(cpu, cpu->ss);                    /* push ss */
                        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x76] */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                        pop_args(cpu, 0xA);                          /* add sp, 0xA */
                        break;
                    }
                }
            }
        }
    }
    /* Advertising bought for next quarter becomes active. */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ADS_BOUGHT))); /* mov ax, word ds:[bx+0x689D] */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - ADS_ACTIVE_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x40B2], ax */
        cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + ADS_BOUGHT), (uint16_t)(0x0)); /* mov word ds:[bx+0x689D], 0x0 */
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    /* Remove the dinos put up for auction. */
    mem_write16(cpu, cpu->ds, SELECTION, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
    mem_write16(cpu, cpu->ds, SELECTION_MODE, (uint16_t)(0x4)); /* mov word ds:[0xBF24], 0x4 */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ARRAY_BEFC);            /* mov ax, 0xBEFC */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05000);          /* call 0000:5000 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    far_call(cpu, SEG_28FF, fn_27B4F);          /* call 27B0:004F */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    set_bp16(cpu, LOCAL_YOUNG_PENS, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x12], ax */
    set_bp16(cpu, LOCAL_REMOVED, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x4], ax */
    set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp-0xE], ds */
    set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(PENS)); /* mov word ss:[bp-0x10], 0x4384 */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x10] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_AUCTION)), 0x0); /* cmp word es:[bx+0x12], 0x0 */
        if (!cc_e(cpu)) {
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
            if (!cc_e(cpu)) {
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES))); /* push word es:[bx+0xE] */
                far_call(cpu, SEG_28FF, fn_27C6A);          /* call 27B0:016A */
                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                push16(cpu, cpu->si);                    /* push si */
                push16(cpu, SEG_28FF);                       /* push cs */
                near_call(cpu, fn_2C75E);                   /* call 0xEF47 */
                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x10] */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_AUCTION), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
                set_bp16(cpu, LOCAL_REMOVED, (uint16_t)(inc16(cpu, bp16(cpu, LOCAL_REMOVED)))); /* inc word ss:[bp-0x4] */
            }
        }
        { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x10] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_FENCE)), 0xFFFE); /* cmp word es:[bx+0xA], 0xFFFE */
        if (!cc_e(cpu)) {
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS)), 0x2); /* cmp word es:[bx+0x10], 0x2 */
            if (!cc_ge(cpu)) {
                set_bp16(cpu, LOCAL_YOUNG_PENS, (uint16_t)(inc16(cpu, bp16(cpu, LOCAL_YOUNG_PENS)))); /* inc word ss:[bp-0x12] */
            }
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
        set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_PEN_OFF), 0x14))); /* add word ss:[bp-0x10], 0x14 */
    }
    flags_cmp16(cpu, bp16(cpu, LOCAL_REMOVED), 0x0); /* cmp word ss:[bp-0x4], 0x0 */
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, bp16(cpu, LOCAL_REMOVED), 0x1); /* cmp word ss:[bp-0x4], 0x1 */
        if (!cc_e(cpu)) {
            cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
            cpu->ax = (uint16_t)(STR_HAVE);            /* mov ax, 0x7087 */
        } else {
            cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
            cpu->ax = (uint16_t)(STR_HAS);            /* mov ax, 0x708D */
        }
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, LOCAL_REMOVED)); /* push word ss:[bp-0x4] */
        cpu->ax = (uint16_t)(MSG_AUCTION_REMOVED);              /* mov ax, 0xB3 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x76] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
        pop_args(cpu, 0xE);                          /* add sp, 0xE */
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x76] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
        pop_args(cpu, 0xA);                          /* add sp, 0xA */
        push16(cpu, SEG_28FF);                       /* push cs */
        near_call(cpu, fn_2CD14);                   /* call 0xF4FD */
    }
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(ARRAY_BB24);            /* mov ax, 0xBB24 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05000);          /* call 0000:5000 */
    pop_args(cpu, 0x8);                          /* add sp, 0x8 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, FLAG_6872), 0x0); /* cmp byte ds:[0x6872], 0x0 */
    if (!cc_e(cpu)) {
        mem_write8(cpu, cpu->ds, FLAG_BB37, (uint8_t)(0x0)); /* mov byte ds:[0xBB37], 0x0 */
    }
    mem_write16(cpu, cpu->ds, PERIOD_COUNTER, (uint16_t)(0x0)); /* mov word ds:[0xBFDD], 0x0 */
    mem_write16(cpu, cpu->ds, QUARTER, (uint16_t)(inc16(cpu, mem_read16(cpu, cpu->ds, QUARTER)))); /* inc word ds:[0xCCFA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MONTH), 0xC); /* cmp word ds:[0xCCFE], 0xC */
    if (cc_ne(cpu)) {
        far_call(cpu, SEG_28FF, fn_0C5AC);          /* call 0B29:131C */
    } else {
        /* Year end. */
        mem_write16(cpu, cpu->ds, MONTH, (uint16_t)(0x0)); /* mov word ds:[0xCCFE], 0x0 */
        push16(cpu, SEG_28FF);                       /* push cs */
        near_call(cpu, fn_2C849);                   /* call 0xF032 */
        mem_write16(cpu, cpu->ds, QUARTER, (uint16_t)(0x0)); /* mov word ds:[0xCCFA], 0x0 */
        mem_write16(cpu, cpu->ds, YEAR, (uint16_t)(inc16(cpu, mem_read16(cpu, cpu->ds, YEAR)))); /* inc word ds:[0xCCFC] */
        mem_write16(cpu, cpu->ds, YEAR_END_FLAG, (uint16_t)(0x1)); /* mov word ds:[0xBFDB], 0x1 */
        push16(cpu, SEG_28FF);                       /* push cs */
        near_call(cpu, fn_2C621);                   /* call 0xEE0A */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCREEN_ID), 0x6); /* cmp word ds:[0x3C5A], 0x6 */
        if (!cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, NEXT_SCREEN, (uint16_t)(0x6)); /* mov word ds:[0x3C5C], 0x6 */
        }
    }
    L_fn_2D817_0002EE:;   /* target of the unreachable jmp in the tail */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, REPORT_FLAGS)); /* mov al, byte ds:[0xBFBA] */
    { uint8_t _r = cpu->al | 0x2; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x2 */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, bp16(cpu, LOCAL_YOUNG_PENS), 0x0); /* cmp word ss:[bp-0x12], 0x0 */
        if (!cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, REPORT_PENDING, (uint16_t)(0xE)); /* mov word ds:[0x6FB6], 0xE */
            far_call(cpu, SEG_28FF, fn_27B0F);          /* call 27B0:000F */
        }
    }
    mem_write16(cpu, cpu->ds, PERIOD_DAY, (uint16_t)(0x0)); /* mov word ds:[0xBF61], 0x0 */
    mem_write16(cpu, cpu->ds, ESCAPED, (uint16_t)(0x0)); /* mov word ds:[0x6FB0], 0x0 */
    mem_write8(cpu, cpu->ds, DAILY_EVENTS_DONE, (uint8_t)(0x0)); /* mov byte ds:[0xBF5C], 0x0 */
    mem_write16(cpu, cpu->ds, EVENTS_DONE, (uint16_t)(0x0)); /* mov word ds:[0xBF5A], 0x0 */
    far_call(cpu, SEG_28FF, fn_1D0A0);          /* call 1D0A:0000 */
    mem_write8(cpu, cpu->ds, REDRAW, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable code (not reached from the entry), kept verbatim. */
    goto L_fn_2D817_0002EE;                  /* jmp 0x02EE */
}

void fn_2D817(CPU *cpu) { end_quarter(cpu); }

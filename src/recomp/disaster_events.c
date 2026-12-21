/*
 * disaster_events.c - cleaned body of fn_2CD45 (linear 0x2CD45).
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define PENS                 0x4384   /* pen records, stride 0x14 */
#define EVENT_FLAG           0xBF9B   /* event flag (inferred) */
#define EVENT_TIMER          0xBF9D   /* event timer (inferred) */
#define SPECIES_PRICE_LO     0x4550   /* species record +0x16: price in dollars, low */
#define SPECIES_PRICE_HI     0x4552   /* species record +0x16: price, high */
#define LEDGER_FEES_LO_NEG   0x3CF5   /* subtracted from bx: monthly ledger ds:0xC30B, low */
#define LEDGER_FEES_HI_NEG   0x3CF3   /* subtracted from bx: monthly ledger ds:0xC30B, high */
#define LEDGER_REPAVE_LO_NEG 0x3DE5   /* subtracted from bx: monthly ledger ds:0xC21B, low */
#define LEDGER_REPAVE_HI_NEG 0x3DE3   /* subtracted from bx: monthly ledger ds:0xC21B, high */
#define VARS                 0xBFC7   /* far pointer to the VARS.DAT table (91 int32) */
#define VARS_SEG_OFF         0x2      /* offset of the VARS pointer segment */
#define WORK_LO              0xBAD4   /* int32 working cash */
#define WORK_HI              0xBAD6
#define CASH_LO              0x5C3A   /* int32 committed cash */
#define CASH_HI              0x5C3C
#define MONTH                0xCCFE   /* month 0..11 */
#define PEN_COUNT            0x444C   /* number of pen records */
#define PEN_SPECIES          0x4392   /* pen +0x0E: species, -1 = empty */
#define SPECIES_NAME_LO      0x453A   /* species record (stride 0x1A) +0x00: far ptr name, low */
#define SPECIES_NAME_HI      0x453C   /* species record +0x00: far ptr name, high */
#define VETS                 0x6F8A   /* vet count */
#define GUARDS               0x6F8C   /* security guard count */
#define PARKING_LOTS         0x6FAC   /* parking lots = building counts ds:0x6FA6[3] */
#define BUILDING_COUNTS      0x6FA6   /* int16[4] building counts */
#define ESCAPED              0x6FB0   /* escaped dino count (inferred) */
#define PERIODS              0xBF63   /* quarter counter, gates events (inferred) */
#define EVENTS_DONE          0xBF5A   /* event bits already used */
#define FEES_DISABLED        0x6FCB   /* nonzero skips the periodic fees (inferred) */

/* pen record fields (offset from the pen pointer) */
#define PF_SPECIES           0xE   /* pen +0x0E: species (with a pen base in bx) */
#define PF_DINOS             0x10   /* pen +0x10: dino count (with a pen base in bx) */

/* VARS.DAT entries (offset from the VARS pointer) */
#define VAR_CASH_GATE        0x158   /* VARS 86: cash gate, low */
#define VAR_CASH_GATE_HI     0x15A
#define VAR_EVENT_CHANCE     0x15C   /* VARS 87: random-event chance % */
#define VAR_REPAVE           0x160   /* VARS 88: parking lot repaving cost per lot */
#define VAR_REPAVE_HI        0x162
#define VAR_LICENSE          0x164   /* VARS 89: license fee per dino */
#define VAR_LICENSE_HI       0x166

/* strings, message ids and addresses loaded as immediates */
#define MSG_EVENT_1          0xD5   /* string 0xD5 */
#define MSG_EVENT_2          0xD6   /* string 0xD6 */
#define MSG_EVENT_4          0xD7   /* string 0xD7 */
#define MSG_EVENT_8          0xD8   /* string 0xD8 */
#define MSG_EVENT_10         0xD9   /* string 0xD9 */
#define MSG_EVENT_20         0xDA   /* string 0xDA */
#define MSG_LICENSE          0xDB   /* string 0xDB: license fee */
#define MSG_REPAVE           0xDC   /* string 0xDC: parking lot repaving */

/* frame slots */
#define LOCAL_BIT            (-0x2)   /* current event bit */
#define LOCAL_INDEX          (-0x4)   /* event index 0..7 */
#define LOCAL_DINOS          (-0x6)   /* sum of pen dino counts */
#define LOCAL_AMOUNT_HI      (-0x8)   /* amount, high */
#define LOCAL_AMOUNT_LO      (-0xA)   /* amount, low */
#define LOCAL_PEN_SEG        (-0xC)   /* far pointer to the current pen, segment */
#define LOCAL_PEN_OFF        (-0xE)   /* far pointer to the current pen, offset */
#define LOCAL_BUFFER         0x72   /* message buffer */

// Old lifted code, kept for review:
//
// void fn_2CD45(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2CD45");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x72)); /* sub sp, 0x72 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2CD45_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2CD45_000013:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15A))); /* mov ax, word es:[bx+0x15A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x158))); /* mov dx, word es:[bx+0x158] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
//     if (cc_l(cpu)) goto L_fn_2CD45_000035;   /* jl 0x0035 */
//     if (cc_le(cpu)) goto L_fn_2CD45_00002C;  /* jle 0x002C */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_00002C:;
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
//     if (cc_be(cpu)) goto L_fn_2CD45_000035;  /* jbe 0x0035 */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_000035:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xE], 0x4384 */
//     goto L_fn_2CD45_00005C;                  /* jmp 0x005C */
// L_fn_2CD45_000046:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2CD45_000057;   /* je 0x0057 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), cpu->ax))); /* add word ss:[bp+-0x6], ax */
// L_fn_2CD45_000057:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x14))); /* add word ss:[bp+-0xE], 0x14 */
// L_fn_2CD45_00005C:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2CD45_000046;   /* jl 0x0046 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0x0); /* cmp word ds:[0x6FCB], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2CD45_00006C;   /* je 0x006C */
//     goto L_fn_2CD45_0001AF;                  /* jmp 0x01AF */
// L_fn_2CD45_00006C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x6); /* cmp word ds:[0xCCFE], 0x6 */
//     if (cc_e(cpu)) goto L_fn_2CD45_000076;   /* je 0x0076 */
//     goto L_fn_2CD45_00011C;                  /* jmp 0x011C */
// L_fn_2CD45_000076:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x166))); /* mov dx, word es:[bx+0x166] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x164))); /* mov ax, word es:[bx+0x164] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
//     if (cc_le(cpu)) goto L_fn_2CD45_0000A6;  /* jle 0x00A6 */
//     goto L_fn_2CD45_0001AF;                  /* jmp 0x01AF */
// L_fn_2CD45_0000A6:;
//     if (cc_l(cpu)) goto L_fn_2CD45_0000B1;   /* jl 0x00B1 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
//     if (cc_b(cpu)) goto L_fn_2CD45_0000B1;   /* jb 0x00B1 */
//     goto L_fn_2CD45_0001AF;                  /* jmp 0x01AF */
// L_fn_2CD45_0000B1:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xDB);              /* mov ax, 0xDB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5)), cpu->dx))); /* add word ds:[bx+-0x3CF5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3CF3], ax */
//     goto L_fn_2CD45_0001AF;                  /* jmp 0x01AF */
//     goto L_fn_2CD45_0001AF;                  /* jmp 0x01AF */
// L_fn_2CD45_00011C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x1); /* cmp word ds:[0xCCFE], 0x1 */
//     if (cc_e(cpu)) goto L_fn_2CD45_000126;   /* je 0x0126 */
//     goto L_fn_2CD45_0001AF;                  /* jmp 0x01AF */
// L_fn_2CD45_000126:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAC)); /* mov ax, word ds:[0x6FAC] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x162))); /* mov dx, word es:[bx+0x162] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x160))); /* mov ax, word es:[bx+0x160] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x8] */
//     if (cc_e(cpu)) goto L_fn_2CD45_0001AF;   /* je 0x01AF */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xDC);              /* mov ax, 0xDC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
// L_fn_2CD45_0001AF:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x8);               /* mov bx, 0x8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01BD; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->cl = (uint8_t)(cpu->dl);            /* mov cl, dl */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     goto L_fn_2CD45_000515;                  /* jmp 0x0515 */
// L_fn_2CD45_0001CC:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0xBF5A) & cpu->ax); /* test word ds:[0xBF5A], ax */
//     if (cc_e(cpu)) goto L_fn_2CD45_0001D8;   /* je 0x01D8 */
//     goto L_fn_2CD45_00050F;                  /* jmp 0x050F */
// L_fn_2CD45_0001D8:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF63)); /* cmp ax, word ds:[0xBF63] */
//     if (cc_le(cpu)) goto L_fn_2CD45_0001E7;  /* jle 0x01E7 */
//     goto L_fn_2CD45_00050F;                  /* jmp 0x050F */
// L_fn_2CD45_0001E7:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01F0; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15C))); /* cmp dx, word es:[bx+0x15C] */
//     if (cc_l(cpu)) goto L_fn_2CD45_000200;   /* jl 0x0200 */
//     goto L_fn_2CD45_00050F;                  /* jmp 0x050F */
// L_fn_2CD45_000200:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     { uint16_t _r = mem_read16(cpu, cpu->ds, 0xBF5A) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0xBF5A, (uint16_t)(_r)); } /* or word ds:[0xBF5A], ax */
//     flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_00020F;  /* jne 0x020F */
//     goto L_fn_2CD45_000472;                  /* jmp 0x0472 */
// L_fn_2CD45_00020F:;
//     if (cc_a(cpu)) goto L_fn_2CD45_00022C;   /* ja 0x022C */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_2CD45_000242;   /* je 0x0242 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_00021E;  /* jne 0x021E */
//     goto L_fn_2CD45_0002D8;                  /* jmp 0x02D8 */
// L_fn_2CD45_00021E:;
//     flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_000226;  /* jne 0x0226 */
//     goto L_fn_2CD45_000384;                  /* jmp 0x0384 */
// L_fn_2CD45_000226:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_00022C:;
//     flags_cmp16(cpu, cpu->ax, 0x10);         /* cmp ax, 0x10 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_000234;  /* jne 0x0234 */
//     goto L_fn_2CD45_0004AB;                  /* jmp 0x04AB */
// L_fn_2CD45_000234:;
//     flags_cmp16(cpu, cpu->ax, 0x20);         /* cmp ax, 0x20 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_00023C;  /* jne 0x023C */
//     goto L_fn_2CD45_0004DA;                  /* jmp 0x04DA */
// L_fn_2CD45_00023C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_000242:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB0), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_00024C;  /* jne 0x024C */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_00024C:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0255; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x3E8);             /* mov ax, 0x3E8 */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xD5);              /* mov ax, 0xD5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
//     mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF5)), cpu->dx))); /* add word ds:[bx+-0x3CF5], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3CF3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3CF3], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_0002D8:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_0002E1;  /* jne 0x02E1 */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_0002E1:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02EA; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_2CD45_0002F3;   /* je 0x02F3 */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_0002F3:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xE], 0x4384 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0301; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x6] */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2CD45_000319;   /* je 0x0319 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8A)); /* mov bx, word ds:[0x6F8A] */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0315; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_2CD45_000319:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_2CD45_000320;  /* jne 0x0320 */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_000320:;
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0xD6);              /* mov ax, 0xD6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2CD45_000370;                  /* jmp 0x0370 */
// L_fn_2CD45_000354:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2CD45_00036F;   /* je 0x036F */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C75E(cpu);                           /* call 0xFA19 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
//     goto L_fn_2CD45_000370;                  /* jmp 0x0370 */
// L_fn_2CD45_00036F:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2CD45_000370:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2CD45_000354;  /* jne 0x0354 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CD14(cpu);                           /* call 0xFFCF */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_000384:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8C), 0x0); /* cmp word ds:[0x6F8C], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2CD45_00039C;   /* je 0x039C */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x6F8C); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0391; recomp_div0("idiv16"); } } /* idiv word ds:[0x6F8C] */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_2CD45_00039C;   /* je 0x039C */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_00039C:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
//     cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xC], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xE], 0x4384 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2CD45_000401;                  /* jmp 0x0401 */
// L_fn_2CD45_0003B5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2CD45_0003FC;   /* je 0x03FC */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
//     if (cc_l(cpu)) goto L_fn_2CD45_0003FC;   /* jl 0x03FC */
//     if (cc_g(cpu)) goto L_fn_2CD45_0003DE;   /* jg 0x03DE */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* cmp dx, word ss:[bp+-0xA] */
//     if (cc_be(cpu)) goto L_fn_2CD45_0003FC;  /* jbe 0x03FC */
// L_fn_2CD45_0003DE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
// L_fn_2CD45_0003FC:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x14))); /* add word ss:[bp+-0xE], 0x14 */
// L_fn_2CD45_000401:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2CD45_0003B5;   /* jl 0x03B5 */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_2CD45_00040F;  /* jne 0x040F */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_00040F:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
//     cpu->ax = (uint16_t)(0xD7);              /* mov ax, 0xD7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x72)); /* lea ax, word ss:[bp+-0x72] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C75E(cpu);                           /* call 0xFA19 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CD14(cpu);                           /* call 0xFFCF */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_000472:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x0); /* cmp word ds:[0x6FA6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2CD45_00047C;  /* jne 0x047C */
//     goto L_fn_2CD45_00051E;                  /* jmp 0x051E */
// L_fn_2CD45_00047C:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xD8);              /* mov ax, 0xD8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBF9B, (uint16_t)(0x1)); /* mov word ds:[0xBF9B], 0x1 */
//     mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(0x7)); /* mov word ds:[0xBF9D], 0x7 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_0004AB:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xD9);              /* mov ax, 0xD9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBF9B, (uint16_t)(0x0)); /* mov word ds:[0xBF9B], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(0x7)); /* mov word ds:[0xBF9D], 0x7 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_0004DA:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xDA);              /* mov ax, 0xDA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xBF9B, (uint16_t)(0x0)); /* mov word ds:[0xBF9B], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(0x7)); /* mov word ds:[0xBF9D], 0x7 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2CD45_00050F:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
//     { uint16_t _v = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(_r)); } } /* shl word ss:[bp+-0x2], 0x1 */
// L_fn_2CD45_000515:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x8); /* cmp word ss:[bp+-0x4], 0x8 */
//     if (cc_ge(cpu)) goto L_fn_2CD45_00051E;  /* jge 0x051E */
//     RECOMP_TICK(cpu);
//     goto L_fn_2CD45_0001CC;                  /* jmp 0x01CC */
// L_fn_2CD45_00051E:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void disaster_events(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CD45");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x72)); /* sub sp, 0x72 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    /* Only run when working cash >= VARS 86 (signed high word, unsigned low word). */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_CASH_GATE_HI))); /* mov ax, word es:[bx+0x15A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_CASH_GATE))); /* mov dx, word es:[bx+0x158] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORK_HI)); /* cmp ax, word ds:[0xBAD6] */
    if (!cc_l(cpu)) {
        if (!cc_le(cpu)) {
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORK_LO)); /* cmp dx, word ds:[0xBAD4] */
        if (!cc_be(cpu)) {
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
    }
    /* Sum the dino counts of every occupied pen. */
    set_bp16(cpu, LOCAL_DINOS, (uint16_t)(0x0)); /* mov word ss:[bp-0x6], 0x0 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp-0xC], ds */
    set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(PENS)); /* mov word ss:[bp-0xE], 0x4384 */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, PEN_COUNT)); /* cmp si, word ds:[0x444C] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0xE] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
        if (!cc_e(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS))); /* mov ax, word es:[bx+0x10] */
            set_bp16(cpu, LOCAL_DINOS, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_DINOS), cpu->ax))); /* add word ss:[bp-0x6], ax */
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
        set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_PEN_OFF), 0x14))); /* add word ss:[bp-0xE], 0x14 */
    }
    /* Periodic fees, unless disabled by ds:0x6FCB. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FEES_DISABLED), 0x0); /* cmp word ds:[0x6FCB], 0x0 */
    if (cc_e(cpu)) {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MONTH), 0x6); /* cmp word ds:[0xCCFE], 0x6 */
        if (cc_e(cpu)) {
            /* Month 6: license fee = dino count x VARS 89, charged only if it is less than working cash. */
            cpu->ax = (uint16_t)(bp16(cpu, LOCAL_DINOS)); /* mov ax, word ss:[bp-0x6] */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_LICENSE_HI))); /* mov dx, word es:[bx+0x166] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_LICENSE))); /* mov ax, word es:[bx+0x164] */
            cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
            cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
            far_call(cpu, SEG_28FF, fn_0163F);          /* call 0000:163F */
            set_bp16(cpu, LOCAL_AMOUNT_HI, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x8], dx */
            set_bp16(cpu, LOCAL_AMOUNT_LO, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0xA], ax */
            cpu->ax = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_HI)); /* mov ax, word ss:[bp-0x8] */
            cpu->dx = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_LO)); /* mov dx, word ss:[bp-0xA] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORK_HI)); /* cmp ax, word ds:[0xBAD6] */
            if (cc_le(cpu)) {
                if (!cc_l(cpu)) {
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORK_LO)); /* cmp dx, word ds:[0xBAD4] */
                }
                if (cc_l(cpu) || cc_b(cpu)) {
                    push16(cpu, bp16(cpu, LOCAL_AMOUNT_HI)); /* push word ss:[bp-0x8] */
                    push16(cpu, bp16(cpu, LOCAL_AMOUNT_LO)); /* push word ss:[bp-0xA] */
                    far_call(cpu, SEG_28FF, fn_21D62);          /* call 202C:1AA2 */
                    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(MSG_LICENSE);              /* mov ax, 0xDB */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                    pop_args(cpu, 0xC);                          /* add sp, 0xC */
                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_HI)); /* mov ax, word ss:[bp-0x8] */
                    cpu->dx = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_LO)); /* mov dx, word ss:[bp-0xA] */
                    mem_write16(cpu, cpu->ds, WORK_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORK_LO), cpu->dx))); /* sub word ds:[0xBAD4], dx */
                    mem_write16(cpu, cpu->ds, WORK_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORK_HI), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
                    mem_write16(cpu, cpu->ds, CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx))); /* sub word ds:[0x5C3A], dx */
                    mem_write16(cpu, cpu->ds, CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
                    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[0xCCFE] */
                    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_LO_NEG)), cpu->dx))); /* add word ds:[bx+-0x3CF5], dx */
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-0x3CF3], ax */
                }
            }
        } else {
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MONTH), 0x1); /* cmp word ds:[0xCCFE], 0x1 */
            if (cc_e(cpu)) {
                /* Month 1: parking lot repaving = lots x VARS 88, if nonzero. */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, PARKING_LOTS)); /* mov ax, word ds:[0x6FAC] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_REPAVE_HI))); /* mov dx, word es:[bx+0x162] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_REPAVE))); /* mov ax, word es:[bx+0x160] */
                cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
                cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
                far_call(cpu, SEG_28FF, fn_0163F);          /* call 0000:163F */
                set_bp16(cpu, LOCAL_AMOUNT_HI, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x8], dx */
                set_bp16(cpu, LOCAL_AMOUNT_LO, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0xA], ax */
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | bp16(cpu, LOCAL_AMOUNT_HI))); /* or ax, word ss:[bp-0x8] */
                if (!cc_e(cpu)) {
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, bp16(cpu, LOCAL_AMOUNT_LO)); /* push word ss:[bp-0xA] */
                    far_call(cpu, SEG_28FF, fn_21D62);          /* call 202C:1AA2 */
                    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(MSG_REPAVE);              /* mov ax, 0xDC */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                    pop_args(cpu, 0xC);                          /* add sp, 0xC */
                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_HI)); /* mov ax, word ss:[bp-0x8] */
                    cpu->dx = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_LO)); /* mov dx, word ss:[bp-0xA] */
                    mem_write16(cpu, cpu->ds, WORK_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORK_LO), cpu->dx))); /* sub word ds:[0xBAD4], dx */
                    mem_write16(cpu, cpu->ds, WORK_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORK_HI), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
                    mem_write16(cpu, cpu->ds, CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx))); /* sub word ds:[0x5C3A], dx */
                    mem_write16(cpu, cpu->ds, CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
                    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[0xCCFE] */
                    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REPAVE_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REPAVE_LO_NEG)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REPAVE_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_REPAVE_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
                }
            }
        }
    }
    /* Pick a random starting event bit 1 << (rand() % 8) and walk the 8 event bits. */
    set_bp16(cpu, LOCAL_INDEX, (uint16_t)(0x0)); /* mov word ss:[bp-0x4], 0x0 */
    far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x8);               /* mov bx, 0x8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01BD; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->cl = (uint8_t)(cpu->dl);            /* mov cl, dl */
    cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
    set_bp16(cpu, LOCAL_BIT, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x2], ax */
    for (;;) {
        flags_cmp16(cpu, bp16(cpu, LOCAL_INDEX), 0x8); /* cmp word ss:[bp-0x4], 0x8 */
        if (cc_ge(cpu)) {
            break;
        }
        RECOMP_TICK(cpu);
        cpu->ax = (uint16_t)(bp16(cpu, LOCAL_BIT)); /* mov ax, word ss:[bp-0x2] */
        flags_logic16(cpu, mem_read16(cpu, cpu->ds, EVENTS_DONE) & cpu->ax); /* test word ds:[0xBF5A], ax */
        if (cc_e(cpu)) {
            cpu->ax = (uint16_t)(bp16(cpu, LOCAL_INDEX)); /* mov ax, word ss:[bp-0x4] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, PERIODS)); /* cmp ax, word ds:[0xBF63] */
            if (cc_le(cpu)) {
                far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01F0; recomp_div0("idiv16"); } } /* idiv bx */
                { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_EVENT_CHANCE))); /* cmp dx, word es:[bx+0x15C] */
                if (cc_l(cpu)) {
                    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_BIT)); /* mov ax, word ss:[bp-0x2] */
                    { uint16_t _r = mem_read16(cpu, cpu->ds, EVENTS_DONE) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, EVENTS_DONE, (uint16_t)(_r)); } /* or word ds:[0xBF5A], ax */
                    flags_cmp16(cpu, cpu->ax, 0x8);          /* cmp ax, 0x8 */
                    if (cc_ne(cpu)) {
                        if (cc_a(cpu)) {
                            flags_cmp16(cpu, cpu->ax, 0x10);         /* cmp ax, 0x10 */
                            if (cc_ne(cpu)) {
                                flags_cmp16(cpu, cpu->ax, 0x20);         /* cmp ax, 0x20 */
                                if (cc_ne(cpu)) {
                                    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                    far_return(cpu);                         /* retf */
                                    return;
                                }
                                /* Event 0x20. */
                                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                                push16(cpu, cpu->ax);                    /* push ax */
                                cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                                push16(cpu, cpu->ax);                    /* push ax */
                                push16(cpu, cpu->dx);                    /* push dx */
                                cpu->ax = (uint16_t)(MSG_EVENT_20);              /* mov ax, 0xDA */
                                push16(cpu, cpu->ax);                    /* push ax */
                                far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                                push16(cpu, cpu->dx);                    /* push dx */
                                push16(cpu, cpu->ax);                    /* push ax */
                                far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                                pop_args(cpu, 0xA);                          /* add sp, 0xA */
                                mem_write16(cpu, cpu->ds, EVENT_FLAG, (uint16_t)(0x0)); /* mov word ds:[0xBF9B], 0x0 */
                                mem_write16(cpu, cpu->ds, EVENT_TIMER, (uint16_t)(0x7)); /* mov word ds:[0xBF9D], 0x7 */
                                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                far_return(cpu);                         /* retf */
                                return;
                            }
                            /* Event 0x10. */
                            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            cpu->ax = (uint16_t)(MSG_EVENT_10);              /* mov ax, 0xD9 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            mem_write16(cpu, cpu->ds, EVENT_FLAG, (uint16_t)(0x0)); /* mov word ds:[0xBF9B], 0x0 */
                            mem_write16(cpu, cpu->ds, EVENT_TIMER, (uint16_t)(0x7)); /* mov word ds:[0xBF9D], 0x7 */
                            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                            far_return(cpu);                         /* retf */
                            return;
                        }
                        flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
                        if (cc_e(cpu)) {
                            /* Event 1. */
                            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ESCAPED), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
                            if (!cc_ne(cpu)) {
                                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                far_return(cpu);                         /* retf */
                                return;
                                return;
                            }
                            far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                            cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
                            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0255; recomp_div0("idiv16"); } } /* idiv bx */
                            cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
                            cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
                            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                            cpu->ax = (uint16_t)(0x3E8);             /* mov ax, 0x3E8 */
                            cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
                            cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
                            far_call(cpu, SEG_28FF, fn_0163F);          /* call 0000:163F */
                            set_bp16(cpu, LOCAL_AMOUNT_HI, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x8], dx */
                            set_bp16(cpu, LOCAL_AMOUNT_LO, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0xA], ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_21D62);          /* call 202C:1AA2 */
                            pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(MSG_EVENT_1);              /* mov ax, 0xD5 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                            pop_args(cpu, 0xC);                          /* add sp, 0xC */
                            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            cpu->ax = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_HI)); /* mov ax, word ss:[bp-0x8] */
                            cpu->dx = (uint16_t)(bp16(cpu, LOCAL_AMOUNT_LO)); /* mov dx, word ss:[bp-0xA] */
                            mem_write16(cpu, cpu->ds, CASH_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, CASH_LO), cpu->dx))); /* sub word ds:[0x5C3A], dx */
                            mem_write16(cpu, cpu->ds, CASH_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, CASH_HI), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
                            mem_write16(cpu, cpu->ds, WORK_LO, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, WORK_LO), cpu->dx))); /* sub word ds:[0xBAD4], dx */
                            mem_write16(cpu, cpu->ds, WORK_HI, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, WORK_HI), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
                            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MONTH)); /* mov bx, word ds:[0xCCFE] */
                            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_LO_NEG), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_LO_NEG)), cpu->dx))); /* add word ds:[bx+-0x3CF5], dx */
                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_HI_NEG), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - LEDGER_FEES_HI_NEG)), cpu->ax, 16))); /* adc word ds:[bx+-0x3CF3], ax */
                            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                            far_return(cpu);                         /* retf */
                            return;
                        }
                        flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                        if (!cc_ne(cpu)) {
                            /* Event 2: kill some dinos. */
                            flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x0); /* cmp word ss:[bp-0x6], 0x0 */
                            if (!cc_ne(cpu)) {
                                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                far_return(cpu);                         /* retf */
                                return;
                                return;
                            }
                            far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                            cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
                            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02EA; recomp_div0("idiv16"); } } /* idiv bx */
                            cpu->dx = logic16(cpu, cpu->dx); /* or dx, dx */
                            if (!cc_e(cpu)) {
                                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                far_return(cpu);                         /* retf */
                                return;
                                return;
                            }
                            set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp-0xC], ds */
                            set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(PENS)); /* mov word ss:[bp-0xE], 0x4384 */
                            far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)bp16(cpu, LOCAL_DINOS); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0301; recomp_div0("idiv16"); } } /* idiv word ss:[bp-0x6] */
                            cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
                            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VETS), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
                            if (!cc_e(cpu)) {
                                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, VETS)); /* mov bx, word ds:[0x6F8A] */
                                cpu->bx = inc16(cpu, cpu->bx); /* inc bx */
                                cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0315; recomp_div0("idiv16"); } } /* idiv bx */
                                cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
                            }
                            cpu->di = logic16(cpu, cpu->di); /* or di, di */
                            if (!cc_ne(cpu)) {
                                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                far_return(cpu);                         /* retf */
                                return;
                                return;
                            }
                            push16(cpu, cpu->di);                    /* push di */
                            cpu->ax = (uint16_t)(MSG_EVENT_2);              /* mov ax, 0xD6 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            cpu->si = logic16(cpu, 0); /* xor si, si */
                            for (;;) {
                                cpu->di = logic16(cpu, cpu->di); /* or di, di */
                                RECOMP_TICK(cpu);
                                if (!cc_ne(cpu)) {
                                    break;
                                }
                                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                                cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                                imul16(cpu, cpu->dx); /* imul dx */
                                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
                                if (cc_e(cpu)) {
                                    cpu->si = inc16(cpu, cpu->si); /* inc si */
                                } else {
                                    push16(cpu, cpu->si);                    /* push si */
                                    push16(cpu, SEG_28FF);                       /* push cs */
                                    near_call(cpu, fn_2C75E);                   /* call 0xFA19 */
                                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                                    cpu->di = dec16(cpu, cpu->di); /* dec di */
                                }
                            }
                            push16(cpu, SEG_28FF);                       /* push cs */
                            near_call(cpu, fn_2CD14);                   /* call 0xFFCF */
                            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                            far_return(cpu);                         /* retf */
                            return;
                        }
                        flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
                        if (!cc_ne(cpu)) {
                            /* Event 4: rustlers take the most valuable pen. */
                            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, GUARDS), 0x0); /* cmp word ds:[0x6F8C], 0x0 */
                            if (!cc_e(cpu)) {
                                far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, GUARDS); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0391; recomp_div0("idiv16"); } } /* idiv word ds:[0x6F8C] */
                                cpu->dx = logic16(cpu, cpu->dx); /* or dx, dx */
                                if (!cc_e(cpu)) {
                                    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                    far_return(cpu);                         /* retf */
                                    return;
                                    return;
                                }
                            }
                            set_bp16(cpu, LOCAL_AMOUNT_HI, (uint16_t)(0x0)); /* mov word ss:[bp-0x8], 0x0 */
                            set_bp16(cpu, LOCAL_AMOUNT_LO, (uint16_t)(0x0)); /* mov word ss:[bp-0xA], 0x0 */
                            cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
                            set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp-0xC], ds */
                            set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(PENS)); /* mov word ss:[bp-0xE], 0x4384 */
                            cpu->si = logic16(cpu, 0); /* xor si, si */
                            for (;;) {
                                flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, PEN_COUNT)); /* cmp si, word ds:[0x444C] */
                                RECOMP_TICK(cpu);
                                if (!cc_l(cpu)) {
                                    break;
                                }
                                { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0xE] */
                                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
                                if (!cc_e(cpu)) {
                                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES))); /* mov ax, word es:[bx+0xE] */
                                    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                                    imul16(cpu, cpu->dx); /* imul dx */
                                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov ax, word ds:[bx+0x4552] */
                                    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov dx, word ds:[bx+0x4550] */
                                    flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_AMOUNT_HI)); /* cmp ax, word ss:[bp-0x8] */
                                    if (!cc_l(cpu)) {
                                        if (!cc_g(cpu)) {
                                            flags_cmp16(cpu, cpu->dx, bp16(cpu, LOCAL_AMOUNT_LO)); /* cmp dx, word ss:[bp-0xA] */
                                        }
                                        if (cc_g(cpu) || !cc_be(cpu)) {
                                            { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0xE] */
                                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES))); /* mov ax, word es:[bx+0xE] */
                                            cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                                            imul16(cpu, cpu->dx); /* imul dx */
                                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI))); /* mov ax, word ds:[bx+0x4552] */
                                            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO))); /* mov dx, word ds:[bx+0x4550] */
                                            set_bp16(cpu, LOCAL_AMOUNT_HI, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x8], ax */
                                            set_bp16(cpu, LOCAL_AMOUNT_LO, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0xA], dx */
                                            cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
                                        }
                                    }
                                }
                                cpu->si = inc16(cpu, cpu->si); /* inc si */
                                set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_PEN_OFF), 0x14))); /* add word ss:[bp-0xE], 0x14 */
                            }
                            flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
                            if (!cc_ne(cpu)) {
                                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                                far_return(cpu);                         /* retf */
                                return;
                                return;
                            }
                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                            cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES))); /* mov ax, word ds:[bx+0x4392] */
                            cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_HI))); /* push word ds:[bx+0x453C] */
                            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_LO))); /* push word ds:[bx+0x453A] */
                            cpu->ax = (uint16_t)(MSG_EVENT_4);              /* mov ax, 0xD7 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                            pop_args(cpu, 0xC);                          /* add sp, 0xC */
                            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            push16(cpu, cpu->di);                    /* push di */
                            push16(cpu, SEG_28FF);                       /* push cs */
                            near_call(cpu, fn_2C75E);                   /* call 0xFA19 */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            push16(cpu, SEG_28FF);                       /* push cs */
                            near_call(cpu, fn_2CD14);                   /* call 0xFFCF */
                            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                            far_return(cpu);                         /* retf */
                            return;
                        }
                        cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                        far_return(cpu);                         /* retf */
                        return;
                    }
                    /* Event 8. */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, BUILDING_COUNTS), 0x0); /* cmp word ds:[0x6FA6], 0x0 */
                    if (!cc_ne(cpu)) {
                        cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                        far_return(cpu);                         /* retf */
                        return;
                        return;
                    }
                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    cpu->ax = (uint16_t)(MSG_EVENT_8);              /* mov ax, 0xD8 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                    mem_write16(cpu, cpu->ds, EVENT_FLAG, (uint16_t)(0x1)); /* mov word ds:[0xBF9B], 0x1 */
                    mem_write16(cpu, cpu->ds, EVENT_TIMER, (uint16_t)(0x7)); /* mov word ds:[0xBF9D], 0x7 */
                    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                    far_return(cpu);                         /* retf */
                    return;
                }
            }
        }
        set_bp16(cpu, LOCAL_INDEX, (uint16_t)(inc16(cpu, bp16(cpu, LOCAL_INDEX)))); /* inc word ss:[bp-0x4] */
        set_bp16(cpu, LOCAL_BIT, (uint16_t)(shl16(cpu, bp16(cpu, LOCAL_BIT), (uint8_t)(0x1)))); /* shl word ss:[bp-0x2], 0x1 */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
}

void fn_2CD45(CPU *cpu) { disaster_events(cpu); }

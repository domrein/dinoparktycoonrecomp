/*
 * daily_random_events.c - cleaned body of fn_2CA76 (linear 0x2CA76).
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define PARKING_LOT_PRICE    0x687B   /* price of a parking lot (inferred) */
#define VISITORS_LO          0xBFDF   /* int32 daily visitors (inferred) */
#define VISITORS_HI          0xBFE1
#define FOOD_STORE           0x6F94   /* int16[3][3] food stands */
#define FOOD_STORE_COPY_NEG  0x461C   /* subtracted from bx: saved copy ds:0xB9E4 of the food stands */
#define VARS                 0xBFC7   /* far pointer to the VARS.DAT table (91 int32) */
#define VARS_SEG_OFF         0x2      /* offset of the VARS pointer segment */
#define WORK_LO              0xBAD4   /* int32 working cash */
#define WORK_HI              0xBAD6
#define PEN_SPECIES          0x4392   /* pen +0x0E: species, -1 = empty */
#define SPECIES_NAME_LO      0x453A   /* species record (stride 0x1A) +0x00: far ptr name, low */
#define SPECIES_NAME_HI      0x453C   /* species record +0x00: far ptr name, high */
#define VETS                 0x6F8A   /* vet count */
#define GUARDS               0x6F8C   /* security guard count */
#define TOUR_GUIDES          0x6F8E   /* tour guide count */
#define PARKING_LOTS         0x6FAC   /* parking lots = building counts ds:0x6FA6[3] */
#define PERIOD_DAY           0xBF61   /* day within the quarter (inferred) */
#define PERIODS              0xBF63   /* quarter counter, gates events (inferred) */
#define DAILY_EVENTS_DONE    0xBF5C   /* daily event bits already used (byte) */

/* VARS.DAT entries (offset from the VARS pointer) */
#define VAR_GUARDS           0x9C   /* VARS 39: visitors per security guard */
#define VAR_GUARDS_HI        0x9E
#define VAR_NO_VET_DEATH     0x148   /* VARS 82: chance % a dino dies with no vets */
#define VAR_NO_VET_DEATH_HI  0x14A

/* strings, message ids and addresses loaded as immediates */
#define MSG_VANDALS          0x5B   /* string 0x5B */
#define MSG_DINO_DIED        0xA4   /* string 0xA4 */
#define MSG_PARKING          0xE5   /* string 0xE5 */

/* frame slots */
#define LOCAL_CHANCE         (-0x2)   /* event chance: period day x 100 / 12 */
#define LOCAL_BIT            (-0x3)   /* current event bit (byte, high half of the word at bp-0x4) */
#define LOCAL_HALF           (-0x6)   /* half of a food stand stock */
#define LOCAL_PRICE_HI       (-0x8)   /* species price, high */
#define LOCAL_PRICE_LO       (-0xA)   /* species price, low */
#define LOCAL_BUFFER         0xA0   /* message buffer */

// Old lifted code, kept for review:
//
// void fn_2CA76(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2CA76");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA0)); /* sub sp, 0xA0 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2CA76_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2CA76_000014:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF61)); /* mov ax, word ds:[0xBF61] */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0020; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3), (uint8_t)(0x1)); /* mov byte ss:[bp+-0x3], 0x1 */
//     goto L_fn_2CA76_00027F;                  /* jmp 0x027F */
// L_fn_2CA76_00002C:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBF5C)); /* mov al, byte ds:[0xBF5C] */
//     { uint8_t _r = cpu->al & mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)); flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, byte ss:[bp+-0x3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2CA76_00003B;   /* je 0x003B */
//     goto L_fn_2CA76_00027C;                  /* jmp 0x027C */
// L_fn_2CA76_00003B:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0044; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp dx, word ss:[bp+-0x2] */
//     if (cc_l(cpu)) goto L_fn_2CA76_00004E;   /* jl 0x004E */
//     goto L_fn_2CA76_00027C;                  /* jmp 0x027C */
// L_fn_2CA76_00004E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, cpu->bx, 0x7);          /* cmp bx, 0x7 */
//     if (cc_be(cpu)) goto L_fn_2CA76_00005E;  /* jbe 0x005E */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_00005E:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3D14)); /* jmp word cs:[bx+0x3D14] */
//       switch (_t) {
//         case 0x3AEB: goto L_fn_2CA76_000065;
//         case 0x3B30: goto L_fn_2CA76_0000AA;
//         case 0x3CFB: goto L_fn_2CA76_000275;
//         case 0x3BE4: goto L_fn_2CA76_00015E;
//         case 0x3CC1: goto L_fn_2CA76_00023B;
//         default: recomp_dispatch(cpu, SEG_28FF, _t); return;
//       } }
// L_fn_2CA76_000065:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8E), 0x0); /* cmp word ds:[0x6F8E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2CA76_00006F;   /* je 0x006F */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_00006F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
//     if (cc_ne(cpu)) goto L_fn_2CA76_00007B;  /* jne 0x007B */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_00007B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x008B; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x8B)); /* add dx, 0x8B */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_0000AA:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x8); /* cmp word ds:[0xBF63], 0x8 */
//     if (cc_ge(cpu)) goto L_fn_2CA76_0000B4;  /* jge 0x00B4 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_0000B4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8C)); /* mov ax, word ds:[0x6F8C] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9E))); /* mov dx, word es:[bx+0x9E] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9C))); /* mov ax, word es:[bx+0x9C] */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
//     if (cc_be(cpu)) goto L_fn_2CA76_0000D8;  /* jbe 0x00D8 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_0000D8:;
//     if (cc_b(cpu)) goto L_fn_2CA76_0000E3;   /* jb 0x00E3 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
//     if (cc_b(cpu)) goto L_fn_2CA76_0000E3;   /* jb 0x00E3 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_0000E3:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x5B);              /* mov ax, 0x5B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2CA76_000156;                  /* jmp 0x0156 */
// L_fn_2CA76_000104:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2CA76_000150;                  /* jmp 0x0150 */
// L_fn_2CA76_000108:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)), cpu->dx))); /* sub word ds:[bx+0x6F94], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C)), cpu->dx))); /* sub word ds:[bx+-0x461C], dx */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2CA76_000150:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2CA76_000108;   /* jl 0x0108 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2CA76_000156:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2CA76_000104;   /* jl 0x0104 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_00015E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0xA); /* cmp word ds:[0xBF63], 0xA */
//     if (cc_ge(cpu)) goto L_fn_2CA76_000168;  /* jge 0x0168 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_000168:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2CA76_000172;   /* je 0x0172 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_000172:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x017B; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14A))); /* cmp dx, word es:[bx+0x14A] */
//     if (cc_le(cpu)) goto L_fn_2CA76_00018E;  /* jle 0x018E */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_00018E:;
//     if (cc_l(cpu)) goto L_fn_2CA76_00019A;   /* jl 0x019A */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x148))); /* cmp ax, word es:[bx+0x148] */
//     if (cc_b(cpu)) goto L_fn_2CA76_00019A;   /* jb 0x019A */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_00019A:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01A3; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     goto L_fn_2CA76_000232;                  /* jmp 0x0232 */
// L_fn_2CA76_0001AF:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ne(cpu)) goto L_fn_2CA76_0001B6;  /* jne 0x01B6 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_2CA76_0001B6:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2CA76_000231;   /* je 0x0231 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_17E0D(cpu);                           /* call 13C5:41BD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xA4);              /* mov ax, 0xA4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0)); /* lea ax, word ss:[bp+-0xA0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2C75E(cpu);                           /* call 0xFCE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_000231:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2CA76_000232:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     if (cc_e(cpu)) goto L_fn_2CA76_000239;   /* je 0x0239 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2CA76_0001AF;                  /* jmp 0x01AF */
// L_fn_2CA76_000239:;
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_00023B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x687B)); /* mov ax, word ds:[0x687B] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp dx, word ds:[0xBAD6] */
//     if (cc_g(cpu)) goto L_fn_2CA76_000275;   /* jg 0x0275 */
//     if (cc_l(cpu)) goto L_fn_2CA76_00024D;   /* jl 0x024D */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp ax, word ds:[0xBAD4] */
//     if (cc_ae(cpu)) goto L_fn_2CA76_000275;  /* jae 0x0275 */
// L_fn_2CA76_00024D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAC), 0x3); /* cmp word ds:[0x6FAC], 0x3 */
//     if (cc_ge(cpu)) goto L_fn_2CA76_000275;  /* jge 0x0275 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xE5);              /* mov ax, 0xE5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
//     goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
// L_fn_2CA76_000275:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3))); /* mov al, byte ss:[bp+-0x3] */
//     { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBF5C) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(_r)); } /* or byte ds:[0xBF5C], al */
// L_fn_2CA76_00027C:;
//     { uint8_t _v = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)); uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3), (uint8_t)(_r)); } } /* shl byte ss:[bp+-0x3], 0x1 */
// L_fn_2CA76_00027F:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x3)), 0x20); /* cmp byte ss:[bp+-0x3], 0x20 */
//     if (cc_a(cpu)) goto L_fn_2CA76_000288;   /* ja 0x0288 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2CA76_00002C;                  /* jmp 0x002C */
// L_fn_2CA76_000288:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     recomp_dispatch(cpu, 0x2CD4, 0x0); return; /* tail-jmp 0x02CD40 */ /* jmp 0x02CA */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)) ^ cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(_r)); } /* xor byte ss:[bp+di], bh */
//     cpu->flags |= FLAG_IF;                   /* sti */
//     flags_cmp8(cpu, cpu->al, 0xE4);          /* cmp al, 0xE4 */
//     flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
//     flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
//     flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
//     flags_cmp8(cpu, cpu->al, 0xC1);          /* cmp al, 0xC1 */
//     recomp_dispatch(cpu, 0x2CD1, 0x3); return; /* fallthrough 0x02CD13 */
// }

void daily_random_events(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CA76");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA0)); /* sub sp, 0xA0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, PERIOD_DAY)); /* mov ax, word ds:[0xBF61] */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0020; recomp_div0("idiv16"); } } /* idiv bx */
    set_bp16(cpu, LOCAL_CHANCE, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x2], ax */
    set_bp8(cpu, LOCAL_BIT, (uint8_t)(0x1)); /* mov byte ss:[bp-0x3], 0x1 */
    /* One pass per event bit, bp-0x3 = 1, 2, 4, ... 0x20. */
    for (;;) {
        flags_cmp8(cpu, bp8(cpu, LOCAL_BIT), 0x20); /* cmp byte ss:[bp-0x3], 0x20 */
        if (cc_a(cpu)) {
            break;
        }
        RECOMP_TICK(cpu);
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DAILY_EVENTS_DONE)); /* mov al, byte ds:[0xBF5C] */
        { uint8_t _r = cpu->al & bp8(cpu, LOCAL_BIT); flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, byte ss:[bp-0x3] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->ax = logic16(cpu, cpu->ax); /* or ax, ax */
        if (cc_e(cpu)) {
            /* This event has not happened yet today. */
            far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0044; recomp_div0("idiv16"); } } /* idiv bx */
            flags_cmp16(cpu, cpu->dx, bp16(cpu, LOCAL_CHANCE)); /* cmp dx, word ss:[bp-0x2] */
            if (cc_l(cpu)) {
                cpu->al = (uint8_t)(bp8(cpu, LOCAL_BIT)); /* mov al, byte ss:[bp-0x3] */
                cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                flags_cmp16(cpu, cpu->bx, 0x7);          /* cmp bx, 0x7 */
                if (cc_be(cpu)) {
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                    switch (mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3D14))) { /* jmp word cs:[bx+0x3D14] */
                    case 0x3AEB:   /* -> 000065 */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, TOUR_GUIDES), 0x0); /* cmp word ds:[0x6F8E], 0x0 */
                        if (cc_e(cpu)) {
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, VISITORS_LO)); /* mov ax, word ds:[0xBFDF] */
                            cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | mem_read16(cpu, cpu->ds, VISITORS_HI))); /* or ax, word ds:[0xBFE1] */
                            if (cc_ne(cpu)) {
                                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                                push16(cpu, cpu->ax);                    /* push ax */
                                cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                                push16(cpu, cpu->ax);                    /* push ax */
                                push16(cpu, cpu->dx);                    /* push dx */
                                far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                                cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
                                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x008B; recomp_div0("idiv16"); } } /* idiv bx */
                                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x8B)); /* add dx, 0x8B */
                                push16(cpu, cpu->dx);                    /* push dx */
                                far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                                push16(cpu, cpu->dx);                    /* push dx */
                                push16(cpu, cpu->ax);                    /* push ax */
                                far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                                pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            }
                        }
                        break;
                    case 0x3B30:   /* -> 0000AA */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x8); /* cmp word ds:[0xBF63], 0x8 */
                        if (cc_ge(cpu)) {
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, GUARDS)); /* mov ax, word ds:[0x6F8C] */
                            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                            { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_GUARDS_HI))); /* mov dx, word es:[bx+0x9E] */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_GUARDS))); /* mov ax, word es:[bx+0x9C] */
                            cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
                            cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
                            far_call(cpu, SEG_28FF, fn_0163F);          /* call 0000:163F */
                            flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, VISITORS_HI)); /* cmp dx, word ds:[0xBFE1] */
                            if (cc_be(cpu)) {
                                if (!cc_b(cpu)) {
                                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, VISITORS_LO)); /* cmp ax, word ds:[0xBFDF] */
                                }
                                if (cc_b(cpu)) {
                                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    push16(cpu, cpu->dx);                    /* push dx */
                                    cpu->ax = (uint16_t)(MSG_VANDALS);              /* mov ax, 0x5B */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                                    push16(cpu, cpu->dx);                    /* push dx */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                                    cpu->di = logic16(cpu, 0); /* xor di, di */
                                    for (;;) {
                                        /* Outer loop over di = 0..2. */
                                        flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
                                        RECOMP_TICK(cpu);
                                        if (!cc_l(cpu)) {
                                            break;
                                        }
                                        cpu->si = logic16(cpu, 0); /* xor si, si */
                                        for (;;) {
                                            /* Inner loop over si = 0..2. */
                                            flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
                                            RECOMP_TICK(cpu);
                                            if (!cc_l(cpu)) {
                                                break;
                                            }
                                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                                            imul16(cpu, cpu->dx); /* imul dx */
                                            cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STORE))); /* mov ax, word ds:[bx+0x6F94] */
                                            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                                            cpu->ax = sar16(cpu, cpu->ax, (uint8_t)(0x1)); /* sar ax, 0x1 */
                                            set_bp16(cpu, LOCAL_HALF, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x6], ax */
                                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                                            imul16(cpu, cpu->dx); /* imul dx */
                                            cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                                            cpu->dx = (uint16_t)(bp16(cpu, LOCAL_HALF)); /* mov dx, word ss:[bp-0x6] */
                                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STORE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STORE)), cpu->dx))); /* sub word ds:[bx+0x6F94], dx */
                                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                                            imul16(cpu, cpu->dx); /* imul dx */
                                            cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                                            cpu->dx = (uint16_t)(bp16(cpu, LOCAL_HALF)); /* mov dx, word ss:[bp-0x6] */
                                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_STORE_COPY_NEG), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_STORE_COPY_NEG)), cpu->dx))); /* sub word ds:[bx+-0x461C], dx */
                                            cpu->si = inc16(cpu, cpu->si); /* inc si */
                                        }
                                        cpu->di = inc16(cpu, cpu->di); /* inc di */
                                    }
                                }
                            }
                        }
                        break;
                    case 0x3BE4:   /* -> 00015E */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0xA); /* cmp word ds:[0xBF63], 0xA */
                        if (cc_ge(cpu)) {
                            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VETS), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
                            if (cc_e(cpu)) {
                                far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                                cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
                                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x017B; recomp_div0("idiv16"); } } /* idiv bx */
                                cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
                                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
                                flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_NO_VET_DEATH_HI))); /* cmp dx, word es:[bx+0x14A] */
                                if (cc_le(cpu)) {
                                    if (!cc_l(cpu)) {
                                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_NO_VET_DEATH))); /* cmp ax, word es:[bx+0x148] */
                                    }
                                    if (cc_l(cpu) || cc_b(cpu)) {
                                        far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                                        cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
                                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                                        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01A3; recomp_div0("idiv16"); } } /* idiv bx */
                                        cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
                                        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                                        cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
                                        cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
                                        for (;;) {
                                            flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
                                            if (cc_e(cpu)) {
                                                break;
                                            }
                                            RECOMP_TICK(cpu);
                                            flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
                                            if (cc_e(cpu)) {
                                                cpu->si = logic16(cpu, 0); /* xor si, si */
                                            }
                                            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                                            cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                                            imul16(cpu, cpu->dx); /* imul dx */
                                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
                                            if (cc_e(cpu)) {
                                                cpu->si = inc16(cpu, cpu->si); /* inc si */
                                            } else {
                                                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                                                cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                                                imul16(cpu, cpu->dx); /* imul dx */
                                                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES))); /* mov ax, word ds:[bx+0x4392] */
                                                cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                                                imul16(cpu, cpu->dx); /* imul dx */
                                                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                                                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_HI))); /* mov ax, word ds:[bx+0x453C] */
                                                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_LO))); /* mov dx, word ds:[bx+0x453A] */
                                                set_bp16(cpu, LOCAL_PRICE_HI, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x8], ax */
                                                set_bp16(cpu, LOCAL_PRICE_LO, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0xA], dx */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                push16(cpu, cpu->dx);                    /* push dx */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                push16(cpu, cpu->dx);                    /* push dx */
                                                far_call(cpu, SEG_28FF, fn_17E0D);          /* call 13C5:41BD */
                                                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                                                push16(cpu, cpu->dx);                    /* push dx */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                cpu->ax = (uint16_t)(MSG_DINO_DIED);              /* mov ax, 0xA4 */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                                                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                                                push16(cpu, cpu->dx);                    /* push dx */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                push16(cpu, cpu->ss);                    /* push ss */
                                                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xA0] */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                                                pop_args(cpu, 0x10);                          /* add sp, 0x10 */
                                                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                push16(cpu, cpu->dx);                    /* push dx */
                                                push16(cpu, cpu->ss);                    /* push ss */
                                                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xA0] */
                                                push16(cpu, cpu->ax);                    /* push ax */
                                                far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                                                pop_args(cpu, 0xA);                          /* add sp, 0xA */
                                                push16(cpu, cpu->si);                    /* push si */
                                                push16(cpu, SEG_28FF);                       /* push cs */
                                                near_call(cpu, fn_2C75E);                   /* call 0xFCE8 */
                                                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                                                break;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    case 0x3CC1:   /* -> 00023B */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, PARKING_LOT_PRICE)); /* mov ax, word ds:[0x687B] */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, WORK_HI)); /* cmp dx, word ds:[0xBAD6] */
                        if (!cc_g(cpu)) {
                            if (!cc_l(cpu)) {
                                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, WORK_LO)); /* cmp ax, word ds:[0xBAD4] */
                            }
                            if (cc_l(cpu) || !cc_ae(cpu)) {
                                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PARKING_LOTS), 0x3); /* cmp word ds:[0x6FAC], 0x3 */
                                if (!cc_ge(cpu)) {
                                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    push16(cpu, cpu->dx);                    /* push dx */
                                    cpu->ax = (uint16_t)(MSG_PARKING);              /* mov ax, 0xE5 */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                                    push16(cpu, cpu->dx);                    /* push dx */
                                    push16(cpu, cpu->ax);                    /* push ax */
                                    far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                                }
                            }
                        }
                        break;
                    case 0x3CFB:   /* -> 000275 */
                        break;
                    default:
                        recomp_dispatch(cpu, SEG_28FF, mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3D14)));
                        return;
                    }
                }
                L_fn_2CA76_000275:;   /* target of the unreachable jmps in the tail */
                /* The event happened: remember its bit. */
                cpu->al = (uint8_t)(bp8(cpu, LOCAL_BIT)); /* mov al, byte ss:[bp-0x3] */
                { uint8_t _r = mem_read8(cpu, cpu->ds, DAILY_EVENTS_DONE) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, DAILY_EVENTS_DONE, (uint8_t)(_r)); } /* or byte ds:[0xBF5C], al */
            }
        }
        set_bp8(cpu, LOCAL_BIT, (uint8_t)(shl8(cpu, bp8(cpu, LOCAL_BIT), (uint8_t)(0x1)))); /* shl byte ss:[bp-0x3], 0x1 */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable code (not reached from the entry), kept verbatim. */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
    /* Unreachable code (not reached from the entry), kept verbatim. */
    goto L_fn_2CA76_000275;                  /* jmp 0x0275 */
    /* Unreachable code (not reached from the entry), kept verbatim. */
    recomp_dispatch(cpu, 0x2CD4, 0x0); return; /* tail-jmp 0x02CD40 */ /* jmp 0x02CA */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)) ^ cpu->bh; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(_r)); } /* xor byte ss:[bp+di], bh */
    cpu->flags |= FLAG_IF;                   /* sti */
    flags_cmp8(cpu, cpu->al, 0xE4);          /* cmp al, 0xE4 */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
    flags_cmp8(cpu, cpu->al, 0xFB);          /* cmp al, 0xFB */
    flags_cmp8(cpu, cpu->al, 0xC1);          /* cmp al, 0xC1 */
    recomp_dispatch(cpu, 0x2CD1, 0x3); return; /* fallthrough 0x02CD13 */
}

void fn_2CA76(CPU *cpu) { daily_random_events(cpu); }

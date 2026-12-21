/*
 * feed_dinos.c - cleaned body of fn_2C335 (linear 0x2C335).
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define FEED_BOOST           0xBFB9   /* byte: nonzero adds half again to the food needed (inferred) */
#define HUNGER_LO            0x6FC0   /* int32 hunger counter */
#define HUNGER_HI            0x6FC2
#define SCREEN_ID            0x3C5A   /* current screen (inferred) */
#define SPECIES_FOOD         0x454A   /* species record +0x10: food per period (inferred) */
#define SPECIES_DIET         0x454C   /* species record +0x12: diet, 0 = meat, 1 = plants (inferred) */
#define FOOD_STORE           0x6F94   /* int16[2][3] food in the food stands */
#define FOOD_STORE_COPY_NEG  0x461C   /* subtracted from bx: saved copy ds:0xB9E4 of the food stores */
#define PEN_SPECIES          0x4392   /* pen +0x0E: species, -1 = empty */
#define PEN_DINOS            0x4394   /* pen +0x10: dino count */
#define STAFF_COUNT          0x6F88   /* int16[] staff counts */
#define STAFF_TYPES          0x5E63   /* number of staff types */
#define VETS                 0x6F8A   /* vet count */
#define DAILY_EVENTS_DONE    0xBF5C   /* daily event bits already used (byte) */

/* strings, message ids and addresses loaded as immediates */
#define STR_ARE              0x7091   /* " are" (inferred) */
#define STR_IS               0x7097   /* " is" (inferred) */
#define MSG_HUNGRY           0x88   /* string 0x88: hungry dinos */
#define MSG_NO_KEEPERS       0x89   /* string 0x89: no keepers */

/* frame slots */
#define LOCAL_SPECIES        (-0x2)   /* species of the current pen */
#define LOCAL_NEED           (-0x6)   /* int16[2] food needed per diet (also the array base) */
#define LOCAL_HUNGRY         (-0x8)   /* nonzero if some food need was not met */
#define LOCAL_STAFF          (-0xA)   /* total staff */
#define LOCAL_DINOS          (-0xC)   /* total dinos in pens */
#define LOCAL_FED_DINOS      (-0xE)   /* dinos counted while totalling food needs */
#define LOCAL_BUFFER         0x72   /* message buffer */

// Old lifted code, kept for review:
//
// void fn_2C335(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2C335");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x72)); /* sub sp, 0x72 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2C335_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2C335_000013:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2C335_000029;   /* je 0x0029 */
//     mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x0)); /* mov byte ds:[0xBFB9], 0x0 */
// L_fn_2C335_000029:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2C335_000053;                  /* jmp 0x0053 */
// L_fn_2C335_000032:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2C335_000052;   /* je 0x0052 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), cpu->ax))); /* add word ss:[bp+-0xC], ax */
// L_fn_2C335_000052:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2C335_000053:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2C335_000032;   /* jl 0x0032 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x0); /* cmp word ss:[bp+-0xC], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2C335_000061;  /* jne 0x0061 */
//     goto L_fn_2C335_0002E6;                  /* jmp 0x02E6 */
// L_fn_2C335_000061:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2C335_000071;                  /* jmp 0x0071 */
// L_fn_2C335_000065:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), cpu->ax))); /* add word ss:[bp+-0xA], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2C335_000071:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2C335_000065;   /* jl 0x0065 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2C335_000080;  /* jne 0x0080 */
//     goto L_fn_2C335_00022E;                  /* jmp 0x022E */
// L_fn_2C335_000080:;
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
//     goto L_fn_2C335_0000F7;                  /* jmp 0x00F7 */
// L_fn_2C335_00009D:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2C335_0000F6;   /* je 0x00F6 */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454A))); /* mov ax, word ds:[bx+0x454A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[bx+0x4394] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454C))); /* mov bx, word ds:[bx+0x454C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), cpu->ax))); /* add word ss:[bp+-0xE], ax */
// L_fn_2C335_0000F6:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2C335_0000F7:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2C335_00009D;   /* jl 0x009D */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2C335_000224;                  /* jmp 0x0224 */
// L_fn_2C335_000101:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2C335_000113;  /* jne 0x0113 */
//     goto L_fn_2C335_000223;                  /* jmp 0x0223 */
// L_fn_2C335_000113:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFB9), 0x0); /* cmp byte ds:[0xBFB9], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2C335_000134;   /* je 0x0134 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
// L_fn_2C335_000134:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2C335_000207;                  /* jmp 0x0207 */
// L_fn_2C335_000139:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx)); /* cmp ax, word ss:[bx] */
//     if (cc_be(cpu)) goto L_fn_2C335_0001D2;  /* jbe 0x01D2 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub ax, word ss:[bx] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x6F94], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* mov ax, word ds:[bx+-0x461C] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub ax, word ss:[bx] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x461C], ax */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
//     goto L_fn_2C335_00020F;                  /* jmp 0x020F */
// L_fn_2C335_0001D2:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* mov ax, word ds:[bx+0x6F94] */
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
//     mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* sub word ss:[bx], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94), (uint16_t)(0x0)); /* mov word ds:[bx+0x6F94], 0x0 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2C335_000207:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     if (cc_ge(cpu)) goto L_fn_2C335_00020F;  /* jge 0x020F */
//     RECOMP_TICK(cpu);
//     goto L_fn_2C335_000139;                  /* jmp 0x0139 */
// L_fn_2C335_00020F:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2C335_000223;   /* je 0x0223 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
// L_fn_2C335_000223:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_2C335_000224:;
//     flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
//     if (cc_ge(cpu)) goto L_fn_2C335_00022C;  /* jge 0x022C */
//     RECOMP_TICK(cpu);
//     goto L_fn_2C335_000101;                  /* jmp 0x0101 */
// L_fn_2C335_00022C:;
//     goto L_fn_2C335_000233;                  /* jmp 0x0233 */
// L_fn_2C335_00022E:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
// L_fn_2C335_000233:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2C335_00023C;  /* jne 0x023C */
//     goto L_fn_2C335_0002DA;                  /* jmp 0x02DA */
// L_fn_2C335_00023C:;
//     mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0), 0x7))); /* add word ds:[0x6FC0], 0x7 */
//     mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x6FC2), 0x0, 16))); /* adc word ds:[0x6FC2], 0x0 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x024F; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
//     if (cc_e(cpu)) goto L_fn_2C335_000259;   /* je 0x0259 */
//     goto L_fn_2C335_0002E6;                  /* jmp 0x02E6 */
// L_fn_2C335_000259:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x4); /* cmp word ds:[0x3C5A], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_2C335_000263;  /* jne 0x0263 */
//     goto L_fn_2C335_0002E6;                  /* jmp 0x02E6 */
// L_fn_2C335_000263:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2C335_000286;  /* jne 0x0286 */
//     cpu->ax = (uint16_t)(0x89);              /* mov ax, 0x89 */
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
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_2C335_0002B5;                  /* jmp 0x02B5 */
// L_fn_2C335_000286:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 0x1); /* cmp word ss:[bp+-0xC], 0x1 */
//     if (cc_le(cpu)) goto L_fn_2C335_000293;  /* jle 0x0293 */
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x7091);            /* mov ax, 0x7091 */
//     goto L_fn_2C335_000298;                  /* jmp 0x0298 */
// L_fn_2C335_000293:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x7097);            /* mov ax, 0x7097 */
// L_fn_2C335_000298:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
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
// L_fn_2C335_0002B5:;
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
//     { uint8_t _r = mem_read8(cpu, cpu->ds, 0xBF5C) | 0x40; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, 0xBF5C, (uint8_t)(_r)); } /* or byte ds:[0xBF5C], 0x40 */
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
// L_fn_2C335_0002DA:;
//     mem_write16(cpu, cpu->ds, 0x6FC2, (uint16_t)(0x0)); /* mov word ds:[0x6FC2], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6FC0, (uint16_t)(0x0)); /* mov word ds:[0x6FC0], 0x0 */
// L_fn_2C335_0002E6:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void feed_dinos(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C335");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x72)); /* sub sp, 0x72 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    set_bp16(cpu, LOCAL_HUNGRY, (uint16_t)(0x0)); /* mov word ss:[bp-0x8], 0x0 */
    set_bp16(cpu, LOCAL_STAFF, (uint16_t)(0x0)); /* mov word ss:[bp-0xA], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, VETS), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
    if (!cc_e(cpu)) {
        mem_write8(cpu, cpu->ds, FEED_BOOST, (uint8_t)(0x0)); /* mov byte ds:[0xBFB9], 0x0 */
    }
    set_bp16(cpu, LOCAL_DINOS, (uint16_t)(0x0)); /* mov word ss:[bp-0xC], 0x0 */
    cpu->si = logic16(cpu, 0); /* xor si, si */
    /* Count the dinos in the occupied pens. */
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu)) {
            break;
        }
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
        if (!cc_e(cpu)) {
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_DINOS))); /* mov ax, word ds:[bx+0x4394] */
            set_bp16(cpu, LOCAL_DINOS, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_DINOS), cpu->ax))); /* add word ss:[bp-0xC], ax */
        }
        cpu->si = inc16(cpu, cpu->si); /* inc si */
    }
    flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x0); /* cmp word ss:[bp-0xC], 0x0 */
    if (cc_ne(cpu)) {
        /* Count the staff. */
        cpu->si = logic16(cpu, 0); /* xor si, si */
        for (;;) {
            flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, STAFF_TYPES)); /* cmp si, word ds:[0x5E63] */
            RECOMP_TICK(cpu);
            if (!cc_l(cpu)) {
                break;
            }
            cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + STAFF_COUNT))); /* mov ax, word ds:[bx+0x6F88] */
            set_bp16(cpu, LOCAL_STAFF, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_STAFF), cpu->ax))); /* add word ss:[bp-0xA], ax */
            cpu->si = inc16(cpu, cpu->si); /* inc si */
        }
        flags_cmp16(cpu, bp16(cpu, LOCAL_STAFF), 0x0); /* cmp word ss:[bp-0xA], 0x0 */
        if (cc_ne(cpu)) {
            /* Food needed per diet type, for each pen. */
            cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea ax, word ss:[bp-0x6] */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_28FF, fn_05000);          /* call 0000:5000 */
            pop_args(cpu, 0x8);                          /* add sp, 0x8 */
            cpu->si = logic16(cpu, 0); /* xor si, si */
            set_bp16(cpu, LOCAL_FED_DINOS, (uint16_t)(0x0)); /* mov word ss:[bp-0xE], 0x0 */
            for (;;) {
                flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu)) {
                    break;
                }
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                imul16(cpu, cpu->dx); /* imul dx */
                cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_SPECIES))); /* mov ax, word ds:[bx+0x4392] */
                set_bp16(cpu, LOCAL_SPECIES, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x2], ax */
                flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
                if (!cc_e(cpu)) {
                    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_FOOD))); /* mov ax, word ds:[bx+0x454A] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                    imul16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_DINOS))); /* imul word ds:[bx+0x4394] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_SPECIES)); /* mov ax, word ss:[bp-0x2] */
                    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_DIET))); /* mov bx, word ds:[bx+0x454C] */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea ax, word ss:[bp-0x6] */
                    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
                    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_DINOS))); /* mov ax, word ds:[bx+0x4394] */
                    set_bp16(cpu, LOCAL_FED_DINOS, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_FED_DINOS), cpu->ax))); /* add word ss:[bp-0xE], ax */
                }
                cpu->si = inc16(cpu, cpu->si); /* inc si */
            }
            cpu->di = logic16(cpu, 0); /* xor di, di */
            /* Feed each diet type from the food stores. */
            for (;;) {
                flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
                if (cc_ge(cpu)) {
                    break;
                }
                RECOMP_TICK(cpu);
                cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea ax, word ss:[bp-0x6] */
                cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
                if (cc_ne(cpu)) {
                    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, FEED_BOOST), 0x0); /* cmp byte ds:[0xBFB9], 0x0 */
                    if (!cc_e(cpu)) {
                        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea ax, word ss:[bp-0x6] */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
                        cpu->ax = shr16(cpu, cpu->ax, (uint8_t)(0x1)); /* shr ax, 0x1 */
                        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        cpu->dx = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea dx, word ss:[bp-0x6] */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                        mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
                    }
                    cpu->si = logic16(cpu, 0); /* xor si, si */
                    for (;;) {
                        flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
                        if (cc_ge(cpu)) {
                            break;
                        }
                        RECOMP_TICK(cpu);
                        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                        cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                        imul16(cpu, cpu->dx); /* imul dx */
                        cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                        cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STORE))); /* mov ax, word ds:[bx+0x6F94] */
                        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        cpu->dx = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea dx, word ss:[bp-0x6] */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx)); /* cmp ax, word ss:[bx] */
                        if (!cc_be(cpu)) {
                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STORE))); /* mov ax, word ds:[bx+0x6F94] */
                            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                            cpu->dx = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea dx, word ss:[bp-0x6] */
                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub ax, word ss:[bx] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STORE), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x6F94], ax */
                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_STORE_COPY_NEG))); /* mov ax, word ds:[bx+-0x461C] */
                            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                            cpu->dx = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea dx, word ss:[bp-0x6] */
                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, cpu->bx))); /* sub ax, word ss:[bx] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                            cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                            cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - FOOD_STORE_COPY_NEG), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x461C], ax */
                            cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea ax, word ss:[bp-0x6] */
                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                            mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(0x0)); /* mov word ss:[bx], 0x0 */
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
                        cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                        cpu->dx = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea dx, word ss:[bp-0x6] */
                        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->dx)); /* add bx, dx */
                        mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* sub word ss:[bx], ax */
                        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                        cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
                        imul16(cpu, cpu->dx); /* imul dx */
                        cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                        cpu->dx = shl16(cpu, cpu->dx, (uint8_t)(0x1)); /* shl dx, 0x1 */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
                        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STORE), (uint16_t)(0x0)); /* mov word ds:[bx+0x6F94], 0x0 */
                        cpu->si = inc16(cpu, cpu->si); /* inc si */
                    }
                    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NEED)); /* lea ax, word ss:[bp-0x6] */
                    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), 0x0); /* cmp word ss:[bx], 0x0 */
                    if (!cc_e(cpu)) {
                        set_bp16(cpu, LOCAL_HUNGRY, (uint16_t)(0x1)); /* mov word ss:[bp-0x8], 0x1 */
                    }
                }
                cpu->di = inc16(cpu, cpu->di); /* inc di */
            }
        } else {
            set_bp16(cpu, LOCAL_HUNGRY, (uint16_t)(0x1)); /* mov word ss:[bp-0x8], 0x1 */
        }
        flags_cmp16(cpu, bp16(cpu, LOCAL_HUNGRY), 0x0); /* cmp word ss:[bp-0x8], 0x0 */
        if (cc_ne(cpu)) {
            /* Hungry: sometimes show a message. */
            mem_write16(cpu, cpu->ds, HUNGER_LO, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, HUNGER_LO), 0x7))); /* add word ds:[0x6FC0], 0x7 */
            mem_write16(cpu, cpu->ds, HUNGER_HI, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, HUNGER_HI), 0x0, 16))); /* adc word ds:[0x6FC2], 0x0 */
            far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
            cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x024F; recomp_div0("idiv16"); } } /* idiv bx */
            flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
            if (!cc_e(cpu)) {
                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
                return;
            }
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCREEN_ID), 0x4); /* cmp word ds:[0x3C5A], 0x4 */
            if (!cc_ne(cpu)) {
                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
                return;
            }
            flags_cmp16(cpu, bp16(cpu, LOCAL_STAFF), 0x0); /* cmp word ss:[bp-0xA], 0x0 */
            if (cc_ne(cpu)) {
                flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x1); /* cmp word ss:[bp-0xC], 0x1 */
                if (!cc_le(cpu)) {
                    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
                    cpu->ax = (uint16_t)(STR_ARE);            /* mov ax, 0x7091 */
                } else {
                    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
                    cpu->ax = (uint16_t)(STR_IS);            /* mov ax, 0x7097 */
                }
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(MSG_HUNGRY);              /* mov ax, 0x88 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
            } else {
                cpu->ax = (uint16_t)(MSG_NO_KEEPERS);              /* mov ax, 0x89 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ss);                    /* push ss */
                cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0x72] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_28FF, fn_05E79);          /* call 0000:5E79 */
                pop_args(cpu, 0x8);                          /* add sp, 0x8 */
            }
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
            { uint8_t _r = mem_read8(cpu, cpu->ds, DAILY_EVENTS_DONE) | 0x40; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ds, DAILY_EVENTS_DONE, (uint8_t)(_r)); } /* or byte ds:[0xBF5C], 0x40 */
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        } else {
            mem_write16(cpu, cpu->ds, HUNGER_HI, (uint16_t)(0x0)); /* mov word ds:[0x6FC2], 0x0 */
            mem_write16(cpu, cpu->ds, HUNGER_LO, (uint16_t)(0x0)); /* mov word ds:[0x6FC0], 0x0 */
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable code (not reached from the entry), kept verbatim. */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2C335(CPU *cpu) { feed_dinos(cpu); }

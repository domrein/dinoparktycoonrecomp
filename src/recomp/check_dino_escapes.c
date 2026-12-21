/*
 * check_dino_escapes.c - cleaned body of fn_2D380 (linear 0x2D380).
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define PENS                 0x4384   /* pen records, stride 0x14 */
#define STAFF_COUNT          0x6F88   /* int16[] staff counts */
#define VARS                 0xBFC7   /* far pointer to the VARS.DAT table (91 int32) */
#define VARS_SEG_OFF         0x2      /* offset of the VARS pointer segment */
#define VARS_SEG             0xBFC9
#define SPECIES_NAME_LO      0x453A   /* species record (stride 0x1A) +0x00: far ptr name, low */
#define SPECIES_NAME_HI      0x453C   /* species record +0x00: far ptr name, high */
#define ESCAPED              0x6FB0   /* escaped dino count (inferred) */
#define PERIOD_DAY           0xBF61   /* day within the quarter (inferred) */
#define PERIODS              0xBF63   /* quarter counter, gates events (inferred) */

/* pen record fields (offset from the pen pointer) */
#define PF_SPECIES           0xE   /* pen +0x0E: species (with a pen base in bx) */
#define PF_DINOS             0x10   /* pen +0x10: dino count (with a pen base in bx) */
#define PF_FENCE            0xA   /* pen +0x0A: fence state, -1 = under construction (inferred) */
#define PF_ELECTRIC         0xC   /* pen +0x0C: electrified (inferred) */

/* VARS.DAT entries (offset from the VARS pointer) */
#define VAR_ESCAPE_ODDS      0x128   /* VARS 74..77: escape odds per fence type */
#define VAR_ELECTRIC_BONUS   0x134   /* VARS 77: subtracted when electrified */
#define VAR_MAINT_DIVISOR    0x138   /* VARS 78: maintenance staff divisor */
#define VAR_MAINT_DIVISOR_HI 0x13A

/* strings, message ids and addresses loaded as immediates */
#define STR_EMPTY            0x7004   /* empty string */
#define MSG_ESCAPE_BUILDING  0xB2   /* string 0xB2 */
#define MSG_ESCAPE           0x21   /* string 0x21 */
#define MSG_ESCAPE_STAFF     0x22   /* string 0x22 */

/* frame slots */
#define LOCAL_FENCE          (-0x2)   /* pen fence value being checked, -1..2 */
#define LOCAL_OCCUPIED       (-0x4)   /* occupied pens counted */
#define LOCAL_DINOS          (-0x6)   /* dino count of the escaping pen */
#define LOCAL_NAME           (-0x10)   /* species name text from fn_2D2FC */
#define LOCAL_NAME_HI        (-0x12)   /* species name pointer, high */
#define LOCAL_NAME_LO        (-0x14)   /* species name pointer, low */
#define LOCAL_PEN_SEG        (-0x16)   /* far pointer to the current pen, segment */
#define LOCAL_PEN_OFF        (-0x18)   /* far pointer to the current pen, offset */
#define LOCAL_ESCAPED_BEFORE (-0x1A)   /* escaped count on entry */
#define LOCAL_BUFFER         0xB0   /* message buffer */

// Old lifted code, kept for review:
//
// void fn_2D380(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D380");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xB0)); /* sub sp, 0xB0 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D380_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D380_000014:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB0)); /* mov ax, word ds:[0x6FB0] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x1); /* cmp word ds:[0xBF63], 0x1 */
//     if (cc_ge(cpu)) goto L_fn_2D380_000029;  /* jge 0x0029 */
//     goto L_fn_2D380_0000F7;                  /* jmp 0x00F7 */
// L_fn_2D380_000029:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x16], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4384)); /* mov word ss:[bp+-0x18], 0x4384 */
//     goto L_fn_2D380_0000EF;                  /* jmp 0x00EF */
// L_fn_2D380_000036:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2D380_000043;  /* jne 0x0043 */
//     goto L_fn_2D380_0000EA;                  /* jmp 0x00EA */
// L_fn_2D380_000043:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFF); /* cmp word es:[bx+0xA], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2D380_00004D;   /* je 0x004D */
//     goto L_fn_2D380_0000EA;                  /* jmp 0x00EA */
// L_fn_2D380_00004D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D2FC(cpu);                           /* call 0xFF7C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x1); /* cmp word ss:[bp+-0x6], 0x1 */
//     if (cc_le(cpu)) goto L_fn_2D380_000093;  /* jle 0x0093 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D34A(cpu);                           /* call 0xFFCA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_2D380_000098;                  /* jmp 0x0098 */
// L_fn_2D380_000093:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x7004);            /* mov ax, 0x7004 */
// L_fn_2D380_000098:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB2);              /* mov ax, 0xB2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0)); /* lea ax, word ss:[bp+-0xB0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0)); /* lea ax, word ss:[bp+-0xB0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D269(cpu);                           /* call 0xFEE9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB0)); /* mov ax, word ds:[0x6FB0] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)))); /* sub ax, word ss:[bp+-0x1A] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBF63)); /* cmp ax, word ds:[0xBF63] */
//     if (cc_ge(cpu)) goto L_fn_2D380_0000F7;  /* jge 0x00F7 */
// L_fn_2D380_0000EA:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x14))); /* add word ss:[bp+-0x18], 0x14 */
// L_fn_2D380_0000EF:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ge(cpu)) goto L_fn_2D380_0000F7;  /* jge 0x00F7 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2D380_000036;                  /* jmp 0x0036 */
// L_fn_2D380_0000F7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* mov ax, word ss:[bp+-0x1A] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FB0)); /* cmp ax, word ds:[0x6FB0] */
//     if (cc_e(cpu)) goto L_fn_2D380_000104;   /* je 0x0104 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CD14(cpu);                           /* call 0xF994 */
// L_fn_2D380_000104:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB0), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2D380_000112;  /* jne 0x0112 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x5); /* cmp word ds:[0xBF63], 0x5 */
//     if (cc_ge(cpu)) goto L_fn_2D380_00011A;  /* jge 0x011A */
// L_fn_2D380_000112:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2D380_00011A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x2], 0xFFFF */
//     goto L_fn_2D380_00027B;                  /* jmp 0x027B */
// L_fn_2D380_000122:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB0), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D380_00012C;   /* je 0x012C */
//     goto L_fn_2D380_000284;                  /* jmp 0x0284 */
// L_fn_2D380_00012C:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x16], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4384)); /* mov word ss:[bp+-0x18], 0x4384 */
//     goto L_fn_2D380_000270;                  /* jmp 0x0270 */
// L_fn_2D380_000139:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2D380_000146;  /* jne 0x0146 */
//     goto L_fn_2D380_00025E;                  /* jmp 0x025E */
// L_fn_2D380_000146:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_2D380_000152;   /* je 0x0152 */
//     goto L_fn_2D380_00026B;                  /* jmp 0x026B */
// L_fn_2D380_000152:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_2D380_000161;  /* jge 0x0161 */
//     cpu->di = (uint16_t)(0x2710);            /* mov di, 0x2710 */
//     goto L_fn_2D380_00018C;                  /* jmp 0x018C */
// L_fn_2D380_000161:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov bx, word es:[bx+0xA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFC9)); /* mov es, word ds:[0xBFC9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBFC7))); /* add bx, word ds:[0xBFC7] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x128))); /* mov di, word es:[bx+0x128] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x0); /* cmp word es:[bx+0xC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D380_00018C;   /* je 0x018C */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x134)))); /* sub di, word es:[bx+0x134] */
// L_fn_2D380_00018C:;
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0192; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, 0xBF61); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[0xBF61] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x2710);            /* mov bx, 0x2710 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01A7; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
//     if (cc_l(cpu)) goto L_fn_2D380_0001B0;   /* jl 0x01B0 */
//     goto L_fn_2D380_00025E;                  /* jmp 0x025E */
// L_fn_2D380_0001B0:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D2FC(cpu);                           /* call 0xFF7C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x1); /* cmp word ss:[bp+-0x6], 0x1 */
//     if (cc_le(cpu)) goto L_fn_2D380_0001F9;  /* jle 0x01F9 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D34A(cpu);                           /* call 0xFFCA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_2D380_0001FE;                  /* jmp 0x01FE */
// L_fn_2D380_0001F9:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x7004);            /* mov ax, 0x7004 */
// L_fn_2D380_0001FE:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0)); /* lea ax, word ss:[bp+-0xB0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x1); /* cmp word ss:[bp+-0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_2D380_00023F;  /* jne 0x023F */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB0))); /* mov al, byte ss:[bp+-0xB0] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D61(cpu);                           /* call 0000:1D61 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB0), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0xB0], al */
// L_fn_2D380_00023F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0)); /* lea ax, word ss:[bp+-0xB0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D269(cpu);                           /* call 0xFEE9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_2D380_000278;                  /* jmp 0x0278 */
// L_fn_2D380_00025E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D380_00026B;   /* je 0x026B */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_2D380_00026B:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x14))); /* add word ss:[bp+-0x18], 0x14 */
// L_fn_2D380_000270:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ge(cpu)) goto L_fn_2D380_000278;  /* jge 0x0278 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2D380_000139;                  /* jmp 0x0139 */
// L_fn_2D380_000278:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
// L_fn_2D380_00027B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x2); /* cmp word ss:[bp+-0x2], 0x2 */
//     if (cc_g(cpu)) goto L_fn_2D380_000284;   /* jg 0x0284 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2D380_000122;                  /* jmp 0x0122 */
// L_fn_2D380_000284:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13A))); /* push word es:[bx+0x13A] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x138))); /* push word es:[bx+0x138] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F88)); /* mov ax, word ds:[0x6F88] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB0), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2D380_0002C4;   /* je 0x02C4 */
//     goto L_fn_2D380_0003CB;                  /* jmp 0x03CB */
// L_fn_2D380_0002C4:;
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02CD; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
//     if (cc_l(cpu)) goto L_fn_2D380_0002D6;   /* jl 0x02D6 */
//     goto L_fn_2D380_0003CB;                  /* jmp 0x03CB */
// L_fn_2D380_0002D6:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     goto L_fn_2D380_0003C2;                  /* jmp 0x03C2 */
// L_fn_2D380_0002DE:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x16], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x4384)); /* mov word ss:[bp+-0x18], 0x4384 */
//     goto L_fn_2D380_0003B2;                  /* jmp 0x03B2 */
// L_fn_2D380_0002EB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x18) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x18] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_2D380_0002F8;  /* jne 0x02F8 */
//     goto L_fn_2D380_0003AD;                  /* jmp 0x03AD */
// L_fn_2D380_0002F8:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2D380_000302;  /* jne 0x0302 */
//     goto L_fn_2D380_0003AD;                  /* jmp 0x03AD */
// L_fn_2D380_000302:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word es:[bx+0xE] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* mov ax, word ds:[bx+0x453C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* mov dx, word ds:[bx+0x453A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D2FC(cpu);                           /* call 0xFF7C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x1); /* cmp word ss:[bp+-0x6], 0x1 */
//     if (cc_le(cpu)) goto L_fn_2D380_000348;  /* jle 0x0348 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D34A(cpu);                           /* call 0xFFCA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_2D380_00034D;                  /* jmp 0x034D */
// L_fn_2D380_000348:;
//     cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
//     cpu->ax = (uint16_t)(0x7004);            /* mov ax, 0x7004 */
// L_fn_2D380_00034D:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x22);              /* mov ax, 0x22 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0)); /* lea ax, word ss:[bp+-0xB0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x1); /* cmp word ss:[bp+-0x6], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_2D380_00038E;  /* jne 0x038E */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB0))); /* mov al, byte ss:[bp+-0xB0] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D61(cpu);                           /* call 0000:1D61 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB0), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0xB0], al */
// L_fn_2D380_00038E:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0)); /* lea ax, word ss:[bp+-0xB0] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2D269(cpu);                           /* call 0xFEE9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_2D380_0003BA;                  /* jmp 0x03BA */
// L_fn_2D380_0003AD:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x14))); /* add word ss:[bp+-0x18], 0x14 */
// L_fn_2D380_0003B2:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_ge(cpu)) goto L_fn_2D380_0003BA;  /* jge 0x03BA */
//     RECOMP_TICK(cpu);
//     goto L_fn_2D380_0002EB;                  /* jmp 0x02EB */
// L_fn_2D380_0003BA:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     if (cc_l(cpu)) goto L_fn_2D380_0003CB;   /* jl 0x03CB */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
// L_fn_2D380_0003C2:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x2); /* cmp word ss:[bp+-0x2], 0x2 */
//     if (cc_g(cpu)) goto L_fn_2D380_0003CB;   /* jg 0x03CB */
//     RECOMP_TICK(cpu);
//     goto L_fn_2D380_0002DE;                  /* jmp 0x02DE */
// L_fn_2D380_0003CB:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB0)); /* mov ax, word ds:[0x6FB0] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* cmp ax, word ss:[bp+-0x1A] */
//     if (cc_e(cpu)) goto L_fn_2D380_0003D7;   /* je 0x03D7 */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CD14(cpu);                           /* call 0xF994 */
// L_fn_2D380_0003D7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB0)); /* mov ax, word ds:[0x6FB0] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D380_0003EB;   /* ja 0x03EB */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D380_0003EB:;
//     mem_write16(cpu, cpu->ds, 0x6FDC, (uint16_t)(0x0)); /* mov word ds:[0x6FDC], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void check_dino_escapes(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D380");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xB0)); /* sub sp, 0xB0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_28FF);
    set_bp16(cpu, LOCAL_OCCUPIED, (uint16_t)(0x0)); /* mov word ss:[bp-0x4], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ESCAPED)); /* mov ax, word ds:[0x6FB0] */
    set_bp16(cpu, LOCAL_ESCAPED_BEFORE, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x1A], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x1); /* cmp word ds:[0xBF63], 0x1 */
    if (cc_ge(cpu)) {
        /* Pens waiting to be built: check each pen for an escape. */
        cpu->si = logic16(cpu, 0); /* xor si, si */
        set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp-0x16], ds */
        set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(PENS)); /* mov word ss:[bp-0x18], 0x4384 */
        for (;;) {
            flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
            if (cc_ge(cpu)) {
                break;
            }
            RECOMP_TICK(cpu);
            { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
            if (cc_ne(cpu)) {
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_FENCE)), 0xFFFF); /* cmp word es:[bx+0xA], 0xFFFF */
                if (cc_e(cpu)) {
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS))); /* mov ax, word es:[bx+0x10] */
                    set_bp16(cpu, LOCAL_DINOS, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x6], ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES))); /* mov ax, word es:[bx+0xE] */
                    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                    imul16(cpu, cpu->dx); /* imul dx */
                    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_HI))); /* mov ax, word ds:[bx+0x453C] */
                    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_LO))); /* mov dx, word ds:[bx+0x453A] */
                    set_bp16(cpu, LOCAL_NAME_HI, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x12], ax */
                    set_bp16(cpu, LOCAL_NAME_LO, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x14], dx */
                    push16(cpu, bp16(cpu, LOCAL_DINOS)); /* push word ss:[bp-0x6] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NAME)); /* lea ax, word ss:[bp-0x10] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, SEG_28FF);                       /* push cs */
                    near_call(cpu, fn_2D2FC);                   /* call 0xFF7C */
                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                    flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x1); /* cmp word ss:[bp-0x6], 0x1 */
                    if (!cc_le(cpu)) {
                        push16(cpu, bp16(cpu, LOCAL_NAME_HI)); /* push word ss:[bp-0x12] */
                        push16(cpu, bp16(cpu, LOCAL_NAME_LO)); /* push word ss:[bp-0x14] */
                        push16(cpu, SEG_28FF);                       /* push cs */
                        near_call(cpu, fn_2D34A);                   /* call 0xFFCA */
                        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                    } else {
                        cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
                        cpu->ax = (uint16_t)(STR_EMPTY);            /* mov ax, 0x7004 */
                    }
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, bp16(cpu, LOCAL_NAME_HI)); /* push word ss:[bp-0x12] */
                    push16(cpu, bp16(cpu, LOCAL_NAME_LO)); /* push word ss:[bp-0x14] */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NAME)); /* lea ax, word ss:[bp-0x10] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(MSG_ESCAPE_BUILDING);              /* mov ax, 0xB2 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xB0] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                    pop_args(cpu, 0x14);                          /* add sp, 0x14 */
                    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ss);                    /* push ss */
                    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xB0] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                    pop_args(cpu, 0xA);                          /* add sp, 0xA */
                    push16(cpu, cpu->si);                    /* push si */
                    push16(cpu, SEG_28FF);                       /* push cs */
                    near_call(cpu, fn_2D269);                   /* call 0xFEE9 */
                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ESCAPED)); /* mov ax, word ds:[0x6FB0] */
                    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, bp16(cpu, LOCAL_ESCAPED_BEFORE))); /* sub ax, word ss:[bp-0x1A] */
                    if (cc_ge(cpu)) {
                        break;
                    }
                }
            }
            cpu->si = inc16(cpu, cpu->si); /* inc si */
            set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_PEN_OFF), 0x14))); /* add word ss:[bp-0x18], 0x14 */
        }
    }
    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_ESCAPED_BEFORE)); /* mov ax, word ss:[bp-0x1A] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, ESCAPED)); /* cmp ax, word ds:[0x6FB0] */
    if (!cc_e(cpu)) {
        push16(cpu, SEG_28FF);                       /* push cs */
        near_call(cpu, fn_2CD14);                   /* call 0xF994 */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ESCAPED), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
    if (cc_ne(cpu)) {
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        far_return(cpu);                         /* retf */
        return;
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PERIODS), 0x5); /* cmp word ds:[0xBF63], 0x5 */
    if (!cc_ge(cpu)) {
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
        cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
        cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
        far_return(cpu);                         /* retf */
        return;
    }
    /* Dinosaurs in pens: try each pen field value -1..2. */
    set_bp16(cpu, LOCAL_FENCE, (uint16_t)(0xFFFF)); /* mov word ss:[bp-0x2], 0xFFFF */
    for (;;) {
        flags_cmp16(cpu, bp16(cpu, LOCAL_FENCE), 0x2); /* cmp word ss:[bp-0x2], 0x2 */
        if (cc_g(cpu)) {
            break;
        }
        RECOMP_TICK(cpu);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ESCAPED), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
        if (cc_e(cpu)) {
            cpu->si = logic16(cpu, 0); /* xor si, si */
            set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp-0x16], ds */
            set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(PENS)); /* mov word ss:[bp-0x18], 0x4384 */
            for (;;) {
                flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
                if (cc_ge(cpu)) {
                    break;
                }
                RECOMP_TICK(cpu);
                { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
                if (cc_ne(cpu)) {
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_FENCE))); /* mov ax, word es:[bx+0xA] */
                    flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_FENCE)); /* cmp ax, word ss:[bp-0x2] */
                    if (cc_e(cpu)) {
                        { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
                        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_FENCE)), 0x0); /* cmp word es:[bx+0xA], 0x0 */
                        if (!cc_ge(cpu)) {
                            cpu->di = (uint16_t)(0x2710);            /* mov di, 0x2710 */
                        } else {
                            { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
                            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_FENCE))); /* mov bx, word es:[bx+0xA] */
                            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
                            cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, VARS_SEG)); /* mov es, word ds:[0xBFC9] */
                            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, VARS))); /* add bx, word ds:[0xBFC7] */
                            cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_ESCAPE_ODDS))); /* mov di, word es:[bx+0x128] */
                            { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
                            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_ELECTRIC)), 0x0); /* cmp word es:[bx+0xC], 0x0 */
                            if (!cc_e(cpu)) {
                                { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
                                cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_ELECTRIC_BONUS)))); /* sub di, word es:[bx+0x134] */
                            }
                        }
                        cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
                        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0192; recomp_div0("idiv16"); } } /* idiv bx */
                        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
                        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
                        { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, PERIOD_DAY); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[0xBF61] */
                        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
                        far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
                        cpu->bx = (uint16_t)(0x2710);            /* mov bx, 0x2710 */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x01A7; recomp_div0("idiv16"); } } /* idiv bx */
                        flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
                        if (cc_l(cpu)) {
                            { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS))); /* mov ax, word es:[bx+0x10] */
                            set_bp16(cpu, LOCAL_DINOS, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x6], ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES))); /* mov ax, word es:[bx+0xE] */
                            cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_HI))); /* mov ax, word ds:[bx+0x453C] */
                            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_LO))); /* mov dx, word ds:[bx+0x453A] */
                            set_bp16(cpu, LOCAL_NAME_HI, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x12], ax */
                            set_bp16(cpu, LOCAL_NAME_LO, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x14], dx */
                            push16(cpu, bp16(cpu, LOCAL_DINOS)); /* push word ss:[bp-0x6] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NAME)); /* lea ax, word ss:[bp-0x10] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, SEG_28FF);                       /* push cs */
                            near_call(cpu, fn_2D2FC);                   /* call 0xFF7C */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x1); /* cmp word ss:[bp-0x6], 0x1 */
                            if (!cc_le(cpu)) {
                                push16(cpu, bp16(cpu, LOCAL_NAME_HI)); /* push word ss:[bp-0x12] */
                                push16(cpu, bp16(cpu, LOCAL_NAME_LO)); /* push word ss:[bp-0x14] */
                                push16(cpu, SEG_28FF);                       /* push cs */
                                near_call(cpu, fn_2D34A);                   /* call 0xFFCA */
                                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                            } else {
                                cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
                                cpu->ax = (uint16_t)(STR_EMPTY);            /* mov ax, 0x7004 */
                            }
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, bp16(cpu, LOCAL_NAME_HI)); /* push word ss:[bp-0x12] */
                            push16(cpu, bp16(cpu, LOCAL_NAME_LO)); /* push word ss:[bp-0x14] */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NAME)); /* lea ax, word ss:[bp-0x10] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(MSG_ESCAPE);              /* mov ax, 0x21 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xB0] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                            pop_args(cpu, 0x14);                          /* add sp, 0x14 */
                            flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x1); /* cmp word ss:[bp-0x6], 0x1 */
                            if (cc_e(cpu)) {
                                cpu->al = (uint8_t)(bp8(cpu, -(int)LOCAL_BUFFER)); /* mov al, byte ss:[bp-0xB0] */
                                cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
                                push16(cpu, cpu->ax);                    /* push ax */
                                far_call(cpu, SEG_28FF, fn_01D61);          /* call 0000:1D61 */
                                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            }
                            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xB0] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            push16(cpu, cpu->si);                    /* push si */
                            push16(cpu, SEG_28FF);                       /* push cs */
                            near_call(cpu, fn_2D269);                   /* call 0xFEE9 */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            break;
                        }
                    }
                }
                /* Next pen. */
                { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
                if (!cc_e(cpu)) {
                    set_bp16(cpu, LOCAL_OCCUPIED, (uint16_t)(inc16(cpu, bp16(cpu, LOCAL_OCCUPIED)))); /* inc word ss:[bp-0x4] */
                }
                cpu->si = inc16(cpu, cpu->si); /* inc si */
                set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_PEN_OFF), 0x14))); /* add word ss:[bp-0x18], 0x14 */
            }
        }
        set_bp16(cpu, LOCAL_FENCE, (uint16_t)(inc16(cpu, bp16(cpu, LOCAL_FENCE)))); /* inc word ss:[bp-0x2] */
    }
    /* Maintenance staff check. */
    { uint16_t _o = mem_read16(cpu, cpu->ds, VARS); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(VARS + VARS_SEG_OFF)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_MAINT_DIVISOR_HI))); /* push word es:[bx+0x13A] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VAR_MAINT_DIVISOR))); /* push word es:[bx+0x138] */
    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_OCCUPIED)); /* mov ax, word ss:[bp-0x4] */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    imul16(cpu, cpu->dx); /* imul dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_0172F);          /* call 0000:172F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STAFF_COUNT)); /* mov ax, word ds:[0x6F88] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = logic16(cpu, 0); /* xor dx, dx */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    far_call(cpu, SEG_28FF, fn_0163F);          /* call 0000:163F */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ESCAPED), 0x0); /* cmp word ds:[0x6FB0], 0x0 */
    if (cc_e(cpu)) {
        far_call(cpu, SEG_28FF, fn_01B4D);          /* call 0000:1B4D */
        cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x02CD; recomp_div0("idiv16"); } } /* idiv bx */
        flags_cmp16(cpu, cpu->dx, cpu->di);      /* cmp dx, di */
        if (cc_l(cpu)) {
            /* Escapes from the pens that are not yet built? */
            set_bp16(cpu, LOCAL_FENCE, (uint16_t)(0x0)); /* mov word ss:[bp-0x2], 0x0 */
            for (;;) {
                flags_cmp16(cpu, bp16(cpu, LOCAL_FENCE), 0x2); /* cmp word ss:[bp-0x2], 0x2 */
                if (cc_g(cpu)) {
                    break;
                }
                RECOMP_TICK(cpu);
                cpu->si = logic16(cpu, 0); /* xor si, si */
                set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp-0x16], ds */
                set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(PENS)); /* mov word ss:[bp-0x18], 0x4384 */
                for (;;) {
                    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
                    if (cc_ge(cpu)) {
                        break;
                    }
                    RECOMP_TICK(cpu);
                    { uint16_t _o = bp16(cpu, LOCAL_PEN_OFF); uint16_t _s = bp16(cpu, LOCAL_PEN_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp-0x18] */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
                    if (cc_ne(cpu)) {
                        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
                        if (cc_ne(cpu)) {
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_DINOS))); /* mov ax, word es:[bx+0x10] */
                            set_bp16(cpu, LOCAL_DINOS, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x6], ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PF_SPECIES))); /* mov ax, word es:[bx+0xE] */
                            cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
                            imul16(cpu, cpu->dx); /* imul dx */
                            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_HI))); /* mov ax, word ds:[bx+0x453C] */
                            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_NAME_LO))); /* mov dx, word ds:[bx+0x453A] */
                            set_bp16(cpu, LOCAL_NAME_HI, (uint16_t)(cpu->ax)); /* mov word ss:[bp-0x12], ax */
                            set_bp16(cpu, LOCAL_NAME_LO, (uint16_t)(cpu->dx)); /* mov word ss:[bp-0x14], dx */
                            push16(cpu, bp16(cpu, LOCAL_DINOS)); /* push word ss:[bp-0x6] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NAME)); /* lea ax, word ss:[bp-0x10] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, SEG_28FF);                       /* push cs */
                            near_call(cpu, fn_2D2FC);                   /* call 0xFF7C */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x1); /* cmp word ss:[bp-0x6], 0x1 */
                            if (!cc_le(cpu)) {
                                push16(cpu, bp16(cpu, LOCAL_NAME_HI)); /* push word ss:[bp-0x12] */
                                push16(cpu, bp16(cpu, LOCAL_NAME_LO)); /* push word ss:[bp-0x14] */
                                push16(cpu, SEG_28FF);                       /* push cs */
                                near_call(cpu, fn_2D34A);                   /* call 0xFFCA */
                                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                            } else {
                                cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
                                cpu->ax = (uint16_t)(STR_EMPTY);            /* mov ax, 0x7004 */
                            }
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, bp16(cpu, LOCAL_NAME_HI)); /* push word ss:[bp-0x12] */
                            push16(cpu, bp16(cpu, LOCAL_NAME_LO)); /* push word ss:[bp-0x14] */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_NAME)); /* lea ax, word ss:[bp-0x10] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = (uint16_t)(MSG_ESCAPE_STAFF);              /* mov ax, 0x22 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_195ED);          /* call 195E:000D */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xB0] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_05BE8);          /* call 0000:5BE8 */
                            pop_args(cpu, 0x14);                          /* add sp, 0x14 */
                            flags_cmp16(cpu, bp16(cpu, LOCAL_DINOS), 0x1); /* cmp word ss:[bp-0x6], 0x1 */
                            if (cc_e(cpu)) {
                                cpu->al = (uint8_t)(bp8(cpu, -(int)LOCAL_BUFFER)); /* mov al, byte ss:[bp-0xB0] */
                                cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
                                push16(cpu, cpu->ax);                    /* push ax */
                                far_call(cpu, SEG_28FF, fn_01D61);          /* call 0000:1D61 */
                                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            }
                            cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->dx = logic16(cpu, 0); /* xor dx, dx */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, cpu->ss);                    /* push ss */
                            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - LOCAL_BUFFER)); /* lea ax, word ss:[bp-0xB0] */
                            push16(cpu, cpu->ax);                    /* push ax */
                            far_call(cpu, SEG_28FF, fn_13336);          /* call 10AE:2856 */
                            pop_args(cpu, 0xA);                          /* add sp, 0xA */
                            push16(cpu, cpu->si);                    /* push si */
                            push16(cpu, SEG_28FF);                       /* push cs */
                            near_call(cpu, fn_2D269);                   /* call 0xFEE9 */
                            pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                            break;
                        }
                    }
                    cpu->si = inc16(cpu, cpu->si); /* inc si */
                    set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(flags_add16(cpu, bp16(cpu, LOCAL_PEN_OFF), 0x14))); /* add word ss:[bp-0x18], 0x14 */
                }
                flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
                if (cc_l(cpu)) {
                    break;
                }
                set_bp16(cpu, LOCAL_FENCE, (uint16_t)(inc16(cpu, bp16(cpu, LOCAL_FENCE)))); /* inc word ss:[bp-0x2] */
            }
        }
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ESCAPED)); /* mov ax, word ds:[0x6FB0] */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_ESCAPED_BEFORE)); /* cmp ax, word ss:[bp-0x1A] */
    if (!cc_e(cpu)) {
        push16(cpu, SEG_28FF);                       /* push cs */
        near_call(cpu, fn_2CD14);                   /* call 0xF994 */
    }
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ESCAPED)); /* mov ax, word ds:[0x6FB0] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable code (not reached from the entry), kept verbatim. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2D380_0003EB;   /* ja 0x03EB */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
    L_fn_2D380_0003EB:;
    mem_write16(cpu, cpu->ds, 0x6FDC, (uint16_t)(0x0)); /* mov word ds:[0x6FDC], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_2D380(CPU *cpu) { check_dino_escapes(cpu); }

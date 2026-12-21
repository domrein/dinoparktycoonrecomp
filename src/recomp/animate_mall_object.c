/*
 * animate_mall_object.c - cleaned body of fn_1CE0B (linear 0x1CE0B).
 *
 * Far, entry 1B5D:183B. No arguments. Frame of 0x38 bytes:
 *   ss:[bp-0x38]  copy of the 0x2D-byte frame table ds:0x5951
 *   ss:[bp-0x2]:ss:[bp-0x4]  far pointer to object ds:0xB8E7 (stride 0xEA)
 *   ss:[bp-0x6]:ss:[bp-0x8]  far pointer to step record ds:0x5921 + step*0xB
 *   ss:[bp-0xA]  frame byte from the table
 * SI and DI are saved. Called from the mall animation loop (fn_1BDA2).
 *
 *   copy the frame table ds:0x5951 (0x16 words + 1 byte) to the frame
 *   if ds:0xA8B8[ds:0xB8E7] == 0: return (object not active)
 *   obj = ds:0x91D1 + ds:0xB8E7 * 0xEA
 *   if ds:0x597E == 0 (start next step):
 *     ds:0x597E = 1; step ds:0x594F++
 *     if step == 4: timer ds:0xB8E9[choice] = rand() % 500; active = 0;
 *         ds:0x597E = 0; step = -1; return
 *     rec = ds:0x5921 + step*0xB; set obj fields from rec; active = 1
 *     ds:0xB8D7 = 0x226; ds:0x594D = 0; return
 *   rec = ds:0x5921 + step*0xB
 *   if (rec+8 == 'J' && obj+0x89 < rec+4) || (rec+8 == 'K' && obj+0x89 > rec+4):
 *     ds:0x597E = 0; return (step done)
 *   obj+0x91 = ds:0xB8D7 / 0x80, negated if rec+6 == -1
 *   ds:0x594D == 0: ds:0xB8D7 -= 8; obj+0xAC = 2 / 0 / 1 by ds:0xB8D7 < 0x80 /
 *       < 0x100 / otherwise; else ds:0xB8D7--
 *   frame = table[ds:0x594D * 15 + obj+0xAC]
 *   advance obj+0xAC if ds:0x594D == 0 or ds:0xB8D7 is odd
 *   if frame == 0xFF: restart: obj+0xAC = 0; ds:0xB8D7 = 0x226; toggle or
 *       randomly pick ds:0x594D; frame = table[...]
 *   obj+0x9A = frame - obj+0x88
 *
 * The unreachable tail after the retf (further entry points) is kept
 * verbatim. The name animate_mall_object is inferred from behavior.
 * fn_1CE0B is a one-line shim.
 *
 * src/recomp/fn_1CE0B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define FRAME_TABLE          0x5951   /* 0x2D bytes of frame numbers */
#define STEP_RECORDS         0x5921   /* 0xB-byte step records (inferred) */
#define MALL_CHOICE          0xB8E7
#define MALL_ACTIVE_NEG      0x5748   /* subtracted from bx: active flags ds:0xA8B8 */
#define MALL_TIMERS_NEG      0x4717   /* subtracted from bx: timers ds:0xB8E9 */
#define OBJECT_TABLE_LO      0x91D1   /* far pointer to the object table */
#define OBJECT_TABLE_HI      0x91D3
#define STEP_RUNNING         0x597E
#define STEP_INDEX           0x594F
#define ANIM_COUNTER         0xB8D7
#define ANIM_MODE            0x594D

/* frame slots */
#define LOCAL_TABLE          0x38   /* ss:[bp-0x38] */
#define LOCAL_OBJ_SEG        (-0x2)
#define LOCAL_OBJ_OFF        (-0x4)
#define LOCAL_REC_SEG        (-0x6)
#define LOCAL_REC_OFF        (-0x8)
#define LOCAL_FRAME          (-0xA)

// Old lifted code, kept for review:
//
// void fn_1CE0B(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1CE0B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x38)); /* sub sp, 0x38 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1CE0B_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1CE0B_000013:;
//     cpu->si = (uint16_t)(0x5951);            /* mov si, 0x5951 */
//     cpu->di = (uint16_t)((uint16_t)(cpu->bp - 0x38)); /* lea di, word ss:[bp+-0x38] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->cx = (uint16_t)(0x16);              /* mov cx, 0x16 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
//     mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E7)); /* mov bx, word ds:[0xB8E7] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748)), 0x0); /* cmp word ds:[bx+-0x5748], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_000031;  /* jne 0x0031 */
//     goto L_fn_1CE0B_00028F;                  /* jmp 0x028F */
// L_fn_1CE0B_000031:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E7)); /* mov ax, word ds:[0xB8E7] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov dx, word ds:[0x91D3] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov bx, word ds:[0x91D1] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x597E), 0x0); /* cmp word ds:[0x597E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1CE0B_000053;   /* je 0x0053 */
//     goto L_fn_1CE0B_000123;                  /* jmp 0x0123 */
// L_fn_1CE0B_000053:;
//     mem_write16(cpu, cpu->ds, 0x597E, (uint16_t)(0x1)); /* mov word ds:[0x597E], 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x594F, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x594F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x594F] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x594F), 0x4); /* cmp word ds:[0x594F], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_000097;  /* jne 0x0097 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x006D; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E7)); /* mov bx, word ds:[0xB8E7] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4717), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4717], dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E7)); /* mov bx, word ds:[0xB8E7] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5748], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x597E, (uint16_t)(0x0)); /* mov word ds:[0x597E], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x594F, (uint16_t)(0xFFFF)); /* mov word ds:[0x594F], 0xFFFF */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1CE0B_000097:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x594F)); /* mov ax, word ds:[0x594F] */
//     cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5921)); /* add ax, 0x5921 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xCF], al */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x93], al */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E7)); /* mov bx, word ds:[0xB8E7] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5748), (uint16_t)(0x1)); /* mov word ds:[bx+-0x5748], 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x89], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov al, byte es:[bx+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x91], al */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA1)))); /* sub ax, word es:[bx+0xA1] */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8B], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9))); /* mov ax, word es:[bx+0x9] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA3], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x594F)); /* mov al, byte ds:[0x594F] */
//     { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
//     { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xCD], al */
//     mem_write16(cpu, cpu->ds, 0xB8D7, (uint16_t)(0x226)); /* mov word ds:[0xB8D7], 0x226 */
//     mem_write16(cpu, cpu->ds, 0x594D, (uint16_t)(0x0)); /* mov word ds:[0x594D], 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1CE0B_000123:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x594F)); /* mov ax, word ds:[0x594F] */
//     cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5921)); /* add ax, 0x5921 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x4A); /* cmp byte es:[bx+0x8], 0x4A */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_00014F;  /* jne 0x014F */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_l(cpu)) goto L_fn_1CE0B_00016A;   /* jl 0x016A */
// L_fn_1CE0B_00014F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x4B); /* cmp byte es:[bx+0x8], 0x4B */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_000176;  /* jne 0x0176 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
//     if (cc_le(cpu)) goto L_fn_1CE0B_000176;  /* jle 0x0176 */
// L_fn_1CE0B_00016A:;
//     mem_write16(cpu, cpu->ds, 0x597E, (uint16_t)(0x0)); /* mov word ds:[0x597E], 0x0 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1CE0B_000176:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8D7)); /* mov ax, word ds:[0xB8D7] */
//     cpu->bx = (uint16_t)(0x80);              /* mov bx, 0x80 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x017D; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x91], al */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xFFFF); /* cmp word es:[bx+0x6], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_0001A0;  /* jne 0x01A0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91))); /* mov al, byte es:[bx+0x91] */
//     cpu->al = (uint8_t)(flags_sub8(cpu, 0, cpu->al)); /* neg al */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x91], al */
// L_fn_1CE0B_0001A0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x594D), 0x0); /* cmp word ds:[0x594D], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_0001DF;  /* jne 0x01DF */
//     mem_write16(cpu, cpu->ds, 0xB8D7, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xB8D7), 0x8))); /* sub word ds:[0xB8D7], 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB8D7), 0x80); /* cmp word ds:[0xB8D7], 0x80 */
//     if (cc_ge(cpu)) goto L_fn_1CE0B_0001BF;  /* jge 0x01BF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x2)); /* mov byte es:[bx+0xAC], 0x2 */
//     goto L_fn_1CE0B_0001E3;                  /* jmp 0x01E3 */
// L_fn_1CE0B_0001BF:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xB8D7), 0x100); /* cmp word ds:[0xB8D7], 0x100 */
//     if (cc_ge(cpu)) goto L_fn_1CE0B_0001D2;  /* jge 0x01D2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
//     goto L_fn_1CE0B_0001E3;                  /* jmp 0x01E3 */
// L_fn_1CE0B_0001D2:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x1)); /* mov byte es:[bx+0xAC], 0x1 */
//     goto L_fn_1CE0B_0001E3;                  /* jmp 0x01E3 */
//     goto L_fn_1CE0B_0001E3;                  /* jmp 0x01E3 */
// L_fn_1CE0B_0001DF:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xB8D7, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xB8D7), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xB8D7] */
// L_fn_1CE0B_0001E3:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x594D)); /* mov ax, word ds:[0x594D] */
//     cpu->dx = (uint16_t)(0xF);               /* mov dx, 0xF */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x38)); /* lea dx, word ss:[bp+-0x38] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x594D), 0x0); /* cmp word ds:[0x594D], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1CE0B_000217;   /* je 0x0217 */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ds, 0xB8D7) & 0x1); /* test word ds:[0xB8D7], 0x1 */
//     if (cc_e(cpu)) goto L_fn_1CE0B_00021F;   /* je 0x021F */
// L_fn_1CE0B_000217:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte es:[bx+0xAC] */
// L_fn_1CE0B_00021F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0xFF); /* cmp word ss:[bp+-0xA], 0xFF */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_00027F;  /* jne 0x027F */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xB8D7, (uint16_t)(0x226)); /* mov word ds:[0xB8D7], 0x226 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x594D), 0x1); /* cmp word ds:[0x594D], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_000244;  /* jne 0x0244 */
//     mem_write16(cpu, cpu->ds, 0x594D, (uint16_t)(0x0)); /* mov word ds:[0x594D], 0x0 */
//     goto L_fn_1CE0B_00025A;                  /* jmp 0x025A */
// L_fn_1CE0B_000244:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x024D; recomp_div0("idiv16"); } } /* idiv bx */
//     flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1CE0B_00025A;  /* jne 0x025A */
//     mem_write16(cpu, cpu->ds, 0x594D, (uint16_t)(0x1)); /* mov word ds:[0x594D], 0x1 */
// L_fn_1CE0B_00025A:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x594D)); /* mov ax, word ds:[0x594D] */
//     cpu->dx = (uint16_t)(0xF);               /* mov dx, 0xF */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x38)); /* lea dx, word ss:[bp+-0x38] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
// L_fn_1CE0B_00027F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov al, byte ss:[bp+-0xA] */
//     cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88)))); /* sub al, byte es:[bx+0x88] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x9A], al */
// L_fn_1CE0B_00028F:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1CE0B_0002A0;   /* ja 0x02A0 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1CE0B_0002A0:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
//     if (cc_e(cpu)) goto L_fn_1CE0B_000313;   /* je 0x0313 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov ax, word ds:[0x6FAE] */
//     mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1CE0B_000313:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1CE0B_00031F;   /* ja 0x031F */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1CE0B_00031F:;
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x35);              /* mov ax, 0x35 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xBB);              /* mov ax, 0xBB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E47D(cpu);                           /* call 0x1672 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1CE0B_00034B;   /* ja 0x034B */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1CE0B_00034B:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E47D(cpu);                           /* call 0x1672 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void animate_mall_object(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1CE0B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x38)); /* sub sp, 0x38 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1B5D);
    cpu->si = (uint16_t)(FRAME_TABLE);            /* mov si, 0x5951 */
    cpu->di = (uint16_t)((uint16_t)(cpu->bp - LOCAL_TABLE)); /* lea di, word ss:[bp+-0x38] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->cx = (uint16_t)(0x16);              /* mov cx, 0x16 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MALL_CHOICE)); /* mov bx, word ds:[0xB8E7] */
    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - MALL_ACTIVE_NEG)), 0x0); /* cmp word ds:[bx+-0x5748], 0x0 */
    if (cc_ne(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MALL_CHOICE)); /* mov ax, word ds:[0xB8E7] */
        cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, OBJECT_TABLE_HI)); /* mov dx, word ds:[0x91D3] */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, OBJECT_TABLE_LO)); /* mov bx, word ds:[0x91D1] */
        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
        set_bp16(cpu, LOCAL_OBJ_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
        set_bp16(cpu, LOCAL_OBJ_OFF, (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STEP_RUNNING), 0x0); /* cmp word ds:[0x597E], 0x0 */
        if (cc_e(cpu)) {
            /* Start the next step of the sequence. */
            mem_write16(cpu, cpu->ds, STEP_RUNNING, (uint16_t)(0x1)); /* mov word ds:[0x597E], 0x1 */
            mem_write16(cpu, cpu->ds, STEP_INDEX, inc16(cpu, mem_read16(cpu, cpu->ds, STEP_INDEX))); /* inc word ds:[0x594F] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STEP_INDEX), 0x4); /* cmp word ds:[0x594F], 0x4 */
            if (cc_e(cpu)) {
                /* Sequence finished: new random timer, deactivate. */
                far_call(cpu, SEG_1B5D, fn_01B4D);       /* call 0000:1B4D */
                cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x006D; recomp_div0("idiv16"); } } /* idiv bx */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MALL_CHOICE)); /* mov bx, word ds:[0xB8E7] */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - MALL_TIMERS_NEG), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x4717], dx */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MALL_CHOICE)); /* mov bx, word ds:[0xB8E7] */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - MALL_ACTIVE_NEG), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5748], 0x0 */
                mem_write16(cpu, cpu->ds, STEP_RUNNING, (uint16_t)(0x0)); /* mov word ds:[0x597E], 0x0 */
                mem_write16(cpu, cpu->ds, STEP_INDEX, (uint16_t)(0xFFFF)); /* mov word ds:[0x594F], 0xFFFF */
                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
                return;
            }
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STEP_INDEX)); /* mov ax, word ds:[0x594F] */
            cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, STEP_RECORDS)); /* add ax, 0x5921 */
            set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
            set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xCF], al */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x93), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x93], al */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, MALL_CHOICE)); /* mov bx, word ds:[0xB8E7] */
            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - MALL_ACTIVE_NEG), (uint16_t)(0x1)); /* mov word ds:[bx+-0x5748], 0x1 */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x89], ax */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov al, byte es:[bx+0x6] */
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x91], al */
            push16(cpu, cpu->es);                    /* push es */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+-0x8] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
            cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA1)))); /* sub ax, word es:[bx+0xA1] */
            cpu->es = (uint16_t)(bp16(cpu, LOCAL_OBJ_SEG)); /* mov es, word ss:[bp+-0x2] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8B], ax */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9))); /* mov ax, word es:[bx+0x9] */
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA3], ax */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, STEP_INDEX)); /* mov al, byte ds:[0x594F] */
            { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
            cpu->al = inc8(cpu, cpu->al); /* inc al */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xCD], al */
            mem_write16(cpu, cpu->ds, ANIM_COUNTER, (uint16_t)(0x226)); /* mov word ds:[0xB8D7], 0x226 */
            mem_write16(cpu, cpu->ds, ANIM_MODE, (uint16_t)(0x0)); /* mov word ds:[0x594D], 0x0 */
            cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
            cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
            far_return(cpu);                         /* retf */
            return;
        }
        /* Step in progress: check whether the move is done. */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STEP_INDEX)); /* mov ax, word ds:[0x594F] */
        cpu->dx = (uint16_t)(0xB);               /* mov dx, 0xB */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, STEP_RECORDS)); /* add ax, 0x5921 */
        set_bp16(cpu, LOCAL_REC_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
        set_bp16(cpu, LOCAL_REC_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
        { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x4A); /* cmp byte es:[bx+0x8], 0x4A */
        if (cc_e(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
            if (cc_l(cpu)) {
                mem_write16(cpu, cpu->ds, STEP_RUNNING, (uint16_t)(0x0)); /* mov word ds:[0x597E], 0x0 */
                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
                return;
            }
        }
        { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x4B); /* cmp byte es:[bx+0x8], 0x4B */
        if (cc_e(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
            { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp ax, word es:[bx+0x4] */
            if (!cc_le(cpu)) {
                mem_write16(cpu, cpu->ds, STEP_RUNNING, (uint16_t)(0x0)); /* mov word ds:[0x597E], 0x0 */
                cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
                cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
                return;
            }
        }
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ANIM_COUNTER)); /* mov ax, word ds:[0xB8D7] */
        cpu->bx = (uint16_t)(0x80);              /* mov bx, 0x80 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x017D; recomp_div0("idiv16"); } } /* idiv bx */
        { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x91], al */
        { uint16_t _o = bp16(cpu, LOCAL_REC_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_REC_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xFFFF); /* cmp word es:[bx+0x6], 0xFFFF */
        if (cc_e(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91))); /* mov al, byte es:[bx+0x91] */
            cpu->al = (uint8_t)(flags_sub8(cpu, 0, cpu->al)); /* neg al */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x91), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x91], al */
        }
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_MODE), 0x0); /* cmp word ds:[0x594D], 0x0 */
        if (cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, ANIM_COUNTER, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, ANIM_COUNTER), 0x8))); /* sub word ds:[0xB8D7], 0x8 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_COUNTER), 0x80); /* cmp word ds:[0xB8D7], 0x80 */
            if (!cc_ge(cpu)) {
                { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x2)); /* mov byte es:[bx+0xAC], 0x2 */
            } else {
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_COUNTER), 0x100); /* cmp word ds:[0xB8D7], 0x100 */
                if (!cc_ge(cpu)) {
                    { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
                } else {
                    { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x1)); /* mov byte es:[bx+0xAC], 0x1 */
                }
            }
        } else {
            mem_write16(cpu, cpu->ds, ANIM_COUNTER, dec16(cpu, mem_read16(cpu, cpu->ds, ANIM_COUNTER))); /* dec word ds:[0xB8D7] */
        }
        { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ANIM_MODE)); /* mov ax, word ds:[0x594D] */
        cpu->dx = (uint16_t)(0xF);               /* mov dx, 0xF */
        imul16(cpu, cpu->dx); /* imul dx */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
        cpu->dx = (uint16_t)((uint16_t)(cpu->bp - LOCAL_TABLE)); /* lea dx, word ss:[bp+-0x38] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        set_bp16(cpu, LOCAL_FRAME, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_MODE), 0x0); /* cmp word ds:[0x594D], 0x0 */
        if (cc_e(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), inc8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)))); /* inc byte es:[bx+0xAC] */
        } else {
            flags_logic16(cpu, mem_read16(cpu, cpu->ds, ANIM_COUNTER) & 0x1); /* test word ds:[0xB8D7], 0x1 */
            if (!cc_e(cpu)) {
                { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), inc8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)))); /* inc byte es:[bx+0xAC] */
            }
        }
        flags_cmp16(cpu, bp16(cpu, LOCAL_FRAME), 0xFF); /* cmp word ss:[bp+-0xA], 0xFF */
        if (cc_e(cpu)) {
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(0x0)); /* mov byte es:[bx+0xAC], 0x0 */
            mem_write16(cpu, cpu->ds, ANIM_COUNTER, (uint16_t)(0x226)); /* mov word ds:[0xB8D7], 0x226 */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, ANIM_MODE), 0x1); /* cmp word ds:[0x594D], 0x1 */
            if (cc_e(cpu)) {
                mem_write16(cpu, cpu->ds, ANIM_MODE, (uint16_t)(0x0)); /* mov word ds:[0x594D], 0x0 */
            } else {
                far_call(cpu, SEG_1B5D, fn_01B4D);       /* call 0000:1B4D */
                cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x024D; recomp_div0("idiv16"); } } /* idiv bx */
                flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
                if (cc_e(cpu)) {
                    mem_write16(cpu, cpu->ds, ANIM_MODE, (uint16_t)(0x1)); /* mov word ds:[0x594D], 0x1 */
                }
            }
            { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
            cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, ANIM_MODE)); /* mov ax, word ds:[0x594D] */
            cpu->dx = (uint16_t)(0xF);               /* mov dx, 0xF */
            imul16(cpu, cpu->dx); /* imul dx */
            cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
            cpu->dx = (uint16_t)((uint16_t)(cpu->bp - LOCAL_TABLE)); /* lea dx, word ss:[bp+-0x38] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
            cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
            cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
            set_bp16(cpu, LOCAL_FRAME, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
        }
        { uint16_t _o = bp16(cpu, LOCAL_OBJ_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_OBJ_SEG)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        cpu->al = (uint8_t)(bp8(cpu, LOCAL_FRAME)); /* mov al, byte ss:[bp+-0xA] */
        cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88)))); /* sub al, byte es:[bx+0x88] */
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x9A], al */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;
    /* Unreachable tail after the retf (further entry points and data), kept verbatim. */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1CE0B_0002A0;   /* ja 0x02A0 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1CE0B_0002A0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
    if (cc_e(cpu)) goto L_fn_1CE0B_000313;   /* je 0x0313 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov ax, word ds:[0x6FAE] */
    mem_write16(cpu, cpu->ds, 0xBA96, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA96], ax */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9F6);            /* mov ax, 0xB9F6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB9E4);            /* mov ax, 0xB9E4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1CE0B_000313:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1CE0B_00031F;   /* ja 0x031F */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1CE0B_00031F:;
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x35);              /* mov ax, 0x35 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBB);              /* mov ax, 0xBB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1E47D(cpu);                           /* call 0x1672 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1CE0B_00034B;   /* ja 0x034B */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1CE0B_00034B:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1E47D(cpu);                           /* call 0x1672 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_1CE0B(CPU *cpu) { animate_mall_object(cpu); }



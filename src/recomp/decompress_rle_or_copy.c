/*
 * decompress_rle_or_copy (inferred) - linear 0x0912E (0907:00BE).
 *
 * Far call. Saves BP, ES, SI, DI, DS.
 * Arguments:
 *   ss:[bp+0x6]   src far pointer (off, seg)
 *   ss:[bp+0xA]   dst far pointer (off, seg)
 *   ss:[bp+0xE]   byte count low word (raw copy count, or RLE input length lo)
 *   ss:[bp+0x10]  byte count high word (RLE input length hi)
 *   ss:[bp+0x12]  mode: <= 0x40 (signed) for raw copy, > 0x40 for PackBits RLE
 *
 * Normalizes both far pointers so SI, DI < 16 and clears DF. If mode <= 0x40,
 * copies size_lo bytes from src to dst. Otherwise decompresses PackBits RLE
 * while the signed 32-bit remaining input count bx:dx is > 0:
 *   - control byte al with bit 7 set: repeat next byte ((-al) + 1) times
 *   - control byte al with bit 7 clear: copy (al + 1) literal bytes
 *
 * The bytes after retf in the lifted copy are unreachable padding/data and
 * are kept only in the commented lift above.
 */
#include "clean_ops.h"

// void fn_0912E(CPU *cpu)
// {
//     cpu->cs = SEG_0907;
//     RECOMP_ENTER("fn_0912E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
//     cpu->flags &= ~FLAG_DF;                  /* cld */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)), 0x40); /* cmp word ss:[bp+0x12], 0x40 */
//     if (cc_le(cpu)) goto L_fn_0912E_00004A;  /* jle 0x004A */
//     goto L_fn_0912E_000058;                  /* jmp 0x0058 */
//     /* nop */                                /* nop */
// L_fn_0912E_00004A:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     goto L_fn_0912E_0000A5;                  /* jmp 0x00A5 */
//     /* nop */                                /* nop */
// L_fn_0912E_000058:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov dx, word ss:[bp+0xE] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov bx, word ss:[bp+0x10] */
//     { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
// L_fn_0912E_000060:;
//     flags_cmp16(cpu, cpu->bx, 0x8000);       /* cmp bx, 0x8000 */
//     if (cc_ae(cpu)) goto L_fn_0912E_0000A5;  /* jae 0x00A5 */
//     { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
//     if (cc_ne(cpu)) goto L_fn_0912E_00006E;  /* jne 0x006E */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_e(cpu)) goto L_fn_0912E_0000A5;   /* je 0x00A5 */
// L_fn_0912E_00006E:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 0x1)); /* sub dx, 0x1 */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, 0x0, 16)); /* sbb bx, 0x0 */
//     flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
//     if (cc_e(cpu)) goto L_fn_0912E_000092;   /* je 0x0092 */
//     cpu->al = (uint8_t)(flags_sub8(cpu, 0, cpu->al)); /* neg al */
//     { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
//     cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 0x1)); /* sub dx, 0x1 */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, 0x0, 16)); /* sbb bx, 0x0 */
//     cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
//     RECOMP_TICK(cpu);
//     goto L_fn_0912E_000060;                  /* jmp 0x0060 */
// L_fn_0912E_000092:;
//     { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
//     cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->cx)); /* sub dx, cx */
//     cpu->bx = (uint16_t)(flags_sbb(cpu, cpu->bx, 0x0, 16)); /* sbb bx, 0x0 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     RECOMP_TICK(cpu);
//     goto L_fn_0912E_000060;                  /* jmp 0x0060 */
// L_fn_0912E_0000A5:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1)), cpu->al))); /* add byte ds:[bx+si+0x1], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5BE6), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5BE6)), cpu->ah))); /* add byte ds:[bx+si+-0x5BE6], ah */
//     { uint8_t _r = cpu->al ^ 0xA8; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, 0xA8 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ah))); /* add byte ds:[bx+si], ah */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     fn_0920E(cpu); return;                   /* fallthrough 0x00920E */
// }

/* Arguments (far frame) */
#define ARG_SRC             0x6
#define ARG_DST             0xA
#define ARG_SIZE_LO         0xE
#define ARG_SIZE_HI         0x10
#define ARG_MODE            0x12

#define DGROUP_SEG          0x3020
#define MODE_RAW_MAX        0x40

static inline uint16_t rcl16_1(CPU *cpu, uint16_t v)
{
    uint64_t val = (uint64_t)v | (cf(cpu) ? 0x10000ull : 0ull);
    uint64_t r = ((val << 1) | (val >> 16)) & 0x1FFFFull;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (((r >> 16) & 1) ? FLAG_CF : 0) |
        ((((r >> 15) ^ (r >> 16)) & 1) ? FLAG_OF : 0));
    return (uint16_t)r;
}

static inline uint8_t lodsb_step(CPU *cpu)
{
    uint8_t v = mem_read8(cpu, cpu->ds, cpu->si);
    cpu->si += df(cpu) ? -1 : 1;
    return v;
}

static inline void stosb_step(CPU *cpu)
{
    mem_write8(cpu, cpu->es, cpu->di, cpu->al);
    cpu->di += df(cpu) ? -1 : 1;
}

static inline void stosw_step(CPU *cpu)
{
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
    cpu->di += df(cpu) ? -2 : 2;
}

static inline void copy_cx_bytes(CPU *cpu)
{
    cpu->cx = shr16(cpu, cpu->cx, 1);
    while (cpu->cx != 0) {
        cpu->cx--;
        movsw(cpu);
    }
    cpu->cx = rcl16_1(cpu, cpu->cx);
    while (cpu->cx != 0) {
        cpu->cx--;
        movsb(cpu);
    }
}

static inline void fill_cx_bytes(CPU *cpu)
{
    cpu->cx = shr16(cpu, cpu->cx, 1);
    while (cpu->cx != 0) {
        cpu->cx--;
        stosw_step(cpu);
    }
    cpu->cx = rcl16_1(cpu, cpu->cx);
    while (cpu->cx != 0) {
        cpu->cx--;
        stosb_step(cpu);
    }
}

static inline void normalize_far_ptr(CPU *cpu, uint16_t *seg, uint16_t *off)
{
    cpu->ax = *off;
    cpu->ax = and16(cpu, cpu->ax, 0xFFF0);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->bx = *seg;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    *seg = cpu->ax;
    *off = and16(cpu, *off, 0xF);
}

/* Linear 0x0912E. */
void decompress_rle_or_copy(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_0912E");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    cpu->ax = DGROUP_SEG;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    /* Load and normalize src (ds:si) and dst (es:di). */
    cpu->si = bp16(cpu, ARG_SRC);
    cpu->ds = bp16(cpu, ARG_SRC + 2);
    cpu->di = bp16(cpu, ARG_DST);
    cpu->es = bp16(cpu, ARG_DST + 2);
    normalize_far_ptr(cpu, &cpu->ds, &cpu->si);
    normalize_far_ptr(cpu, &cpu->es, &cpu->di);
    cpu->flags &= ~FLAG_DF; /* cld */

    flags_cmp16(cpu, bp16(cpu, ARG_MODE), MODE_RAW_MAX);
    if (cc_le(cpu)) {
        /* Raw copy of size_lo bytes. */
        cpu->cx = bp16(cpu, ARG_SIZE_LO);
        copy_cx_bytes(cpu);
    } else {
        /* PackBits RLE decode over 32-bit input byte count bx:dx. */
        cpu->dx = bp16(cpu, ARG_SIZE_LO);
        cpu->bx = bp16(cpu, ARG_SIZE_HI);
        cpu->ch = logic8(cpu, 0); /* xor ch, ch */

        for (;;) {
            flags_cmp16(cpu, cpu->bx, 0x8000);
            if (cc_ae(cpu))
                break;
            cpu->bx = or16(cpu, cpu->bx, cpu->bx);
            if (cc_e(cpu)) {
                cpu->dx = or16(cpu, cpu->dx, cpu->dx);
                if (cc_e(cpu))
                    break;
            }

            cpu->al = lodsb_step(cpu);
            cpu->dx = flags_sub16(cpu, cpu->dx, 1);
            cpu->bx = flags_sbb(cpu, cpu->bx, 0, 16);
            flags_logic8(cpu, cpu->al & 0x80);
            if (!cc_e(cpu)) {
                /* Repeat run: count = (-al) + 1, value = next byte. */
                cpu->al = flags_sub8(cpu, 0, cpu->al);
                cpu->al = inc8(cpu, cpu->al);
                cpu->cl = cpu->al;
                cpu->al = lodsb_step(cpu);
                cpu->dx = flags_sub16(cpu, cpu->dx, 1);
                cpu->bx = flags_sbb(cpu, cpu->bx, 0, 16);
                cpu->ah = cpu->al;
                fill_cx_bytes(cpu);
            } else {
                /* Literal run: count = al + 1 bytes copied verbatim. */
                cpu->al = inc8(cpu, cpu->al);
                cpu->cl = cpu->al;
                cpu->dx = flags_sub16(cpu, cpu->dx, cpu->cx);
                cpu->bx = flags_sbb(cpu, cpu->bx, 0, 16);
                copy_cx_bytes(cpu);
            }
            RECOMP_TICK(cpu);
        }
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0912E: address shim for existing call sites. */
void fn_0912E(CPU *cpu) { decompress_rle_or_copy(cpu); }

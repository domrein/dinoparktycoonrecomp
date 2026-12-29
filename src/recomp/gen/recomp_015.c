#include "recomp_all.h"

/* probe_ems_driver, linear 0x2FB3E, is cleaned in probe_ems_driver.c. */

/* init_swap_file_loader, linear 0x2FB80, is cleaned in init_swap_file_loader.c. */

/* close_swap_file, linear 0x2FB90, is cleaned in close_swap_file.c. */

/* store_block_in_swap_file, linear 0x2FB9B, is cleaned in store_block_in_swap_file.c. */

/* load_block_from_swap_file, linear 0x2FC0D, is cleaned in load_block_from_swap_file.c. */

/* seek_swap_block, linear 0x2FC6C, is cleaned in seek_swap_block.c. */

/* open_swap_file, linear 0x2FC9C, is cleaned in open_swap_file.c. */

/* misaligned_init_xms_loader, linear 0x2FCAB, is cleaned in misaligned_init_xms_loader.c. */

/* free_xms_block, linear 0x2FCF9, is cleaned in free_xms_block.c. */

/* store_block_in_xms, linear 0x2FD04, is cleaned in store_block_in_xms.c. */

/* load_block_from_xms, linear 0x2FDAF, is cleaned in load_block_from_xms.c. */

/* probe_xms_driver, linear 0x2FE4B, is cleaned in probe_xms_driver.c. */

/* misaligned_init_extmem_loader, linear 0x2FE69, is cleaned in misaligned_init_extmem_loader.c. */

void fn_2FF5F(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FF5F");
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    flags_cmp8(cpu, cpu->ah, 0x88);          /* cmp ah, 0x88 */
    if (cc_e(cpu)) goto L_fn_2FF5F_000012;   /* je 0x0012 */
    cpu->flags = pop16(cpu);                 /* popf */
    { uint16_t _o=0x1151; uint16_t _s=SEG_2EE1; recomp_dispatch(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); return; } /* jmp far word cs:[0x1151] */
L_fn_2FF5F_000012:;
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_2EE1, 0x114F)); /* mov ax, word cs:[0x114F] */
    /* iret - return from interrupt */       /* iret */
    return;
}

void fn_2FF76(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FF76");
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E4)); /* mov ax, word ds:[0x74E4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x74E2), 0x0); /* cmp word ds:[0x74E2], 0x0 */
    if (cc_e(cpu)) goto L_fn_2FF76_000063;   /* je 0x0063 */
    mem_write16(cpu, cpu->ds, 0x74E0, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x74E0), cpu->ax))); /* sub word ds:[0x74E0], ax */
    cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E2)); /* mov cx, word ds:[0x74E2] */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->di = (uint16_t)(0x2C);              /* mov di, 0x2C */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->di), cpu->ax))); /* sub word es:[di], ax */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2)), cpu->dl, 8))); /* sbb byte es:[di+0x2], dl */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x10), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x10], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x18), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x18], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1A), (uint16_t)(0x0)); /* mov word ds:[si+0x1A], 0x0 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1C), (uint8_t)(0x10)); /* mov byte ds:[si+0x1C], 0x10 */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x14), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x14], bl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x74C2)); /* add ax, 0x74C2 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x12), (uint16_t)(cpu->ax)); /* mov word ds:[si+0x12], ax */
    cpu->cx = (uint16_t)(0x10);              /* mov cx, 0x10 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
L_fn_2FF76_000063:;
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, SEG_2EE1, 0x1151); uint16_t _s = mem_read16(cpu, SEG_2EE1, (uint16_t)(0x1151 + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word cs:[0x1151] */
    cpu->ax = (uint16_t)(0x2515);            /* mov ax, 0x2515 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
}

void fn_2FFE7(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FFE7");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(cpu->dx)); /* mov word ds:[0x751D], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74F8, (uint16_t)(cpu->ax)); /* mov word ds:[0x74F8], ax */
    mem_write8(cpu, cpu->ds, 0x74FA, (uint8_t)(cpu->cl)); /* mov byte ds:[0x74FA], cl */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2FFE7_00002B:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9C0(cpu);                           /* call 0xF9D9 */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2FFE7_00003E;   /* je 0x003E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
    goto L_fn_2FFE7_000040;                  /* jmp 0x0040 */
    /* nop */                                /* nop */
L_fn_2FFE7_00003E:;
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
L_fn_2FFE7_000040:;
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->si = (uint16_t)(0x7500);            /* lea si, word ds:[0x7500] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_30100(cpu);                           /* call 0x0119 */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x751D)); /* cmp cx, word ds:[0x751D] */
    if (cc_b(cpu)) goto L_fn_2FFE7_000055;   /* jb 0x0055 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x751D)); /* mov cx, word ds:[0x751D] */
L_fn_2FFE7_000055:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74F6, (uint16_t)(cpu->cx)); /* mov word ds:[0x74F6], cx */
    mem_write16(cpu, cpu->ds, 0x74FE, (uint16_t)(cpu->cx)); /* mov word ds:[0x74FE], cx */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0x74F8, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74F8), cpu->cx))); /* add word ds:[0x74F8], cx */
    mem_write8(cpu, cpu->ds, 0x74FA, (uint8_t)(flags_adc(cpu, mem_read8(cpu, cpu->ds, 0x74FA), 0x0, 8))); /* adc byte ds:[0x74FA], 0x0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x751D), cpu->cx))); /* sub word ds:[0x751D], cx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FFE7_00002B;  /* jne 0x002B */
    cpu->sp += 2; return;                    /* ret */
}

void fn_3007A(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_3007A");
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(cpu->dx)); /* mov word ds:[0x751D], dx */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7500, (uint16_t)(cpu->ax)); /* mov word ds:[0x7500], ax */
    mem_write8(cpu, cpu->ds, 0x7502, (uint8_t)(cpu->cl)); /* mov byte ds:[0x7502], cl */
L_fn_3007A_000026:;
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->si = (uint16_t)(0x74F8);            /* lea si, word ds:[0x74F8] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_30100(cpu);                           /* call 0x0086 */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x751D)); /* cmp cx, word ds:[0x751D] */
    if (cc_b(cpu)) goto L_fn_3007A_00003B;   /* jb 0x003B */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x751D)); /* mov cx, word ds:[0x751D] */
L_fn_3007A_00003B:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74F6, (uint16_t)(cpu->cx)); /* mov word ds:[0x74F6], cx */
    mem_write16(cpu, cpu->ds, 0x74FE, (uint16_t)(cpu->cx)); /* mov word ds:[0x74FE], cx */
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    mem_write16(cpu, cpu->ds, 0x7500, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x7500), cpu->cx))); /* add word ds:[0x7500], cx */
    mem_write8(cpu, cpu->ds, 0x7502, (uint8_t)(flags_adc(cpu, mem_read8(cpu, cpu->ds, 0x7502), 0x0, 8))); /* adc byte ds:[0x7502], 0x0 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, 0x751D, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x751D), cpu->cx))); /* sub word ds:[0x751D], cx */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFF)); /* mov word es:[di], 0xFFFF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->flags = pop16(cpu);                 /* popf */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_3007A_000026;  /* jne 0x0026 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
}

/* store_extmem_block_addr, linear 0x30100, is cleaned in store_extmem_block_addr.c. */

void fn_30132(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_30132");
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    flags_cmp8(cpu, cpu->ah, 0x88);          /* cmp ah, 0x88 */
    if (cc_e(cpu)) goto L_fn_30132_000011;   /* je 0x0011 */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_ne(cpu)) goto L_fn_30132_000014;  /* jne 0x0014 */
L_fn_30132_000011:;
    goto L_fn_30132_0000BE;                  /* jmp 0x00BE */
L_fn_30132_000014:;
    cpu->ax = (uint16_t)(0x3519);            /* mov ax, 0x3519 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    mem_write16(cpu, cpu->ds, 0x74E2, (uint16_t)(cpu->ax)); /* mov word ds:[0x74E2], ax */
    cpu->di = (uint16_t)(0x12);              /* mov di, 0x12 */
    cpu->si = (uint16_t)(0x7518);            /* mov si, 0x7518 */
    cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    if (cc_e(cpu)) goto L_fn_30132_000034;   /* je 0x0034 */
    mem_write16(cpu, cpu->ds, 0x74E2, (uint16_t)(0x0)); /* mov word ds:[0x74E2], 0x0 */
    goto L_fn_30132_0000B9;                  /* jmp 0x00B9 */
L_fn_30132_000034:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x10), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x10], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x18), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x18], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x12), (uint16_t)(0x0)); /* mov word ds:[si+0x12], 0x0 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x14), (uint8_t)(0x10)); /* mov byte ds:[si+0x14], 0x10 */
    { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1C), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x1C], bl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x74C2)); /* add ax, 0x74C2 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1A), (uint16_t)(cpu->ax)); /* mov word ds:[si+0x1A], ax */
    cpu->cx = (uint16_t)(0x10);              /* mov cx, 0x10 */
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    if (cc_b(cpu)) goto L_fn_30132_0000BE;   /* jb 0x00BE */
    cpu->di = (uint16_t)(0x74C5);            /* mov di, 0x74C5 */
    cpu->si = (uint16_t)(0x7518);            /* mov si, 0x7518 */
    cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
    while (cpu->cx != 0) { cpu->cx--;        /* repz cmpsb */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), mem_read8(cpu, cpu->es, cpu->di)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* cmpsb */
        if (!zf(cpu)) break;
    }
    if (cc_ne(cpu)) goto L_fn_30132_0000BE;  /* jne 0x00BE */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E0)); /* mov ax, word ds:[0x74E0] */
    cpu->cx = (uint16_t)(0x400);             /* mov cx, 0x400 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E2)); /* mov cx, word ds:[0x74E2] */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->di = (uint16_t)(0x2C);              /* mov di, 0x2C */
    flags_cmp8(cpu, cpu->dl, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* cmp dl, byte es:[di+0x2] */
    if (cc_ne(cpu)) goto L_fn_30132_00009C;  /* jne 0x009C */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->di)); /* cmp ax, word es:[di] */
    if (cc_e(cpu)) goto L_fn_30132_0000B9;   /* je 0x00B9 */
L_fn_30132_00009C:;
    if (cc_l(cpu)) goto L_fn_30132_0000A8;   /* jl 0x00A8 */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint8_t)(cpu->dl)); /* mov byte es:[di+0x2], dl */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->ax)); /* mov word es:[di], ax */
    goto L_fn_30132_0000B9;                  /* jmp 0x00B9 */
    /* nop */                                /* nop */
L_fn_30132_0000A8:;
    { uint8_t _r = cpu->dh ^ cpu->dh; flags_logic8(cpu, _r); cpu->dh = (uint8_t)(_r); } /* xor dh, dh */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dl, byte es:[di+0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov ax, word es:[di] */
    cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->cx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_2EE1; cpu->ip = 0x00B4; recomp_div0("div16"); } } /* div cx */
    mem_write16(cpu, cpu->ds, 0x74E0, (uint16_t)(cpu->ax)); /* mov word ds:[0x74E0], ax */
L_fn_30132_0000B9:;
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->sp += 2; return;                    /* ret */
L_fn_30132_0000BE:;
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->sp += 2; return;                    /* ret */
}

void fn_301F5(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_301F5");
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F)), cpu->al))); /* add byte ss:[bp+si+0x6F], al */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0x3027, 0x4); return; } /* tail-jcc 0x030274 */ /* jb 0x007F */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
    { uint8_t _r = mem_read8(cpu, cpu->fs, (uint16_t)(cpu->bp + cpu->di + 0x2B)) & cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->fs, (uint16_t)(cpu->bp + cpu->di + 0x2B), (uint8_t)(_r)); } /* and byte fs:[bp+di+0x2B], al */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)))); /* sub sp, word ds:[bx+si] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x4320)); /* sub ax, 0x4320 */
    port_out16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; /* outsw */
    if (cc_o(cpu)) { recomp_dispatch(cpu, 0x3028, 0xF); return; } /* tail-jcc 0x03028F */ /* jo 0x009A */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0x3028, 0x1); return; } /* tail-jcc 0x030281 */ /* jb 0x008C */
    push16(cpu, 0x2074);                     /* push 0x2074 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)) ^ cpu->di; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(_r)); } /* xor word ds:[bx+di], di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->si); /* cmp word ds:[bx+di], si */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F)) & cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x6F), (uint8_t)(_r)); } /* and byte ss:[bp+si+0x6F], al */
    if (cc_b(cpu)) { recomp_dispatch(cpu, 0x3029, 0x1); return; } /* tail-jcc 0x030291 */ /* jb 0x009C */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
    { uint8_t _r = mem_read8(cpu, cpu->fs, (uint16_t)(cpu->bx + cpu->di + 0x6E)) & cpu->cl; flags_logic8(cpu, _r); mem_write8(cpu, cpu->fs, (uint16_t)(cpu->bx + cpu->di + 0x6E), (uint8_t)(_r)); } /* and byte fs:[bx+di+0x6E], cl */
    if (cc_e(cpu)) { recomp_dispatch(cpu, 0x3029, 0x9); return; } /* tail-jcc 0x030299 */ /* je 0x00A4 */
    mem_write8(cpu, SEG_2EE1, (uint16_t)(cpu->si + 0x69), (uint8_t)(flags_add8(cpu, mem_read8(cpu, SEG_2EE1, (uint16_t)(cpu->si + 0x69)), cpu->al))); /* add byte cs:[si+0x69], al */
    if (cc_be(cpu)) { recomp_dispatch(cpu, 0x3029, 0xC); return; } /* tail-jcc 0x03029C */ /* jbe 0x00A7 */
    recomp_dispatch(cpu, 0x3023, 0x3); return; /* fallthrough 0x030233 */
}

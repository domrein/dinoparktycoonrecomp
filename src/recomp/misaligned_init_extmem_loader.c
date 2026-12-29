/*
 * misaligned_init_extmem_loader.c - cleaned body of fn_2FE69 (linear 0x2FE69).
 * See docs/examples/fn_2FE69.md. The name misaligned_init_extmem_loader is inferred from behavior.
 * fn_2FE69 is a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "runtime16.h"

/* Memory-manager loader constants shared by the batch 40 bodies (segment 2EE1). */
#define BLK_SIZE          0x2     /* block header: size in paragraphs */
#define DESC_LIMIT        0xA     /* descriptor: end offset of the slot table */
#define DESC_CAPACITY     0xC     /* descriptor: capacity / free-slot count */
#define DESC_TABLE_SEG    0xE     /* descriptor: segment of the slot table */

#define DOS_OPEN_READ     0x3D00  /* INT 21h AX=3D00h: open read-only */
#define DOS_OPEN_RW       0x3D02  /* INT 21h AX=3D02h: open read/write */
#define DOS_CLOSE         0x3E    /* INT 21h AH=3Eh: close handle */
#define DOS_READ          0x3F    /* INT 21h AH=3Fh: read */
#define DOS_WRITE         0x40    /* INT 21h AH=40h: write */
#define DOS_IOCTL_GET_INFO 0x4400 /* INT 21h AX=4400h: get device information */
#define DOS_IOCTL_OUT_STATUS 0x4407 /* INT 21h AX=4407h: output status */

#define EMS_DEVICE_NAME   0x745C  /* "EMMXXXX0" */
#define EMS_PAGE_FRAME    0x7469  /* EMS page frame segment */
#define EMS_GET_PAGE_FRAME 0x41   /* INT 67h AH=41h */

#define SWAP_FILE_NAME    0x747E  /* far pointer to the swap file name */
#define SWAP_FILE_HANDLE  0x7482  /* DOS handle of the swap file */
#define SWAP_REMAINING    0x7484  /* paragraphs left to move */

#define XMS_HANDLE        0x7498  /* XMS handle of the loader's block */
#define XMS_DRIVER        0x749C  /* far pointer to the XMS driver entry */
#define XMS_MOVE_LEN      0x74A0  /* XMS move parameter block: length (dword) */
#define XMS_MOVE_LEN_HI   0x74A2
#define XMS_MOVE_SRC_HANDLE 0x74A4
#define XMS_MOVE_SRC_OFF  0x74A6
#define XMS_MOVE_SRC_SEG  0x74A8
#define XMS_MOVE_DST_HANDLE 0x74AA
#define XMS_MOVE_DST_OFF  0x74AC
#define XMS_MOVE_DST_SEG  0x74AE
#define XMS_REMAINING     0x74B0  /* paragraphs left to move */
#define XMS_QUERY_FREE    0x08    /* XMS AH=08h */
#define XMS_ALLOCATE      0x09    /* XMS AH=09h */
#define XMS_FREE          0x0A    /* XMS AH=0Ah */
#define XMS_MOVE          0x0B    /* XMS AH=0Bh */
#define XMS_INSTALL_CHECK 0x4300  /* INT 2Fh AX=4300h */
#define XMS_GET_ENTRY     0x4310  /* INT 2Fh AX=4310h */

#define EXTMEM_NEXT_KB    0x74E0
#define EXTMEM_OWNER_SEG  0x74E2
#define EXTMEM_SIZE_KB    0x74E4
#define EXTMEM_GDT        0x74E6
#define EXTMEM_BASE_24    0x7516  /* extended-memory base, in 256-byte units */

// Old lifted code (src/recomp/gen/recomp_015.c), kept for review:
//
// void fn_2FE69(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FE69");
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57)), cpu->dl))); /* add byte ss:[bp+0x57], dl */
//     cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
//     int_handler(cpu, 0x15);                  /* int 0x15 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x74E2), 0x0); /* cmp word ds:[0x74E2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2FE69_000019;   /* je 0x0019 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x400)); /* add ax, 0x400 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x74E0))); /* sub ax, word ds:[0x74E0] */
// L_fn_2FE69_000019:;
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_ae(cpu)) goto L_fn_2FE69_000024;  /* jae 0x0024 */
//     goto L_fn_2FE69_0000DE;                  /* jmp 0x00DE */
// L_fn_2FE69_000024:;
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_b(cpu)) goto L_fn_2FE69_00002A;   /* jb 0x002A */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
// L_fn_2FE69_00002A:;
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xC], ax */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xA], ax */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     mem_write16(cpu, cpu->ds, 0x74E4, (uint16_t)(cpu->ax)); /* mov word ds:[0x74E4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x74E2), 0x0); /* cmp word ds:[0x74E2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2FE69_0000AA;   /* je 0x00AA */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E0)); /* mov cx, word ds:[0x74E0] */
//     mem_write16(cpu, cpu->ds, 0x7516, (uint16_t)(cpu->cx)); /* mov word ds:[0x7516], cx */
//     mem_write16(cpu, cpu->ds, 0x74E0, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74E0), cpu->ax))); /* add word ds:[0x74E0], ax */
//     cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74E2)); /* mov cx, word ds:[0x74E2] */
//     cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
//     cpu->di = (uint16_t)(0x2C);              /* mov di, 0x2C */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->di), cpu->ax))); /* add word es:[di], ax */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint8_t)(flags_adc(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2)), cpu->dl, 8))); /* adc byte es:[di+0x2], dl */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
//     cpu->si = (uint16_t)(0x74E6);            /* mov si, 0x74E6 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x10), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x10], cx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x18), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x18], cx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1A), (uint16_t)(0x0)); /* mov word ds:[si+0x1A], 0x0 */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1C), (uint8_t)(0x10)); /* mov byte ds:[si+0x1C], 0x10 */
//     { uint16_t _r = cpu->bx ^ cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* xor bx, bx */
//     cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x14), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x14], bl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x74C2)); /* add ax, 0x74C2 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x12), (uint16_t)(cpu->ax)); /* mov word ds:[si+0x12], ax */
//     cpu->cx = (uint16_t)(0x10);              /* mov cx, 0x10 */
//     cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
//     int_handler(cpu, 0x15);                  /* int 0x15 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     goto L_fn_2FE69_0000DF;                  /* jmp 0x00DF */
//     /* nop */                                /* nop */
// L_fn_2FE69_0000AA:;
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
//     int_handler(cpu, 0x15);                  /* int 0x15 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, SEG_2EE1, 0x114F, (uint16_t)(cpu->ax)); /* mov word cs:[0x114F], ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x400)); /* add ax, 0x400 */
//     mem_write16(cpu, cpu->ds, 0x7516, (uint16_t)(cpu->ax)); /* mov word ds:[0x7516], ax */
//     cpu->ax = (uint16_t)(0x3515);            /* mov ax, 0x3515 */
//     dos_int21(cpu);                          /* int 0x21 */
//     mem_write16(cpu, SEG_2EE1, 0x1151, (uint16_t)(cpu->bx)); /* mov word cs:[0x1151], bx */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     mem_write16(cpu, SEG_2EE1, 0x1153, (uint16_t)(cpu->ax)); /* mov word cs:[0x1153], ax */
//     cpu->dx = (uint16_t)(0x1155);            /* mov dx, 0x1155 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(SEG_2EE1);          /* mov ax, cs */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->ax = (uint16_t)(0x2515);            /* mov ax, 0x2515 */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     goto L_fn_2FE69_0000DF;                  /* jmp 0x00DF */
//     /* nop */                                /* nop */
// L_fn_2FE69_0000DE:;
//     cpu->flags |= FLAG_CF;                   /* stc */
// L_fn_2FE69_0000DF:;
//     push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7516)); /* mov ax, word ds:[0x7516] */
//     cpu->cx = (uint16_t)(0x400);             /* mov cx, 0x400 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul cx */
//     mem_write8(cpu, cpu->ds, 0x7516, (uint8_t)(cpu->ah)); /* mov byte ds:[0x7516], ah */
//     mem_write8(cpu, cpu->ds, 0x7517, (uint8_t)(cpu->dl)); /* mov byte ds:[0x7517], dl */
//     cpu->flags = pop16(cpu);                 /* popf */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp += 2; return;                    /* ret */
// }

void misaligned_init_extmem_loader(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FE69");
    /* Misaligned entry: the byte at 0x2FE69 is padding, and 00 56 57 decodes
     * as add ss:[bp+0x57], dl, swallowing the real entry's push si / push di
     * at 0x2FE6A. Kept as lifted. */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57)), cpu->dl))); /* add byte ss:[bp+0x57], dl */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
    int_handler(cpu, 0x15);                  /* int 0x15 */
    /* INT 15h AH=88h: extended memory size in KB. If extended memory is
     * already owned (ds:[0x74E2] != 0), only what is left above ds:[0x74E0]. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, EXTMEM_OWNER_SEG), 0x0); /* cmp word ds:[0x74E2], 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x0019 */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x400)); /* add ax, 0x400 */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, EXTMEM_NEXT_KB))); /* sub ax, word ds:[0x74E0] */
    }
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    cpu->ax = sar16(cpu, cpu->ax, cpu->cl); /* sar ax, cl */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (!cc_ae(cpu)) {                       /* jae 0x0024; else jmp 0x00DE */
        cpu->flags |= FLAG_CF;                   /* stc */
    } else {
        flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
        if (!cc_b(cpu))                          /* jb 0x002A */
            cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */

        /* Capacity ds:[si+0xC] = AX << 5, limit ds:[si+0xA] = AX << 6 */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
        cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + DESC_CAPACITY), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xC], ax */
        cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + DESC_LIMIT), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xA], ax */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        mem_write16(cpu, cpu->ds, EXTMEM_SIZE_KB, (uint16_t)(cpu->ax)); /* mov word ds:[0x74E4], ax */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, EXTMEM_OWNER_SEG), 0x0); /* cmp word ds:[0x74E2], 0x0 */
        if (!cc_e(cpu)) {                        /* je 0x00AA */
            cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, EXTMEM_NEXT_KB)); /* mov cx, word ds:[0x74E0] */
            mem_write16(cpu, cpu->ds, EXTMEM_BASE_24, (uint16_t)(cpu->cx)); /* mov word ds:[0x7516], cx */
            mem_write16(cpu, cpu->ds, EXTMEM_NEXT_KB, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, EXTMEM_NEXT_KB), cpu->ax))); /* add word ds:[0x74E0], ax */
            cpu->cx = (uint16_t)(0x40);              /* mov cx, 0x40 */
            { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
            cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, EXTMEM_OWNER_SEG)); /* mov cx, word ds:[0x74E2] */
            cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
            cpu->di = (uint16_t)(0x2C);              /* mov di, 0x2C */
            mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->di), cpu->ax))); /* add word es:[di], ax */
            mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint8_t)(flags_adc(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x2)), cpu->dl, 8))); /* adc byte es:[di+0x2], dl */
            push16(cpu, cpu->si);                    /* push si */
            cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
            cpu->si = (uint16_t)(EXTMEM_GDT);            /* mov si, 0x74E6 */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x10), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x10], cx */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x18), (uint16_t)(cpu->cx)); /* mov word ds:[si+0x18], cx */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1A), (uint16_t)(0x0)); /* mov word ds:[si+0x1A], 0x0 */
            mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x1C), (uint8_t)(0x10)); /* mov byte ds:[si+0x1C], 0x10 */
            cpu->bx = logic16(cpu, cpu->bx ^ cpu->bx); /* xor bx, bx */
            cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            { uint16_t _v = (uint16_t)cpu->bx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->bx = (uint16_t)((uint16_t)_r); } } /* rcl bx, 0x1 */
            mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x14), (uint8_t)(cpu->bl)); /* mov byte ds:[si+0x14], bl */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x74C2)); /* add ax, 0x74C2 */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x12), (uint16_t)(cpu->ax)); /* mov word ds:[si+0x12], ax */
            cpu->cx = (uint16_t)(0x10);              /* mov cx, 0x10 */
            cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
            cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
            cpu->ah = (uint8_t)(0x87);               /* mov ah, 0x87 */
            int_handler(cpu, 0x15);                  /* int 0x15 */
            cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
            cpu->flags &= ~FLAG_CF;                  /* clc */
        } else {
            cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
            cpu->ah = (uint8_t)(0x88);               /* mov ah, 0x88 */
            int_handler(cpu, 0x15);                  /* int 0x15 */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
            mem_write16(cpu, SEG_2EE1, 0x114F, (uint16_t)(cpu->ax)); /* mov word cs:[0x114F], ax */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x400)); /* add ax, 0x400 */
            mem_write16(cpu, cpu->ds, EXTMEM_BASE_24, (uint16_t)(cpu->ax)); /* mov word ds:[0x7516], ax */
            cpu->ax = (uint16_t)(0x3515);            /* mov ax, 0x3515 */
            dos_int21(cpu);                          /* int 0x21 */
            mem_write16(cpu, SEG_2EE1, 0x1151, (uint16_t)(cpu->bx)); /* mov word cs:[0x1151], bx */
            cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
            mem_write16(cpu, SEG_2EE1, 0x1153, (uint16_t)(cpu->ax)); /* mov word cs:[0x1153], ax */
            cpu->dx = (uint16_t)(0x1155);            /* mov dx, 0x1155 */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(SEG_2EE1);          /* mov ax, cs */
            cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
            cpu->ax = (uint16_t)(0x2515);            /* mov ax, 0x2515 */
            dos_int21(cpu);                          /* int 0x21 */
            cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
            cpu->flags &= ~FLAG_CF;                  /* clc */
        }
    }
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, EXTMEM_BASE_24)); /* mov ax, word ds:[0x7516] */
    cpu->cx = (uint16_t)(0x400);             /* mov cx, 0x400 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul cx */
    mem_write8(cpu, cpu->ds, EXTMEM_BASE_24, (uint8_t)(cpu->ah)); /* mov byte ds:[0x7516], ah */
    mem_write8(cpu, cpu->ds, EXTMEM_BASE_24 + 1, (uint8_t)(cpu->dl)); /* mov byte ds:[0x7517], dl */
    cpu->flags = pop16(cpu);                 /* popf */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    near_return(cpu);                        /* ret */
}

void fn_2FE69(CPU *cpu) { misaligned_init_extmem_loader(cpu); }

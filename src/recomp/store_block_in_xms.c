/*
 * store_block_in_xms.c - cleaned body of fn_2FD04 (linear 0x2FD04).
 * See docs/examples/fn_2FD04.md. The name store_block_in_xms is inferred from behavior.
 * fn_2FD04 is a one-line shim.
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
// void fn_2FD04(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FD04");
//     mem_write16(cpu, cpu->ds, 0x74A2, (uint16_t)(0x0)); /* mov word ds:[0x74A2], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x74A4, (uint16_t)(0x0)); /* mov word ds:[0x74A4], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov ax, word ds:[0x7498] */
//     mem_write16(cpu, cpu->ds, 0x74AA, (uint16_t)(cpu->ax)); /* mov word ds:[0x74AA], ax */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(cpu->dx)); /* mov word ds:[0x74B0], dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ds, 0x74A8, (uint16_t)(cpu->ax)); /* mov word ds:[0x74A8], ax */
//     mem_write16(cpu, cpu->ds, 0x74A6, (uint16_t)(0x0)); /* mov word ds:[0x74A6], 0x0 */
//     cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
// L_fn_2FD04_00002D:;
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F9C0(cpu);                           /* call 0xFCBC */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2FD04_000040;   /* je 0x0040 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
//     goto L_fn_2FD04_000042;                  /* jmp 0x0042 */
//     /* nop */                                /* nop */
// L_fn_2FD04_000040:;
//     cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
// L_fn_2FD04_000042:;
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
//     mem_write16(cpu, cpu->ds, 0x74AC, (uint16_t)(cpu->dx)); /* mov word ds:[0x74AC], dx */
//     mem_write16(cpu, cpu->ds, 0x74AE, (uint16_t)(cpu->cx)); /* mov word ds:[0x74AE], cx */
//     cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x74B0)); /* cmp cx, word ds:[0x74B0] */
//     if (cc_b(cpu)) goto L_fn_2FD04_00007A;   /* jb 0x007A */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74B0)); /* mov cx, word ds:[0x74B0] */
// L_fn_2FD04_00007A:;
//     push16(cpu, cpu->cx);                    /* push cx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     mem_write16(cpu, cpu->ds, 0x74A0, (uint16_t)(cpu->cx)); /* mov word ds:[0x74A0], cx */
//     cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
//     cpu->si = (uint16_t)(0x74A0);            /* mov si, 0x74A0 */
//     push16(cpu, cpu->bx);                    /* push bx */
//     { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write16(cpu, cpu->ds, 0x74A8, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74A8), cpu->cx))); /* add word ds:[0x74A8], cx */
//     mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x74B0), cpu->cx))); /* sub word ds:[0x74B0], cx */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2FD04_00002D;  /* jne 0x002D */
//     cpu->sp += 2; return;                    /* ret */
// }

void store_block_in_xms(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FD04");

    /* XMS move block ds:0x74A0: source handle 0 (conventional), source ES:0000,
     * destination handle ds:[0x7498] */
    mem_write16(cpu, cpu->ds, XMS_MOVE_LEN_HI, (uint16_t)(0x0)); /* mov word ds:[0x74A2], 0x0 */
    mem_write16(cpu, cpu->ds, XMS_MOVE_SRC_HANDLE, (uint16_t)(0x0)); /* mov word ds:[0x74A4], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, XMS_HANDLE)); /* mov ax, word ds:[0x7498] */
    mem_write16(cpu, cpu->ds, XMS_MOVE_DST_HANDLE, (uint16_t)(cpu->ax)); /* mov word ds:[0x74AA], ax */

    /* Remaining paragraphs = block size es:[2] - 1 (the header paragraph) */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, BLK_SIZE)); /* mov dx, word es:[0x2] */
    cpu->dx = dec16(cpu, cpu->dx); /* dec dx */
    mem_write16(cpu, cpu->ds, XMS_REMAINING, (uint16_t)(cpu->dx)); /* mov word ds:[0x74B0], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    mem_write16(cpu, cpu->ds, XMS_MOVE_SRC_SEG, (uint16_t)(cpu->ax)); /* mov word ds:[0x74A8], ax */
    mem_write16(cpu, cpu->ds, XMS_MOVE_SRC_OFF, (uint16_t)(0x0)); /* mov word ds:[0x74A6], 0x0 */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
    do {
        /* Allocate a slot; link it after the previous slot, or remember the first */
        near_call(cpu, fn_2F9C0); /* find_free_table_slot */
        flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
        if (cc_e(cpu)) {                         /* je 0x0040 */
            cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
        } else {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_TABLE_SEG))); /* mov ax, word ds:[bx+0xE] */
            cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
            mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
        }
        push16(cpu, cpu->dx);                    /* push dx */

        /* Destination offset CX:DX = slot DX << 8 (256-byte units) */
        cpu->cx = logic16(cpu, cpu->cx ^ cpu->cx); /* xor cx, cx */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
        { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
        mem_write16(cpu, cpu->ds, XMS_MOVE_DST_OFF, (uint16_t)(cpu->dx)); /* mov word ds:[0x74AC], dx */
        mem_write16(cpu, cpu->ds, XMS_MOVE_DST_SEG, (uint16_t)(cpu->cx)); /* mov word ds:[0x74AE], cx */

        /* Chunk = min(0x20, remaining) paragraphs, moved as paragraphs * 16 bytes */
        cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
        flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, XMS_REMAINING)); /* cmp cx, word ds:[0x74B0] */
        if (!cc_b(cpu))                          /* jb 0x007A */
            cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, XMS_REMAINING)); /* mov cx, word ds:[0x74B0] */
        push16(cpu, cpu->cx);                    /* push cx */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        mem_write16(cpu, cpu->ds, XMS_MOVE_LEN, (uint16_t)(cpu->cx)); /* mov word ds:[0x74A0], cx */

        /* XMS AH=0Bh: move, parameter block at ds:0x74A0 */
        cpu->ah = (uint8_t)(XMS_MOVE);           /* mov ah, 0xB */
        cpu->si = (uint16_t)(XMS_MOVE_LEN);      /* mov si, 0x74A0 */
        push16(cpu, cpu->bx);                    /* push bx */
        { uint16_t _o=XMS_DRIVER; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
        cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
        cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        mem_write16(cpu, cpu->ds, XMS_MOVE_SRC_SEG, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, XMS_MOVE_SRC_SEG), cpu->cx))); /* add word ds:[0x74A8], cx */
        mem_write16(cpu, cpu->ds, XMS_REMAINING, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, XMS_REMAINING), cpu->cx))); /* sub word ds:[0x74B0], cx */

        /* Mark this slot as the end of the chain (0xFFFE) */
        cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_TABLE_SEG))); /* mov ax, word ds:[bx+0xE] */
        cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
        mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));                        /* jne 0x002D */
    near_return(cpu);                        /* ret */
}

void fn_2FD04(CPU *cpu) { store_block_in_xms(cpu); }

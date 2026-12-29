/*
 * load_block_from_swap_file.c - cleaned body of fn_2FC0D (linear 0x2FC0D).
 * See docs/examples/fn_2FC0D.md. The name load_block_from_swap_file is inferred from behavior.
 * fn_2FC0D is a one-line shim.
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
// void fn_2FC0D(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FC0D");
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(cpu->dx)); /* mov word ds:[0x7484], dx */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, cpu->es);                    /* push es */
// L_fn_2FC0D_00000F:;
//     cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x7484)); /* cmp cx, word ds:[0x7484] */
//     if (cc_b(cpu)) goto L_fn_2FC0D_00001C;   /* jb 0x001C */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7484)); /* mov cx, word ds:[0x7484] */
// L_fn_2FC0D_00001C:;
//     push16(cpu, cpu->cx);                    /* push cx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->cx);                    /* push cx */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2FC6C(cpu);                           /* call 0x005F */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ah = (uint8_t)(0x3F);               /* mov ah, 0x3F */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7484), cpu->cx))); /* sub word ds:[0x7484], cx */
//     push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
//     mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(0xFFFF)); /* mov word es:[si], 0xFFFF */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->flags = pop16(cpu);                 /* popf */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_2FC0D_00000F;  /* jne 0x000F */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp += 2; return;                    /* ret */
// }

void load_block_from_swap_file(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FC0D");

    /* Remaining paragraphs = size DX - 1 */
    cpu->dx = dec16(cpu, cpu->dx); /* dec dx */
    mem_write16(cpu, cpu->ds, SWAP_REMAINING, (uint16_t)(cpu->dx)); /* mov word ds:[0x7484], dx */

    /* Swap BX and SI: BX = descriptor (was SI), SI = first slot (was BX) */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->si);                    /* push si */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, cpu->es);                    /* push es */
    do {
        /* Chunk = min(0x20, remaining) paragraphs, read as paragraphs * 16 bytes */
        cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
        flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, SWAP_REMAINING)); /* cmp cx, word ds:[0x7484] */
        if (!cc_b(cpu))                          /* jb 0x001C */
            cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, SWAP_REMAINING)); /* mov cx, word ds:[0x7484] */
        push16(cpu, cpu->cx);                    /* push cx */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        cpu->cx = shl16(cpu, cpu->cx, 0x1); /* shl cx, 0x1 */
        push16(cpu, cpu->bx);                    /* push bx */
        push16(cpu, cpu->cx);                    /* push cx */
        cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
        near_call(cpu, fn_2FC6C); /* seek_swap_block */

        /* INT 21h AH=3Fh: read CX bytes into ES:0000 from the swap file */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
        cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
        cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx); /* xor dx, dx */
        cpu->ah = (uint8_t)(DOS_READ);           /* mov ah, 0x3F */
        dos_int21(cpu);                          /* int 0x21 */
        cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
        cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
        cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
        cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
        cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
        cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
        mem_write16(cpu, cpu->ds, SWAP_REMAINING, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, SWAP_REMAINING), cpu->cx))); /* sub word ds:[0x7484], cx */

        /* Free this slot (0xFFFF), count it, follow the chain to the next slot */
        push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
        push16(cpu, cpu->es);                    /* push es */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_TABLE_SEG))); /* mov ax, word ds:[bx+0xE] */
        cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
        mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(0xFFFF)); /* mov word es:[si], 0xFFFF */
        { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_CAPACITY), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + DESC_CAPACITY)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
        cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
        cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
        cpu->flags = pop16(cpu);                 /* popf */
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));                        /* jne 0x000F */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    near_return(cpu);                        /* ret */
}

void fn_2FC0D(CPU *cpu) { load_block_from_swap_file(cpu); }

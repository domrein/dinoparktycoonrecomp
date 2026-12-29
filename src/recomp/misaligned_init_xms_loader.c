/*
 * misaligned_init_xms_loader.c - cleaned body of fn_2FCAB (linear 0x2FCAB).
 * See docs/examples/fn_2FCAB.md. The name misaligned_init_xms_loader is inferred from behavior.
 * fn_2FCAB is a one-line shim.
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
// void fn_2FCAB(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FCAB");
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57)), cpu->dl))); /* add byte ss:[bp+0x57], dl */
//     cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ah = (uint8_t)(0x8);                /* mov ah, 0x8 */
//     push16(cpu, cpu->bx);                    /* push bx */
//     { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_b(cpu)) goto L_fn_2FCAB_000048;   /* jb 0x0048 */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_b(cpu)) goto L_fn_2FCAB_00001F;   /* jb 0x001F */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
// L_fn_2FCAB_00001F:;
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xC], ax */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xA], ax */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     cpu->ah = (uint8_t)(0x9);                /* mov ah, 0x9 */
//     push16(cpu, cpu->bx);                    /* push bx */
//     { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2FCAB_000048;   /* je 0x0048 */
//     mem_write16(cpu, cpu->ds, 0x7498, (uint16_t)(cpu->dx)); /* mov word ds:[0x7498], dx */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     goto L_fn_2FCAB_000049;                  /* jmp 0x0049 */
//     /* nop */                                /* nop */
// L_fn_2FCAB_000048:;
//     cpu->flags |= FLAG_CF;                   /* stc */
// L_fn_2FCAB_000049:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp += 2; return;                    /* ret */
// }

void misaligned_init_xms_loader(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FCAB");

    /* Misaligned entry: the byte at 0x2FCAB is padding, and 00 56 57 decodes
     * as add ss:[bp+0x57], dl, swallowing the real entry's push si / push di
     * at 0x2FCAC. Kept as lifted. */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x57)), cpu->dl))); /* add byte ss:[bp+0x57], dl */
    cpu->si = (uint16_t)(cpu->bx);           /* mov si, bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, cpu->dx);                    /* push dx */

    /* XMS AH=08h: query free extended memory, largest block in AX (KB) */
    cpu->ah = (uint8_t)(XMS_QUERY_FREE);     /* mov ah, 0x8 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _o=XMS_DRIVER; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    cpu->ax = sar16(cpu, cpu->ax, cpu->cl); /* sar ax, cl */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    int failed = cc_b(cpu);                  /* jb 0x0048 */
    if (!failed) {
        flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
        if (!cc_b(cpu))                          /* jb 0x001F */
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
        cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */

        /* XMS AH=09h: allocate DX KB; AX = 0 on failure, DX = handle */
        cpu->ah = (uint8_t)(XMS_ALLOCATE);       /* mov ah, 0x9 */
        push16(cpu, cpu->bx);                    /* push bx */
        { uint16_t _o=XMS_DRIVER; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
        cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
        flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
        if (cc_e(cpu)) {                         /* je 0x0048 */
            failed = 1;
        } else {
            mem_write16(cpu, cpu->ds, XMS_HANDLE, (uint16_t)(cpu->dx)); /* mov word ds:[0x7498], dx */
            cpu->flags &= ~FLAG_CF;                  /* clc */
        }
    }
    if (failed)
        cpu->flags |= FLAG_CF;                   /* stc */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    near_return(cpu);                        /* ret */
}

void fn_2FCAB(CPU *cpu) { misaligned_init_xms_loader(cpu); }

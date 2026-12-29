/*
 * probe_ems_driver.c - cleaned body of fn_2FB3E (linear 0x2FB3E).
 * See docs/examples/fn_2FB3E.md. The name probe_ems_driver is inferred from behavior.
 * fn_2FB3E is a one-line shim.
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
// void fn_2FB3E(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FB3E");
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->dx = (uint16_t)(0x745C);            /* mov dx, 0x745C */
//     cpu->ax = (uint16_t)(0x3D00);            /* mov ax, 0x3D00 */
//     dos_int21(cpu);                          /* int 0x21 */
//     if (cc_b(cpu)) goto L_fn_2FB3E_00003F;   /* jb 0x003F */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(0x4400);            /* mov ax, 0x4400 */
//     dos_int21(cpu);                          /* int 0x21 */
//     if (cc_b(cpu)) goto L_fn_2FB3E_00003B;   /* jb 0x003B */
//     { uint16_t _r = cpu->dx & 0x80; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0x80 */
//     if (cc_e(cpu)) goto L_fn_2FB3E_00003B;   /* je 0x003B */
//     cpu->ax = (uint16_t)(0x4407);            /* mov ax, 0x4407 */
//     dos_int21(cpu);                          /* int 0x21 */
//     if (cc_b(cpu)) goto L_fn_2FB3E_00003B;   /* jb 0x003B */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_e(cpu)) goto L_fn_2FB3E_00003B;   /* je 0x003B */
//     cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
//     dos_int21(cpu);                          /* int 0x21 */
//     if (cc_b(cpu)) goto L_fn_2FB3E_00003B;   /* jb 0x003B */
//     cpu->ah = (uint8_t)(0x41);               /* mov ah, 0x41 */
//     int_handler(cpu, 0x67);                  /* int 0x67 */
//     flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2FB3E_00003F;  /* jne 0x003F */
//     mem_write16(cpu, cpu->ds, 0x7469, (uint16_t)(cpu->bx)); /* mov word ds:[0x7469], bx */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->sp += 2; return;                    /* ret */
// L_fn_2FB3E_00003B:;
//     cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
//     dos_int21(cpu);                          /* int 0x21 */
// L_fn_2FB3E_00003F:;
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->sp += 2; return;                    /* ret */
// }

void probe_ems_driver(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB3E");
    push16(cpu, cpu->bx);                    /* push bx */

    /* INT 21h AX=3D00h: open the device name ds:0x745C ("EMMXXXX0") read-only */
    cpu->dx = (uint16_t)(EMS_DEVICE_NAME);    /* mov dx, 0x745C */
    cpu->ax = (uint16_t)(DOS_OPEN_READ);     /* mov ax, 0x3D00 */
    dos_int21(cpu);                          /* int 0x21 */
    if (!cc_b(cpu)) {                        /* jb 0x003F */
        /* INT 21h AX=4400h: device information of the handle; bit 7 of DX = device */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->ax = (uint16_t)(DOS_IOCTL_GET_INFO); /* mov ax, 0x4400 */
        dos_int21(cpu);                          /* int 0x21 */
        int ok = !cc_b(cpu);                     /* jb 0x003B */
        if (ok) {
            cpu->dx = and16(cpu, cpu->dx, 0x80);  /* and dx, 0x80 */
            ok = !cc_e(cpu);                      /* je 0x003B */
        }
        if (ok) {
            /* INT 21h AX=4407h: output status; AL = 0 means not ready */
            cpu->ax = (uint16_t)(DOS_IOCTL_OUT_STATUS); /* mov ax, 0x4407 */
            dos_int21(cpu);                          /* int 0x21 */
            ok = !cc_b(cpu);                         /* jb 0x003B */
        }
        if (ok) {
            cpu->al = logic8(cpu, cpu->al | cpu->al); /* or al, al */
            ok = !cc_e(cpu);                          /* je 0x003B */
        }
        if (ok) {
            cpu->ah = (uint8_t)(DOS_CLOSE);          /* mov ah, 0x3E */
            dos_int21(cpu);                          /* int 0x21 */
            ok = !cc_b(cpu);                         /* jb 0x003B */
        }
        if (ok) {
            /* INT 67h AH=41h: EMS page frame segment in BX */
            cpu->ah = (uint8_t)(EMS_GET_PAGE_FRAME); /* mov ah, 0x41 */
            int_handler(cpu, 0x67);                  /* int 0x67 */
            flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
            if (cc_e(cpu)) {                         /* jne 0x003F */
                mem_write16(cpu, cpu->ds, EMS_PAGE_FRAME, (uint16_t)(cpu->bx)); /* mov word ds:[0x7469], bx */
                cpu->flags &= ~FLAG_CF;                  /* clc */
                cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
                near_return(cpu);                        /* ret */
                return;
            }
        } else {
            cpu->ah = (uint8_t)(DOS_CLOSE);          /* mov ah, 0x3E */
            dos_int21(cpu);                          /* int 0x21 */
        }
    }
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    near_return(cpu);                        /* ret */
}

void fn_2FB3E(CPU *cpu) { probe_ems_driver(cpu); }

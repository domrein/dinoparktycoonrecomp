/*
 * probe_xms_driver.c - cleaned body of fn_2FE4B (linear 0x2FE4B).
 * See docs/examples/fn_2FE4B.md. The name probe_xms_driver is inferred from behavior.
 * fn_2FE4B is a one-line shim.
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
// void fn_2FE4B(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FE4B");
//     cpu->ax = (uint16_t)(0x4300);            /* mov ax, 0x4300 */
//     int_handler(cpu, 0x2F);                  /* int 0x2F */
//     flags_cmp8(cpu, cpu->al, 0x80);          /* cmp al, 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2FE4B_00001C;  /* jne 0x001C */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->ax = (uint16_t)(0x4310);            /* mov ax, 0x4310 */
//     int_handler(cpu, 0x2F);                  /* int 0x2F */
//     mem_write16(cpu, cpu->ds, 0x749C, (uint16_t)(cpu->bx)); /* mov word ds:[0x749C], bx */
//     mem_write16(cpu, cpu->ds, 0x749E, (uint16_t)(cpu->es)); /* mov word ds:[0x749E], es */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->sp += 2; return;                    /* ret */
// L_fn_2FE4B_00001C:;
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->sp += 2; return;                    /* ret */
// }

void probe_xms_driver(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FE4B");

    /* INT 2Fh AX=4300h: XMS installation check, AL = 80h when installed */
    cpu->ax = (uint16_t)(XMS_INSTALL_CHECK); /* mov ax, 0x4300 */
    int_handler(cpu, 0x2F);                  /* int 0x2F */
    flags_cmp8(cpu, cpu->al, 0x80);          /* cmp al, 0x80 */
    if (cc_ne(cpu)) {                        /* jne 0x001C */
        cpu->flags |= FLAG_CF;               /* stc */
        near_return(cpu);                    /* ret */
        return;
    }
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->es);                    /* push es */

    /* INT 2Fh AX=4310h: XMS driver entry in ES:BX, saved in ds:[0x749C] */
    cpu->ax = (uint16_t)(XMS_GET_ENTRY);     /* mov ax, 0x4310 */
    int_handler(cpu, 0x2F);                  /* int 0x2F */
    mem_write16(cpu, cpu->ds, XMS_DRIVER, (uint16_t)(cpu->bx)); /* mov word ds:[0x749C], bx */
    mem_write16(cpu, cpu->ds, XMS_DRIVER + 2, (uint16_t)(cpu->es)); /* mov word ds:[0x749E], es */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    near_return(cpu);                        /* ret */
}

void fn_2FE4B(CPU *cpu) { probe_xms_driver(cpu); }

/*
 * set_video_mode_for_driver.c - cleaned body of fn_090E4 (linear 0x090E4).
 *
 * Near (ret), entry 0907:0074. No arguments, no stack check. AX, BX, DX
 * and ES are saved. Called from fn_090C9 (with DS = 0x3020 and
 * interrupts off).
 *
 * Sets the BIOS video mode that matches the video driver byte
 * ds:[0x3C4A]:
 *   2: INT 10h AX=0009
 *   1: INT 10h AX=000D (mode 0Dh, 320x200x16 EGA)
 *   3: INT 10h AX=0013 (mode 13h, 320x200x256)
 *   4: set_mode_x fn_09078 (mode 13h unchained)
 *   other: INT 10h AX=0B00 BX=0100 (palette), then INT 10h AX=0004
 *          (CGA 320x200x4)
 *
 * The name set_video_mode_for_driver is inferred from behavior.
 * fn_090E4 is a one-line shim.
 *
 * src/recomp/fn_090E4_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_090E4(CPU *cpu)
// {
//     cpu->cs = SEG_0907;
//     RECOMP_ENTER("fn_090E4");
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->es);                    /* push es */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_090E4_000011;  /* jne 0x0011 */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     goto L_fn_090E4_000043;                  /* jmp 0x0043 */
//     /* nop */                                /* nop */
// L_fn_090E4_000011:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_090E4_00001E;  /* jne 0x001E */
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     goto L_fn_090E4_000043;                  /* jmp 0x0043 */
//     /* nop */                                /* nop */
// L_fn_090E4_00001E:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_090E4_00002B;  /* jne 0x002B */
//     cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
//     goto L_fn_090E4_000043;                  /* jmp 0x0043 */
//     /* nop */                                /* nop */
// L_fn_090E4_00002B:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_090E4_000039;  /* jne 0x0039 */
//     push16(cpu, SEG_0907);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_09078(cpu);                           /* call 0xFF94 */
//     goto L_fn_090E4_000045;                  /* jmp 0x0045 */
//     /* nop */                                /* nop */
// L_fn_090E4_000039:;
//     cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
//     cpu->bx = (uint16_t)(0x100);             /* mov bx, 0x100 */
//     bios_int10(cpu);                         /* int 0x10 */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
// L_fn_090E4_000043:;
//     bios_int10(cpu);                         /* int 0x10 */
// L_fn_090E4_000045:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->sp += 2; return;                    /* ret */
// }

#define VIDEO_DRIVER     0x3C4A   /* byte: video driver / mode */
#define MODE_EGA_LO      0x9
#define MODE_EGA_320     0xD
#define MODE_VGA_320     0x13
#define MODE_CGA_320     0x4

void set_video_mode_for_driver(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_090E4");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, VIDEO_DRIVER), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_e(cpu)) {                         /* jne 0x0011 */
        cpu->ax = (uint16_t)(MODE_EGA_LO);   /* mov ax, 0x9 */
        /* nop */                            /* nop */
        bios_int10(cpu);                     /* int 0x10 */
    } else {
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, VIDEO_DRIVER), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
        if (cc_e(cpu)) {                     /* jne 0x001E */
            cpu->ax = (uint16_t)(MODE_EGA_320); /* mov ax, 0xD */
            /* nop */                        /* nop */
            bios_int10(cpu);                 /* int 0x10 */
        } else {
            flags_cmp8(cpu, mem_read8(cpu, cpu->ds, VIDEO_DRIVER), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
            if (cc_e(cpu)) {                 /* jne 0x002B */
                cpu->ax = (uint16_t)(MODE_VGA_320); /* mov ax, 0x13 */
                /* nop */                    /* nop */
                bios_int10(cpu);             /* int 0x10 */
            } else {
                flags_cmp8(cpu, mem_read8(cpu, cpu->ds, VIDEO_DRIVER), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
                if (cc_e(cpu)) {             /* jne 0x0039 */
                    push16(cpu, cpu->cs);    /* push cs */
                    near_call(cpu, fn_09078); /* call 0xFF94 */
                    /* nop */                /* nop */
                } else {
                    cpu->ah = (uint8_t)(0xB); /* mov ah, 0xB */
                    cpu->bx = (uint16_t)(0x100); /* mov bx, 0x100 */
                    bios_int10(cpu);         /* int 0x10 */
                    cpu->ax = (uint16_t)(MODE_CGA_320); /* mov ax, 0x4 */
                    bios_int10(cpu);         /* int 0x10 */
                }
            }
        }
    }

    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->sp += 2; return;                    /* ret */
}

void fn_090E4(CPU *cpu) { set_video_mode_for_driver(cpu); }

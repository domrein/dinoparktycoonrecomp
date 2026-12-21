/*
 * set_mode_x_display_start (inferred) - linear 0x09501 (091D:0331).
 *
 * Far call. Saves BP.
 * Arguments:
 *   ss:[bp+0x6]  window index (used to index the segment table at cs:[0x2E])
 *   ss:[bp+0x8]  horizontal pixel offset (x_offset)
 *
 * Sets the Mode X CRTC display start address and VGA Attribute Controller
 * horizontal pixel panning for smooth scrolling:
 *   1. Loads page segment from SEG_091D:[window * 2 + 0x2E] into SEG_091D:[0x38].
 *   2. Computes CRTC start address = (page_seg << 4) + (x_offset >> 2).
 *   3. Waits for Display Enable / HBlank edge on port 0x3DA bit 0 (1 then 0).
 *   4. Writes CRTC Start Address High (0x0C) and Low (0x0D) to port 0x3D4 under cli/sti.
 *   5. Waits for Vertical Retrace edge on port 0x3DA bit 3 (0 then 1).
 *   6. Resets Attribute Controller flip-flop (in 0x3DA) under cli, writes
 *      Horizontal Pixel Panning register (0x33) = (x_offset & 3) << 1 to 0x3C0,
 *      writes 0x20 to 0x3C0 to re-enable video, then sti.
 */
#include "clean_ops.h"

// void fn_09501(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09501");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     mem_write16(cpu, SEG_091D, 0x38, (uint16_t)(cpu->ax)); /* mov word cs:[0x38], ax */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
//     cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
//     cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
// L_fn_09501_000027:;
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_logic8(cpu, cpu->al & 0x1);        /* test al, 0x1 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_09501_000027;   /* je 0x0027 */
// L_fn_09501_00002C:;
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_logic8(cpu, cpu->al & 0x1);        /* test al, 0x1 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_09501_00002C;  /* jne 0x002C */
//     cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
//     cpu->ah = (uint8_t)(cpu->ch);            /* mov ah, ch */
//     cpu->al = (uint8_t)(0xC);                /* mov al, 0xC */
//     cpu->flags &= ~FLAG_IF;                  /* cli */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->ah = (uint8_t)(cpu->cl);            /* mov ah, cl */
//     { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->flags |= FLAG_IF;                   /* sti */
// L_fn_09501_000040:;
//     cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_09501_000040;  /* jne 0x0040 */
// L_fn_09501_000048:;
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_09501_000048;   /* je 0x0048 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
//     { uint16_t _r = cpu->bx & 0x3; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0x3 */
//     cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
//     cpu->flags &= ~FLAG_IF;                  /* cli */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->al = (uint8_t)(0x33);               /* mov al, 0x33 */
//     cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     goto L_fn_09501_000061;                  /* jmp 0x0061 */
//     /* nop */                                /* nop */
// L_fn_09501_000061:;
//     cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
//     { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     goto L_fn_09501_000069;                  /* jmp 0x0069 */
//     /* nop */                                /* nop */
// L_fn_09501_000069:;
//     cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->flags |= FLAG_IF;                   /* sti */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_WINDOW          0x6
#define ARG_X_OFFSET        0x8

/* Mode X driver locals in SEG_091D */
#define MODEX_PAGE_TABLE    0x2E        /* array of page segment bases */
#define MODEX_CUR_PAGE_SEG  0x38        /* active displayed page segment */

/* VGA hardware ports and registers */
#define VGA_ATTR_PORT       0x3C0
#define VGA_CRTC_PORT       0x3D4
#define VGA_STATUS_PORT     0x3DA
#define VGA_STAT_DE         0x1         /* display enable / horizontal blank */
#define VGA_STAT_VRETRACE   0x8         /* vertical retrace */
#define CRTC_START_HI       0xC
#define ATTR_HPAN_PAS       0x33        /* reg 0x13 (Horizontal Pixel Panning) | PAS 0x20 */
#define ATTR_VIDEO_ENABLE   0x20

/* Linear 0x09501. */
void set_mode_x_display_start(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09501");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;

    /* CRTC start address = (page_seg << 4) + (x_offset >> 2) */
    cpu->bx = bp16(cpu, ARG_WINDOW);
    cpu->bx = shl16(cpu, cpu->bx, 1);
    cpu->ax = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + MODEX_PAGE_TABLE));
    mem_write16(cpu, SEG_091D, MODEX_CUR_PAGE_SEG, cpu->ax);
    cpu->ax = shl16(cpu, cpu->ax, 1);
    cpu->ax = shl16(cpu, cpu->ax, 1);
    cpu->ax = shl16(cpu, cpu->ax, 1);
    cpu->ax = shl16(cpu, cpu->ax, 1);

    cpu->cx = bp16(cpu, ARG_X_OFFSET);
    cpu->cx = shr16(cpu, cpu->cx, 1);
    cpu->cx = shr16(cpu, cpu->cx, 1);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->cx);
    cpu->cx = cpu->ax;

    /* Wait for display-enable bit 0 to go 1 then 0 before programming CRTC. */
    cpu->dx = VGA_STATUS_PORT;
    do {
        cpu->al = port_in8(cpu, cpu->dx);
        flags_logic8(cpu, cpu->al & VGA_STAT_DE);
        RECOMP_TICK(cpu);
    } while (cc_e(cpu));
    do {
        cpu->al = port_in8(cpu, cpu->dx);
        flags_logic8(cpu, cpu->al & VGA_STAT_DE);
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));

    /* Write CRTC Start Address High (0x0C) and Low (0x0D) atomically. */
    cpu->dx = VGA_CRTC_PORT;
    cpu->ah = cpu->ch;
    cpu->al = CRTC_START_HI;
    cpu->flags &= ~FLAG_IF; /* cli */
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->ah = cpu->cl;
    cpu->al = inc8(cpu, cpu->al);
    port_out16(cpu, cpu->dx, cpu->ax);
    cpu->flags |= FLAG_IF;  /* sti */

    /* Wait for vertical retrace bit 3 to go 0 then 1. */
    do {
        cpu->dx = VGA_STATUS_PORT;
        cpu->al = port_in8(cpu, cpu->dx);
        flags_logic8(cpu, cpu->al & VGA_STAT_VRETRACE);
        RECOMP_TICK(cpu);
    } while (cc_ne(cpu));
    do {
        cpu->al = port_in8(cpu, cpu->dx);
        flags_logic8(cpu, cpu->al & VGA_STAT_VRETRACE);
        RECOMP_TICK(cpu);
    } while (cc_e(cpu));

    /* Program Attribute Controller horizontal pixel panning = (x_offset & 3) << 1. */
    cpu->bx = bp16(cpu, ARG_X_OFFSET);
    cpu->bx = and16(cpu, cpu->bx, 0x3);
    cpu->dx = VGA_STATUS_PORT;
    cpu->flags &= ~FLAG_IF; /* cli */
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->al = ATTR_HPAN_PAS;
    cpu->dx = VGA_ATTR_PORT;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->al = cpu->bl;
    cpu->al = shl8(cpu, cpu->al, 1);
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->al = ATTR_VIDEO_ENABLE;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->flags |= FLAG_IF;  /* sti */

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x09501: address shim for existing call sites. */
void fn_09501(CPU *cpu) { set_mode_x_display_start(cpu); }

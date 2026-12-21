/*
 * cycle_rainbow_palette.c - cleaned body of fn_18662 (linear 0x18662).
 *
 * Far, entry 17E5:0812. Arguments:
 *   ss:[bp+0x6]  uint16_t first_color (di)
 *   ss:[bp+0x8]  uint16_t last_color  (si)
 *
 * Advances a 3-byte 6-bit RGB rainbow color at ds:0x5684..0x5686 controlled
 * by rising channel index ds:0x5687 and falling channel index ds:0x5688:
 *   - If rising channel < 0x3C, adds 4 to it.
 *   - Else if falling channel != 0, subtracts 4 (adds 0xFC) from it.
 *   - Else rotates the (rising, falling) channel pair: if rising != 0,
 *     decrements rising and sets falling = rising + 1; else sets (2, 0).
 * If first_color != last_color, rotates palette entries first_color..last_color
 * via rotate_palette_ranges (fn_0EEDB). Copies the new RGB triple into
 * ds:[0x9DBF + last_color * 3] via fn_04FB8 and uploads entry last_color via
 * set_palette_range (fn_101F0).
 *
 * Name cycle_rainbow_palette is inferred from behavior.
 */
#include "clean_ops.h"

#define ARG_FIRST_COLOR     0x6
#define ARG_LAST_COLOR      0x8

#define DG_RAINBOW_RGB      0x5684
#define DG_RAINBOW_RISE_IDX 0x5687
#define DG_RAINBOW_FALL_IDX 0x5688
#define DG_PALETTE_BUF      0x9DBF

#define RGB_MAX_COMPONENT   0x3C
#define RGB_STEP_UP         0x04
#define RGB_STEP_DOWN       0xFC    /* -4 mod 256 */

// Original lifted body (src/recomp/gen/recomp_010.c):
// void fn_18662(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18662");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18662_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18662_000016:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov al, byte ds:[0x5687] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684)), 0x3C); /* cmp byte ds:[bx+0x5684], 0x3C */
//     if (cc_ae(cpu)) goto L_fn_18662_00003F;  /* jae 0x003F */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov al, byte ds:[0x5687] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684))); /* mov al, byte ds:[bx+0x5684] */
//     cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x4)); /* add al, 0x4 */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov dl, byte ds:[0x5687] */
//     cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
//     cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684), (uint8_t)(cpu->al)); /* mov byte ds:[bx+0x5684], al */
//     goto L_fn_18662_000087;                  /* jmp 0x0087 */
// L_fn_18662_00003F:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5688)); /* mov al, byte ds:[0x5688] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684)), 0x0); /* cmp byte ds:[bx+0x5684], 0x0 */
//     if (cc_e(cpu)) goto L_fn_18662_000068;   /* je 0x0068 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5688)); /* mov al, byte ds:[0x5688] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684))); /* mov al, byte ds:[bx+0x5684] */
//     cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xFC)); /* add al, 0xFC */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5688)); /* mov dl, byte ds:[0x5688] */
//     cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
//     cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684), (uint8_t)(cpu->al)); /* mov byte ds:[bx+0x5684], al */
//     goto L_fn_18662_000087;                  /* jmp 0x0087 */
// L_fn_18662_000068:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5687), 0x0); /* cmp byte ds:[0x5687], 0x0 */
//     if (cc_e(cpu)) goto L_fn_18662_00007D;   /* je 0x007D */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x5687, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x5687), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x5687] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov al, byte ds:[0x5687] */
//     { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
//     mem_write8(cpu, cpu->ds, 0x5688, (uint8_t)(cpu->al)); /* mov byte ds:[0x5688], al */
//     goto L_fn_18662_000087;                  /* jmp 0x0087 */
// L_fn_18662_00007D:;
//     mem_write8(cpu, cpu->ds, 0x5687, (uint8_t)(0x2)); /* mov byte ds:[0x5687], 0x2 */
//     mem_write8(cpu, cpu->ds, 0x5688, (uint8_t)(0x0)); /* mov byte ds:[0x5688], 0x0 */
// L_fn_18662_000087:;
//     flags_cmp16(cpu, cpu->di, cpu->si);      /* cmp di, si */
//     if (cc_e(cpu)) goto L_fn_18662_00009D;   /* je 0x009D */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EEDB(cpu);                           /* call 0D88:165B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_18662_00009D:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5684);            /* mov ax, 0x5684 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9DBF)); /* add ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_101F0(cpu);                           /* call 0F0B:1140 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void cycle_rainbow_palette(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_18662");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_FIRST_COLOR);
    cpu->si = bp16(cpu, ARG_LAST_COLOR);
    stack_check(cpu, SEG_17E5);

    /* Advance the 3-channel rainbow RGB state. */
    cpu->al = mem_read8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX);
    cpu->ah = 0;
    cpu->bx = cpu->ax;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_RAINBOW_RGB)), RGB_MAX_COMPONENT);
    if (!cc_ae(cpu)) {
        cpu->al = mem_read8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX);
        cpu->ah = 0;
        cpu->bx = cpu->ax;
        cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_RAINBOW_RGB));
        cpu->al = flags_add8(cpu, cpu->al, RGB_STEP_UP);
        cpu->dl = mem_read8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX);
        cpu->dh = 0;
        cpu->bx = cpu->dx;
        mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_RAINBOW_RGB), cpu->al);
    } else {
        cpu->al = mem_read8(cpu, cpu->ds, DG_RAINBOW_FALL_IDX);
        cpu->ah = 0;
        cpu->bx = cpu->ax;
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_RAINBOW_RGB)), 0);
        if (cc_ne(cpu)) {
            cpu->al = mem_read8(cpu, cpu->ds, DG_RAINBOW_FALL_IDX);
            cpu->ah = 0;
            cpu->bx = cpu->ax;
            cpu->al = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_RAINBOW_RGB));
            cpu->al = flags_add8(cpu, cpu->al, RGB_STEP_DOWN);
            cpu->dl = mem_read8(cpu, cpu->ds, DG_RAINBOW_FALL_IDX);
            cpu->dh = 0;
            cpu->bx = cpu->dx;
            mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + DG_RAINBOW_RGB), cpu->al);
        } else {
            flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX), 0);
            if (cc_ne(cpu)) {
                mem_write8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX,
                    dec8(cpu, mem_read8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX)));
                cpu->al = mem_read8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX);
                cpu->al = inc8(cpu, cpu->al);
                mem_write8(cpu, cpu->ds, DG_RAINBOW_FALL_IDX, cpu->al);
            } else {
                mem_write8(cpu, cpu->ds, DG_RAINBOW_RISE_IDX, 2);
                mem_write8(cpu, cpu->ds, DG_RAINBOW_FALL_IDX, 0);
            }
        }
    }

    /* Rotate range if multi-entry, then store and upload last_color. */
    flags_cmp16(cpu, cpu->di, cpu->si);
    if (cc_ne(cpu)) {
        cpu->ax = 0xFFFF;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->si);
        push16(cpu, cpu->di);
        cpu->ax = 1;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_17E5, fn_0EEDB);
        pop_args(cpu, 8);
    }

    cpu->ax = 3;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DG_RAINBOW_RGB;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = shl16(cpu, cpu->si, 1);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->si);
    cpu->ax = flags_add16(cpu, cpu->ax, DG_PALETTE_BUF);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_04FB8);
    pop_args(cpu, 0xA);

    push16(cpu, cpu->si);
    push16(cpu, cpu->si);
    push16(cpu, cpu->ds);
    cpu->ax = DG_PALETTE_BUF;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_101F0);
    pop_args(cpu, 8);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_18662(CPU *cpu) { cycle_rainbow_palette(cpu); }

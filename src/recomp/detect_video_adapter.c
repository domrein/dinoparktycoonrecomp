/*
 * detect_video_adapter.c - cleaned body of fn_1B55B (linear 0x1B55B).
 *
 * Far, entry 1B51:004B, no arguments. BX, CX, DI, SI and ES are saved.
 * No stack check. Called from game_startup (fn_0C6A6), which stores the
 * result in the video driver byte ds:[0x3C4A].
 *
 *   INT 10h AX=1A00 (get display combination code):
 *     AL == 1A: BL < 0x0A -> ds:[0x5842] = 4, else 3
 *   otherwise INT 10h AX=1200 BX=FF10 CL=0F (EGA info):
 *     BH <= 1 or BL <= 3 -> ds:[0x5842] = 1
 *     else ds:[0x5843] = 0; if detect_tandy_bios() and byte F000:C000 == '!'
 *       -> ds:[0x5843] = 2, ds:[0x5842] = 2; else ds:[0x5842] = 0
 *       (ds:[0x5843] = 2 when Tandy was found but the '!' check failed)
 * Returns AX = ds:[0x5842].
 *
 * Name inferred from behavior. fn_1B55B is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1B55B(CPU *cpu)
// {
//     cpu->cs = SEG_1B51;
//     RECOMP_ENTER("fn_1B55B");
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, cpu->cx);                    /* push cx */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->ax = (uint16_t)(0x1A00);            /* mov ax, 0x1A00 */
//     bios_int10(cpu);                         /* int 0x10 */
//     flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
//     if (cc_ne(cpu)) goto L_fn_1B55B_000023;  /* jne 0x0023 */
//     flags_cmp8(cpu, cpu->bl, 0xA);           /* cmp bl, 0xA */
//     if (cc_ge(cpu)) goto L_fn_1B55B_00001B;  /* jge 0x001B */
//     mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x4)); /* mov byte ds:[0x5842], 0x4 */
//     goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
//     /* nop */                                /* nop */
// L_fn_1B55B_00001B:;
//     mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x3)); /* mov byte ds:[0x5842], 0x3 */
//     goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
//     /* nop */                                /* nop */
// L_fn_1B55B_000023:;
//     cpu->ax = (uint16_t)(0x1200);            /* mov ax, 0x1200 */
//     cpu->bx = (uint16_t)(0xFF10);            /* mov bx, 0xFF10 */
//     cpu->cl = (uint8_t)(0xF);                /* mov cl, 0xF */
//     bios_int10(cpu);                         /* int 0x10 */
//     flags_cmp8(cpu, cpu->bh, 0x1);           /* cmp bh, 0x1 */
//     if (cc_be(cpu)) goto L_fn_1B55B_000037;  /* jbe 0x0037 */
//     flags_cmp8(cpu, cpu->bl, 0x3);           /* cmp bl, 0x3 */
//     if (cc_a(cpu)) goto L_fn_1B55B_00003F;   /* ja 0x003F */
// L_fn_1B55B_000037:;
//     mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x1)); /* mov byte ds:[0x5842], 0x1 */
//     goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
//     /* nop */                                /* nop */
// L_fn_1B55B_00003F:;
//     mem_write8(cpu, cpu->ds, 0x5843, (uint8_t)(0x0)); /* mov byte ds:[0x5843], 0x0 */
//     push16(cpu, SEG_1B51);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1B51C(cpu);                           /* call 0xFFC1 */
//     flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
//     if (cc_e(cpu)) goto L_fn_1B55B_000066;   /* je 0x0066 */
//     mem_write8(cpu, cpu->ds, 0x5843, (uint8_t)(0x2)); /* mov byte ds:[0x5843], 0x2 */
//     cpu->ax = (uint16_t)(0xF000);            /* mov ax, 0xF000 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, 0xC000), 0x21); /* cmp byte es:[0xC000], 0x21 */
//     if (cc_ne(cpu)) goto L_fn_1B55B_000066;  /* jne 0x0066 */
//     mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x2)); /* mov byte ds:[0x5842], 0x2 */
//     goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
//     /* nop */                                /* nop */
// L_fn_1B55B_000066:;
//     mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x0)); /* mov byte ds:[0x5842], 0x0 */
// L_fn_1B55B_00006B:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5842)); /* mov al, byte ds:[0x5842] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define VIDEO_ADAPTER      0x5842  /* detected adapter code */
#define TANDY_FLAG         0x5843
#define BIOS_ROM_SEG       0xF000
#define BIOS_MODEL_BYTE    0xC000

/* Linear 0x1B55B. */
void detect_video_adapter(CPU *cpu)
{
    cpu->cs = SEG_1B51;
    RECOMP_ENTER("fn_1B55B");
    push16(cpu, cpu->bx);
    push16(cpu, cpu->cx);
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    push16(cpu, cpu->es);

    /* VGA/MCGA display combination code */
    cpu->ax = 0x1A00;
    bios_int10(cpu);
    flags_cmp8(cpu, cpu->al, 0x1A);
    if (cc_e(cpu)) {
        flags_cmp8(cpu, cpu->bl, 0xA);
        mem_write8(cpu, cpu->ds, VIDEO_ADAPTER, cc_ge(cpu) ? 0x3 : 0x4);
    } else {
        /* EGA info */
        cpu->ax = 0x1200;
        cpu->bx = 0xFF10;
        cpu->cl = 0xF;
        bios_int10(cpu);
        flags_cmp8(cpu, cpu->bh, 0x1);
        if (cc_be(cpu)) {
            mem_write8(cpu, cpu->ds, VIDEO_ADAPTER, 0x1);
        } else {
            flags_cmp8(cpu, cpu->bl, 0x3);
            if (!cc_a(cpu)) {
                mem_write8(cpu, cpu->ds, VIDEO_ADAPTER, 0x1);
            } else {
                mem_write8(cpu, cpu->ds, TANDY_FLAG, 0x0);
                far_call(cpu, SEG_1B51, fn_1B51C);   /* push cs + near call */
                flags_cmp8(cpu, cpu->al, 0x0);
                if (cc_e(cpu)) {
                    mem_write8(cpu, cpu->ds, VIDEO_ADAPTER, 0x0);
                } else {
                    mem_write8(cpu, cpu->ds, TANDY_FLAG, 0x2);
                    cpu->ax = BIOS_ROM_SEG;
                    cpu->es = cpu->ax;
                    flags_cmp8(cpu, mem_read8(cpu, cpu->es, BIOS_MODEL_BYTE), 0x21);
                    mem_write8(cpu, cpu->ds, VIDEO_ADAPTER, cc_e(cpu) ? 0x2 : 0x0);
                }
            }
        }
    }

    cpu->es = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->cx = pop16(cpu);
    cpu->bx = pop16(cpu);
    cpu->al = mem_read8(cpu, cpu->ds, VIDEO_ADAPTER);
    cpu->ah = 0;
    far_return(cpu);
}

/* 0x1B55B: address shim for existing call sites. */
void fn_1B55B(CPU *cpu) { detect_video_adapter(cpu); }

/*
 * load_sprite_from_file.c - cleaned body of fn_0E281 (linear 0x0E281).
 *
 * Far, entry 0D88:0A01. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  const char far *filename
 *   ss:[bp+0xA]           uint16_t sprite_index
 *   ss:[bp+0xC]:[bp+0xE]  void far *entry (0x19-byte sprite control record)
 *
 * Opens filename in binary-read mode (ds:0x3FBD), reads the 4-byte table
 * base offset at file offset 6, reads the 4-byte sprite record offset at
 * base + (sprite_index << 2), seeks to that offset, loads the record via
 * load_sprite_control (fn_0E359), and closes the file.
 *
 * Name load_sprite_from_file is inferred from behavior.
 */
#include "clean_ops.h"

#define ARG_NAME_OFF    0x6
#define ARG_NAME_SEG    0x8
#define ARG_INDEX       0xA
#define ARG_ENTRY_OFF   0xC
#define ARG_ENTRY_SEG   0xE

#define LOCAL_OFF_LO    (-0x8)
#define LOCAL_OFF_HI    (-0x6)
#define LOCAL_FP_OFF    (-0x4)
#define LOCAL_FP_SEG    (-0x2)

#define DG_MODE_RB      0x3FBD

// Original lifted body (src/recomp/gen/recomp_007.c):
// void fn_0E281(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0E281");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0E281_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0E281_000011:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3FBD);            /* mov ax, 0x3FBD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_196CF(cpu);                           /* call 195E:00EF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19801(cpu);                           /* call 195E:0221 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, 0x0, 16)); /* adc dx, 0x0 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->bx);                    /* push bx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19801(cpu);                           /* call 195E:0221 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19767(cpu);                           /* call 195E:0187 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19801(cpu);                           /* call 195E:0221 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0E359(cpu);                           /* call 0x00D8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1972E(cpu);                           /* call 195E:014E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void load_sprite_from_file(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E281");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8); /* sub sp, 0x8 */
    stack_check(cpu, SEG_0D88);

    /* fp = open_file(filename, "rb") */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = DG_MODE_RB;                    /* mov ax, 0x3FBD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, ARG_NAME_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF));    /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_0D88, fn_196CF);       /* call open_file */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    set_bp16(cpu, LOCAL_FP_SEG, cpu->dx);    /* mov [bp-0x2], dx */
    set_bp16(cpu, LOCAL_FP_OFF, cpu->ax);    /* mov [bp-0x4], ax */

    /* Seek to file offset 6 and read the 4-byte table base offset */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax (SEEK_SET) */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->dx = 0x6;                           /* mov dx, 6 */
    push16(cpu, cpu->ax);                    /* push ax (offset hi = 0) */
    push16(cpu, cpu->dx);                    /* push dx (offset lo = 6) */
    push16(cpu, bp16(cpu, LOCAL_FP_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));    /* push word ss:[bp-0x4] */
    far_call(cpu, SEG_0D88, fn_19801);       /* call seek_file */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    push16(cpu, bp16(cpu, LOCAL_FP_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));    /* push word ss:[bp-0x4] */
    cpu->ax = 0x1;                           /* mov ax, 1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x4;                           /* mov ax, 4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_OFF_LO); /* lea ax, [bp-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_19767);       /* call read_file */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* Seek to base + (sprite_index << 2) and read the 4-byte record offset */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax (SEEK_SET) */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = bp16(cpu, ARG_INDEX);          /* mov ax, [bp+0xA] */
    cpu->cl = 0x2;                           /* mov cl, 2 */
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl);  /* shl ax, cl */
    cpu->dx = bp16(cpu, LOCAL_OFF_HI);       /* mov dx, [bp-0x6] */
    cpu->bx = bp16(cpu, LOCAL_OFF_LO);       /* mov bx, [bp-0x8] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    cpu->dx = flags_adc(cpu, cpu->dx, 0x0, 16);   /* adc dx, 0 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, bp16(cpu, LOCAL_FP_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));    /* push word ss:[bp-0x4] */
    far_call(cpu, SEG_0D88, fn_19801);       /* call seek_file */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    push16(cpu, bp16(cpu, LOCAL_FP_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));    /* push word ss:[bp-0x4] */
    cpu->ax = 0x1;                           /* mov ax, 1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x4;                           /* mov ax, 4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_OFF_LO); /* lea ax, [bp-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0D88, fn_19767);       /* call read_file */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* Seek to the record offset, load the sprite control record, and close */
    cpu->ax = logic16(cpu, 0);               /* xor ax, ax (SEEK_SET) */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, LOCAL_OFF_HI));    /* push word ss:[bp-0x6] */
    push16(cpu, bp16(cpu, LOCAL_OFF_LO));    /* push word ss:[bp-0x8] */
    push16(cpu, bp16(cpu, LOCAL_FP_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));    /* push word ss:[bp-0x4] */
    far_call(cpu, SEG_0D88, fn_19801);       /* call seek_file */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    push16(cpu, bp16(cpu, ARG_ENTRY_SEG));   /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_ENTRY_OFF));   /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, LOCAL_FP_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));    /* push word ss:[bp-0x4] */
    far_call(cpu, SEG_0D88, fn_0E359);       /* call load_sprite_control */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */

    push16(cpu, bp16(cpu, LOCAL_FP_SEG));    /* push word ss:[bp-0x2] */
    push16(cpu, bp16(cpu, LOCAL_FP_OFF));    /* push word ss:[bp-0x4] */
    far_call(cpu, SEG_0D88, fn_1972E);       /* call close_file */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0E281(CPU *cpu) { load_sprite_from_file(cpu); }

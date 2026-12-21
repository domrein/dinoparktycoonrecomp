/*
 * default_drive_is_remote.c - cleaned body of fn_2EA04 (linear 0x2EA04).
 *
 * Far, entry 2E79:0274 (called with push cs / near calls). No arguments.
 * 0x10 bytes of locals: a REGS block at [bp-0x10]. Stack check.
 *
 *   if DOS version (major ds:[0x7D], minor ds:[0x7E], stored by the
 *   startup from INT 21h AH=30h) is 3.00 or below 3.00: return 0
 *   regs.ax = 0x4409; regs.bx low byte = 0 (default drive)
 *   fn_02ACE(&regs, &regs)  (intdos: INT 21h AX=4409h, IOCTL check
 *                           block device remote)
 *   return 1 if regs.dx & 0x1000 (remote bit), else 0
 * Called from fn_2E79A's neighbours in the file library.
 *
 * The name default_drive_is_remote is inferred from behavior. fn_2EA04
 * is a one-line shim.
 *
 * src/recomp/fn_2EA04_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define FRAME_LOCALS       0x10
#define LOCAL_REGS         (-0x10) /* REGS: +0 ax, +2 bx, +4 cx, +6 dx */
#define LOCAL_REGS_AX_HI   (-0xF)
#define LOCAL_REGS_BX      (-0xE)
#define LOCAL_REGS_DX      (-0xA)
#define DOS_VERSION_MAJOR  0x7D
#define DOS_VERSION_MINOR  0x7E
#define REMOTE_BIT         0x1000


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EA04(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2EA04");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EA04_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EA04_000011:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_2EA04_00001F;  /* jne 0x001F */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7E), 0x0); /* cmp byte ds:[0x7E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2EA04_000026;   /* je 0x0026 */
// L_fn_2EA04_00001F:;
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
//     if (cc_ae(cpu)) goto L_fn_2EA04_00002C;  /* jae 0x002C */
// L_fn_2EA04_000026:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EA04_00002C:;
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xF), (uint8_t)(0x44)); /* mov byte ss:[bp+-0xF], 0x44 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint8_t)(0x9)); /* mov byte ss:[bp+-0x10], 0x9 */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint8_t)(0x0)); /* mov byte ss:[bp+-0xE], 0x0 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02ACE(cpu);                           /* call 0000:2ACE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) & 0x1000); /* test word ss:[bp+-0xA], 0x1000 */
//     if (cc_be(cpu)) goto L_fn_2EA04_000053;  /* jbe 0x0053 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_2EA04_000055;                  /* jmp 0x0055 */
// L_fn_2EA04_000053:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_2EA04_000055:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void default_drive_is_remote(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EA04");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0x10 */
    stack_check(cpu, SEG_2E79);

    /* IOCTL 4409h needs DOS 3.1 or later: return 0 for DOS 3.00 and
     * for any DOS below 3 */
    int too_old = 0;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DOS_VERSION_MAJOR), 0x3); /* cmp byte ds:[0x7D], 0x3 */
    if (cc_e(cpu)) {                         /* jne 0x001F */
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DOS_VERSION_MINOR), 0x0); /* cmp byte ds:[0x7E], 0x0 */
        too_old = cc_e(cpu);                 /* je 0x0026 */
    }
    if (!too_old) {
        flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DOS_VERSION_MAJOR), 0x3); /* cmp byte ds:[0x7D], 0x3 */
        too_old = !cc_ae(cpu);               /* jae 0x002C */
    }

    if (too_old) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    } else {
        /* REGS at [bp-0x10]: AX = 4409h, BL = 0 (default drive); the
         * other registers are left as they are on the stack */
        set_bp8(cpu, LOCAL_REGS_AX_HI, 0x44); /* mov byte ss:[bp+-0xF], 0x44 */
        set_bp8(cpu, LOCAL_REGS, 0x9);       /* mov byte ss:[bp+-0x10], 0x9 */
        set_bp8(cpu, LOCAL_REGS_BX, 0x0);    /* mov byte ss:[bp+-0xE], 0x0 */

        /* intdos(&regs, &regs): INT 21h AX=4409h, check block device remote */
        push16(cpu, cpu->ss);                /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_REGS)); /* lea ax, word ss:[bp+-0x10] */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ss);                /* push ss */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_2E79, fn_02ACE);    /* call 0000:2ACE */
        pop_args(cpu, 0x8);                  /* add sp, 0x8 */

        /* AX = 1 if DX bit 12 (remote) is set, else 0 */
        flags_logic16(cpu, bp16(cpu, LOCAL_REGS_DX) & REMOTE_BIT); /* test word ss:[bp+-0xA], 0x1000 */
        if (!cc_be(cpu))                     /* jbe 0x0053 */
            cpu->ax = (uint16_t)(0x1);       /* mov ax, 0x1 */
        else
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    }

    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2EA04(CPU *cpu) { default_drive_is_remote(cpu); }

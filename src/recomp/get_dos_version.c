/*
 * get_dos_version.c - cleaned body of fn_0D847 (linear 0x0D847).
 *
 * Far, entry 0C6A:11A7. No arguments. BP saved; 0x10 bytes of locals,
 * the register block for int86 at [bp-0x10]. Stack check. No direct
 * call, jump or data pointer to this entry was found in DINOPARK.EXE.
 *
 * Asks DOS for its version through fn_02A04 (int86): the input block
 * word [bp-0x10] = 0x3000 (AH = 30h, get DOS version), called as
 * fn_02A04(0x21, &block, &block). DOS returns the major version in AL
 * and the minor version in AH, which land in the low and high bytes of
 * [bp-0x10]. Returns AX = major * 100 + minor (signed imul by 0x64).
 *
 * The name get_dos_version is inferred from behavior. fn_0D847 is a
 * one-line shim.
 *
 * src/recomp/fn_0D847_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0D847(CPU *cpu)
// {
//     cpu->cs = SEG_0C6A;
//     RECOMP_ENTER("fn_0D847");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0D847_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0D847_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x3000)); /* mov word ss:[bp+-0x10], 0x3000 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10)); /* lea ax, word ss:[bp+-0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02A04(cpu);                           /* call 0000:2A04 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov al, byte ss:[bp+-0x10] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xF))); /* mov dl, byte ss:[bp+-0xF] */
//     cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_REGS   (-0x10)  /* int86 register block */
#define FRAME_LOCALS 0x10
#define DOS_GET_VERSION 0x3000 /* AX = 3000h: INT 21h AH=30h */

void get_dos_version(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D847");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS); /* sub sp, 0x10 */
    stack_check(cpu, SEG_0C6A);
    set_bp16(cpu, LOCAL_REGS, DOS_GET_VERSION); /* mov word ss:[bp+-0x10], 0x3000 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->bp + LOCAL_REGS); /* lea ax, word ss:[bp+-0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = 0x21;                          /* mov ax, 0x21 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0C6A, fn_02A04);        /* call 0000:2A04 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */
    cpu->al = bp8(cpu, LOCAL_REGS);          /* mov al, byte ss:[bp+-0x10] */
    cpu->ah = 0x0;                           /* mov ah, 0x0 */
    cpu->dx = 0x64;                          /* mov dx, 0x64 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->dl = bp8(cpu, LOCAL_REGS + 1);      /* mov dl, byte ss:[bp+-0xF] */
    cpu->dh = 0x0;                           /* mov dh, 0x0 */
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0D847: address shim for existing call sites. */
void fn_0D847(CPU *cpu) { get_dos_version(cpu); }

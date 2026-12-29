/*
 * clear_pen_record_marks.c - cleaned body of fn_17751 (linear 0x17751).
 *
 * Near call, entry 13C5:3B01. No arguments. Stack check. For CX = 0 while
 * CX < ds:[0x4524] (signed), clears word +8 of the 0xC-byte record at
 * ds:0x4458 + CX * 0xC (ds:[BX+0x4460]). Called from setup_park_screen
 * (fn_17777) and draw_pens_screen (fn_17257).
 *
 * The name clear_pen_record_marks is inferred from behavior. fn_17751 is a
 * one-line shim.
 *
 * src/recomp/fn_17751_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17751(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17751");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17751_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17751_00000B:;
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     goto L_fn_17751_00001F;                  /* jmp 0x001F */
// L_fn_17751_00000F:;
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4460), (uint16_t)(0x0)); /* mov word ds:[bx+0x4460], 0x0 */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
// L_fn_17751_00001F:;
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x4524)); /* cmp cx, word ds:[0x4524] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17751_00000F;   /* jl 0x000F */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void clear_pen_record_marks(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17751");
    stack_check(cpu, SEG_13C5);
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    for (;;) {
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x4524)); /* cmp cx, word ds:[0x4524] */
    RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl: leave the loop */
            break;
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4460), (uint16_t)(0x0)); /* mov word ds:[bx+0x4460], 0x0 */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    }
    far_return(cpu);                         /* retf */
}

/* 0x17751: address shim for existing call sites. */
void fn_17751(CPU *cpu) { clear_pen_record_marks(cpu); }

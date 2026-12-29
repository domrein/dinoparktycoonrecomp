/*
 * set_picture_header_size.c - cleaned body of fn_0E7C8 (linear 0x0E7C8).
 *
 * Far, entry 0D88:0F48; reached by near calls that push CS and 0xFFFF
 * from load_picture (fn_0E7F5, three sites) and draw_library_picture
 * (fn_0EC68). Arguments: far pointer to a picture header
 * ss:[bp+6]:[bp+8], width ss:[bp+0xA], height ss:[bp+0xC]. BP saved.
 * Stack check. Width and height are loaded into DX and CX before the
 * stack check.
 *
 * Writes the 4-byte picture header (width word, height word):
 *   - width != 0xFFFF: header[0] = width;
 *   - height != 0xFFFF: header[1] = height.
 * A value of 0xFFFF leaves that header word unchanged (load_picture
 * passes 0xFFFF for the width when its keep-width byte is set).
 *
 * The name set_picture_header_size is inferred from behavior. fn_0E7C8
 * is a one-line shim.
 *
 * src/recomp/fn_0E7C8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0E7C8(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0E7C8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0E7C8_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0E7C8_000014:;
//     flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0E7C8_00001F;   /* je 0x001F */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->dx)); /* mov word es:[bx], dx */
// L_fn_0E7C8_00001F:;
//     flags_cmp16(cpu, cpu->cx, 0xFFFF);       /* cmp cx, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0E7C8_00002B;   /* je 0x002B */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->cx)); /* mov word es:[bx+0x2], cx */
// L_fn_0E7C8_00002B:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_HDR_OFF  0x6   /* far pointer to the picture header */
#define ARG_WIDTH    0xA
#define ARG_HEIGHT   0xC

void set_picture_header_size(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0E7C8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->dx = bp16(cpu, ARG_WIDTH);          /* mov dx, word ss:[bp+0xA] */
    cpu->cx = bp16(cpu, ARG_HEIGHT);         /* mov cx, word ss:[bp+0xC] */
    stack_check(cpu, SEG_0D88);
    flags_cmp16(cpu, cpu->dx, 0xFFFF);       /* cmp dx, 0xFFFF */
    if (!cc_e(cpu)) {
        cpu->bx = bp16(cpu, ARG_HDR_OFF);    /* les bx, word ss:[bp+0x6] */
        cpu->es = bp16(cpu, ARG_HDR_OFF + 2);
        mem_write16(cpu, cpu->es, cpu->bx, cpu->dx); /* mov word es:[bx], dx */
    }
    flags_cmp16(cpu, cpu->cx, 0xFFFF);       /* cmp cx, 0xFFFF */
    if (!cc_e(cpu)) {
        cpu->bx = bp16(cpu, ARG_HDR_OFF);    /* les bx, word ss:[bp+0x6] */
        cpu->es = bp16(cpu, ARG_HDR_OFF + 2);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), cpu->cx); /* mov word es:[bx+0x2], cx */
    }
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0E7C8: address shim for existing call sites. */
void fn_0E7C8(CPU *cpu) { set_picture_header_size(cpu); }

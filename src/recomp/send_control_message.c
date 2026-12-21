/*
 * send_control_message.c - cleaned body of fn_135BA (linear 0x135BA).
 *
 * Far, entry 10AE:2ADA, 4 word arguments at ss:[bp+0x6..0xC]:
 * (control_id, message, param_lo, param_hi).
 * Looks control_id up with fn_1273E (find_dialog_control_index). If it is
 * not found (0xFFFF), returns DX:AX = the param pair (param_hi:param_lo)
 * unchanged. Otherwise builds the far pointer to the 22-byte control
 * record (ds:[0xA2D8] : ds:[0xA2D6] + index * 0x16 + 0x0E), keeps it in
 * [bp-0x4..-0x2], calls the control type's far handler at
 * ds:[type * 4 + 0x42A8] (DG_CTRLS; type is the record's first word) with
 * (record_off, record_seg, message, param_lo, param_hi), stores the
 * handler's DX:AX into ss:[bp+0xC..0xA], and returns it in DX:AX.
 * Same shape as set_control (dialog.c), which always sends message 0x35.
 *
 * Callers: fn_11C1D, fn_125DA (text_edit), fn_1280E (recomp_008.c),
 * fn_2954F (recomp_013.c), and the dispatch entry 0x135BA.
 *
 * The name send_control_message is inferred from behavior (no symbols or
 * debug info). fn_135BA is a one-line shim.
 *
 * src/recomp/fn_135BA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_135BA(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_135BA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_135BA_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_135BA_000012:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1273E(cpu);                           /* call 0xF184 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_135BA_00005D;   /* je 0x005D */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D8)); /* mov dx, word ds:[0xA2D8] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D6)); /* mov bx, word ds:[0xA2D6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xE)); /* add bx, 0xE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     { uint16_t _o=(uint16_t)(cpu->bx + 0x42A8); uint16_t _s=cpu->ds; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[bx+0x42A8] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->dx)); /* mov word ss:[bp+0xC], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xA], ax */
// L_fn_135BA_00005D:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x135BA. */
void send_control_message(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("send_control_message");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_10AE);

    push16(cpu, bp16(cpu, 0x6));
    far_call(cpu, SEG_10AE, fn_1273E);
    pop_args(cpu, 0x2);

    cpu->si = cpu->ax;
    flags_cmp16(cpu, cpu->si, 0xFFFF);
    if (!cc_e(cpu)) {
        cpu->dx = 0x16;
        imul16(cpu, cpu->dx);
        cpu->dx = mem_read16(cpu, cpu->ds, 0xA2D8);
        cpu->bx = mem_read16(cpu, cpu->ds, 0xA2D6);
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
        cpu->bx = flags_add16(cpu, cpu->bx, 0xE);
        set_bp16(cpu, -0x2, cpu->dx);
        set_bp16(cpu, -0x4, cpu->bx);

        push16(cpu, bp16(cpu, 0xC));
        push16(cpu, bp16(cpu, 0xA));
        push16(cpu, bp16(cpu, 0x8));
        push16(cpu, cpu->dx);
        push16(cpu, cpu->bx);

        cpu->es = bp16(cpu, -0x2);
        cpu->bx = mem_read16(cpu, cpu->es, cpu->bx);
        cpu->cl = 0x2;
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
        {
            uint16_t slot = (uint16_t)(cpu->bx + 0x42A8);
            push16(cpu, SEG_10AE);
            push16(cpu, 0xFFFF);
            dispatch_far(cpu,
                mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2)),
                mem_read16(cpu, cpu->ds, slot));
        }
        pop_args(cpu, 0xA);
        set_bp16(cpu, 0xC, cpu->dx);
        set_bp16(cpu, 0xA, cpu->ax);
    }

    cpu->dx = bp16(cpu, 0xC);
    cpu->ax = bp16(cpu, 0xA);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x135BA: address shim for existing call sites. */
void fn_135BA(CPU *cpu) { send_control_message(cpu); }

/*
 * show_dinomart_refund_icon.c - cleaned body of fn_24781 (linear 0x24781).
 *
 * Far, entry 234B:12D1. No arguments. Frame of 4 bytes: hotspot record far
 * pointer [bp-0x4]/[bp-0x2]. Called from setup_dinomart_screen (when byte
 * ds:[0x6872] != 0), refund_vegasaurus_selection and animate_dinomart_scene.
 *
 *   record = find_object_by_id(0x77)
 *   draw_shape_and_mark_dirty(0x47, 3, record.x, 0x7B, 0)
 *   draw_shape_clipped(0x47, 2, record.x, 0x7B, 0)
 *   update_hotspot(0x77, -1, -1, 0)
 *   byte ds:[0x6872] = 1
 *
 * Name inferred from behavior. fn_24781 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_24781(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24781");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24781_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24781_000011:;
//     cpu->ax = (uint16_t)(0x77);              /* mov ax, 0x77 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x77);              /* mov ax, 0x77 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write8(cpu, cpu->ds, 0x6872, (uint8_t)(0x1)); /* mov byte ds:[0x6872], 0x1 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_REC_SEG    (-0x2)
#define LOCAL_REC_OFF    (-0x4)
#define REFUND_HOTSPOT   0x77
#define REFUND_SHAPE     0x47
#define REFUND_Y         0x7B
#define REFUND_PENDING   0x6872

#define LES_LOCAL(off) { uint16_t _o = bp16(cpu, off); uint16_t _s = bp16(cpu, (off) + 2); cpu->bx = _o; cpu->es = _s; }

/* Linear 0x24781. */
void show_dinomart_refund_icon(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24781");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    stack_check(cpu, SEG_234B);

    cpu->ax = REFUND_HOTSPOT;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0BACC);        /* find_object_by_id */
    pop_args(cpu, 0x2);
    set_bp16(cpu, LOCAL_REC_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_REC_OFF, cpu->ax);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = REFUND_Y;
    push16(cpu, cpu->ax);
    LES_LOCAL(LOCAL_REC_OFF);
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
    cpu->al = 0x3;
    push16(cpu, cpu->ax);
    cpu->ax = REFUND_SHAPE;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0C392);        /* draw_shape_and_mark_dirty */
    pop_args(cpu, 0xA);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = REFUND_Y;
    push16(cpu, cpu->ax);
    LES_LOCAL(LOCAL_REC_OFF);
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    cpu->ax = REFUND_SHAPE;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_10224);        /* draw_shape_clipped */
    pop_args(cpu, 0xA);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = REFUND_HOTSPOT;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0BA53);        /* update_hotspot(0x77, -1, -1, 0) */
    pop_args(cpu, 0x8);
    mem_write8(cpu, cpu->ds, REFUND_PENDING, 0x1);

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x24781: address shim for existing call sites. */
void fn_24781(CPU *cpu) { show_dinomart_refund_icon(cpu); }

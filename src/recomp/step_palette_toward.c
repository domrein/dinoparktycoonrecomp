/*
 * step_palette_toward.c - cleaned body of fn_26707 (linear 0x26707).
 *
 * Far, entry 2619:0690; also reached by a near call from fn_267E8.
 * Arguments:
 *   ss:[bp+0x6]:[bp+0x8]   far pointer to the current palette
 *   ss:[bp+0xA]:[bp+0xC]   far pointer to the target palette
 *   ss:[bp+0xE]            first palette index
 *   ss:[bp+0x10]           last palette index
 *   ss:[bp+0x12]           step
 * SI and DI are saved. 0xC bytes of locals: [bp-2] difference, [bp-4] byte
 * count, [bp-8]/[bp-6] current pointer, [bp-0xC]/[bp-0xA] target pointer.
 * Stack check.
 *
 * One step of a palette fade: for each of the 3 * (last - first + 1)
 * component bytes of entries first..last, the current byte moves toward
 * the target byte by at most the step. Then set_palette_range(current,
 * first, last) uploads the range. AX = DI = byte count minus the number of
 * components that were already equal. Callers pass e.g.
 * (ds:0x9ABF, ds:0xBB44, 0x27, 0xEF, 1).
 *
 * The name step_palette_toward is inferred from behavior. fn_26707 is a one-line
 * shim.
 *
 * src/recomp/fn_26707_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_CUR_OFF    0x6     /* current palette far pointer: offset */
#define ARG_CUR_SEG    0x8     /* current palette far pointer: segment */
#define ARG_TGT_OFF    0xA     /* target palette far pointer: offset */
#define ARG_TGT_SEG    0xC     /* target palette far pointer: segment */
#define ARG_FIRST      0xE     /* first palette index */
#define ARG_LAST       0x10    /* last palette index */
#define ARG_STEP       0x12    /* maximum change per component */
#define LOCAL_DIFF     -0x2    /* target byte - current byte */
#define LOCAL_COUNT    -0x4    /* component bytes in the range */
#define LOCAL_CUR_SEG  -0x6
#define LOCAL_CUR_OFF  -0x8
#define LOCAL_TGT_SEG  -0xA
#define LOCAL_TGT_OFF  -0xC
#define FRAME_LOCALS   0xC


// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_26707(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_26707");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26707_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26707_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* sub ax, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0xC], bx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_26707_0000C0;                  /* jmp 0x00C0 */
// L_fn_26707_000059:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
//     cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_26707_000077;  /* jne 0x0077 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
//     goto L_fn_26707_0000B9;                  /* jmp 0x00B9 */
// L_fn_26707_000077:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_26707_00009E;  /* jge 0x009E */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* cmp ax, word ss:[bp+0x12] */
//     if (cc_ge(cpu)) goto L_fn_26707_00008E;  /* jge 0x008E */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(flags_sub8(cpu, 0, cpu->al)); /* neg al */
//     goto L_fn_26707_000091;                  /* jmp 0x0091 */
// L_fn_26707_00008E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov al, byte ss:[bp+0x12] */
// L_fn_26707_000091:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
//     cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
//     goto L_fn_26707_0000B9;                  /* jmp 0x00B9 */
// L_fn_26707_00009E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* cmp ax, word ss:[bp+0x12] */
//     if (cc_ge(cpu)) goto L_fn_26707_0000AB;  /* jge 0x00AB */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     goto L_fn_26707_0000AE;                  /* jmp 0x00AE */
// L_fn_26707_0000AB:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov al, byte ss:[bp+0x12] */
// L_fn_26707_0000AE:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
//     cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, cpu->al)); /* add dl, al */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
// L_fn_26707_0000B9:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xC] */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_26707_0000C0:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp si, word ss:[bp+-0x4] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_26707_000059;   /* jl 0x0059 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* push word ss:[bp+0x10] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_101F0(cpu);                           /* call 0F0B:1140 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void step_palette_toward(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_26707");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_2619);

    /* DI = byte count = 3 * (last - first) + 3 = 3 * (last - first + 1) */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_LAST)); /* mov ax, word ss:[bp+0x10] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, bp16(cpu, ARG_FIRST))); /* sub ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    cpu->dx = shl16(cpu, cpu->dx, 0x1);      /* shl dx, 0x1 */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
    set_bp16(cpu, LOCAL_COUNT, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */

    /* Local current pointer [bp-8] = current palette + 3 * first */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_FIRST)); /* mov ax, word ss:[bp+0xE] */
    cpu->ax = shl16(cpu, cpu->ax, 0x1);      /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, ARG_FIRST))); /* add ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(bp16(cpu, ARG_CUR_SEG)); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_CUR_OFF)); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    set_bp16(cpu, LOCAL_CUR_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    set_bp16(cpu, LOCAL_CUR_OFF, (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */

    /* Local target pointer [bp-0xC] = target palette + 3 * first */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_FIRST)); /* mov ax, word ss:[bp+0xE] */
    cpu->ax = shl16(cpu, cpu->ax, 0x1);      /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, bp16(cpu, ARG_FIRST))); /* add ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(bp16(cpu, ARG_TGT_SEG)); /* mov dx, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_TGT_OFF)); /* mov bx, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    set_bp16(cpu, LOCAL_TGT_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
    set_bp16(cpu, LOCAL_TGT_OFF, (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0xC], bx */

    /* For each component byte: move the current value toward the target by
     * at most the step; DI counts down once per component already equal */
    cpu->si = logic16(cpu, cpu->si ^ cpu->si); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, bp16(cpu, LOCAL_COUNT)); /* cmp si, word ss:[bp+-0x4] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x0059 */
            break;

        /* [bp-2] = target byte - current byte (unsigned bytes) */
        { uint16_t _o = bp16(cpu, LOCAL_TGT_OFF); uint16_t _s = bp16(cpu, LOCAL_TGT_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
        cpu->ah = (uint8_t)(0x0);            /* mov ah, 0x0 */
        { uint16_t _o = bp16(cpu, LOCAL_CUR_OFF); uint16_t _s = bp16(cpu, LOCAL_CUR_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
        cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
        cpu->dh = (uint8_t)(0x0);            /* mov dh, 0x0 */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        set_bp16(cpu, LOCAL_DIFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */

        flags_cmp16(cpu, bp16(cpu, LOCAL_DIFF), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
        if (cc_e(cpu)) {                     /* jne 0x0077 */
            cpu->di = dec16(cpu, cpu->di);   /* dec di */
        } else {
            flags_cmp16(cpu, bp16(cpu, LOCAL_DIFF), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
            if (cc_l(cpu)) {                 /* jge 0x009E: target below current */
                /* AL = min(-diff, step) */
                cpu->ax = (uint16_t)(bp16(cpu, LOCAL_DIFF)); /* mov ax, word ss:[bp+-0x2] */
                cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
                flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_STEP)); /* cmp ax, word ss:[bp+0x12] */
                if (cc_l(cpu))               /* jge 0x008E */
                    cpu->al = (uint8_t)(flags_sub8(cpu, 0, bp8(cpu, LOCAL_DIFF))); /* neg al */
                else
                    cpu->al = (uint8_t)(bp8(cpu, ARG_STEP)); /* mov al, byte ss:[bp+0x12] */
                /* current -= AL */
                { uint16_t _o = bp16(cpu, LOCAL_CUR_OFF); uint16_t _s = bp16(cpu, LOCAL_CUR_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
                cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
                cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, cpu->al)); /* sub dl, al */
                mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
            } else {
                /* target above current: AL = min(diff, step) */
                cpu->ax = (uint16_t)(bp16(cpu, LOCAL_DIFF)); /* mov ax, word ss:[bp+-0x2] */
                flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_STEP)); /* cmp ax, word ss:[bp+0x12] */
                if (cc_l(cpu))               /* jge 0x00AB */
                    cpu->al = (uint8_t)(bp8(cpu, LOCAL_DIFF)); /* mov al, byte ss:[bp+-0x2] */
                else
                    cpu->al = (uint8_t)(bp8(cpu, ARG_STEP)); /* mov al, byte ss:[bp+0x12] */
                /* current += AL */
                { uint16_t _o = bp16(cpu, LOCAL_CUR_OFF); uint16_t _s = bp16(cpu, LOCAL_CUR_SEG); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
                cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov dl, byte es:[bx] */
                cpu->dl = (uint8_t)(flags_add8(cpu, cpu->dl, cpu->al)); /* add dl, al */
                mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
            }
        }

        set_bp16(cpu, LOCAL_CUR_OFF, inc16(cpu, bp16(cpu, LOCAL_CUR_OFF))); /* inc word ss:[bp+-0x8] */
        set_bp16(cpu, LOCAL_TGT_OFF, inc16(cpu, bp16(cpu, LOCAL_TGT_OFF))); /* inc word ss:[bp+-0xC] */
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }

    /* Upload the updated range of the current palette */
    push16(cpu, bp16(cpu, ARG_LAST));         /* push word ss:[bp+0x10] */
    push16(cpu, bp16(cpu, ARG_FIRST));        /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_CUR_SEG));      /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_CUR_OFF));      /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_2619, set_palette_range); /* call 0F0B:1140 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */

    /* AX = components that were already equal, counted down from the count */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_26707(CPU *cpu) { step_palette_toward(cpu); }

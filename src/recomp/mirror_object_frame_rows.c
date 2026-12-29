/*
 * mirror_object_frame_rows.c - cleaned body of fn_1B1C4 (linear 0x1B1C4).
 *
 * Far, entry 1A4E:0CE4. No arguments. Frame of 0x14E bytes: a 320-byte
 * row buffer at [bp-0x14E], then locals: pixel count [bp-0xE] =
 * width * height, row offset [bp-0xC], frame index [bp-6], width [bp-8]
 * (object +0x9F), height [bp-0xA] (object +0xA1), far pointer to the
 * current object ds:0xA8F8 + ds:[0x580E] * 0xEA at [bp-4]. SI and DI
 * saved. Stack check. No direct call, jump or stored far pointer to this
 * entry was found in DINOPARK.EXE; it is in the dispatch table.
 *
 *   for frame = 0; frame < (signed byte) object[+0x99] (frame count); frame++:
 *     row offset = 0
 *     do:
 *       copy width bytes from frame bitmap (far pointer object[+4 + frame*4])
 *         + row offset into the buffer; buffer[width] = 0
 *       fn_0601A(ss:buffer)            (reverse the string in place)
 *       copy width bytes back from the buffer to the same place
 *       row offset += width
 *     while row offset < width * height (signed)
 *   AX = 0
 * Each row of every frame of the current object is reversed, i.e. the
 * frames are mirrored left-right (inferred).
 *
 * The name mirror_object_frame_rows is inferred from behavior. fn_1B1C4 is
 * a one-line shim.
 *
 * src/recomp/fn_1B1C4_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1B1C4(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1B1C4");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x14E)); /* sub sp, 0x14E */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1B1C4_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1B1C4_000014:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x580E)); /* mov ax, word ds:[0x580E] */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9F))); /* mov ax, word es:[bx+0x9F] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA1))); /* mov ax, word es:[bx+0xA1] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     goto L_fn_1B1C4_0000CF;                  /* jmp 0x00CF */
// L_fn_1B1C4_00004E:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1B1C4_00006F;                  /* jmp 0x006F */
// L_fn_1B1C4_000052:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)))); /* add bx, word ss:[bp+-0xC] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x14E), (uint8_t)(cpu->al)); /* mov byte ss:[bp+di+-0x14E], al */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1B1C4_00006F:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp di, word ss:[bp+-0x8] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1B1C4_000052;   /* jl 0x0052 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14E)); /* lea ax, word ss:[bp+-0x14E] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov bx, word ss:[bp+-0x8] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x0)); /* mov byte ss:[bx], 0x0 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0601A(cpu);                           /* call 0000:601A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1B1C4_0000B4;                  /* jmp 0x00B4 */
// L_fn_1B1C4_00008F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->di)); /* add dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* add dx, word es:[bx+0x4] */
//     cpu->bl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x14E))); /* mov bl, byte ss:[bp+di+-0x14E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _t = cpu->dx; cpu->dx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg dx, bx */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->dl)); /* mov byte es:[bx], dl */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1B1C4_0000B4:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp di, word ss:[bp+-0x8] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1B1C4_00008F;   /* jl 0x008F */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), cpu->ax))); /* add word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* cmp ax, word ss:[bp+-0xE] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1B1C4_00004E;   /* jl 0x004E */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x0)); /* mov word ss:[bp+-0xC], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
// L_fn_1B1C4_0000CF:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_le(cpu)) goto L_fn_1B1C4_0000E0;  /* jle 0x00E0 */
//     RECOMP_TICK(cpu);
//     goto L_fn_1B1C4_00004E;                  /* jmp 0x004E */
// L_fn_1B1C4_0000E0:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define CURRENT_OBJECT  0x580E
#define OBJECT_STRIDE   0xEA
#define OBJECT_BASE     0xA8F8
#define OBJ_FRAMES      0x04    /* far pointers to frame bitmaps, 4 bytes each */
#define OBJ_FRAME_COUNT 0x99
#define OBJ_WIDTH       0x9F
#define OBJ_HEIGHT      0xA1
#define LOCAL_BUFFER    -0x14E
#define LOCAL_PIXELS    -0xE
#define LOCAL_ROW       -0xC
#define LOCAL_HEIGHT    -0xA
#define LOCAL_WIDTH     -0x8
#define LOCAL_FRAME     -0x6
#define LOCAL_OBJ_OFF   -0x4

/* les bx, ss:[bp-4]: BX/ES = current object. */
static void les_object(CPU *cpu)
{
    cpu->bx = bp16(cpu, LOCAL_OBJ_OFF);
    cpu->es = bp16(cpu, LOCAL_OBJ_OFF + 2);
}

/* AX = frame index << 2. */
static void frame_slot_offset(CPU *cpu)
{
    cpu->ax = bp16(cpu, LOCAL_FRAME);        /* mov ax, word ss:[bp+-0x6] */
    cpu->cl = 0x2;                           /* mov cl, 0x2 */
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl);  /* shl ax, cl */
}

void mirror_object_frame_rows(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1B1C4");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x14E); /* sub sp, 0x14E */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1A4E);

    set_bp16(cpu, LOCAL_ROW, 0x0);           /* mov word ss:[bp+-0xC], 0x0 */
    cpu->ax = mem_read16(cpu, cpu->ds, CURRENT_OBJECT); /* mov ax, word ds:[0x580E] */
    cpu->dx = OBJECT_STRIDE;                 /* mov dx, 0xEA */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = flags_add16(cpu, cpu->ax, OBJECT_BASE); /* add ax, 0xA8F8 */
    set_bp16(cpu, LOCAL_OBJ_OFF + 2, cpu->ds); /* mov word ss:[bp+-0x2], ds */
    set_bp16(cpu, LOCAL_OBJ_OFF, cpu->ax);   /* mov word ss:[bp+-0x4], ax */
    les_object(cpu);                         /* les bx, word ss:[bp+-0x4] */
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_WIDTH)); /* mov ax, word es:[bx+0x9F] */
    set_bp16(cpu, LOCAL_WIDTH, cpu->ax);     /* mov word ss:[bp+-0x8], ax */
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_HEIGHT)); /* mov ax, word es:[bx+0xA1] */
    set_bp16(cpu, LOCAL_HEIGHT, cpu->ax);    /* mov word ss:[bp+-0xA], ax */
    cpu->ax = bp16(cpu, LOCAL_WIDTH);        /* mov ax, word ss:[bp+-0x8] */
    imul16(cpu, bp16(cpu, LOCAL_HEIGHT));    /* imul word ss:[bp+-0xA] */
    set_bp16(cpu, LOCAL_PIXELS, cpu->ax);    /* mov word ss:[bp+-0xE], ax */
    set_bp16(cpu, LOCAL_FRAME, 0x0);         /* mov word ss:[bp+-0x6], 0x0 */

    for (;;) {
        /* while frame < frame count (signed byte, sign-extended) */
        les_object(cpu);                     /* les bx, word ss:[bp+-0x4] */
        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAME_COUNT)); /* mov al, byte es:[bx+0x99] */
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
        flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_FRAME)); /* cmp ax, word ss:[bp+-0x6] */
        if (cc_le(cpu))                      /* jle 0x00E0 */
            break;
        RECOMP_TICK(cpu);

        do {
            /* Copy one row into the buffer. */
            cpu->di = logic16(cpu, (uint16_t)(cpu->di ^ cpu->di)); /* xor di, di */
            for (;;) {
                flags_cmp16(cpu, cpu->di, bp16(cpu, LOCAL_WIDTH)); /* cmp di, word ss:[bp+-0x8] */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu))              /* jl 0x0052 */
                    break;
                frame_slot_offset(cpu);
                les_object(cpu);             /* les bx, word ss:[bp+-0x4] */
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
                cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAMES)); /* les bx, word es:[bx+0x4] */
                cpu->es = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAMES + 2));
                cpu->bx = cpu->ax;
                cpu->bx = flags_add16(cpu, cpu->bx, bp16(cpu, LOCAL_ROW)); /* add bx, word ss:[bp+-0xC] */
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->di); /* add bx, di */
                cpu->al = mem_read8(cpu, cpu->es, cpu->bx); /* mov al, byte es:[bx] */
                mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + LOCAL_BUFFER), cpu->al); /* mov byte ss:[bp+di+-0x14E], al */
                cpu->di = inc16(cpu, cpu->di); /* inc di */
            }
            cpu->ax = (uint16_t)(cpu->bp + LOCAL_BUFFER); /* lea ax, word ss:[bp+-0x14E] */
            cpu->bx = bp16(cpu, LOCAL_WIDTH); /* mov bx, word ss:[bp+-0x8] */
            cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
            mem_write8(cpu, cpu->ss, cpu->bx, 0x0); /* mov byte ss:[bx], 0x0 */
            push16(cpu, cpu->ss);            /* push ss */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1A4E, fn_0601A); /* call 0000:601A reverse string */
            pop_args(cpu, 0x4);              /* add sp, 0x4 */

            /* Copy the reversed row back. */
            cpu->di = logic16(cpu, (uint16_t)(cpu->di ^ cpu->di)); /* xor di, di */
            for (;;) {
                flags_cmp16(cpu, cpu->di, bp16(cpu, LOCAL_WIDTH)); /* cmp di, word ss:[bp+-0x8] */
                RECOMP_TICK(cpu);
                if (!cc_l(cpu))              /* jl 0x008F */
                    break;
                frame_slot_offset(cpu);
                les_object(cpu);             /* les bx, word ss:[bp+-0x4] */
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
                cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAMES + 2)); /* mov ax, word es:[bx+0x6] */
                cpu->dx = bp16(cpu, LOCAL_ROW); /* mov dx, word ss:[bp+-0xC] */
                cpu->dx = flags_add16(cpu, cpu->dx, cpu->di); /* add dx, di */
                cpu->dx = flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + OBJ_FRAMES))); /* add dx, word es:[bx+0x4] */
                cpu->bl = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di + LOCAL_BUFFER)); /* mov bl, byte ss:[bp+di+-0x14E] */
                cpu->es = cpu->ax;           /* mov es, ax */
                { uint16_t t = cpu->dx; cpu->dx = cpu->bx; cpu->bx = t; } /* xchg dx, bx */
                mem_write8(cpu, cpu->es, cpu->bx, cpu->dl); /* mov byte es:[bx], dl */
                cpu->di = inc16(cpu, cpu->di); /* inc di */
            }
            cpu->ax = bp16(cpu, LOCAL_WIDTH); /* mov ax, word ss:[bp+-0x8] */
            set_bp16(cpu, LOCAL_ROW, flags_add16(cpu, bp16(cpu, LOCAL_ROW), cpu->ax)); /* add word ss:[bp+-0xC], ax */
            cpu->ax = bp16(cpu, LOCAL_ROW);  /* mov ax, word ss:[bp+-0xC] */
            flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_PIXELS)); /* cmp ax, word ss:[bp+-0xE] */
            RECOMP_TICK(cpu);
        } while (cc_l(cpu));                 /* jl 0x004E */

        set_bp16(cpu, LOCAL_ROW, 0x0);       /* mov word ss:[bp+-0xC], 0x0 */
        set_bp16(cpu, LOCAL_FRAME, inc16(cpu, bp16(cpu, LOCAL_FRAME))); /* inc word ss:[bp+-0x6] */
    }

    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1B1C4: address shim for existing call sites. */
void fn_1B1C4(CPU *cpu) { mirror_object_frame_rows(cpu); }

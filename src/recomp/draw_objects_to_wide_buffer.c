/*
 * draw_objects_to_wide_buffer.c - cleaned body of fn_1CA93 (linear 0x1CA93).
 *
 * Far, entry 1B5D:14C3. Callers: fn_1BA8F (direct) and fn_1C6F8 (tail
 * call).
 *
 * Sets the plane stride to 0x280 (640), then for each object i below
 * ds:[0x589A], except i == 4: the record at ds:0x585E + i * 10 holds
 * +0 picture A, +2 picture B, +4 x, +6 y, +8 selector (nonzero picks A).
 * It draws fn_10224(picture, 2, x, y, 0), then marks the area dirty with
 * fn_0C33E(x, y, width, height), where width (word +0) and height (byte
 * +2) come from the 25-byte picture record at far ds:[0x97F9] + picture *
 * 0x19. Finally it sets the stride back to 0x140 (320).
 *
 * Locals: [bp-4]/[bp-2] far pointer to the picture record. The record
 * offset is recomputed with imul si, 10 before each access, as the lift
 * does.
 *
 * The name draw_objects_to_wide_buffer is inferred from behavior (no symbols or debug info).
 * fn_1CA93 is a one-line shim.
 *
 * src/recomp/fn_1CA93_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1CA93(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1CA93");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1CA93_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1CA93_000013:;
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1CA93_0000C9;                  /* jmp 0x00C9 */
// L_fn_1CA93_000024:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_ne(cpu)) goto L_fn_1CA93_00002C;  /* jne 0x002C */
//     goto L_fn_1CA93_0000C8;                  /* jmp 0x00C8 */
// L_fn_1CA93_00002C:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5866)), 0x0); /* cmp word ds:[bx+0x5866], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1CA93_00004B;   /* je 0x004B */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x585E))); /* mov ax, word ds:[bx+0x585E] */
//     goto L_fn_1CA93_000058;                  /* jmp 0x0058 */
// L_fn_1CA93_00004B:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5860))); /* mov ax, word ds:[bx+0x5860] */
// L_fn_1CA93_000058:;
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov dx, word ds:[0x97FB] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5864))); /* push word ds:[bx+0x5864] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5862))); /* push word ds:[bx+0x5862] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5864))); /* push word ds:[bx+0x5864] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5862))); /* push word ds:[bx+0x5862] */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1CA93_0000C8:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1CA93_0000C9:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x589A)); /* cmp si, word ds:[0x589A] */
//     if (cc_ge(cpu)) goto L_fn_1CA93_0000D2;  /* jge 0x00D2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_1CA93_000024;                  /* jmp 0x0024 */
// L_fn_1CA93_0000D2:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* BX = SI * 10 (imul; AX, DX and flags as the lift). */
static void object_offset(CPU *cpu)
{
    cpu->ax = cpu->si;
    cpu->dx = 0xA;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
}

static uint16_t object_word(CPU *cpu, uint16_t field)
{
    object_offset(cpu);
    return mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x585E + field));
}

static void set_stride(CPU *cpu, uint16_t width)
{
    cpu->ax = width;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1B5D, fn_0B099);        /* set_plane_stride */
    pop_args(cpu, 0x2);
}

void draw_objects_to_wide_buffer(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("draw_objects_to_wide_buffer");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_1B5D);
    set_stride(cpu, WORLD_W);                          /* screen: WORLD_W 640 stride */

    for (cpu->si = and16(cpu, cpu->si, 0);; cpu->si = inc16(cpu, cpu->si)) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x589A));
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);
        flags_cmp16(cpu, cpu->si, 0x4);
        if (cc_e(cpu))
            continue;                              /* object 4 is skipped */

        /* Picture: A when the selector (+8) is nonzero, else B. */
        flags_cmp16(cpu, object_word(cpu, 0x8), 0x0);
        cpu->ax = !cc_e(cpu) ? object_word(cpu, 0x0) : object_word(cpu, 0x2);
        cpu->di = cpu->ax;
        /* [bp-4] = far ds:[0x97F9] + picture * 0x19 */
        cpu->dx = 0x19;
        imul16(cpu, cpu->dx);
        cpu->dx = mem_read16(cpu, cpu->ds, 0x97FB);
        cpu->bx = mem_read16(cpu, cpu->ds, 0x97F9);
        cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
        set_bp16(cpu, -0x2, cpu->dx);
        set_bp16(cpu, -0x4, cpu->bx);

        /* fn_10224(picture, 2, x, y, 0) */
        cpu->ax = and16(cpu, cpu->ax, 0);          /* xor ax, ax */
        push16(cpu, cpu->ax);
        push16(cpu, object_word(cpu, 0x6));
        push16(cpu, object_word(cpu, 0x4));
        cpu->ax = 0x2;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->di);
        far_call(cpu, SEG_1B5D, fn_10224);
        pop_args(cpu, 0xA);

        /* fn_0C33E(x, y, width, height): mark the area dirty. */
        cpu->bx = bp16(cpu, -0x4);
        cpu->es = bp16(cpu, -0x2);
        cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
        cpu->ah = 0x0;
        push16(cpu, cpu->ax);
        push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
        push16(cpu, object_word(cpu, 0x6));
        push16(cpu, object_word(cpu, 0x4));
        far_call(cpu, SEG_1B5D, fn_0C33E);
        pop_args(cpu, 0x8);
    }

    set_stride(cpu, SCREEN_W);                          /* screen: SCREEN_W 320 stride reset */
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_1CA93(CPU *cpu) { draw_objects_to_wide_buffer(cpu); }

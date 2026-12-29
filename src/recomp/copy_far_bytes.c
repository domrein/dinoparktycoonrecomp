/*
 * copy_far_bytes (inferred) - linear 0x0ACC7 (091D:1AF7).
 *
 * Far call. Saves BP, ES, SI, DI, DS. Sets DS = ES = 0x3020 (DGROUP).
 * Arguments:
 *   ss:[bp+0x6]   source far pointer
 *   ss:[bp+0xA]   destination far pointer
 *   ss:[bp+0xE], ss:[bp+0x10]  not read
 *   ss:[bp+0x12]  byte count
 *
 * No direct call, slot or data pointer to this entry was found in
 * DINOPARK.EXE.
 *
 * Copies the count bytes from source to destination with rep movsb (pointers
 * not normalized, honors DF). Quirk kept from the original: after the copy
 * the saved BP is popped before AX is loaded from ss:[bp+0x12], so AX is
 * ss:[caller bp + 0x12], not the count argument. DX = 0.
 */
#include "clean_ops.h"

#define DGROUP_SEG   0x3020


/* Normalize es:di: es += (di & 0xFFF0) >> 4; di &= 0xF (flags as the lift). */
#define NORM_ES_DI(cpu) do { \
    (cpu)->ax = (cpu)->di; \
    (cpu)->ax = and16(cpu, (cpu)->ax, 0xFFF0); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->bx = (cpu)->es; \
    (cpu)->ax = flags_add16(cpu, (cpu)->ax, (cpu)->bx); \
    (cpu)->es = (cpu)->ax; \
    (cpu)->di = and16(cpu, (cpu)->di, 0xF); \
} while (0)

/* Normalize ds:si the same way. */
#define NORM_DS_SI(cpu) do { \
    (cpu)->ax = (cpu)->si; \
    (cpu)->ax = and16(cpu, (cpu)->ax, 0xFFF0); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->ax = shr16(cpu, (cpu)->ax, 1); \
    (cpu)->bx = (cpu)->ds; \
    (cpu)->ax = flags_add16(cpu, (cpu)->ax, (cpu)->bx); \
    (cpu)->ds = (cpu)->ax; \
    (cpu)->si = and16(cpu, (cpu)->si, 0xF); \
} while (0)

/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0ACC7(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0ACC7");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xA] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov cx, word ss:[bp+0x12] */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     cpu->dx = (uint16_t)(0x0);               /* mov dx, 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_SRC      0x6
#define ARG_DST      0xA
#define ARG_COUNT    0x12

/* Linear 0x0ACC7. */
void copy_far_bytes(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0ACC7");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    cpu->ax = DGROUP_SEG;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    /* Copy CX bytes from ds:si to es:di (pointers not normalized). */
    cpu->si = bp16(cpu, ARG_SRC);
    cpu->ds = bp16(cpu, ARG_SRC + 2);
    cpu->di = bp16(cpu, ARG_DST);
    cpu->es = bp16(cpu, ARG_DST + 2);
    cpu->cx = bp16(cpu, ARG_COUNT);
    while (cpu->cx != 0) {
        cpu->cx--;
        movsb(cpu);
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    /* Quirk: BP is the caller's BP again, so this reads ss:[caller bp + 0x12],
     * not the count argument at ss:[entry bp + 0x12]. */
    cpu->ax = bp16(cpu, ARG_COUNT);
    cpu->dx = 0x0;
    far_return(cpu);
}

/* 0x0ACC7: address shim for existing call sites. */
void fn_0ACC7(CPU *cpu) { copy_far_bytes(cpu); }

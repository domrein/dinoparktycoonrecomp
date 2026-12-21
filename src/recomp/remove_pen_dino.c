/*
 * remove_pen_dino.c - cleaned body of fn_2C75E (linear 0x2C75E).
 *
 * Far, entry 28FF:376E; also reached by near calls that push CS and
 * 0xFFFF. One word argument: ss:[bp+6] pen slot. BP and SI saved; 8
 * bytes of locals: far pointer to the pen record ds:0x4384 + slot*0x14
 * at [bp-4], far pointer to its saved copy ds:0xB91C + slot*0x14 at
 * [bp-8]. Stack check.
 *
 * Removes one dinosaur from a pen:
 *   pen[+0x10]--; saved[+0x10]--        (dino counts)
 *   if pen[+0x10] == 0:   pen[+0x12] = 0;   pen[+0xE] = -1 (no species)
 *   if saved[+0x10] == 0: saved[+0x12] = 0; saved[+0xE] = -1
 *   if word ds:[0x685E] != 0: draw_land_slot fn_1D253(slot)
 * Called from carnivore_eats_neighbour, remove_escaped_pen_dinos,
 * disaster_events, daily_random_events and end_quarter.
 *
 * The name remove_pen_dino is inferred from behavior. fn_2C75E is a
 * one-line shim.
 *
 * src/recomp/fn_2C75E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_2C75E(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2C75E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2C75E_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2C75E_000015:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4384)); /* add ax, 0x4384 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB91C)); /* add ax, 0xB91C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x10] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x10] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2C75E_000059;  /* jne 0x0059 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xE], 0xFFFF */
// L_fn_2C75E_000059:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_2C75E_00006F;  /* jne 0x006F */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xE], 0xFFFF */
// L_fn_2C75E_00006F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2C75E_00007F;   /* je 0x007F */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D253(cpu);                           /* call 1D0A:01B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2C75E_00007F:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_SLOT           0x6
#define LOCAL_PEN_SEG      (-0x2)
#define LOCAL_PEN_OFF      (-0x4)
#define LOCAL_SAVED_SEG    (-0x6)
#define LOCAL_SAVED_OFF    (-0x8)
#define FRAME_LOCALS       0x8
#define PEN_TABLE          0x4384   /* 0x14-byte pen records */
#define SAVED_PEN_TABLE    0xB91C   /* saved copy of the pen records */
#define PEN_RECORD_SIZE    0x14
#define PEN_SPECIES        0xE      /* word: species, -1 = none */
#define PEN_DINO_COUNT     0x10     /* word */
#define PEN_FIELD_12       0x12     /* word */
#define DG_LAND_SCREEN     0x685E   /* word: nonzero while the land screen is up */

/* les bx, ss:[bp+off] */
#define LES_BX_BP(cpu, off) \
    do { \
        cpu->bx = bp16(cpu, off); \
        cpu->es = bp16(cpu, (off) + 2); \
    } while (0)

void remove_pen_dino(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C75E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(bp16(cpu, ARG_SLOT)); /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_28FF);

    /* [bp-4] = ds : 0x4384 + slot * 0x14; [bp-8] = ds : 0xB91C + slot * 0x14 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(PEN_RECORD_SIZE);   /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, PEN_TABLE)); /* add ax, 0x4384 */
    set_bp16(cpu, LOCAL_PEN_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    set_bp16(cpu, LOCAL_PEN_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(PEN_RECORD_SIZE);   /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SAVED_PEN_TABLE)); /* add ax, 0xB91C */
    set_bp16(cpu, LOCAL_SAVED_SEG, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    set_bp16(cpu, LOCAL_SAVED_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */

    /* Decrement both dino counts. */
    LES_BX_BP(cpu, LOCAL_PEN_OFF);           /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_DINO_COUNT), dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_DINO_COUNT)))); /* dec word es:[bx+0x10] */
    LES_BX_BP(cpu, LOCAL_SAVED_OFF);         /* les bx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_DINO_COUNT), dec16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_DINO_COUNT)))); /* dec word es:[bx+0x10] */

    /* An emptied pen loses its species. */
    LES_BX_BP(cpu, LOCAL_PEN_OFF);           /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_DINO_COUNT)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
    if (cc_e(cpu)) {                         /* jne 0x0059 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_SPECIES), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xE], 0xFFFF */
    }
    LES_BX_BP(cpu, LOCAL_SAVED_OFF);         /* les bx, word ss:[bp+-0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_DINO_COUNT)), 0x0); /* cmp word es:[bx+0x10], 0x0 */
    if (cc_e(cpu)) {                         /* jne 0x006F */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_FIELD_12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + PEN_SPECIES), (uint16_t)(0xFFFF)); /* mov word es:[bx+0xE], 0xFFFF */
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_LAND_SCREEN), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (!cc_e(cpu)) {                        /* je 0x007F */
        push16(cpu, cpu->si);                /* push si */
        far_call(cpu, SEG_28FF, fn_1D253);   /* call 1D0A:01B3 */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2C75E(CPU *cpu) { remove_pen_dino(cpu); }

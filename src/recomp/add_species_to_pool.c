/*
 * add_species_to_pool.c - cleaned body of fn_2D772 (linear 0x2D772).
 *
 * Far (retf), entry 28FF:4782. Argument: species [bp+6]. Stack check.
 * Called three times by setup_auction_scene (fn_2873B).
 *
 * If the signed count ds:[0x6FDC] < 25, pool[count] = species (ds:0xBF65 +
 * 2 * count) and count++. A full pool ignores the species.
 *
 * The name add_species_to_pool is inferred from behavior.
 *
 * fn_2D772 is a one-line shim.
 *
 * src/recomp/fn_2D772_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_SPECIES 0x6
#define POOL_COUNT  0x6FDC   /* number of species in the pool */
#define POOL        0xBF65   /* word array of species (bx-0x409B) */
#define POOL_MAX    0x19     /* 25 entries */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2D772(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D772");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D772_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D772_00000E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FDC), 0x19); /* cmp word ds:[0x6FDC], 0x19 */
//     if (cc_ge(cpu)) goto L_fn_2D772_000026;  /* jge 0x0026 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FDC)); /* mov bx, word ds:[0x6FDC] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x409B), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x409B], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FDC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FDC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FDC] */
// L_fn_2D772_000026:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void add_species_to_pool(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D772");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_28FF);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, POOL_COUNT), POOL_MAX); /* cmp word ds:[0x6FDC], 0x19 */
    if (cc_l(cpu)) {                         /* jge 0x0026 */
        cpu->bx = mem_read16(cpu, cpu->ds, POOL_COUNT); /* mov bx, word ds:[0x6FDC] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1);   /* shl bx, 0x1 */
        cpu->ax = bp16(cpu, ARG_SPECIES);    /* mov ax, word ss:[bp+0x6] */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + POOL), cpu->ax); /* mov word ds:[bx+-0x409B], ax */
        mem_write16(cpu, cpu->ds, POOL_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, POOL_COUNT))); /* inc word ds:[0x6FDC] */
    }
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x2D772: address shim for existing call sites. */
void fn_2D772(CPU *cpu) { add_species_to_pool(cpu); }

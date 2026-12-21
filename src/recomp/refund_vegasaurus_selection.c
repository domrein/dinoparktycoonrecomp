/*
 * refund_vegasaurus_selection.c - cleaned body of fn_251CE (linear 0x251CE).
 *
 * Far, entry 234B:211E. No arguments, no frame.
 *
 * 1. ds:0xBB14 = DG_SCROLL (ds:0x3DEE) + SCREEN_W + 1, and ds:0xBB18 =
 *    that minus 1 (so DG_SCROLL + SCREEN_W). SCREEN_W is the widescreen
 *    viewport width; the original constant is 0x141. These are the right
 *    edge values used by the dino shop hit tests (inferred role).
 * 2. Call fn_08C17.
 * 3. If the selected species ds:0x68A5 is 0x13 (19, Vegasaurus):
 *    - near-call fn_24781;
 *    - add the species price (int32 at ds:0x4550 + index * 0x1A, the
 *      +0x16 price field of the 0x1A-byte species table at ds:0x453A) to
 *      working cash ds:0xBAD4 / ds:0xBAD6. The index is re-read from
 *      ds:0x68A5 after fn_24781;
 *    - call fn_0C2EF (redraws the cash display, inferred).
 *
 * Callers: fn_25216 (dino shop, recomp_012.c) when ds:0xBB1A != 0xFFFF,
 * and the dispatch entry 0x251CE. The balance survey lists it with the
 * refund/sell readers of the species price.
 *
 * The name refund_vegasaurus_selection is inferred from behavior.
 * fn_251CE is a one-line shim.
 *
 * src/recomp/fn_251CE_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "screen.h"

#define DG_SCROLL          0x3DEE   /* park scroll, 0..SCROLL_MAX */
#define RIGHT_EDGE_PLUS1   0xBB14
#define RIGHT_EDGE         0xBB18
#define SELECTED_SPECIES   0x68A5
#define VEGASAURUS         0x13     /* species index 19 */
#define SPECIES_PRICE_LO   0x4550   /* species[i].price, int32; stride 0x1A */
#define SPECIES_PRICE_HI   0x4552
#define SPECIES_STRIDE     0x1A
#define WORKING_CASH_LO    0xBAD4   /* int32 working cash */
#define WORKING_CASH_HI    0xBAD6

// Old lifted code, kept for review:
//
// void fn_251CE(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_251CE");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_251CE_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_251CE_00000B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, (uint16_t)(SCREEN_W + 1))); /* add ax, 0x141 */
//     mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB14], ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB18], ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08C17(cpu);                           /* call 0862:05F7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
//     if (cc_ne(cpu)) goto L_fn_251CE_000047;  /* jne 0x0047 */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24781(cpu);                           /* call 0xF5B3 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
//     cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
//     mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
//     mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
// L_fn_251CE_000047:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x251CE. */
void refund_vegasaurus_selection(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_251CE");
    stack_check(cpu, SEG_234B);

    /* Right-edge values from the scroll position. */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = flags_add16(cpu, cpu->ax, (uint16_t)(SCREEN_W + 1)); /* add ax, 0x141 */
    mem_write16(cpu, cpu->ds, RIGHT_EDGE_PLUS1, cpu->ax); /* mov word ds:[0xBB14], ax */
    { int c = cf(cpu); cpu->ax = flags_sub16(cpu, cpu->ax, 1); cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF)); } /* dec ax */
    mem_write16(cpu, cpu->ds, RIGHT_EDGE, cpu->ax); /* mov word ds:[0xBB18], ax */

    far_call(cpu, SEG_234B, fn_08C17);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_SPECIES), VEGASAURUS); /* cmp word ds:[0x68A5], 0x13 */
    if (cc_e(cpu)) {
        push16(cpu, SEG_234B);                   /* push cs */
        near_call(cpu, fn_24781);

        /* BX = species index * 0x1A (low word of the signed product). */
        cpu->ax = mem_read16(cpu, cpu->ds, SELECTED_SPECIES); /* mov ax, word ds:[0x68A5] */
        cpu->dx = SPECIES_STRIDE;                /* mov dx, 0x1A */
        imul16(cpu, cpu->dx);                    /* imul dx */
        cpu->bx = cpu->ax;                       /* mov bx, ax */

        /* working cash += species price */
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_HI)); /* mov ax, word ds:[bx+0x4552] */
        cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SPECIES_PRICE_LO)); /* mov dx, word ds:[bx+0x4550] */
        mem_write16(cpu, cpu->ds, WORKING_CASH_LO, flags_add16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), cpu->dx)); /* add word ds:[0xBAD4], dx */
        mem_write16(cpu, cpu->ds, WORKING_CASH_HI, flags_adc(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), cpu->ax, 16)); /* adc word ds:[0xBAD6], ax */

        far_call(cpu, SEG_234B, fn_0C2EF);
    }
    far_return(cpu);
}

/* 0x251CE: address shim for existing call sites. */
void fn_251CE(CPU *cpu) { refund_vegasaurus_selection(cpu); }

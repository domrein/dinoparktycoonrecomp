/*
 * update_buy_icon_state.c - cleaned body of fn_234B8 (linear 0x234B8).
 *
 * Far, entry 202C:31F8. Arguments: ss:[bp+6]:[bp+8] int32 price.
 * Frame of 2 bytes: affordable [bp-0x2]. SI (result) saved. Returns AX =
 * 1 when the price can be paid. Called from the store screen
 * (store_screen_handler, refresh_store_tab, blink_store_selection).
 *
 *   affordable = price <= working cash ds:[0xBAD4]/[0xBAD6] (signed 32-bit)
 *   if (signed char) ds:[0x6866] != affordable:
 *     set_icon_state(9, affordable); ds:[0x6866] = affordable
 *
 * Name inferred from behavior. fn_234B8 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_234B8(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_234B8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_234B8_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_234B8_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
//     if (cc_l(cpu)) goto L_fn_234B8_00002F;   /* jl 0x002F */
//     if (cc_g(cpu)) goto L_fn_234B8_000026;   /* jg 0x0026 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
//     if (cc_be(cpu)) goto L_fn_234B8_00002F;  /* jbe 0x002F */
// L_fn_234B8_000026:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_234B8_000037;                  /* jmp 0x0037 */
// L_fn_234B8_00002F:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
// L_fn_234B8_000037:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x6866)); /* mov al, byte ds:[0x6866] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_234B8_000055;   /* je 0x0055 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     mem_write8(cpu, cpu->ds, 0x6866, (uint8_t)(cpu->al)); /* mov byte ds:[0x6866], al */
// L_fn_234B8_000055:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_PRICE_LO     0x6
#define ARG_PRICE_HI     0x8
#define LOCAL_AFFORD     (-0x2)
#define CASH_LO          0xBAD4   /* int32 working cash */
#define CASH_HI          0xBAD6
#define BUY_ICON_STATE   0x6866   /* signed byte: last state given to icon 9 */
#define ICON_BUY         0x9

/* Linear 0x234B8. */
void update_buy_icon_state(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_234B8");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_202C);

    /* affordable = price <= working cash (signed 32-bit). */
    int affordable;
    cpu->ax = bp16(cpu, ARG_PRICE_HI);
    cpu->dx = bp16(cpu, ARG_PRICE_LO);
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CASH_HI));
    if (cc_l(cpu)) {
        affordable = 1;
    } else {
        affordable = 0;
        if (!cc_g(cpu)) {
            flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CASH_LO));
            affordable = cc_be(cpu);
        }
    }
    if (affordable) {
        set_bp16(cpu, LOCAL_AFFORD, 0x1);
        cpu->si = 0x1;
    } else {
        set_bp16(cpu, LOCAL_AFFORD, 0x0);
        cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    }

    cpu->al = mem_read8(cpu, cpu->ds, BUY_ICON_STATE);
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_AFFORD));
    if (!cc_e(cpu)) {
        push16(cpu, bp16(cpu, LOCAL_AFFORD));
        cpu->ax = ICON_BUY;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_202C, fn_0BF31);    /* set_icon_state(9, affordable) */
        pop_args(cpu, 0x4);
        cpu->al = bp8(cpu, LOCAL_AFFORD);
        mem_write8(cpu, cpu->ds, BUY_ICON_STATE, cpu->al);
    }
    cpu->ax = cpu->si;

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x234B8: address shim for existing call sites. */
void fn_234B8(CPU *cpu) { update_buy_icon_state(cpu); }

/*
 * food_purchase_affordability.c - cleaned body of fn_1F6A5 (linear 0x1F6A5).
 *
 * Far, entry 1D0A:2605. One argument: ss:[bp+0x6] (a byte, the picture
 * map / page passed on to fn_0C392; AH is whatever the caller left).
 * No frame. Reached by fall-through from the data after fn_1F5FF and
 * through dispatch entry 0x1F6A5.
 *
 * Food shop selection (inferred):
 *   ds:0x5EE1  food page (0 meats, 1 plants, 2 seeds)
 *   ds:0x5EDF  food item on that page, 0xFFFF = none
 *   ds:0x5EB9  int16 food prices [page][item], index page*3 + item
 *   ds:0x6F94  int16 food stock [page][item]
 *   ds:0xB9E4  int16 copy of the food stock (pending / saved counts)
 *   ds:0xBAD4 / ds:0xBAD6  int32 working cash
 *   ds:0xBA4C / ds:0xBA4E  x / y passed to the sprite draw fn_0C392
 *
 * When an item is selected:
 *   - if saved count ds:0xB9E4[k] > stock ds:0x6F94[k] (signed):
 *       fn_0C392(0, arg, 0x3E, y + 9, 0)
 *   - if price ds:0x5EB9[k] <= working cash (signed 32-bit, price sign
 *       extended): fn_0C392(1, arg, 0x6D, y + 9, 0)
 *   - always: fn_0C392(2, arg, ds:0xBA4C, ds:0xBA4E, 0)
 * Then always fn_1FFA3 (update_flyby_critter) and fn_1E440.
 *
 * The name food_purchase_affordability is inferred from behavior. fn_1F6A5 is a
 * one-line shim.
 *
 * src/recomp/fn_1F6A5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define FOOD_PAGE       0x5EE1
#define FOOD_ITEM       0x5EDF
#define FOOD_PRICE      0x5EB9
#define FOOD_STOCK      0x6F94
#define FOOD_SAVED      0xB9E4
#define CASH_LO         0xBAD4
#define CASH_HI         0xBAD6
#define HOVER_X         0xBA4C
#define HOVER_Y         0xBA4E
#define ARG_MAP         0x6

// Old lifted code, kept for review:
//
// void fn_1F6A5(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1F6A5");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1F6A5_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1F6A5_00000E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDF), 0xFFFF); /* cmp word ds:[0x5EDF], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1F6A5_000018;  /* jne 0x0018 */
//     goto L_fn_1F6A5_0000C3;                  /* jmp 0x00C3 */
// L_fn_1F6A5_000018:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* mov ax, word ds:[bx+-0x461C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94))); /* cmp ax, word ds:[bx+0x6F94] */
//     if (cc_le(cpu)) goto L_fn_1F6A5_000065;  /* jle 0x0065 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA4E)); /* mov ax, word ds:[0xBA4E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1F6A5_000065:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EDF)); /* mov dx, word ds:[0x5EDF] */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5EB9))); /* mov ax, word ds:[bx+0x5EB9] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp dx, word ds:[0xBAD6] */
//     if (cc_g(cpu)) goto L_fn_1F6A5_0000A8;   /* jg 0x00A8 */
//     if (cc_ne(cpu)) goto L_fn_1F6A5_00008A;  /* jne 0x008A */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp ax, word ds:[0xBAD4] */
//     if (cc_a(cpu)) goto L_fn_1F6A5_0000A8;   /* ja 0x00A8 */
// L_fn_1F6A5_00008A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA4E)); /* mov ax, word ds:[0xBA4E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6D);              /* mov ax, 0x6D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1F6A5_0000A8:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4E)); /* push word ds:[0xBA4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA4C)); /* push word ds:[0xBA4C] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1F6A5_0000C3:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FFA3(cpu);                           /* call 0x08FE */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E440(cpu);                           /* call 0xED9B */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Byte offset of the selected food slot, (page * 3 + item) * 2.
 * Leaves it in AX and BX, as the lift does. */
static void food_slot_offset(CPU *cpu)
{
    cpu->ax = mem_read16(cpu, cpu->ds, FOOD_PAGE); /* mov ax, word ds:[0x5EE1] */
    cpu->dx = 0x6;                               /* mov dx, 0x6 */
    imul16(cpu, cpu->dx);                        /* imul dx */
    cpu->dx = mem_read16(cpu, cpu->ds, FOOD_ITEM); /* mov dx, word ds:[0x5EDF] */
    {                                            /* shl dx, 0x1 */
        uint16_t v = cpu->dx;
        uint16_t r = (uint16_t)(v << 1);
        int c = (v >> 15) & 1;
        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) |
                                ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0));
        flags_shift16(cpu, r);
        cpu->dx = r;
    }
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
    cpu->bx = cpu->ax;                           /* mov bx, ax */
}

/* push the argument byte ss:[bp+0x6] (mov al, ...: AH kept). */
static void push_map_arg(CPU *cpu)
{
    cpu->al = bp8(cpu, ARG_MAP);                 /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                        /* push ax */
}

/* Linear 0x1F6A5. */
void food_purchase_affordability(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1F6A5");
    push16(cpu, cpu->bp);                        /* push bp */
    cpu->bp = cpu->sp;                           /* mov bp, sp */
    stack_check(cpu, SEG_1D0A);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FOOD_ITEM), 0xFFFF); /* cmp word ds:[0x5EDF], 0xFFFF */
    if (cc_ne(cpu)) {
        /* saved count > stock ? */
        food_slot_offset(cpu);
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_SAVED)); /* mov ax, word ds:[bx+-0x461C] */
        push16(cpu, cpu->ax);                    /* push ax */
        food_slot_offset(cpu);
        cpu->ax = pop16(cpu);                    /* pop ax */
        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_STOCK))); /* cmp ax, word ds:[bx+0x6F94] */
        if (cc_g(cpu)) {
            cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = mem_read16(cpu, cpu->ds, HOVER_Y); /* mov ax, word ds:[0xBA4E] */
            cpu->ax = flags_add16(cpu, cpu->ax, 0x9); /* add ax, 0x9 */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = 0x3E;                      /* mov ax, 0x3E */
            push16(cpu, cpu->ax);                /* push ax */
            push_map_arg(cpu);
            cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
            push16(cpu, cpu->ax);                /* push ax */
            far_call(cpu, SEG_1D0A, fn_0C392);
            pop_args(cpu, 0xA);
        }

        /* price (sign-extended) vs working cash, signed 32-bit */
        food_slot_offset(cpu);
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FOOD_PRICE)); /* mov ax, word ds:[bx+0x5EB9] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CASH_HI)); /* cmp dx, word ds:[0xBAD6] */
        int affordable;
        if (cc_g(cpu)) {
            affordable = 0;
        } else if (cc_ne(cpu)) {
            affordable = 1;                      /* high word < cash high */
        } else {
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CASH_LO)); /* cmp ax, word ds:[0xBAD4] */
            affordable = !cc_a(cpu);
        }

        if (affordable) {
            cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = mem_read16(cpu, cpu->ds, HOVER_Y); /* mov ax, word ds:[0xBA4E] */
            cpu->ax = flags_add16(cpu, cpu->ax, 0x9); /* add ax, 0x9 */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = 0x6D;                      /* mov ax, 0x6D */
            push16(cpu, cpu->ax);                /* push ax */
            push_map_arg(cpu);
            cpu->ax = 0x1;                       /* mov ax, 0x1 */
            push16(cpu, cpu->ax);                /* push ax */
            far_call(cpu, SEG_1D0A, fn_0C392);
            pop_args(cpu, 0xA);
        }
        {
            cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
            push16(cpu, cpu->ax);                /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ds, HOVER_Y)); /* push word ds:[0xBA4E] */
            push16(cpu, mem_read16(cpu, cpu->ds, HOVER_X)); /* push word ds:[0xBA4C] */
            push_map_arg(cpu);
            cpu->ax = 0x2;                       /* mov ax, 0x2 */
            push16(cpu, cpu->ax);                /* push ax */
            far_call(cpu, SEG_1D0A, fn_0C392);
            pop_args(cpu, 0xA);
        }
    }

    /* nop */
    push16(cpu, SEG_1D0A);                       /* push cs */
    near_call(cpu, fn_1FFA3);
    push16(cpu, SEG_1D0A);                       /* push cs */
    near_call(cpu, fn_1E440);
    cpu->bp = pop16(cpu);                        /* pop bp */
    far_return(cpu);
}

/* 0x1F6A5: address shim for existing call sites. */
void fn_1F6A5(CPU *cpu) { food_purchase_affordability(cpu); }

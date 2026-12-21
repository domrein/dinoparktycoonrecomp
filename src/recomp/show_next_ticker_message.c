/*
 * show_next_ticker_message.c - cleaned body of fn_1B677 (linear 0x1B677).
 *
 * Far, entry 1A4E:0AA7 (called with push cs + near call from
 * park_tick_and_click fn_1C6F8 when the scrolling strip reaches
 * ds:[0xB8D9]). No arguments. 0x7C bytes of locals: text buffer
 * [bp-0x66] (100 bytes) and scratch string [bp-0x7C].
 *
 *   select_font(0)
 *   ds:[0x590E] == 6: sprintf(text, format_money(ds:[0x5680]/[0x5682]));
 *     next = 0xFF
 *   otherwise next = rand() % 7:
 *     next == 6: scratch = ds:0xA8A2; uppercase(scratch);
 *       sprintf(text, get_string(next + 0xA5), scratch)
 *     else strcpy(text, get_string(next + 0xA5))
 *   ds:[0x590E] = next
 *   fill_bitmap_rect(ds:[0xB8E1]/[0xB8E3], 0, 0, 0x172, 8, 0)
 *   draw_string(text, 0x2C, 0, -2, 0xFB)
 *   ds:[0x5850] = 0; ds:[0xB8D9] = string_pixel_width(text) + 0x2C
 *
 * The preceding fn_1B5D1 lift ends with unreachable data bytes and a
 * fallthrough into this function; that stays as lifted.
 * Name inferred from behavior. fn_1B677 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1B677(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1B677");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x7C)); /* sub sp, 0x7C */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1B677_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1B677_000011:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x590E), 0x6); /* cmp byte ds:[0x590E], 0x6 */
//     if (cc_ne(cpu)) goto L_fn_1B677_000049;  /* jne 0x0049 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5682)); /* push word ds:[0x5682] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5680)); /* push word ds:[0x5680] */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x66)); /* lea ax, word ss:[bp+-0x66] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xFF)); /* mov word ss:[bp+-0x2], 0xFF */
//     goto L_fn_1B677_0000BF;                  /* jmp 0x00BF */
// L_fn_1B677_000049:;
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1A4E; cpu->ip = 0x0052; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x6); /* cmp word ss:[bp+-0x2], 0x6 */
//     if (cc_e(cpu)) goto L_fn_1B677_00007D;   /* je 0x007D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA5)); /* add ax, 0xA5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x66)); /* lea ax, word ss:[bp+-0x66] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_1B677_0000BF;                  /* jmp 0x00BF */
// L_fn_1B677_00007D:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA8A2);            /* mov ax, 0xA8A2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7C)); /* lea ax, word ss:[bp+-0x7C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7C)); /* lea ax, word ss:[bp+-0x7C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06115(cpu);                           /* call 0000:6115 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7C)); /* lea ax, word ss:[bp+-0x7C] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA5)); /* add ax, 0xA5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x66)); /* lea ax, word ss:[bp+-0x66] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_1B677_0000BF:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     mem_write8(cpu, cpu->ds, 0x590E, (uint8_t)(cpu->al)); /* mov byte ds:[0x590E], al */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x172);             /* mov ax, 0x172 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E3)); /* push word ds:[0xB8E3] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xB8E1)); /* push word ds:[0xB8E1] */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F7A8(cpu);                           /* call 0F0B:06F8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->al = (uint8_t)(0xFB);               /* mov al, 0xFB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFE);            /* mov ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2C);              /* mov ax, 0x2C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x66)); /* lea ax, word ss:[bp+-0x66] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(0x0)); /* mov word ds:[0x5850], 0x0 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x66)); /* lea ax, word ss:[bp+-0x66] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2C)); /* add ax, 0x2C */
//     mem_write16(cpu, cpu->ds, 0xB8D9, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8D9], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_NEXT        (-0x2)
#define LOCAL_TEXT        (-0x66)
#define LOCAL_SCRATCH     (-0x7C)
#define TICKER_STATE      0x590E
#define MONEY_LO          0x5680
#define MONEY_HI          0x5682
#define STR_PREFIX        0xA8A2
#define TICKER_BITMAP_LO  0xB8E1
#define TICKER_BITMAP_HI  0xB8E3
#define TICKER_SCROLL_X   0x5850
#define TICKER_END_X      0xB8D9
#define STRING_BASE       0xA5
#define TEXT_X            0x2C

/* push ss; lea ax, [bp+off]; push ax */
#define PUSH_LOCAL(off) push16(cpu, cpu->ss); cpu->ax = (uint16_t)(cpu->bp + (off)); push16(cpu, cpu->ax)

/* Linear 0x1B677. */
void show_next_ticker_message(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1B677");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x7C);
    stack_check(cpu, SEG_1A4E);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1A4E, fn_10F17);        /* select_font(0) */
    pop_args(cpu, 0x2);

    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, TICKER_STATE), 0x6);
    if (cc_e(cpu)) {
        push16(cpu, mem_read16(cpu, cpu->ds, MONEY_HI));
        push16(cpu, mem_read16(cpu, cpu->ds, MONEY_LO));
        far_call(cpu, SEG_1A4E, fn_21D62);    /* format_money */
        pop_args(cpu, 0x4);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        PUSH_LOCAL(LOCAL_TEXT);
        far_call(cpu, SEG_1A4E, fn_05BE8);    /* sprintf */
        pop_args(cpu, 0x8);
        set_bp16(cpu, LOCAL_NEXT, 0xFF);
    } else {
        far_call(cpu, SEG_1A4E, fn_01B4D);    /* rand */
        cpu->bx = 0x7;
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1A4E; cpu->ip = 0x0052; recomp_div0("idiv16"); } } /* idiv bx */
        set_bp16(cpu, LOCAL_NEXT, cpu->dx);
        flags_cmp16(cpu, bp16(cpu, LOCAL_NEXT), 0x6);
        if (!cc_e(cpu)) {
            cpu->ax = bp16(cpu, LOCAL_NEXT);
            cpu->ax = flags_add16(cpu, cpu->ax, STRING_BASE);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_195ED);    /* get_string */
            pop_args(cpu, 0x2);
            push16(cpu, cpu->dx);
            push16(cpu, cpu->ax);
            PUSH_LOCAL(LOCAL_TEXT);
            far_call(cpu, SEG_1A4E, fn_05E79);    /* strcpy */
            pop_args(cpu, 0x8);
        } else {
            push16(cpu, cpu->ds);
            cpu->ax = STR_PREFIX;
            push16(cpu, cpu->ax);
            PUSH_LOCAL(LOCAL_SCRATCH);
            far_call(cpu, SEG_1A4E, fn_05E79);    /* strcpy */
            pop_args(cpu, 0x8);
            PUSH_LOCAL(LOCAL_SCRATCH);
            far_call(cpu, SEG_1A4E, fn_06115);    /* uppercase */
            pop_args(cpu, 0x4);
            PUSH_LOCAL(LOCAL_SCRATCH);
            cpu->ax = bp16(cpu, LOCAL_NEXT);
            cpu->ax = flags_add16(cpu, cpu->ax, STRING_BASE);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_1A4E, fn_195ED);    /* get_string */
            pop_args(cpu, 0x2);
            push16(cpu, cpu->dx);
            push16(cpu, cpu->ax);
            PUSH_LOCAL(LOCAL_TEXT);
            far_call(cpu, SEG_1A4E, fn_05BE8);    /* sprintf */
            pop_args(cpu, 0xC);
        }
    }

    cpu->al = bp8(cpu, LOCAL_NEXT);
    mem_write8(cpu, cpu->ds, TICKER_STATE, cpu->al);

    /* Clear the ticker strip. */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x8;
    push16(cpu, cpu->ax);
    cpu->ax = 0x172;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, mem_read16(cpu, cpu->ds, TICKER_BITMAP_HI));
    push16(cpu, mem_read16(cpu, cpu->ds, TICKER_BITMAP_LO));
    far_call(cpu, SEG_1A4E, fn_0F7A8);        /* fill_bitmap_rect */
    pop_args(cpu, 0xE);

    cpu->al = 0xFB;
    push16(cpu, cpu->ax);
    cpu->ax = 0xFFFE;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = TEXT_X;
    push16(cpu, cpu->ax);
    PUSH_LOCAL(LOCAL_TEXT);
    far_call(cpu, SEG_1A4E, fn_1101A);        /* draw_string */
    pop_args(cpu, 0xC);

    mem_write16(cpu, cpu->ds, TICKER_SCROLL_X, 0x0);
    PUSH_LOCAL(LOCAL_TEXT);
    far_call(cpu, SEG_1A4E, fn_10FD9);        /* string_pixel_width */
    pop_args(cpu, 0x4);
    cpu->ax = flags_add16(cpu, cpu->ax, TEXT_X);
    mem_write16(cpu, cpu->ds, TICKER_END_X, cpu->ax);

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1B677: address shim for existing call sites. */
void fn_1B677(CPU *cpu) { show_next_ticker_message(cpu); }

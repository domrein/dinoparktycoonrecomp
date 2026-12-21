/*
 * tick_clear_message_panel (inferred) - linear 0x24D83 (234B:18D3).
 *
 * Far call, no arguments. Frame of 2 bytes: [bp-2] quotient.
 * Called from store_screen_handler, animate_auction_scene,
 * animate_dinomart_scene, animate_land_screen and blink_store_selection.
 *
 * Scales the message panel timer ds:[0xBE58] by the frame divisor ds:[0x3C69]:
 *   quotient = ds:[0xBE58] / ds:[0x3C69]
 *   if quotient >= 3 and ds:[0xBE58] % ds:[0x3C69] == 0:
 *     fill_rect_on_page(3, 0x14E, 0xA1, ds:[0xBB0E], 6, 0xFA)
 *     mark_dirty_tiles(0x14E, 0xA1, ds:[0xBB0E], 6)
 *     ds:[0xBE58] = 0
 *   else:
 *     ds:[0xBE58]++
 */
#include "clean_ops.h"

// void fn_24D83(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24D83");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24D83_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24D83_000011:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x3C69); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0015; recomp_div0("idiv16"); } } /* idiv word ds:[0x3C69] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x3); /* cmp word ss:[bp+-0x2], 0x3 */
//     if (cc_l(cpu)) goto L_fn_24D83_00006E;   /* jl 0x006E */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE58)); /* mov ax, word ds:[0xBE58] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x3C69); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0026; recomp_div0("idiv16"); } } /* idiv word ds:[0x3C69] */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_24D83_00006E;  /* jne 0x006E */
//     cpu->al = (uint8_t)(0xFA);               /* mov al, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB0E)); /* push word ds:[0xBB0E] */
//     cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x14E);             /* mov ax, 0x14E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBB0E)); /* push word ds:[0xBB0E] */
//     cpu->ax = (uint16_t)(0xA1);              /* mov ax, 0xA1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x14E);             /* mov ax, 0x14E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C434(cpu);                           /* call 0B29:11A4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_24D83_00006E:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBE58), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBE58] */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Frame slots */
#define FRAME_LOCALS        0x2
#define LOCAL_QUOTIENT      (-0x2)

/* DGROUP globals */
#define FRAME_DIVISOR       0x3C69      /* ticks per step */
#define MSG_PANEL_WIDTH     0xBB0E      /* width of drawn message string */
#define MSG_CLEAR_TICKS     0xBE58      /* elapsed ticks since message shown */

/* Message strip geometry on page 3 */
#define MSG_PAGE            0x3
#define MSG_X               0x14E
#define MSG_Y               0xA1
#define MSG_HEIGHT          0x6
#define MSG_BG_COLOR        0xFA
#define MSG_CLEAR_STEPS     0x3

static inline void idiv16_dgroup(CPU *cpu, uint16_t ip)
{
    int32_t n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax);
    int16_t d = (int16_t)mem_read16(cpu, cpu->ds, FRAME_DIVISOR);
    long long q = d ? (long long)n / d : 0;
    if (d && q >= -32768 && q <= 32767) {
        cpu->ax = (uint16_t)(int16_t)q;
        cpu->dx = (uint16_t)(int16_t)((long long)n % d);
    } else {
        cpu->cs = SEG_234B;
        cpu->ip = ip;
        recomp_div0("idiv16");
    }
}

/* Linear 0x24D83. */
void tick_clear_message_panel(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24D83");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_234B);

    /* quotient = ds:[0xBE58] / ds:[0x3C69] */
    cpu->ax = mem_read16(cpu, cpu->ds, MSG_CLEAR_TICKS);
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    idiv16_dgroup(cpu, 0x0015);
    set_bp16(cpu, LOCAL_QUOTIENT, cpu->ax);

    flags_cmp16(cpu, bp16(cpu, LOCAL_QUOTIENT), MSG_CLEAR_STEPS);
    if (!cc_l(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, MSG_CLEAR_TICKS);
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        idiv16_dgroup(cpu, 0x0026);
        cpu->dx = or16(cpu, cpu->dx, cpu->dx);
        if (cc_e(cpu)) {
            /* Clear the message strip on page 3 and mark those tiles dirty. */
            cpu->al = MSG_BG_COLOR;
            push16(cpu, cpu->ax);
            cpu->ax = MSG_HEIGHT;
            push16(cpu, cpu->ax);
            push16(cpu, mem_read16(cpu, cpu->ds, MSG_PANEL_WIDTH));
            cpu->ax = MSG_Y;
            push16(cpu, cpu->ax);
            cpu->ax = MSG_X;
            push16(cpu, cpu->ax);
            cpu->al = MSG_PAGE;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_234B, fill_rect_on_page);
            pop_args(cpu, 0xC);

            cpu->ax = MSG_HEIGHT;
            push16(cpu, cpu->ax);
            push16(cpu, mem_read16(cpu, cpu->ds, MSG_PANEL_WIDTH));
            cpu->ax = MSG_Y;
            push16(cpu, cpu->ax);
            cpu->ax = MSG_X;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_234B, mark_dirty_tiles);
            pop_args(cpu, 0x8);

            mem_write16(cpu, cpu->ds, MSG_CLEAR_TICKS, 0);
            cpu->sp = cpu->bp;
            cpu->bp = pop16(cpu);
            far_return(cpu);
            return;
        }
    }

    mem_write16(cpu, cpu->ds, MSG_CLEAR_TICKS,
        inc16(cpu, mem_read16(cpu, cpu->ds, MSG_CLEAR_TICKS)));
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x24D83: address shim for existing call sites. */
void fn_24D83(CPU *cpu) { tick_clear_message_panel(cpu); }

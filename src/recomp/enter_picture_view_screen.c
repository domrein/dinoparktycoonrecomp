/*
 * enter_picture_view_screen.c - cleaned body of fn_20817 (linear 0x20817, 202C:0557).
 *
 * Far, no arguments. SI saved, no locals. Stack check.
 * Screen enter hook installed as ds:[0x97EF] = 202C:0557 by
 * enter_picture_view (fn_208E6, winshop.pic). init_view_entry calls the
 * hook on entry to a view. The lifter left it after the retf of
 * update_coin_counter, so its labels carry the name fn_205B0.
 *
 *   ds:[0x3C69] = 2
 *   reset_object_tables() (fn_0BB0B)
 *   for si = 0; si < ds:[0x617C] (signed); si++:
 *     add_hotspot(record si of the 16-byte table at ds:0x616C: words
 *     +0, +2, +4, +6, +8, +0xA, +0xC) (fn_0B977)
 *   layout_bottom_icon_bar(2, -1) (fn_0BCB4)
 *   update_hotspot(0x64, -1, -1, 0) (fn_0BA53)
 *   ds:[0xBB08] = rand() % 50 (signed idiv remainder); ds:[0x622E] = 0
 *   draw_park_status_summary() (fn_20345, near call)
 *   ds:[0xBB02] = 3; if ds:[0xBB02] > ds:[0x6230] (signed): ds:[0xBB02] = ds:[0x6230]
 *   fn_08F75()
 *   ds:[0xBA9A]:ds:[0xBA98] = fn_08DB7(ds:0x64A0 "crunch2.abt")
 *   returns 0
 *
 * The name enter_picture_view_screen is inferred from behavior. fn_20817 is a one-line shim.
 *
 * src/recomp/fn_20817_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_20817(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_20817");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_205B0_000273;   /* ja 0x0273 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_205B0_000273:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_205B0_0002C1;                  /* jmp 0x02C1 */
// L_fn_205B0_000282:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6178))); /* push word ds:[bx+0x6178] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6176))); /* push word ds:[bx+0x6176] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6174))); /* push word ds:[bx+0x6174] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6172))); /* push word ds:[bx+0x6172] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6170))); /* push word ds:[bx+0x6170] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616E))); /* push word ds:[bx+0x616E] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x616C))); /* push word ds:[bx+0x616C] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_205B0_0002C1:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x617C)); /* cmp si, word ds:[0x617C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_205B0_000282;   /* jl 0x0282 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x02F4; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0xBB08, (uint16_t)(cpu->dx)); /* mov word ds:[0xBB08], dx */
//     mem_write16(cpu, cpu->ds, 0x622E, (uint16_t)(0x0)); /* mov word ds:[0x622E], 0x0 */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20345(cpu);                           /* call 0xFD95 */
//     mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(0x3)); /* mov word ds:[0xBB02], 0x3 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB02)); /* mov ax, word ds:[0xBB02] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6230)); /* cmp ax, word ds:[0x6230] */
//     if (cc_le(cpu)) goto L_fn_205B0_000319;  /* jle 0x0319 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6230)); /* mov ax, word ds:[0x6230] */
//     mem_write16(cpu, cpu->ds, 0xBB02, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB02], ax */
// L_fn_205B0_000319:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x64A0);            /* mov ax, 0x64A0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define HOTSPOT_MODE   0x3C69
#define HOTSPOT_COUNT  0x617C
#define HOTSPOT_TABLE  0x616C   /* 16-byte records, 7 words passed to add_hotspot */
#define COIN_TIMER     0xBB08
#define COIN_STATE     0x622E
#define COIN_LEFT      0xBB02
#define COIN_TOTAL     0x6230
#define BRUSH_HANDLE_OFF 0xBA98
#define BRUSH_HANDLE_SEG 0xBA9A
#define STR_CRUNCH2    0x64A0   /* "crunch2.abt" */

/* bx = si << 4: byte offset of hotspot record si. */
#define RECORD_BX() do { cpu->bx = cpu->si; cpu->cl = 0x4; cpu->bx = shl16(cpu, cpu->bx, cpu->cl); } while (0)

/* Linear 0x20817. */
void enter_picture_view_screen(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_20817");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_1D0A);

    mem_write16(cpu, cpu->ds, HOTSPOT_MODE, 0x2);
    far_call(cpu, SEG_1D0A, fn_0BB0B);        /* reset_object_tables */
    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, HOTSPOT_COUNT));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        RECORD_BX();
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + 0xC)));
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + 0xA)));
        RECORD_BX();
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + 0x8)));
        RECORD_BX();
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + 0x6)));
        RECORD_BX();
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + 0x4)));
        RECORD_BX();
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + 0x2)));
        RECORD_BX();
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE)));
        far_call(cpu, SEG_1D0A, fn_0B977);    /* add_hotspot */
        pop_args(cpu, 0xE);
        cpu->si = inc16(cpu, cpu->si);
    }

    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_0BCB4);        /* layout_bottom_icon_bar */
    pop_args(cpu, 0x4);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x64;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_0BA53);        /* update_hotspot */
    pop_args(cpu, 0x8);

    far_call(cpu, SEG_1D0A, fn_01B4D);        /* rand */
    cpu->bx = 0x32;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x02F4; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, COIN_TIMER, cpu->dx);
    mem_write16(cpu, cpu->ds, COIN_STATE, 0x0);
    push16(cpu, SEG_1D0A);                   /* push cs */
    near_call(cpu, fn_20345);                /* draw_park_status_summary */
    mem_write16(cpu, cpu->ds, COIN_LEFT, 0x3);
    cpu->ax = mem_read16(cpu, cpu->ds, COIN_LEFT);
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, COIN_TOTAL));
    if (!cc_le(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, COIN_TOTAL);
        mem_write16(cpu, cpu->ds, COIN_LEFT, cpu->ax);
    }
    far_call(cpu, SEG_1D0A, fn_08F75);
    push16(cpu, cpu->ds);
    cpu->ax = STR_CRUNCH2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_08DB7);
    pop_args(cpu, 0x4);
    mem_write16(cpu, cpu->ds, BRUSH_HANDLE_SEG, cpu->dx);
    mem_write16(cpu, cpu->ds, BRUSH_HANDLE_OFF, cpu->ax);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    cpu->si = pop16(cpu);
    far_return(cpu);
}

/* 0x20817: address shim for existing call sites. */
void fn_20817(CPU *cpu) { enter_picture_view_screen(cpu); }

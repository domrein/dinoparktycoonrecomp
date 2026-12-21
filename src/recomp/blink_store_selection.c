/*
 * blink_store_selection.c - cleaned body of fn_243AE (linear 0x243AE).
 *
 * Far, entry 234B:0EFE. One byte argument at ss:[bp+0x6]. Frame of 6 bytes:
 *   ss:[bp-0x2]:ss:[bp-0x4]  far pointer to the selected item's hotspot record
 *   ss:[bp-0x6]              1 when the argument byte is 0 (inferred)
 *
 * Part of the general store (fn_23B05):
 *   ds:0x685E  nonzero while the store is busy / leaving (inferred)
 *   ds:0x685C  store tab: 1 fences, 2 buildings, 3 advertising
 *   ds:0x6862 / 0x6860 / 0x6864  selected fence / building / ad, -1 = none
 *   ds:0x687D, 0x6875  int16 fence / building prices; ds:0x6885 int32 ad prices
 *   ds:0xBA92  blink counter (inferred)
 *
 *   if ds:0x685E == 0:
 *     fn_1E440()
 *     tab 1: if a fence is selected: fn_234B8(price); record = fn_0BACC(0xC9 + sel)
 *     tab 2: if a building is selected: fn_234B8(price); record = fn_0BACC(0xCD + sel)
 *     tab 3: if an ad is selected: fn_234B8(price); record = fn_0BACC(0xD1 + sel)
 *     if a record was found and ds:0xBA92 is even:
 *       fn_0C392(3, show, record->+2, record->+0, 0)
 *     if ds:0xBA92 != 0 and --ds:0xBA92 == 0:
 *       fn_0BF31(9, 0)
 *       tab 2: ds:0x6860 = -1; fn_235BF(); return
 *       tab 3: ds:0x6864 = -1; refresh_store_ad_flags(); return
 *   else:
 *     fn_1D11F(); fn_24D83()
 *
 * The unreachable epilogue after the tab-3 return is kept verbatim.
 * The name blink_store_selection is inferred from behavior. fn_243AE is a
 * one-line shim.
 *
 * src/recomp/fn_243AE_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* DGROUP globals */
#define STORE_BUSY           0x685E   /* nonzero while the store is busy (inferred) */
#define STORE_TAB            0x685C   /* 1 fences, 2 buildings, 3 advertising */
#define FENCE_SELECTED       0x6862   /* -1 = none */
#define BUILDING_SELECTED    0x6860   /* -1 = none */
#define AD_SELECTED          0x6864   /* -1 = none */
#define FENCE_PRICES         0x687D   /* int16[] */
#define BUILDING_PRICES      0x6875   /* int16[] */
#define AD_PRICES            0x6885   /* int32[] */
#define BLINK_COUNT          0xBA92   /* blink counter (inferred) */

/* hotspot ids */
#define FENCE_HOTSPOT_BASE    0xC9
#define BUILDING_HOTSPOT_BASE 0xCD
#define AD_HOTSPOT_BASE       0xD1

/* frame slots */
#define ARG_SHOW             0x6    /* byte argument */
#define LOCAL_NAME_SEG       (-0x2)   /* far pointer to the hotspot record */
#define LOCAL_NAME_OFF       (-0x4)
#define LOCAL_SHOW           (-0x6)   /* argument == 0 */

// Old lifted code, kept for review:
//
// void fn_243AE(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_243AE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23B05_0008BA;   /* ja 0x08BA */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23B05_0008BA:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_0008DA;   /* je 0x08DA */
//     goto L_fn_23B05_000A1F;                  /* jmp 0x0A1F */
// L_fn_23B05_0008DA:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E440(cpu);                           /* call 1D0A:13A0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_23B05_0008F4;   /* je 0x08F4 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_23B05_000932;   /* je 0x0932 */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_000966;   /* je 0x0966 */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_0008F4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_23B05_00090F;   /* je 0x090F */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_23B05_00090F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_23B05_000919;  /* jne 0x0919 */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_000919:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov ax, word ds:[0x6862] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC9)); /* add ax, 0xC9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_000932:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), 0xFFFF); /* cmp word ds:[0x6860], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov ax, word ds:[0x6860] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCD)); /* add ax, 0xCD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_000966:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), 0xFFFF); /* cmp word ds:[0x6864], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_23B05_00099B;   /* je 0x099B */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* push word ds:[bx+0x6887] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* push word ds:[bx+0x6885] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_234B8(cpu);                           /* call 0xF9B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov ax, word ds:[0x6864] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xD1)); /* add ax, 0xD1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     goto L_fn_23B05_00099B;                  /* jmp 0x099B */
// L_fn_23B05_00099B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
//     if (cc_e(cpu)) goto L_fn_23B05_0009CD;   /* je 0x09CD */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA92)); /* mov ax, word ds:[0xBA92] */
//     cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x09AA; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_23B05_0009CD;  /* jne 0x09CD */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_23B05_0009CD:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_e(cpu)) goto L_fn_23B05_000A29;   /* je 0x0A29 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBA92] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA92), 0x0); /* cmp word ds:[0xBA92], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_23B05_000A29;  /* jne 0x0A29 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov ax, word ds:[0x685C] */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_23B05_0009FF;   /* je 0x09FF */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_23B05_000A0D;   /* je 0x0A0D */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_23B05_0009FF:;
//     mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_235BF(cpu);                           /* call 0xFABA */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_23B05_000A0D:;
//     mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(0xFFFF)); /* mov word ds:[0x6864], 0xFFFF */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2366D(cpu);                           /* call 0xFB68 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_23B05_000A1F:;
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D11F(cpu);                           /* call 1D0A:007F */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_24D83(cpu);                           /* call 0x127E */
// L_fn_23B05_000A29:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void blink_store_selection(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_243AE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    stack_check(cpu, SEG_234B);
    set_bp16(cpu, LOCAL_NAME_SEG, (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    set_bp16(cpu, LOCAL_NAME_OFF, (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    /* LOCAL_SHOW = (argument byte == 0) */
    cpu->al = (uint8_t)(bp8(cpu, ARG_SHOW)); /* mov al, byte ss:[bp+0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax); /* inc ax */
    set_bp16(cpu, LOCAL_SHOW, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STORE_BUSY), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) {
        far_call(cpu, SEG_234B, fn_1E440);       /* call 1D0A:13A0 */
        /* Pick the selected item of the current store tab and get its hotspot record. */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STORE_TAB)); /* mov ax, word ds:[0x685C] */
        flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
        if (cc_e(cpu)) {
            /* Tab 1: fences. */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FENCE_SELECTED), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
            if (!cc_e(cpu)) {
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SELECTED)); /* mov bx, word ds:[0x6862] */
                cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + FENCE_PRICES))); /* mov ax, word ds:[bx+0x687D] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_234B);                   /* push cs */
                near_call(cpu, fn_234B8);                /* call 0xF9B3 */
                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
            }
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FENCE_SELECTED), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
            if (!cc_e(cpu)) {
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, FENCE_SELECTED)); /* mov ax, word ds:[0x6862] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, FENCE_HOTSPOT_BASE)); /* add ax, 0xC9 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_234B, fn_0BACC);       /* call 0B29:083C */
                pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                set_bp16(cpu, LOCAL_NAME_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
                set_bp16(cpu, LOCAL_NAME_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
            }
        } else {
            flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
            if (cc_e(cpu)) {
                /* Tab 2: buildings. */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, BUILDING_SELECTED), 0xFFFF); /* cmp word ds:[0x6860], 0xFFFF */
                if (!cc_e(cpu)) {
                    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, BUILDING_SELECTED)); /* mov bx, word ds:[0x6860] */
                    cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_PRICES))); /* mov ax, word ds:[bx+0x6875] */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, SEG_234B);                   /* push cs */
                    near_call(cpu, fn_234B8);                /* call 0xF9B3 */
                    pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, BUILDING_SELECTED)); /* mov ax, word ds:[0x6860] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, BUILDING_HOTSPOT_BASE)); /* add ax, 0xCD */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_234B, fn_0BACC);       /* call 0B29:083C */
                    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                    set_bp16(cpu, LOCAL_NAME_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
                    set_bp16(cpu, LOCAL_NAME_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                }
            } else {
                flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
                if (cc_e(cpu)) {
                    /* Tab 3: advertising. */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AD_SELECTED), 0xFFFF); /* cmp word ds:[0x6864], 0xFFFF */
                    if (!cc_e(cpu)) {
                        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, AD_SELECTED)); /* mov bx, word ds:[0x6864] */
                        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                        cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(cpu->cl)); /* shl bx, cl */
                        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES + 2))); /* push word ds:[bx+0x6887] */
                        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_PRICES))); /* push word ds:[bx+0x6885] */
                        push16(cpu, SEG_234B);                   /* push cs */
                        near_call(cpu, fn_234B8);                /* call 0xF9B3 */
                        pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, AD_SELECTED)); /* mov ax, word ds:[0x6864] */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, AD_HOTSPOT_BASE)); /* add ax, 0xD1 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        far_call(cpu, SEG_234B, fn_0BACC);       /* call 0B29:083C */
                        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
                        set_bp16(cpu, LOCAL_NAME_SEG, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
                        set_bp16(cpu, LOCAL_NAME_OFF, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
                    }
                }
            }
        }
        /* Draw the item into its hotspot on even blink counts. */
        cpu->ax = (uint16_t)(bp16(cpu, LOCAL_NAME_OFF)); /* mov ax, word ss:[bp+-0x4] */
        { uint16_t _r = cpu->ax | bp16(cpu, LOCAL_NAME_SEG); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
        if (!cc_e(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, BLINK_COUNT)); /* mov ax, word ds:[0xBA92] */
            cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x09AA; recomp_div0("idiv16"); } } /* idiv bx */
            { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
            if (cc_e(cpu)) {
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = bp16(cpu, LOCAL_NAME_OFF); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + LOCAL_NAME_OFF + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
                cpu->al = (uint8_t)(bp8(cpu, LOCAL_SHOW)); /* mov al, byte ss:[bp+-0x6] */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_234B, fn_0C392);       /* call 0B29:1102 */
                pop_args(cpu, 0xA);                          /* add sp, 0xA */
            }
        }
        /* Count the blink down; at zero clear the selection of tabs 2 and 3. */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, BLINK_COUNT), 0x0); /* cmp word ds:[0xBA92], 0x0 */
        if (!cc_e(cpu)) {
            mem_write16(cpu, cpu->ds, BLINK_COUNT, dec16(cpu, mem_read16(cpu, cpu->ds, BLINK_COUNT))); /* dec word ds:[0xBA92] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, BLINK_COUNT), 0x0); /* cmp word ds:[0xBA92], 0x0 */
            if (cc_e(cpu)) {
                cpu->ax = logic16(cpu, 0); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_234B, fn_0BF31);       /* call 0B29:0CA1 */
                pop_args(cpu, 0x4);                          /* add sp, 0x4 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, STORE_TAB)); /* mov ax, word ds:[0x685C] */
                flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                if (cc_e(cpu)) {
                    mem_write16(cpu, cpu->ds, BUILDING_SELECTED, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
                    push16(cpu, SEG_234B);                   /* push cs */
                    near_call(cpu, fn_235BF);                /* call 0xFABA */
                    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                    far_return(cpu);                         /* retf */
                    return;
                }
                flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
                if (cc_e(cpu)) {
                    mem_write16(cpu, cpu->ds, AD_SELECTED, (uint16_t)(0xFFFF)); /* mov word ds:[0x6864], 0xFFFF */
                    push16(cpu, SEG_234B);                   /* push cs */
                    near_call(cpu, fn_2366D);                /* call 0xFB68 */
                    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                    far_return(cpu);                         /* retf */
                    return;
                }
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
                return;
                /* Unreachable epilogue (after the retf), kept verbatim. */
                cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
                cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
                far_return(cpu);                         /* retf */
            }
        }
    } else {
        far_call(cpu, SEG_234B, fn_1D11F);       /* call 1D0A:007F */
        /* nop */                                /* nop */
        push16(cpu, SEG_234B);                   /* push cs */
        near_call(cpu, fn_24D83);                /* call 0x127E */
    }
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_243AE(CPU *cpu) { blink_store_selection(cpu); }

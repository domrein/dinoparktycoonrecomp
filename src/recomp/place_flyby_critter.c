/*
 * place_flyby_critter.c - cleaned body of fn_1FE28 (linear 0x1FE28).
 *
 * Far (retf), entry 1D0A:2D88. No arguments, no frame. Stack check.
 * Called near (push cs / call near) from food_shop_handler (fn_1F773)
 * when food page button 0x71 or 0x72 is clicked, before
 * refresh_selection_panel.
 *
 * Places the flyby critter where the mouse is (inferred):
 *   if ds:[0x5EE7] (flyby state) == 0: return
 *   inside the placement area, i.e. mouse x ds:[0xBA0E] > 0x11 and
 *   mouse y ds:[0xBA0C] > 0x31 (signed), x < 0x13A - DG_FONT word +0x96
 *   (unsigned) and y < 0xB1 - DG_FONT byte +0x98 - 4 (signed):
 *     fn_08AB8(ds:0xBA54 far)  (sploit22 brush sound)
 *     record ds:0xBA10[count] = {x, y, ds:[0x5EE3]}; count ds:[0x5EE5]++
 *     if count == 10: copy 0x36 bytes ds:0xBA16 -> ds:0xBA10 (drop the
 *       oldest record); count--
 *     ds:[0x5EDD] = rand() % 100 + 1; ds:[0x5EE7] = 0; return
 *   otherwise:
 *     ds:[0x5EE7] = 1; update_flyby_sound(); ds:[0x5EDD] = rand() % 100 + 1
 *
 * Screen constants: 0x13A and 0xB1 are placement bounds near the right
 * and bottom edges (recorded in todo.md, unchanged).
 *
 * The name place_flyby_critter is inferred from behavior.
 * fn_1FE28 is a one-line shim.
 *
 * src/recomp/fn_1FE28_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define FLYBY_STATE      0x5EE7
#define FLYBY_COUNTDOWN  0x5EDD
#define PLACED_COUNT     0x5EE5
#define SELECTED_PAGE    0x5EE3
#define MOUSE_X          0xBA0E
#define MOUSE_Y          0xBA0C
#define CRITTER_BRUSH    0xBA54
#define PLACED_RECORDS   0xBA10   /* 6-byte records: x, y, selection */
#define PLACED_X         0xBA10
#define PLACED_Y         0xBA12
#define PLACED_SEL       0xBA14
#define DG_FONT          0x97F9

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1FE28(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1FE28");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FE28_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FE28_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1FE28_000015;  /* jne 0x0015 */
//     goto L_fn_1FE28_0000F3;                  /* jmp 0x00F3 */
// L_fn_1FE28_000015:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x11); /* cmp word ds:[0xBA0E], 0x11 */
//     if (cc_g(cpu)) goto L_fn_1FE28_00001F;   /* jg 0x001F */
//     goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
// L_fn_1FE28_00001F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0x31); /* cmp word ds:[0xBA0C], 0x31 */
//     if (cc_g(cpu)) goto L_fn_1FE28_000029;   /* jg 0x0029 */
//     goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
// L_fn_1FE28_000029:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(0x13A);             /* mov ax, 0x13A */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x96)))); /* sub ax, word es:[bx+0x96] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA0E)); /* cmp ax, word ds:[0xBA0E] */
//     if (cc_a(cpu)) goto L_fn_1FE28_00003E;   /* ja 0x003E */
//     goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
// L_fn_1FE28_00003E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98))); /* mov al, byte es:[bx+0x98] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0xB1);              /* mov dx, 0xB1 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFC)); /* add dx, 0xFFFC */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBA0C)); /* cmp dx, word ds:[0xBA0C] */
//     if (cc_g(cpu)) goto L_fn_1FE28_000056;   /* jg 0x0056 */
//     goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
// L_fn_1FE28_000056:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA56)); /* push word ds:[0xBA56] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA54)); /* push word ds:[0xBA54] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0E)); /* mov dx, word ds:[0xBA0E] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45F0), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45F0], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0C)); /* mov dx, word ds:[0xBA0C] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EE], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE3)); /* mov dx, word ds:[0x5EE3] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EC), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EC], dx */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x5EE5] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 0xA); /* cmp word ds:[0x5EE5], 0xA */
//     if (cc_ne(cpu)) goto L_fn_1FE28_0000C1;  /* jne 0x00C1 */
//     cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBA16);            /* mov ax, 0xBA16 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBA10);            /* mov ax, 0xBA10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EE5] */
// L_fn_1FE28_0000C1:;
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00CA; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1FE28_0000D8:;
//     mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1FF1C(cpu);                           /* call 0x00F4 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00EC; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
// L_fn_1FE28_0000F3:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void place_flyby_critter(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FE28");
    stack_check(cpu, SEG_1D0A);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FLYBY_STATE), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
    if (cc_ne(cpu)) {                        /* jne 0x0015 */
        int placed = 0;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MOUSE_X), 0x11); /* cmp word ds:[0xBA0E], 0x11 */
        if (cc_g(cpu)) {                     /* jg 0x001F */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, MOUSE_Y), 0x31); /* cmp word ds:[0xBA0C], 0x31 */
            if (cc_g(cpu)) {                 /* jg 0x0029 */
                {
                    uint16_t o = mem_read16(cpu, cpu->ds, DG_FONT);
                    uint16_t s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FONT + 2));
                    cpu->bx = o;
                    cpu->es = s;
                }                            /* les bx, word ds:[0x97F9] */
                cpu->ax = 0x13A;             /* mov ax, 0x13A */
                cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x96))); /* sub ax, word es:[bx+0x96] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, MOUSE_X)); /* cmp ax, word ds:[0xBA0E] */
                if (cc_a(cpu)) {             /* ja 0x003E */
                    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98)); /* mov al, byte es:[bx+0x98] */
                    cpu->ah = 0x0;           /* mov ah, 0x0 */
                    cpu->dx = 0xB1;          /* mov dx, 0xB1 */
                    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax); /* sub dx, ax */
                    cpu->dx = flags_add16(cpu, cpu->dx, 0xFFFC); /* add dx, 0xFFFC */
                    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, MOUSE_Y)); /* cmp dx, word ds:[0xBA0C] */
                    if (cc_g(cpu))           /* jg 0x0056 */
                        placed = 1;
                }
            }
        }
        if (placed) {
            push16(cpu, mem_read16(cpu, cpu->ds, CRITTER_BRUSH + 2)); /* push word ds:[0xBA56] */
            push16(cpu, mem_read16(cpu, cpu->ds, CRITTER_BRUSH)); /* push word ds:[0xBA54] */
            far_call(cpu, SEG_1D0A, fn_08AB8); /* call 0862:0498 */
            pop_args(cpu, 0x4);              /* add sp, 0x4 */
            cpu->ax = mem_read16(cpu, cpu->ds, PLACED_COUNT); /* mov ax, word ds:[0x5EE5] */
            cpu->dx = 0x6;                   /* mov dx, 0x6 */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dx = mem_read16(cpu, cpu->ds, MOUSE_X); /* mov dx, word ds:[0xBA0E] */
            cpu->bx = cpu->ax;               /* mov bx, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + PLACED_X), cpu->dx); /* mov word ds:[bx+-0x45F0], dx */
            cpu->ax = mem_read16(cpu, cpu->ds, PLACED_COUNT); /* mov ax, word ds:[0x5EE5] */
            cpu->dx = 0x6;                   /* mov dx, 0x6 */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dx = mem_read16(cpu, cpu->ds, MOUSE_Y); /* mov dx, word ds:[0xBA0C] */
            cpu->bx = cpu->ax;               /* mov bx, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + PLACED_Y), cpu->dx); /* mov word ds:[bx+-0x45EE], dx */
            cpu->ax = mem_read16(cpu, cpu->ds, PLACED_COUNT); /* mov ax, word ds:[0x5EE5] */
            cpu->dx = 0x6;                   /* mov dx, 0x6 */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dx = mem_read16(cpu, cpu->ds, SELECTED_PAGE); /* mov dx, word ds:[0x5EE3] */
            cpu->bx = cpu->ax;               /* mov bx, ax */
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + PLACED_SEL), cpu->dx); /* mov word ds:[bx+-0x45EC], dx */
            {
                int c = cf(cpu);
                mem_write16(cpu, cpu->ds, PLACED_COUNT, flags_add16(cpu, mem_read16(cpu, cpu->ds, PLACED_COUNT), 1));
                cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
            }                                /* inc word ds:[0x5EE5] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PLACED_COUNT), 0xA); /* cmp word ds:[0x5EE5], 0xA */
            if (cc_e(cpu)) {                 /* jne 0x00C1 */
                cpu->ax = 0x36;              /* mov ax, 0x36 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, cpu->ds);        /* push ds */
                cpu->ax = PLACED_RECORDS + 6; /* mov ax, 0xBA16 */
                push16(cpu, cpu->ax);        /* push ax */
                push16(cpu, cpu->ds);        /* push ds */
                cpu->ax = PLACED_RECORDS;    /* mov ax, 0xBA10 */
                push16(cpu, cpu->ax);        /* push ax */
                far_call(cpu, SEG_1D0A, fn_04FB8); /* call 0000:4FB8 copy 0x36 bytes */
                pop_args(cpu, 0xA);          /* add sp, 0xA */
                {
                    int c = cf(cpu);
                    mem_write16(cpu, cpu->ds, PLACED_COUNT, flags_sub16(cpu, mem_read16(cpu, cpu->ds, PLACED_COUNT), 1));
                    cpu->flags = (uint16_t)(c ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
                }                            /* dec word ds:[0x5EE5] */
            }
            far_call(cpu, SEG_1D0A, fn_01B4D); /* call 0000:1B4D rand */
            cpu->bx = 0x64;                  /* mov bx, 0x64 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00CA; recomp_div0("idiv16"); } } /* idiv bx */
            cpu->dx = inc16(cpu, cpu->dx);   /* inc dx */
            mem_write16(cpu, cpu->ds, FLYBY_COUNTDOWN, cpu->dx); /* mov word ds:[0x5EDD], dx */
            mem_write16(cpu, cpu->ds, FLYBY_STATE, 0x0); /* mov word ds:[0x5EE7], 0x0 */
            far_return(cpu);                 /* retf */
            return;
        }
        mem_write16(cpu, cpu->ds, FLYBY_STATE, 0x1); /* mov word ds:[0x5EE7], 0x1 */
        /* nop */                            /* nop */
        push16(cpu, SEG_1D0A);               /* push cs */
        near_call(cpu, fn_1FF1C);            /* call 0x00F4 update_flyby_sound */
        far_call(cpu, SEG_1D0A, fn_01B4D);    /* call 0000:1B4D rand */
        cpu->bx = 0x64;                      /* mov bx, 0x64 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00EC; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->dx = inc16(cpu, cpu->dx);       /* inc dx */
        mem_write16(cpu, cpu->ds, FLYBY_COUNTDOWN, cpu->dx); /* mov word ds:[0x5EDD], dx */
    }
    far_return(cpu);                         /* retf */
}

/* 0x1FE28: address shim for existing call sites. */
void fn_1FE28(CPU *cpu) { place_flyby_critter(cpu); }

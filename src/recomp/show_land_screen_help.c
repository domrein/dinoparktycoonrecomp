/*
 * show_land_screen_help.c - cleaned body of fn_1D656 (linear 0x1D656).
 *
 * Far, entry 1D0A:05B6. One word argument: control / hotspot id [bp+6]
 * (DI). SI and DI saved. Stack check (after DI is loaded). Installed as
 * the key/help callback ds:[0x97F3] by land_screen_handler (fn_1DFF3) and
 * by park_frame's Escape path; park_frame calls ds:[0x97F3](id).
 *
 *   id 0: scroll ds:[0x3DEE] != 0 -> string 0x24;
 *         else land selection ds:[0xBA96] == -1 -> string 0x23, else 0x2D
 *   id 1: string 0x29            (jump table cs:0x69C, ids 0..4)
 *   id 2: string 0x26
 *   id 3: as default
 *   id 4: scroll == 0 -> string 0x27, else 0x28
 *   id 9: string 0x25
 *   id 0x64..0x66: string 0x2A
 *   default: if 0x1388 <= id <= 0x1391 (pen slot hotspots 5000..5009) and
 *     scroll != 0: n = id * 0x14;
 *       ds:[n + 0x3286] > ds:[n - 0x4312] (signed) -> string 0x2B, else 0x2E
 *     otherwise none (SI = 0xFFFF)
 *   if a string was chosen: show_message_box(get_string(SI, 0, 0, 0), 0, 0, 0)
 *
 * The jump table is still read from the code segment, as in the lift; an
 * unknown entry goes to recomp_dispatch. The bytes after the retf (jump
 * table data, then reset_land_sprites fn_1D746) are unreachable and stay
 * in the lifted comment.
 *
 * The name show_land_screen_help is inferred from behavior. fn_1D656 is a
 * one-line shim.
 *
 * src/recomp/fn_1D656_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1D656(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D656");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D656_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D656_000013:;
//     cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
//     flags_cmp16(cpu, cpu->bx, 0x9);          /* cmp bx, 0x9 */
//     if (cc_e(cpu)) goto L_fn_1D656_00005A;   /* je 0x005A */
//     if (cc_g(cpu)) goto L_fn_1D656_000028;   /* jg 0x0028 */
//     flags_cmp16(cpu, cpu->bx, 0x4);          /* cmp bx, 0x4 */
//     if (cc_a(cpu)) goto L_fn_1D656_000081;   /* ja 0x0081 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x69C)); /* jmp word cs:[bx+0x69C] */
//       switch (_t) {
//         case 0x05EF: goto L_fn_1D656_000039;
//         case 0x062D: goto L_fn_1D656_000077;
//         case 0x0615: goto L_fn_1D656_00005F;
//         case 0x0637: goto L_fn_1D656_000081;
//         case 0x061A: goto L_fn_1D656_000064;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1D656_000028:;
//     flags_cmp16(cpu, cpu->bx, 0x64);         /* cmp bx, 0x64 */
//     if (cc_e(cpu)) goto L_fn_1D656_00007C;   /* je 0x007C */
//     flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
//     if (cc_e(cpu)) goto L_fn_1D656_00007C;   /* je 0x007C */
//     flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
//     if (cc_e(cpu)) goto L_fn_1D656_00007C;   /* je 0x007C */
//     goto L_fn_1D656_000081;                  /* jmp 0x0081 */
// L_fn_1D656_000039:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1D656_000053;  /* jne 0x0053 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1D656_00004C;  /* jne 0x004C */
//     cpu->si = (uint16_t)(0x23);              /* mov si, 0x23 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_00004C:;
//     cpu->si = (uint16_t)(0x2D);              /* mov si, 0x2D */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_000053:;
//     cpu->si = (uint16_t)(0x24);              /* mov si, 0x24 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_00005A:;
//     cpu->si = (uint16_t)(0x25);              /* mov si, 0x25 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_00005F:;
//     cpu->si = (uint16_t)(0x26);              /* mov si, 0x26 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_000064:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1D656_000070;  /* jne 0x0070 */
//     cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_000070:;
//     cpu->si = (uint16_t)(0x28);              /* mov si, 0x28 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_000077:;
//     cpu->si = (uint16_t)(0x29);              /* mov si, 0x29 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_00007C:;
//     cpu->si = (uint16_t)(0x2A);              /* mov si, 0x2A */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_000081:;
//     flags_cmp16(cpu, cpu->di, 0x1388);       /* cmp di, 0x1388 */
//     if (cc_l(cpu)) goto L_fn_1D656_0000BE;   /* jl 0x00BE */
//     flags_cmp16(cpu, cpu->di, 0x1391);       /* cmp di, 0x1391 */
//     if (cc_g(cpu)) goto L_fn_1D656_0000BE;   /* jg 0x00BE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1D656_0000BE;   /* je 0x00BE */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3286))); /* mov ax, word ds:[bx+0x3286] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4312))); /* cmp ax, word ds:[bx+-0x4312] */
//     if (cc_le(cpu)) goto L_fn_1D656_0000B7;  /* jle 0x00B7 */
//     cpu->si = (uint16_t)(0x2B);              /* mov si, 0x2B */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_0000B7:;
//     cpu->si = (uint16_t)(0x2E);              /* mov si, 0x2E */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_0000BE:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
//     goto L_fn_1D656_0000C3;                  /* jmp 0x00C3 */
// L_fn_1D656_0000C3:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1D656_0000E2;   /* je 0x00E2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1D656_0000E2:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x62D)); /* add ax, 0x62D */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0x3706, 16)); /* adc ax, 0x3706 */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->al = (uint8_t)(flags_sbb(cpu, cpu->al, mem_read8(cpu, cpu->ds, 0x8B55), 8)); /* sbb al, byte ds:[0x8B55] */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D656_000101;   /* ja 0x0101 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D656_000101:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBA58)); /* mov word ss:[bp+-0x4], 0xBA58 */
//     goto L_fn_1D656_000127;                  /* jmp 0x0127 */
// L_fn_1D656_00010D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(0x0)); /* mov word es:[bx+0x4], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0x0)); /* mov word es:[bx+0x6], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xA))); /* add word ss:[bp+-0x4], 0xA */
// L_fn_1D656_000127:;
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1D656_00010D;   /* jl 0x010D */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_ID          0x6
#define SCROLL_X        0x3DEE
#define LAND_SELECTION  0xBA96
#define HELP_TABLE      0x69C
#define SLOT_ID_FIRST   0x1388
#define SLOT_ID_LAST    0x1391
#define SLOT_STRIDE     0x14

/* Default case (0x0081): pen slot ids in the slot view compare two fields. */
static void land_help_default(CPU *cpu)
{
    flags_cmp16(cpu, cpu->di, SLOT_ID_FIRST); /* cmp di, 0x1388 */
    if (cc_l(cpu)) {                         /* jl 0x00BE */
        cpu->si = 0xFFFF;                    /* mov si, 0xFFFF */
        return;
    }
    flags_cmp16(cpu, cpu->di, SLOT_ID_LAST); /* cmp di, 0x1391 */
    if (cc_g(cpu)) {                         /* jg 0x00BE */
        cpu->si = 0xFFFF;                    /* mov si, 0xFFFF */
        return;
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCROLL_X), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_e(cpu)) {                         /* je 0x00BE */
        cpu->si = 0xFFFF;                    /* mov si, 0xFFFF */
        return;
    }
    cpu->ax = cpu->di;                       /* mov ax, di */
    cpu->dx = SLOT_STRIDE;                   /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->bx = cpu->ax;                       /* mov bx, ax */
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3286)); /* mov ax, word ds:[bx+0x3286] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = cpu->di;                       /* mov ax, di */
    cpu->dx = SLOT_STRIDE;                   /* mov dx, 0x14 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->bx = cpu->ax;                       /* mov bx, ax */
    cpu->ax = pop16(cpu);                    /* pop ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4312))); /* cmp ax, word ds:[bx+-0x4312] */
    if (cc_le(cpu))                          /* jle 0x00B7 */
        cpu->si = 0x2E;                      /* mov si, 0x2E */
    else
        cpu->si = 0x2B;                      /* mov si, 0x2B */
}

void show_land_screen_help(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D656");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_ID);             /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_1D0A);

    cpu->bx = cpu->di;                       /* mov bx, di */
    flags_cmp16(cpu, cpu->bx, 0x9);          /* cmp bx, 0x9 */
    if (cc_e(cpu)) {                         /* je 0x005A */
        cpu->si = 0x25;                      /* mov si, 0x25 */
    } else if (cc_g(cpu)) {                  /* jg 0x0028: id > 9 */
        flags_cmp16(cpu, cpu->bx, 0x64);     /* cmp bx, 0x64 */
        if (cc_e(cpu)) {                     /* je 0x007C */
            cpu->si = 0x2A;                  /* mov si, 0x2A */
        } else {
            flags_cmp16(cpu, cpu->bx, 0x65); /* cmp bx, 0x65 */
            if (cc_e(cpu)) {                 /* je 0x007C */
                cpu->si = 0x2A;              /* mov si, 0x2A */
            } else {
                flags_cmp16(cpu, cpu->bx, 0x66); /* cmp bx, 0x66 */
                if (cc_e(cpu))               /* je 0x007C */
                    cpu->si = 0x2A;          /* mov si, 0x2A */
                else
                    land_help_default(cpu);
            }
        }
    } else {
        flags_cmp16(cpu, cpu->bx, 0x4);      /* cmp bx, 0x4 */
        if (cc_a(cpu)) {                     /* ja 0x0081: id 5..8 or negative */
            land_help_default(cpu);
        } else {
            uint16_t target;
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            target = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + HELP_TABLE)); /* jmp word cs:[bx+0x69C] */
            switch (target) {
            case 0x05EF:                     /* id 0 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCROLL_X), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
                if (cc_ne(cpu)) {            /* jne 0x0053 */
                    cpu->si = 0x24;          /* mov si, 0x24 */
                } else {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, LAND_SELECTION), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
                    if (cc_ne(cpu))          /* jne 0x004C */
                        cpu->si = 0x2D;      /* mov si, 0x2D */
                    else
                        cpu->si = 0x23;      /* mov si, 0x23 */
                }
                break;
            case 0x062D:                     /* id 1 */
                cpu->si = 0x29;              /* mov si, 0x29 */
                break;
            case 0x0615:                     /* id 2 */
                cpu->si = 0x26;              /* mov si, 0x26 */
                break;
            case 0x0637:                     /* id 3 */
                land_help_default(cpu);
                break;
            case 0x061A:                     /* id 4 */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCROLL_X), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
                if (cc_ne(cpu))              /* jne 0x0070 */
                    cpu->si = 0x28;          /* mov si, 0x28 */
                else
                    cpu->si = 0x27;          /* mov si, 0x27 */
                break;
            default:
                recomp_dispatch(cpu, SEG_1D0A, target);
                return;
            }
        }
    }

    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (!cc_e(cpu)) {                        /* je 0x00E2 */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->si);                /* push si */
        far_call(cpu, SEG_1D0A, fn_195ED);   /* call 195E:000D get_string */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1D0A, fn_13336);   /* call 10AE:2856 show_message_box */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
    }
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1D656: address shim for existing call sites. */
void fn_1D656(CPU *cpu) { show_land_screen_help(cpu); }

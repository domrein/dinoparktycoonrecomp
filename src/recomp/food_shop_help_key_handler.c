/*
 * food_shop_help_key_handler.c - cleaned body of fn_1F5FF (linear 0x1F5FF).
 *
 * Far (retf), entry 1D0A:255F. One word argument ss:[bp+6]: the hovered
 * object id. SI saved. Stack check. Installed as the help key handler
 * ds:[0x97F3] = 1D0A:255F by start_food_shop_screen (fn_201E8); park_frame
 * calls ds:[0x97F3](id) for key 0x35.
 *
 * Picks a strings.dat help text from the hovered id:
 *   0 (nothing hovered): 0x3F if food page ds:[0x5EE1] == 0xFFFF,
 *       else 0x45 if food item ds:[0x5EDF] == 0xFFFF, else 0x46
 *   0x71: 0x40      0x72: 0x41      0x73: 0x42
 *   0x74, 0x75, 0x76: 0x43 (jump table cs:0x25FD, index id - 0x73)
 *   0x67, 0x68: 0x44
 *   otherwise none (SI = 0xFFFF)
 * If a text was chosen: show_message_box(get_string(SI, 0, 0, 0), 0, 0, 0).
 *
 * The bytes after the retf are the jump table (decoded as instructions,
 * then a fallthrough into food_purchase_affordability); they are
 * unreachable and stay in the commented lifted copy. So does the
 * unreachable duplicate jmp after SI = 0x46.
 *
 * The name food_shop_help_key_handler is inferred from behavior.
 * fn_1F5FF is a one-line shim.
 *
 * src/recomp/fn_1F5FF_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID     0x6     /* hovered object id */
#define FOOD_PAGE  0x5EE1  /* food page, 0xFFFF = none (inferred) */
#define FOOD_ITEM  0x5EDF  /* food item on that page, 0xFFFF = none (inferred) */

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1F5FF(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1F5FF");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1F5FF_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1F5FF_00000F:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->bx, 0x72);         /* cmp bx, 0x72 */
//     if (cc_e(cpu)) goto L_fn_1F5FF_000065;   /* je 0x0065 */
//     if (cc_g(cpu)) goto L_fn_1F5FF_000032;   /* jg 0x0032 */
//     flags_cmp16(cpu, cpu->bx, 0x68);         /* cmp bx, 0x68 */
//     if (cc_e(cpu)) goto L_fn_1F5FF_000074;   /* je 0x0074 */
//     if (cc_g(cpu)) goto L_fn_1F5FF_00002B;   /* jg 0x002B */
//     { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
//     if (cc_e(cpu)) goto L_fn_1F5FF_000041;   /* je 0x0041 */
//     flags_cmp16(cpu, cpu->bx, 0x67);         /* cmp bx, 0x67 */
//     if (cc_e(cpu)) goto L_fn_1F5FF_000074;   /* je 0x0074 */
//     goto L_fn_1F5FF_000079;                  /* jmp 0x0079 */
// L_fn_1F5FF_00002B:;
//     flags_cmp16(cpu, cpu->bx, 0x71);         /* cmp bx, 0x71 */
//     if (cc_e(cpu)) goto L_fn_1F5FF_000060;   /* je 0x0060 */
//     goto L_fn_1F5FF_000079;                  /* jmp 0x0079 */
// L_fn_1F5FF_000032:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x73)); /* sub bx, 0x73 */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_a(cpu)) goto L_fn_1F5FF_000079;   /* ja 0x0079 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x25FD)); /* jmp word cs:[bx+0x25FD] */
//       switch (_t) {
//         case 0x25C9: goto L_fn_1F5FF_00006A;
//         case 0x25CE: goto L_fn_1F5FF_00006F;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1F5FF_000041:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1F5FF_00004D;  /* jne 0x004D */
//     cpu->si = (uint16_t)(0x3F);              /* mov si, 0x3F */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_00004D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EDF), 0xFFFF); /* cmp word ds:[0x5EDF], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1F5FF_000059;  /* jne 0x0059 */
//     cpu->si = (uint16_t)(0x45);              /* mov si, 0x45 */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_000059:;
//     cpu->si = (uint16_t)(0x46);              /* mov si, 0x46 */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_000060:;
//     cpu->si = (uint16_t)(0x40);              /* mov si, 0x40 */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_000065:;
//     cpu->si = (uint16_t)(0x41);              /* mov si, 0x41 */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_00006A:;
//     cpu->si = (uint16_t)(0x42);              /* mov si, 0x42 */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_00006F:;
//     cpu->si = (uint16_t)(0x43);              /* mov si, 0x43 */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_000074:;
//     cpu->si = (uint16_t)(0x44);              /* mov si, 0x44 */
//     goto L_fn_1F5FF_00007C;                  /* jmp 0x007C */
// L_fn_1F5FF_000079:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
// L_fn_1F5FF_00007C:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1F5FF_00009B;   /* je 0x009B */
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
// L_fn_1F5FF_00009B:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->sp = cpu->bp; cpu->bp = pop16(cpu); /* leave */
//     { uint16_t _r = cpu->ax & 0x25CE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x25CE */
//     /* UNHANDLED: into */                    /* into */
//     { uint16_t _r = cpu->ax & 0x25CE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x25CE */
//     fn_1F6A5(cpu); return;                   /* fallthrough 0x01F6A5 */
// }
void food_shop_help_key_handler(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1F5FF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1D0A);

    cpu->bx = bp16(cpu, ARG_ID);             /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x72);         /* cmp bx, 0x72 */
    if (cc_e(cpu)) {                         /* je 0x0065: id 0x72 */
        cpu->si = 0x41;                      /* mov si, 0x41 */
    } else if (cc_g(cpu)) {                  /* jg 0x0032: id > 0x72 (signed) */
        cpu->bx = flags_sub16(cpu, cpu->bx, 0x73); /* sub bx, 0x73 */
        flags_cmp16(cpu, cpu->bx, 0x3);      /* cmp bx, 0x3 */
        if (cc_a(cpu)) {                     /* ja 0x0079 */
            cpu->si = 0xFFFF;                /* mov si, 0xFFFF */
        } else {
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            /* jmp word cs:[bx+0x25FD]; table at 0x1F69D: 25C9 25CE 25CE 25CE. */
            switch (cpu->bx) {
            case 0:                          /* id 0x73 -> 0x1F669 */
                cpu->si = 0x42;              /* mov si, 0x42 */
                break;
            case 2:                          /* id 0x74 -> 0x1F66E */
            case 4:                          /* id 0x75 -> 0x1F66E */
            case 6:                          /* id 0x76 -> 0x1F66E */
                cpu->si = 0x43;              /* mov si, 0x43 */
                break;
            default:
                recomp_dispatch(cpu, SEG_1D0A, mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x25FD)));
                return;
            }
        }
    } else {                                 /* id < 0x72 (signed) */
        flags_cmp16(cpu, cpu->bx, 0x68);     /* cmp bx, 0x68 */
        if (cc_e(cpu)) {                     /* je 0x0074: id 0x68 */
            cpu->si = 0x44;                  /* mov si, 0x44 */
        } else if (cc_g(cpu)) {              /* jg 0x002B: 0x68 < id < 0x72 */
            flags_cmp16(cpu, cpu->bx, 0x71); /* cmp bx, 0x71 */
            if (cc_e(cpu)) {                 /* je 0x0060: id 0x71 */
                cpu->si = 0x40;              /* mov si, 0x40 */
            } else {
                cpu->si = 0xFFFF;            /* mov si, 0xFFFF */
            }
        } else {                             /* id <= 0x68 (signed) */
            cpu->bx = logic16(cpu, (uint16_t)(cpu->bx | cpu->bx)); /* or bx, bx */
            if (cc_e(cpu)) {                 /* je 0x0041: id 0 (nothing hovered) */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FOOD_PAGE), 0xFFFF); /* cmp word ds:[0x5EE1], 0xFFFF */
                if (cc_ne(cpu)) {            /* jne 0x004D */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FOOD_ITEM), 0xFFFF); /* cmp word ds:[0x5EDF], 0xFFFF */
                    if (cc_ne(cpu))          /* jne 0x0059 */
                        cpu->si = 0x46;      /* mov si, 0x46 */
                    else
                        cpu->si = 0x45;      /* mov si, 0x45 */
                } else {
                    cpu->si = 0x3F;          /* mov si, 0x3F */
                }
            } else {
                flags_cmp16(cpu, cpu->bx, 0x67); /* cmp bx, 0x67 */
                if (cc_e(cpu))               /* je 0x0074: id 0x67 */
                    cpu->si = 0x44;          /* mov si, 0x44 */
                else
                    cpu->si = 0xFFFF;        /* mov si, 0xFFFF */
            }
        }
    }

    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (!cc_e(cpu)) {                        /* je 0x009B */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->si);                /* push si */
        far_call(cpu, SEG_1D0A, fn_195ED);    /* call 195E:000D get_string */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1D0A, fn_13336);    /* call 10AE:2856 show_message_box */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
    }
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1F5FF: address shim for existing call sites. */
void fn_1F5FF(CPU *cpu) { food_shop_help_key_handler(cpu); }

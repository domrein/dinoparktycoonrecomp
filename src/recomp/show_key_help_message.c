/*
 * show_key_help_message.c - cleaned body of fn_1B5D1 (linear 0x1B5D1).
 *
 * Far, entry 1B5D:0001. One word argument: key / control id [bp+6] (BX).
 * SI (string index) saved. Stack check. No direct call, jump or stored
 * far pointer to this entry was found in DINOPARK.EXE; it is in the
 * dispatch table.
 *
 *   id 0x64 -> string 0x0F      id 0x67 -> string 0x12
 *   id 0x65 -> string 0x10      id 0x68 -> string 0x13
 *   id 0x66 -> string 0x11      id 0x69 -> string 0x14
 *   id 0x01 -> string 0x15      id 0x6A -> string 0x18
 *   id 0x03 -> string 0x16
 *   id 0x0B -> string 0x17
 *   otherwise none (SI = 0xFFFF)
 *   ids 0x67..0x6A go through the jump table cs:0x9F (index id - 0x67).
 *   if a string was chosen: show_message_box(get_string(SI, 0, 0, 0), 0, 0, 0)
 *
 * The jump is the switch on BX fixed in todo.md ("Keep fn_1B5D1's jump
 * inside the function"), kept as is. The bytes after the retf are the
 * jump table (decoded as instructions, then a fallthrough into
 * show_next_ticker_message); they are unreachable and stay in the lifted
 * comment.
 *
 * The name show_key_help_message is inferred from behavior. fn_1B5D1 is a
 * one-line shim.
 *
 * src/recomp/fn_1B5D1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1B5D1(CPU *cpu)
// {
//     cpu->cs = SEG_1A4E;
//     RECOMP_ENTER("fn_1B5D1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1B5D1_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1B5D1_00000F:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
//     if (cc_e(cpu)) goto L_fn_1B5D1_000051;   /* je 0x0051 */
//     if (cc_g(cpu)) goto L_fn_1B5D1_000038;   /* jg 0x0038 */
//     flags_cmp16(cpu, cpu->bx, 0xB);          /* cmp bx, 0xB */
//     if (cc_e(cpu)) goto L_fn_1B5D1_00006F;   /* je 0x006F */
//     if (cc_g(cpu)) goto L_fn_1B5D1_00002C;   /* jg 0x002C */
//     flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
//     if (cc_e(cpu)) goto L_fn_1B5D1_000065;   /* je 0x0065 */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_e(cpu)) goto L_fn_1B5D1_00006A;   /* je 0x006A */
//     goto L_fn_1B5D1_000079;                  /* jmp 0x0079 */
// L_fn_1B5D1_00002C:;
//     flags_cmp16(cpu, cpu->bx, 0x64);         /* cmp bx, 0x64 */
//     if (cc_e(cpu)) goto L_fn_1B5D1_000047;   /* je 0x0047 */
//     flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
//     if (cc_e(cpu)) goto L_fn_1B5D1_00004C;   /* je 0x004C */
//     goto L_fn_1B5D1_000079;                  /* jmp 0x0079 */
// L_fn_1B5D1_000038:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x67)); /* sub bx, 0x67 */
//     flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
//     if (cc_a(cpu)) goto L_fn_1B5D1_000079;   /* ja 0x0079 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     /* jmp word cs:[bx+0x9F]. Table lives in segment 1B5D, right after this
//        function's retf, and every target is a mov si still in fn_1B5D1.
//        The lift read segment 1A4E and returned, so the push bp / push si
//        frame stayed live and these four keys never set si. */
//     switch (cpu->bx) {
//     case 0: goto L_fn_1B5D1_000056;
//     case 2: goto L_fn_1B5D1_00005B;
//     case 4: goto L_fn_1B5D1_000060;
//     case 6: goto L_fn_1B5D1_000074;
//     default: goto L_fn_1B5D1_000079;
//     }
// L_fn_1B5D1_000047:;
//     cpu->si = (uint16_t)(0xF);               /* mov si, 0xF */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_00004C:;
//     cpu->si = (uint16_t)(0x10);              /* mov si, 0x10 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_000051:;
//     cpu->si = (uint16_t)(0x11);              /* mov si, 0x11 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_000056:;
//     cpu->si = (uint16_t)(0x12);              /* mov si, 0x12 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_00005B:;
//     cpu->si = (uint16_t)(0x13);              /* mov si, 0x13 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_000060:;
//     cpu->si = (uint16_t)(0x14);              /* mov si, 0x14 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_000065:;
//     cpu->si = (uint16_t)(0x15);              /* mov si, 0x15 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_00006A:;
//     cpu->si = (uint16_t)(0x16);              /* mov si, 0x16 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_00006F:;
//     cpu->si = (uint16_t)(0x17);              /* mov si, 0x17 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_000074:;
//     cpu->si = (uint16_t)(0x18);              /* mov si, 0x18 */
//     goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
// L_fn_1B5D1_000079:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
// L_fn_1B5D1_00007C:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1B5D1_00009B;   /* je 0x009B */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1B5D1_00009B:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     push16(cpu, cpu->di);                    /* push di */
//     mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->bl))); /* add byte ds:[si], bl */
//     cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
//     mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->di), cpu->dh))); /* add byte ds:[di], dh */
//     fn_1B677(cpu); return;                   /* fallthrough 0x01B677 */
// }

#define ARG_ID 0x6

void show_key_help_message(CPU *cpu)
{

    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1B5D1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1A4E);

    cpu->bx = bp16(cpu, ARG_ID);             /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
    if (cc_e(cpu)) {                         /* je 0x0051 */
        cpu->si = 0x11;                      /* mov si, 0x11 */
    } else if (cc_g(cpu)) {                  /* jg 0x0038: id > 0x66 */
        cpu->bx = flags_sub16(cpu, cpu->bx, 0x67); /* sub bx, 0x67 */
        flags_cmp16(cpu, cpu->bx, 0x3);      /* cmp bx, 0x3 */
        if (cc_a(cpu)) {                     /* ja 0x0079 */
            cpu->si = 0xFFFF;                /* mov si, 0xFFFF */
        } else {
            cpu->bx = shl16(cpu, cpu->bx, 0x1); /* shl bx, 0x1 */
            /* jmp word cs:[bx+0x9F]; see the lifted comment. */
            switch (cpu->bx) {
            case 0:                          /* id 0x67 */
                cpu->si = 0x12;              /* mov si, 0x12 */
                break;
            case 2:                          /* id 0x68 */
                cpu->si = 0x13;              /* mov si, 0x13 */
                break;
            case 4:                          /* id 0x69 */
                cpu->si = 0x14;              /* mov si, 0x14 */
                break;
            case 6:                          /* id 0x6A */
                cpu->si = 0x18;              /* mov si, 0x18 */
                break;
            default:
                cpu->si = 0xFFFF;            /* mov si, 0xFFFF */
                break;
            }
        }
    } else {                                 /* id < 0x66 */
        flags_cmp16(cpu, cpu->bx, 0xB);      /* cmp bx, 0xB */
        if (cc_e(cpu)) {                     /* je 0x006F */
            cpu->si = 0x17;                  /* mov si, 0x17 */
        } else if (cc_g(cpu)) {              /* jg 0x002C: 0x0B < id < 0x66 */
            flags_cmp16(cpu, cpu->bx, 0x64); /* cmp bx, 0x64 */
            if (cc_e(cpu)) {                 /* je 0x0047 */
                cpu->si = 0xF;               /* mov si, 0xF */
            } else {
                flags_cmp16(cpu, cpu->bx, 0x65); /* cmp bx, 0x65 */
                if (cc_e(cpu)) {             /* je 0x004C */
                    cpu->si = 0x10;          /* mov si, 0x10 */
                } else {
                    cpu->si = 0xFFFF;        /* mov si, 0xFFFF */
                }
            }
        } else {                             /* id <= 0x0B */
            flags_cmp16(cpu, cpu->bx, 0x1);  /* cmp bx, 0x1 */
            if (cc_e(cpu)) {                 /* je 0x0065 */
                cpu->si = 0x15;              /* mov si, 0x15 */
            } else {
                flags_cmp16(cpu, cpu->bx, 0x3); /* cmp bx, 0x3 */
                if (cc_e(cpu)) {             /* je 0x006A */
                    cpu->si = 0x16;          /* mov si, 0x16 */
                } else {
                    cpu->si = 0xFFFF;        /* mov si, 0xFFFF */
                }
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
        far_call(cpu, SEG_1A4E, fn_195ED);   /* call 195E:000D get_string */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        push16(cpu, cpu->dx);                /* push dx */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1A4E, fn_13336);   /* call 10AE:2856 show_message_box */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
    }
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1B5D1: address shim for existing call sites. */
void fn_1B5D1(CPU *cpu) { show_key_help_message(cpu); }

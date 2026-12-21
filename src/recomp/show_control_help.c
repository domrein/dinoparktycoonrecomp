/*
 * show_control_help.c - cleaned body of fn_1E948 (linear 0x1E948).
 *
 * Far, entry 1D0A:1C3E. Argument: control / hotspot id at ss:[bp+6]. No
 * frame. SI (help string index) is saved.
 *
 *   id 0x69        -> string 0x32 "You do not have enough money to buy a pen."
 *   id 0x6A..0x6E  -> strings 0x33..0x37 (jump table cs:0x195E, index id - 0x6A)
 *   id 0x6F        -> none
 *   id 0x70        -> string 0x3E "Click on the HIRE button ..."
 *   id > 0x70      -> none
 *   id 0           -> string 0x30 if scroll ds:0x3DEE == 0, else 0x31
 *   id 1           -> string 0x3D
 *   id 2           -> string 0x3A if scroll ds:0x3DEE == 0, else 0x3B
 *   id 3..0xC      -> none
 *   id 0xD, 0xE    -> strings 0x38, 0x39 (jump table cs:0x196C, index id)
 *   id 0xF..0x68   -> none
 *   if a string was chosen: message box fn_13336(get_string(si, 0, 0, 0), ...)
 *
 * The jump tables are still read from the code segment, as in the lift.
 * The code after the retf (jump-table data decoded as instructions, then a
 * routine returning the staff wage ds:0x5D49[type], inferred) is kept
 * verbatim. The name show_control_help is inferred from behavior.
 * fn_1E948 is a one-line shim.
 *
 * src/recomp/fn_1E948_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define SCROLL_X        0x3DEE   /* park scroll position */
#define ARG_ID          0x6

// Old lifted code, kept for review:
//
// void fn_1E948(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E948");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E948_00000F;   /* ja 0x000F */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E948_00000F:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     flags_cmp16(cpu, cpu->bx, 0x69);         /* cmp bx, 0x69 */
//     if (cc_e(cpu)) goto L_fn_1E948_00004C;   /* je 0x004C */
//     if (cc_g(cpu)) goto L_fn_1E948_000025;   /* jg 0x0025 */
//     flags_cmp16(cpu, cpu->bx, 0xE);          /* cmp bx, 0xE */
//     if (cc_a(cpu)) goto L_fn_1E948_000091;   /* ja 0x0091 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x196C)); /* jmp word cs:[bx+0x196C] */
//       switch (_t) {
//         case 0x18DC: goto L_fn_1E948_000034;
//         case 0x1934: goto L_fn_1E948_00008C;
//         case 0x191C: goto L_fn_1E948_000074;
//         case 0x1939: goto L_fn_1E948_000091;
//         case 0x192F: goto L_fn_1E948_000087;
//         case 0x1912: goto L_fn_1E948_00006A;
//         case 0x1917: goto L_fn_1E948_00006F;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1E948_000025:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x6A)); /* sub bx, 0x6A */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_a(cpu)) goto L_fn_1E948_000091;   /* ja 0x0091 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x195E)); /* jmp word cs:[bx+0x195E] */
//       switch (_t) {
//         case 0x18F9: goto L_fn_1E948_000051;
//         case 0x18FE: goto L_fn_1E948_000056;
//         case 0x1903: goto L_fn_1E948_00005B;
//         case 0x1908: goto L_fn_1E948_000060;
//         case 0x190D: goto L_fn_1E948_000065;
//         case 0x1939: goto L_fn_1E948_000091;
//         case 0x18EF: goto L_fn_1E948_000047;
//         default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
//       } }
// L_fn_1E948_000034:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1E948_000040;  /* jne 0x0040 */
//     cpu->si = (uint16_t)(0x30);              /* mov si, 0x30 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000040:;
//     cpu->si = (uint16_t)(0x31);              /* mov si, 0x31 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000047:;
//     cpu->si = (uint16_t)(0x3E);              /* mov si, 0x3E */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_00004C:;
//     cpu->si = (uint16_t)(0x32);              /* mov si, 0x32 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000051:;
//     cpu->si = (uint16_t)(0x33);              /* mov si, 0x33 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000056:;
//     cpu->si = (uint16_t)(0x34);              /* mov si, 0x34 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_00005B:;
//     cpu->si = (uint16_t)(0x35);              /* mov si, 0x35 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000060:;
//     cpu->si = (uint16_t)(0x36);              /* mov si, 0x36 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000065:;
//     cpu->si = (uint16_t)(0x37);              /* mov si, 0x37 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_00006A:;
//     cpu->si = (uint16_t)(0x38);              /* mov si, 0x38 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_00006F:;
//     cpu->si = (uint16_t)(0x39);              /* mov si, 0x39 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000074:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1E948_000080;  /* jne 0x0080 */
//     cpu->si = (uint16_t)(0x3A);              /* mov si, 0x3A */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000080:;
//     cpu->si = (uint16_t)(0x3B);              /* mov si, 0x3B */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000087:;
//     cpu->si = (uint16_t)(0x3C);              /* mov si, 0x3C */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_00008C:;
//     cpu->si = (uint16_t)(0x3D);              /* mov si, 0x3D */
//     goto L_fn_1E948_000094;                  /* jmp 0x0094 */
// L_fn_1E948_000091:;
//     cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
// L_fn_1E948_000094:;
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1E948_0000B3;   /* je 0x00B3 */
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
// L_fn_1E948_0000B3:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->flags |= FLAG_CF;                   /* stc */
//     cpu->dh = (uint8_t)(flags_sbb(cpu, cpu->dh, cpu->bh, 8)); /* sbb dh, bh */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->al, 8))); /* sbb byte ss:[bp+di], al */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cx, 16))); /* sbb word ds:[bx+si], cx */
//     mem_write16(cpu, cpu->ds, cpu->di, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->di), cpu->cx, 16))); /* sbb word ds:[di], cx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     cpu->di = (uint16_t)(flags_sbb(cpu, cpu->di, cpu->bp, 16)); /* sbb di, bp */
//     cpu->ah = (uint8_t)(flags_sbb(cpu, cpu->ah, cpu->bl, 8)); /* sbb ah, bl */
//     mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->dh, 8))); /* sbb byte ds:[si], dh */
//     mem_write16(cpu, cpu->ds, cpu->si, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->si), cpu->bx, 16))); /* sbb word ds:[si], bx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->bx), cpu->bp, 16))); /* sbb word ds:[bx], bp */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->dx, 16))); /* sbb word ss:[bp+si], dx */
//     mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->bx), cpu->dx, 16))); /* sbb word ds:[bx], dx */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dx, 16))); /* sbb word ds:[di+-0x75], dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E948_0000F0;   /* ja 0x00F0 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E948_0000F0:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void show_control_help(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E948");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1D0A);
    /* BX = control / hotspot id; SI = help string index, -1 = no help */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_ID)); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x69);         /* cmp bx, 0x69 */
    /* id 0x69: string 0x32 "You do not have enough money to buy a pen." */
    if (cc_e(cpu)) {                 /* je 0x004C: id 0x69 */
        cpu->si = (uint16_t)(0x32);              /* mov si, 0x32 */
    } else if (cc_g(cpu)) {          /* jg 0x0025: id > 0x69 */
        /* ids 0x6A..0x70: second jump table (cs:0x195E), index id - 0x6A */
        cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x6A)); /* sub bx, 0x6A */
        flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
        if (cc_a(cpu)) {             /* ja 0x0091: id > 0x70 */
            cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
        } else {
            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
            { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x195E)); /* jmp word cs:[bx+0x195E] */
                switch (_t) {            /* jmp word cs:[bx+0x195E] */
                /* 0x6A..0x6E: strings 0x33..0x37 (BUY, land area, plot, employee, HIRE/FIRE help) */
                case 0x18F9:             /* id 0x6A */
                    cpu->si = (uint16_t)(0x33);              /* mov si, 0x33 */
                    break;
                case 0x18FE:             /* id 0x6B */
                    cpu->si = (uint16_t)(0x34);              /* mov si, 0x34 */
                    break;
                case 0x1903:             /* id 0x6C */
                    cpu->si = (uint16_t)(0x35);              /* mov si, 0x35 */
                    break;
                case 0x1908:             /* id 0x6D */
                    cpu->si = (uint16_t)(0x36);              /* mov si, 0x36 */
                    break;
                case 0x190D:             /* id 0x6E */
                    cpu->si = (uint16_t)(0x37);              /* mov si, 0x37 */
                    break;
                case 0x1939:             /* id 0x6F: no help */
                    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
                    break;
                /* 0x70: string 0x3E "Click on the HIRE button..." */
                case 0x18EF:             /* id 0x70 */
                    cpu->si = (uint16_t)(0x3E);              /* mov si, 0x3E */
                    break;
                default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
                } }
        }
    } else {                         /* id < 0x69 */
        /* ids 0..0xE: first jump table (cs:0x196C), index id */
        flags_cmp16(cpu, cpu->bx, 0xE);          /* cmp bx, 0xE */
        if (cc_a(cpu)) {             /* ja 0x0091: 0x0F <= id <= 0x68 */
            cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
        } else {
            cpu->bx = shl16(cpu, cpu->bx, (uint8_t)(0x1)); /* shl bx, 0x1 */
            { uint16_t _t = mem_read16(cpu, SEG_1D0A, (uint16_t)(cpu->bx + 0x196C)); /* jmp word cs:[bx+0x196C] */
                switch (_t) {            /* jmp word cs:[bx+0x196C] */
                /* id 0: string 0x30 or 0x31 depending on scroll ds:0x3DEE */
                case 0x18DC:             /* id 0 */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCROLL_X), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
                    if (cc_e(cpu))                   /* scroll == 0: string 0x30 (original jne 0x0040 jumped to 0x31) */
                        cpu->si = (uint16_t)(0x30);              /* mov si, 0x30 */
                    else
                        cpu->si = (uint16_t)(0x31);              /* mov si, 0x31 */
                    break;
                /* id 1: string 0x3D */
                case 0x1934:             /* id 1 */
                    cpu->si = (uint16_t)(0x3D);              /* mov si, 0x3D */
                    break;
                /* id 2: string 0x3A or 0x3B depending on scroll ds:0x3DEE */
                case 0x191C:             /* id 2 */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCROLL_X), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
                    if (cc_e(cpu))                   /* scroll == 0: string 0x3A (original jne 0x0080 jumped to 0x3B) */
                        cpu->si = (uint16_t)(0x3A);              /* mov si, 0x3A */
                    else
                        cpu->si = (uint16_t)(0x3B);              /* mov si, 0x3B */
                    break;
                case 0x1939:             /* ids 3..0xC: no help */
                    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
                    break;
                case 0x192F:             /* unused table slot */
                    cpu->si = (uint16_t)(0x3C);              /* mov si, 0x3C */
                    break;
                /* id 0xD: string 0x38 */
                case 0x1912:             /* id 0xD */
                    cpu->si = (uint16_t)(0x38);              /* mov si, 0x38 */
                    break;
                /* id 0xE: string 0x39 */
                case 0x1917:             /* id 0xE */
                    cpu->si = (uint16_t)(0x39);              /* mov si, 0x39 */
                    break;
                default: recomp_dispatch(cpu, SEG_1D0A, _t); return;
                } }
        }
    }
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    /* show the help string in a message box: fn_13336(get_string(si, 0, 0, 0), ...) */
    if (!cc_e(cpu)) {                  /* cmp si, 0xFFFF; je 0x00B3: no help for this id */
        cpu->ax = logic16(cpu, 0); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->dx = logic16(cpu, 0); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->si);                    /* push si */
        far_call(cpu, SEG_1D0A, fn_195ED);           /* call 195E:000D */
        pop_args(cpu, 0x2);                          /* add sp, 0x2 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_13336);           /* call 10AE:2856 */
        pop_args(cpu, 0xA);                          /* add sp, 0xA */
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    return;

    /* Unreachable tail, kept verbatim: the two jump tables (decoded as
     * instructions) followed by a second routine (stack check, then AX =
     * staff wage ds:0x5D49[type * 0x36], inferred). It is kept so the
     * behavior matches the lift even if the tail were entered. */
    cpu->flags |= FLAG_CF;                   /* stc */
    cpu->dh = (uint8_t)(flags_sbb(cpu, cpu->dh, cpu->bh, 8)); /* sbb dh, bh */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->al, 8))); /* sbb byte ss:[bp+di], al */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cx, 16))); /* sbb word ds:[bx+si], cx */
    mem_write16(cpu, cpu->ds, cpu->di, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->di), cpu->cx, 16))); /* sbb word ds:[di], cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    cpu->di = (uint16_t)(flags_sbb(cpu, cpu->di, cpu->bp, 16)); /* sbb di, bp */
    cpu->ah = (uint8_t)(flags_sbb(cpu, cpu->ah, cpu->bl, 8)); /* sbb ah, bl */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_sbb(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->dh, 8))); /* sbb byte ds:[si], dh */
    mem_write16(cpu, cpu->ds, cpu->si, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->si), cpu->bx, 16))); /* sbb word ds:[si], bx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->bx), cpu->bp, 16))); /* sbb word ds:[bx], bp */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->di, 16))); /* sbb word ds:[bx+di], di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->dx, 16))); /* sbb word ss:[bp+si], dx */
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, cpu->bx), cpu->dx, 16))); /* sbb word ds:[bx], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dx, 16))); /* sbb word ds:[di+-0x75], dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1E948_0000F0;   /* ja 0x00F0 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1E948_0000F0:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49))); /* mov ax, word ds:[bx+0x5D49] */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void fn_1E948(CPU *cpu) { show_control_help(cpu); }

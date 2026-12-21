/*
 * quarter_end_blocked_in_view (inferred) - linear 0x2CA18 (28FF:3A28).
 *
 * Far call (also recurses via push cs / call near), no arguments. SI saved.
 * Called from run_view_event_loop and year_end_tax_and_ledger_shift.
 *
 * Returns AX = 1 if quarter-end processing must be deferred in the current
 * view mode ds:[0x3C5A], or AX = 0 if quarter-end may run now.
 * Dispatches ds:[0x3C5A] - 2 (when unsigned <= 8) through the CS jump table
 * at SEG_28FF:0x3A74:
 *   0x3A47 -> return 1 (blocked)
 *   0x3A4C -> if ds:[0x3C5E] == 5 return 1; else temporarily copy
 *             ds:[0x3C5E] into ds:[0x3C5A], recurse, copy ds:[0x3C5A]
 *             back to ds:[0x3C5E], return recursive result
 *   0x3A6E -> return 0 (allowed)
 *   default -> recomp_dispatch(SEG_28FF, target)
 *
 * The bytes after retf in the lifted copy are the CS jump-table words
 * disassembled as instructions; they are unreachable and kept only in the
 * commented lift above.
 */
#include "clean_ops.h"

// void fn_2CA18(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2CA18");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2CA18_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2CA18_00000C:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x2)); /* sub bx, 0x2 */
//     flags_cmp16(cpu, cpu->bx, 0x8);          /* cmp bx, 0x8 */
//     if (cc_a(cpu)) goto L_fn_2CA18_000046;   /* ja 0x0046 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x3A74)); /* jmp word cs:[bx+0x3A74] */
//       switch (_t) {
//         case 0x3A47: goto L_fn_2CA18_00001F;
//         case 0x3A4C: goto L_fn_2CA18_000024;
//         case 0x3A6E: goto L_fn_2CA18_000046;
//         default: recomp_dispatch(cpu, SEG_28FF, _t); return;
//       } }
// L_fn_2CA18_00001F:;
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
// L_fn_2CA18_000024:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5E), 0x5); /* cmp word ds:[0x3C5E], 0x5 */
//     if (cc_e(cpu)) goto L_fn_2CA18_00003F;   /* je 0x003F */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5E)); /* mov ax, word ds:[0x3C5E] */
//     mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5A], ax */
//     push16(cpu, SEG_28FF);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2CA18(cpu);                           /* call 0x0000 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov ax, word ds:[0x3C5A] */
//     mem_write16(cpu, cpu->ds, 0x3C5E, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5E], ax */
//     goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
// L_fn_2CA18_00003F:;
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
//     goto L_fn_2CA18_000048;                  /* jmp 0x0048 */
// L_fn_2CA18_000046:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_2CA18_000048:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     flags_cmp8(cpu, cpu->cl, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->si + 0x3A))); /* cmp cl, byte ds:[si+0x3A] */
//     port_out8(cpu, cpu->dx, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; /* outsb */
//     flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3A))); /* cmp al, byte ds:[bx+0x3A] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     flags_cmp8(cpu, cpu->ch, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x3A))); /* cmp ch, byte ss:[bp+0x3A] */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     recomp_dispatch(cpu, 0x2CA7, 0x5); return; /* fallthrough 0x02CA75 */
// }

/* DGROUP globals */
#define VIEW_MODE           0x3C5A      /* current view / screen mode */
#define PREV_VIEW_MODE      0x3C5E      /* saved view mode (overlay / sub-screen) */

/* Jump table in SEG_28FF for view modes 2..10 */
#define VIEW_BASE           0x2
#define VIEW_MAX_INDEX      0x8
#define VIEW_JMPTABLE       0x3A74
#define CASE_BLOCKED        0x3A47
#define CASE_CHECK_PREV     0x3A4C
#define CASE_ALLOWED        0x3A6E
#define VIEW_MODE_BLOCKED_5 0x5

/* Linear 0x2CA18. */
void quarter_end_blocked_in_view(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2CA18");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_28FF);

    cpu->bx = mem_read16(cpu, cpu->ds, VIEW_MODE);
    cpu->bx = flags_sub16(cpu, cpu->bx, VIEW_BASE);
    flags_cmp16(cpu, cpu->bx, VIEW_MAX_INDEX);
    if (cc_a(cpu)) {
        cpu->si = logic16(cpu, 0); /* xor si, si */
    } else {
        cpu->bx = shl16(cpu, cpu->bx, 1);
        uint16_t target = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + VIEW_JMPTABLE));
        switch (target) {
        case CASE_BLOCKED:
            cpu->si = 1;
            break;
        case CASE_CHECK_PREV:
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PREV_VIEW_MODE), VIEW_MODE_BLOCKED_5);
            if (cc_e(cpu)) {
                cpu->si = 1;
            } else {
                cpu->ax = mem_read16(cpu, cpu->ds, PREV_VIEW_MODE);
                mem_write16(cpu, cpu->ds, VIEW_MODE, cpu->ax);
                far_call(cpu, SEG_28FF, quarter_end_blocked_in_view); /* push cs / call near */
                cpu->si = cpu->ax;
                cpu->ax = mem_read16(cpu, cpu->ds, VIEW_MODE);
                mem_write16(cpu, cpu->ds, PREV_VIEW_MODE, cpu->ax);
            }
            break;
        case CASE_ALLOWED:
            cpu->si = logic16(cpu, 0); /* xor si, si */
            break;
        default:
            recomp_dispatch(cpu, SEG_28FF, target);
            return;
        }
    }

    cpu->ax = cpu->si;
    cpu->si = pop16(cpu);
    far_return(cpu);
}

/* 0x2CA18: address shim for existing call sites. */
void fn_2CA18(CPU *cpu) { quarter_end_blocked_in_view(cpu); }

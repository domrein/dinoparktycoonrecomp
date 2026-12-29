/*
 * update_staff_hire_icons.c - cleaned body of fn_1E6DB (linear 0x1E6DB).
 *
 * Far, entry 1D0A:163B (push cs / near call from draw_staff_hire_summary
 * fn_1E74D). No arguments. 2 bytes of locals: saved ds:[0x3C5C] at
 * [bp-2]. SI saved. Stack check.
 *
 *   saved = ds:[0x3C5C]; if DG_SCROLL ds:[0x3DEE] == 0: ds:[0x3C5C] = 1
 *   count = saved staff ds:0xB9F6[ds:[0x5C2C]] (selected staff type)
 *   set_icon_state(0xD, count < 99)     (hire + button enabled while < 99)
 *   count = saved staff ds:0xB9F6[ds:[0x5C2C]] (read again)
 *   set_icon_state(0xE, count != 0)     (hire - button enabled while > 0)
 *   ds:[0x3C5C] = saved
 *
 * The name update_staff_hire_icons is inferred from behavior. fn_1E6DB is a
 * one-line shim.
 *
 * src/recomp/fn_1E6DB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1E6DB(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E6DB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E6DB_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E6DB_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5C)); /* mov ax, word ds:[0x3C5C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1E6DB_000025;  /* jne 0x0025 */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
// L_fn_1E6DB_000025:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x63); /* cmp word ds:[bx+-0x460A], 0x63 */
//     if (cc_ge(cpu)) goto L_fn_1E6DB_000037;  /* jge 0x0037 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     goto L_fn_1E6DB_000039;                  /* jmp 0x0039 */
// L_fn_1E6DB_000037:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_1E6DB_000039:;
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C2C)); /* mov bx, word ds:[0x5C2C] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1E6DB_000058;   /* je 0x0058 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     goto L_fn_1E6DB_00005A;                  /* jmp 0x005A */
// L_fn_1E6DB_000058:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_1E6DB_00005A:;
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0xE);               /* mov ax, 0xE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define SAVED_MODE      0x3C5C
#define SCROLL_X        0x3DEE
#define SELECTED_STAFF  0x5C2C
#define SAVED_STAFF     0xB9F6   /* ds:[bx - 0x460A] */
#define ICON_HIRE_PLUS  0xD
#define ICON_HIRE_MINUS 0xE
#define MAX_STAFF       0x63

void update_staff_hire_icons(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E6DB");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_1D0A);

    cpu->ax = mem_read16(cpu, cpu->ds, SAVED_MODE); /* mov ax, word ds:[0x3C5C] */
    set_bp16(cpu, -0x2, cpu->ax);            /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SCROLL_X), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_e(cpu))                           /* jne 0x0025 */
        mem_write16(cpu, cpu->ds, SAVED_MODE, 0x1); /* mov word ds:[0x3C5C], 0x1 */

    cpu->bx = mem_read16(cpu, cpu->ds, SELECTED_STAFF); /* mov bx, word ds:[0x5C2C] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STAFF)), MAX_STAFF); /* cmp word ds:[bx+-0x460A], 0x63 */
    if (cc_ge(cpu))                          /* jge 0x0037 */
        cpu->si = logic16(cpu, (uint16_t)(cpu->si ^ cpu->si)); /* xor si, si */
    else
        cpu->si = 0x1;                       /* mov si, 0x1 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = ICON_HIRE_PLUS;                /* mov ax, 0xD */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BF31);       /* call 0B29:0CA1 set_icon_state */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    cpu->bx = mem_read16(cpu, cpu->ds, SELECTED_STAFF); /* mov bx, word ds:[0x5C2C] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STAFF)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
    if (cc_e(cpu))                           /* je 0x0058 */
        cpu->si = logic16(cpu, (uint16_t)(cpu->si ^ cpu->si)); /* xor si, si */
    else
        cpu->si = 0x1;                       /* mov si, 0x1 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = ICON_HIRE_MINUS;               /* mov ax, 0xE */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_0BF31);       /* call 0B29:0CA1 set_icon_state */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    cpu->ax = bp16(cpu, -0x2);               /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, SAVED_MODE, cpu->ax); /* mov word ds:[0x3C5C], ax */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1E6DB: address shim for existing call sites. */
void fn_1E6DB(CPU *cpu) { update_staff_hire_icons(cpu); }

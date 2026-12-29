/*
 * init_view_entry (inferred) - linear 0x0B2D4 (0B29:0044).
 *
 * Near call (push cs / call near) from run_view_event_loop (fn_0B73A), which
 * calls it on entry to every view. Saves BP. Stack check.
 *
 *   ds:[0x91CF] = fn_01B4D() % 500 + 1   (signed idiv; countdown that
 *                fn_0B40A uses for the flyby animation)
 *   byte ds:[0x4292] = 0                (page select)
 *   clear_dirty_map(ds:[0x4292])        (fn_0C2C3, near call with CS pushed)
 *   clear_dirty_map(ds:[0x4292] == 0)   (neg / sbb / inc: 1 when the byte is 0)
 *   fn_05000(ds:0xA8B8, 0, 0x40)        (memset)
 *   call far [ds:0x97EF]                (screen enter hook)
 *
 * The byte ds:[0x4292] is re-read after each clear_dirty_map call, so a
 * callee that changes it changes the next argument.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0B2D4(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B2D4");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B2D4_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B2D4_00000E:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01B4D(cpu);                           /* call 0000:1B4D */
//     cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0017; recomp_div0("idiv16"); } } /* idiv bx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     mem_write16(cpu, cpu->ds, 0x91CF, (uint16_t)(cpu->dx)); /* mov word ds:[0x91CF], dx */
//     mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(0x0)); /* mov byte ds:[0x4292], 0x0 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C2C3(cpu);                           /* call 0x0FEF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C2C3(cpu);                           /* call 0x0FEF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(0x40);              /* mov ax, 0x40 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xA8B8);            /* mov ax, 0xA8B8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o=0x97EF; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97EF] */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define RAND_MODULUS        0x1F4   /* 500 */
#define DG_FLYBY_COUNTDOWN  0x91CF  /* word: countdown used by fn_0B40A */
#define DG_PAGE_SELECT      0x4292  /* byte: dirty-map / page select */
#define DG_ACT_FLAGS        0xA8B8  /* 0x40 bytes cleared here */
#define CLEAR_LEN           0x40
#define DG_ENTER_HOOK       0x97EF  /* far pointer: screen enter hook */

/* Linear 0x0B2D4. */
void init_view_entry(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B2D4");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_0B29);

    /* ds:[0x91CF] = rand() % 500 + 1 (countdown to the next flyby animation). */
    far_call(cpu, SEG_0B29, fn_01B4D);
    cpu->bx = RAND_MODULUS;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0B29; cpu->ip = 0x0017; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = inc16(cpu, cpu->dx);
    mem_write16(cpu, cpu->ds, DG_FLYBY_COUNTDOWN, cpu->dx);

    /* Page select = 0; clear dirty map 0, then dirty map (select == 0). */
    mem_write8(cpu, cpu->ds, DG_PAGE_SELECT, 0x0);
    cpu->al = mem_read8(cpu, cpu->ds, DG_PAGE_SELECT);
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0B29, clear_dirty_map);
    pop_args(cpu, 0x2);

    cpu->al = mem_read8(cpu, cpu->ds, DG_PAGE_SELECT);
    cpu->ah = 0x0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax); /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16); /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0B29, clear_dirty_map);
    pop_args(cpu, 0x2);

    /* memset(ds:0xA8B8, 0, 0x40) */
    cpu->ax = CLEAR_LEN;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = DG_ACT_FLAGS;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_0B29, fn_05000);
    pop_args(cpu, 0x8);

    /* Screen enter hook. */
    push16(cpu, SEG_0B29);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, mem_read16(cpu, cpu->ds, DG_ENTER_HOOK + 2), mem_read16(cpu, cpu->ds, DG_ENTER_HOOK));

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x0B2D4: address shim for existing call sites. */
void fn_0B2D4(CPU *cpu) { init_view_entry(cpu); }

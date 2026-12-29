/*
 * draw_pen_overlays.c - cleaned body of fn_140D1 (linear 0x140D1).
 *
 * Near call (push cs / call near), entry 13C5:0481. One word argument [bp+6] (SI): nonzero advances the animation. SI saved; local [bp-2] shape. If ds:[0xBFB7] >= 6: shape = (arg ? 8 : 0xC) + ds:[0x49FC]; if arg: ds:[0x49FE]++, and when it reaches 3, ds:[0x49FC] = (ds:[0x49FC] + 1) % 4 and ds:[0x49FE] = 0; draw_shape_and_mark_dirty(shape, 0x0103, 0x1B3, 0x33, 0). If ds:[0xA4DA] != -100 and arg: draw_shape_and_mark_dirty(0x71, 3, ds:[0xA4DC], ds:[0xA4DA] - font byte +0xB0B, 0). Called twice by update_pen_dinos (0 then 1).
 * *
 * The name draw_pen_overlays is inferred from behavior. fn_140D1 is a
 * one-line shim.
 *
 * src/recomp/fn_140D1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_140D1(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_140D1");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_140D1_000015;   /* ja 0x0015 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_140D1_000015:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x6); /* cmp word ds:[0xBFB7], 0x6 */
//     if (cc_l(cpu)) goto L_fn_140D1_00006E;   /* jl 0x006E */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_140D1_000025;   /* je 0x0025 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     goto L_fn_140D1_000028;                  /* jmp 0x0028 */
// L_fn_140D1_000025:;
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
// L_fn_140D1_000028:;
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x49FC))); /* add ax, word ds:[0x49FC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_140D1_000055;   /* je 0x0055 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x49FE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x49FE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x49FE] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x49FE), 0x3); /* cmp word ds:[0x49FE], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_140D1_000055;  /* jne 0x0055 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x49FC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x49FC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x49FC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x49FC), 0x4); /* cmp word ds:[0x49FC], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_140D1_00004F;  /* jne 0x004F */
//     mem_write16(cpu, cpu->ds, 0x49FC, (uint16_t)(0x0)); /* mov word ds:[0x49FC], 0x0 */
// L_fn_140D1_00004F:;
//     mem_write16(cpu, cpu->ds, 0x49FE, (uint16_t)(0x0)); /* mov word ds:[0x49FE], 0x0 */
// L_fn_140D1_000055:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1B3);             /* mov ax, 0x1B3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_140D1_00006E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
//     if (cc_e(cpu)) goto L_fn_140D1_0000A1;   /* je 0x00A1 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_e(cpu)) goto L_fn_140D1_0000A1;   /* je 0x00A1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0B))); /* mov al, byte es:[bx+0xB0B] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA4DA)); /* mov dx, word ds:[0xA4DA] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA4DC)); /* push word ds:[0xA4DC] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x71);              /* mov ax, 0x71 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_140D1_0000A1:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void draw_pen_overlays(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_140D1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_13C5);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x6); /* cmp word ds:[0xBFB7], 0x6 */
    if (!cc_l(cpu)) {                    /* jl 0x006E */
            { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
        if (!cc_e(cpu))                  /* je 0x0025 */
                cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
        else
                cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x49FC))); /* add ax, word ds:[0x49FC] */
            mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
            { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
        if (!cc_e(cpu)) {                /* je 0x0055 */
                { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x49FE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x49FE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x49FE] */
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x49FE), 0x3); /* cmp word ds:[0x49FE], 0x3 */
            if (cc_e(cpu)) {             /* jne 0x0055 */
                    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x49FC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x49FC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x49FC] */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x49FC), 0x4); /* cmp word ds:[0x49FC], 0x4 */
                if (cc_e(cpu))           /* jne 0x004F */
                        mem_write16(cpu, cpu->ds, 0x49FC, (uint16_t)(0x0)); /* mov word ds:[0x49FC], 0x0 */
                    mem_write16(cpu, cpu->ds, 0x49FE, (uint16_t)(0x0)); /* mov word ds:[0x49FE], 0x0 */
            }
        }
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x1B3);             /* mov ax, 0x1B3 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
            push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
            fn_0C392(cpu);                           /* call 0B29:1102 */
            cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA4DA), 0xFF9C); /* cmp word ds:[0xA4DA], 0xFF9C */
    if (!cc_e(cpu)) {                    /* je 0x00A1 */
            { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
        if (!cc_e(cpu)) {                /* je 0x00A1 */
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB0B))); /* mov al, byte es:[bx+0xB0B] */
                cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA4DA)); /* mov dx, word ds:[0xA4DA] */
                cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, mem_read16(cpu, cpu->ds, 0xA4DC)); /* push word ds:[0xA4DC] */
                cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x71);              /* mov ax, 0x71 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
                fn_0C392(cpu);                           /* call 0B29:1102 */
                cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
        }
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* 0x140D1: address shim for existing call sites. */
void fn_140D1(CPU *cpu) { draw_pen_overlays(cpu); }

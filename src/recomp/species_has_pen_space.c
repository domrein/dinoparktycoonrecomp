/*
 * species_has_pen_space.c - cleaned body of fn_25019 (linear 0x25019).
 *
 * Far, entry 234B:1B69. One word argument ss:[bp+6]: species. BP and SI
 * (species) saved. Stack check. Returns 1 or 0 in AX.
 *
 * Called from dinomart_screen_handler (buy) and setup_auction_scene.
 *
 *   species == ds:[0x4742] - 1 (last species): return 0
 *   for i = 0..9 (saved pen records, stride 0x14):
 *     saved state ds:0xB926[i] > -2 (signed) and saved species
 *       ds:0xB92A[i] == -1: return 1 (an empty pen)
 *     saved species == species and ds:0xB92C[i] < 2 (signed): return 1
 *   return 0
 *
 * Name inferred from behavior. fn_25019 is a one-line shim.
 *
 * src/recomp/fn_25019_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_25019(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_25019");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25019_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25019_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     if (cc_ne(cpu)) goto L_fn_25019_00001F;  /* jne 0x001F */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_25019_00001F:;
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     goto L_fn_25019_000069;                  /* jmp 0x0069 */
// L_fn_25019_000023:;
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFE); /* cmp word ds:[bx+-0x46DA], 0xFFFE */
//     if (cc_le(cpu)) goto L_fn_25019_000043;  /* jle 0x0043 */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D6)), 0xFFFF); /* cmp word ds:[bx+-0x46D6], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_25019_000062;   /* je 0x0062 */
// L_fn_25019_000043:;
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D6)), cpu->si); /* cmp word ds:[bx+-0x46D6], si */
//     if (cc_ne(cpu)) goto L_fn_25019_000068;  /* jne 0x0068 */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D4)), 0x2); /* cmp word ds:[bx+-0x46D4], 0x2 */
//     if (cc_ge(cpu)) goto L_fn_25019_000068;  /* jge 0x0068 */
// L_fn_25019_000062:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_25019_000068:;
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
// L_fn_25019_000069:;
//     flags_cmp16(cpu, cpu->cx, 0xA);          /* cmp cx, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_25019_000023;   /* jl 0x0023 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_SPECIES      0x6
#define SPECIES_COUNT    0x4742
#define SAVED_PEN_STATE  0xB926   /* saved pen[i] +0x0A, stride 0x14 */
#define SAVED_PEN_SPEC   0xB92A   /* saved pen[i] +0x0E, stride 0x14 */
#define SAVED_PEN_COUNT  0xB92C   /* saved pen[i] +0x10, stride 0x14 */
#define PEN_STRIDE       0x14
#define PEN_COUNT        0xA

static uint16_t saved_pen_word(CPU *cpu, uint16_t base)
{
    cpu->ax = cpu->cx;
    cpu->dx = PEN_STRIDE;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
    return mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + base));
}

/* Linear 0x25019. */
void species_has_pen_space(CPU *cpu)
{
    int found = 0;

    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25019");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, ARG_SPECIES);
    stack_check(cpu, SEG_234B);

    cpu->ax = mem_read16(cpu, cpu->ds, SPECIES_COUNT);
    cpu->ax = dec16(cpu, cpu->ax);
    flags_cmp16(cpu, cpu->ax, cpu->si);
    if (cc_e(cpu)) {
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);   /* last species: 0 */
    } else {
        cpu->cx = logic16(cpu, cpu->cx ^ cpu->cx);
        for (;;) {
            flags_cmp16(cpu, saved_pen_word(cpu, SAVED_PEN_STATE), 0xFFFE);
            if (!cc_le(cpu)) {
                flags_cmp16(cpu, saved_pen_word(cpu, SAVED_PEN_SPEC), 0xFFFF);
                if (cc_e(cpu)) {
                    found = 1;                       /* empty pen */
                    break;
                }
            }
            flags_cmp16(cpu, saved_pen_word(cpu, SAVED_PEN_SPEC), cpu->si);
            if (cc_e(cpu)) {
                flags_cmp16(cpu, saved_pen_word(cpu, SAVED_PEN_COUNT), 0x2);
                if (!cc_ge(cpu)) {
                    found = 1;                       /* pen with this species, < 2 */
                    break;
                }
            }
            cpu->cx = inc16(cpu, cpu->cx);
            flags_cmp16(cpu, cpu->cx, PEN_COUNT);
            RECOMP_TICK(cpu);
            if (!cc_l(cpu))
                break;
        }
        if (found)
            cpu->ax = 0x1;
        else
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    }
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x25019: address shim for existing call sites. */
void fn_25019(CPU *cpu) { species_has_pen_space(cpu); }

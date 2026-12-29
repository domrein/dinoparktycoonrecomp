/*
 * load_panel_object_view.c - cleaned body of fn_1E556 (linear 0x1E556).
 *
 * Far, entry 1D0A:14B6 (push cs / near call from handle_object_panel_control
 * fn_1ECE4 with sel = id - 0x69). One word argument: object index
 * [bp+6]. 2 bytes of locals: saved view level ds:[0x3F62] at [bp-2].
 * SI and DI saved. Stack check.
 *
 * Six 0x20-byte records at ds:0x5C5F: +0 index, +2/+4 view name far
 * pointer, +8 loaded flag, +0x1E loaded level.
 *   find SI = 0..5 with record[SI].index == argument (SI = 6 if none)
 *   if found and record[SI].loaded == 0:
 *     saved = ds:[0x3F62]
 *     record[SI].level = load_view_level(record[SI].name)
 *     select_view_level(saved)
 *     record[SI].loaded = 1
 *
 * The name load_panel_object_view is inferred from behavior. fn_1E556 is a
 * one-line shim.
 *
 * src/recomp/fn_1E556_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1E556(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E556");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E556_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E556_000013:;
//     cpu->di = (uint16_t)(0x6);               /* mov di, 0x6 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1E556_00002A;                  /* jmp 0x002A */
// L_fn_1E556_00001A:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C5F))); /* mov ax, word ds:[bx+0x5C5F] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* cmp ax, word ss:[bp+0x6] */
//     if (cc_e(cpu)) goto L_fn_1E556_00002E;   /* je 0x002E */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1E556_00002A:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1E556_00001A;   /* jl 0x001A */
// L_fn_1E556_00002E:;
//     flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
//     if (cc_e(cpu)) goto L_fn_1E556_00007C;   /* je 0x007C */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C67)), 0x0); /* cmp word ds:[bx+0x5C67], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1E556_00007C;  /* jne 0x007C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov ax, word ds:[0x3F62] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C63))); /* push word ds:[bx+0x5C63] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C61))); /* push word ds:[bx+0x5C61] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C7D), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x5C7D], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DBF1(cpu);                           /* call 0D88:0371 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5C67), (uint16_t)(0x1)); /* mov word ds:[bx+0x5C67], 0x1 */
// L_fn_1E556_00007C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_INDEX       0x6
#define PANEL_RECORDS   0x5C5F
#define REC_NAME_OFF    0x5C61
#define REC_NAME_SEG    0x5C63
#define REC_LOADED      0x5C67
#define REC_LEVEL       0x5C7D
#define VIEW_LEVEL      0x3F62
#define PANEL_COUNT     0x6

/* BX = SI << 5 (record offset). */
static void panel_record_offset(CPU *cpu)
{
    cpu->bx = cpu->si;                       /* mov bx, si */
    cpu->cl = 0x5;                           /* mov cl, 0x5 */
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl);  /* shl bx, cl */
}

void load_panel_object_view(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E556");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);

    cpu->di = PANEL_COUNT;                   /* mov di, 0x6 */
    cpu->si = logic16(cpu, (uint16_t)(cpu->si ^ cpu->si)); /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, cpu->di);  /* cmp si, di */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x001A */
            break;
        panel_record_offset(cpu);
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PANEL_RECORDS)); /* mov ax, word ds:[bx+0x5C5F] */
        flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_INDEX)); /* cmp ax, word ss:[bp+0x6] */
        if (cc_e(cpu))                       /* je 0x002E */
            break;
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }

    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    if (!cc_e(cpu)) {                        /* je 0x007C */
        panel_record_offset(cpu);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + REC_LOADED)), 0x0); /* cmp word ds:[bx+0x5C67], 0x0 */
        if (cc_e(cpu)) {                     /* jne 0x007C */
            cpu->ax = mem_read16(cpu, cpu->ds, VIEW_LEVEL); /* mov ax, word ds:[0x3F62] */
            set_bp16(cpu, -0x2, cpu->ax);    /* mov word ss:[bp+-0x2], ax */
            panel_record_offset(cpu);
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + REC_NAME_SEG))); /* push word ds:[bx+0x5C63] */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + REC_NAME_OFF))); /* push word ds:[bx+0x5C61] */
            far_call(cpu, SEG_1D0A, fn_0D885); /* call 0D88:0005 load_view_level */
            pop_args(cpu, 0x4);              /* add sp, 0x4 */
            panel_record_offset(cpu);
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + REC_LEVEL), cpu->ax); /* mov word ds:[bx+0x5C7D], ax */
            push16(cpu, bp16(cpu, -0x2));    /* push word ss:[bp+-0x2] */
            far_call(cpu, SEG_1D0A, fn_0DBF1); /* call 0D88:0371 select_view_level */
            pop_args(cpu, 0x2);              /* add sp, 0x2 */
            panel_record_offset(cpu);
            mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + REC_LOADED), 0x1); /* mov word ds:[bx+0x5C67], 0x1 */
        }
    }
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1E556: address shim for existing call sites. */
void fn_1E556(CPU *cpu) { load_panel_object_view(cpu); }

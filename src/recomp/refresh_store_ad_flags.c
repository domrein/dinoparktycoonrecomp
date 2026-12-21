/*
 * refresh_store_ad_flags.c - cleaned body of fn_2366D (linear 0x2366D).
 *
 * Far, entry 202C:163D. No arguments.
 * Frame of 4 bytes: ss:[bp-0x4] far pointer to the hotspot record of
 * ad i. SI (ad index) and DI (enabled flag) are saved.
 *
 * Called from refresh_store_tab (fn_236F5, general store case 2, the
 * advertising tab) and from the general store fn_23B05.
 *
 *   ds:0x6895  int16[4] ads bought for next quarter (inferred)
 *   ds:0x6864  selected ad, 0xFFFF = none (inferred)
 *
 * For each ad i = 0..3:
 *   rec = fn_0BACC(0xD1 + i)            (hotspot / object record)
 *   if ds:0x6895[i] != 0:               (ad bought)
 *       draw_shape_clipped(0x10 + i, 2, rec->x + 2, rec->y + 2, 0)
 *       fn_0C2EF()
 *       if ds:0x6864 == i: ds:0x6864 = 0xFFFF
 *       flag = 0
 *   else:
 *       flag = 1
 *   rec->+0xE = flag
 *
 * The name refresh_store_ad_flags is inferred from behavior. fn_2366D is
 * a one-line shim.
 *
 * src/recomp/fn_2366D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define AD_FLAGS        0x6895   /* int16[4] */
#define AD_SELECTED     0x6864
#define LOCAL_REC_LO    (-0x4)
#define LOCAL_REC_HI    (-0x2)

// Old lifted code, kept for review:
//
// void fn_2366D(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_2366D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2366D_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2366D_000013:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_2366D_00007D;                  /* jmp 0x007D */
// L_fn_2366D_000017:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xD1)); /* add ax, 0xD1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6895)), 0x0); /* cmp word ds:[bx+0x6895], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2366D_000072;   /* je 0x0072 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), cpu->si); /* cmp word ds:[0x6864], si */
//     if (cc_ne(cpu)) goto L_fn_2366D_00006E;  /* jne 0x006E */
//     mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(0xFFFF)); /* mov word ds:[0x6864], 0xFFFF */
// L_fn_2366D_00006E:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_2366D_000075;                  /* jmp 0x0075 */
// L_fn_2366D_000072:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
// L_fn_2366D_000075:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->di)); /* mov word es:[bx+0xE], di */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_2366D_00007D:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_2366D_000017;   /* jl 0x0017 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* shl bx, 0x1 with the lift's flags. */
static uint16_t shl1_bx(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)(v << 1);
    int c = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) |
                            ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0));
    flags_shift16(cpu, r);
    return r;
}

/* les bx, dword ss:[bp-0x4]: ES:BX = ad record. */
static void load_rec(CPU *cpu)
{
    cpu->bx = bp16(cpu, LOCAL_REC_LO);
    cpu->es = bp16(cpu, LOCAL_REC_HI);
}

/* Linear 0x2366D. */
void refresh_store_ad_flags(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_2366D");
    push16(cpu, cpu->bp);                        /* push bp */
    cpu->bp = cpu->sp;                           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);    /* sub sp, 0x4 */
    push16(cpu, cpu->si);                        /* push si */
    push16(cpu, cpu->di);                        /* push di */
    stack_check(cpu, SEG_202C);

    cpu->si = logic16(cpu, 0);                   /* xor si, si */
    while (1) {
        flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;

        /* rec = fn_0BACC(0xD1 + i) */
        cpu->ax = cpu->si;                       /* mov ax, si */
        cpu->ax = flags_add16(cpu, cpu->ax, 0xD1); /* add ax, 0xD1 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_202C, fn_0BACC);
        pop_args(cpu, 0x2);
        set_bp16(cpu, LOCAL_REC_HI, cpu->dx);    /* mov word ss:[bp+-0x2], dx */
        set_bp16(cpu, LOCAL_REC_LO, cpu->ax);    /* mov word ss:[bp+-0x4], ax */

        cpu->bx = cpu->si;                       /* mov bx, si */
        cpu->bx = shl1_bx(cpu, cpu->bx);         /* shl bx, 0x1 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + AD_FLAGS)), 0x0); /* cmp word ds:[bx+0x6895], 0x0 */
        if (cc_ne(cpu)) {
            /* ad bought: draw its mark at rec + (2, 2) */
            cpu->ax = logic16(cpu, 0);           /* xor ax, ax */
            push16(cpu, cpu->ax);                /* push ax */
            load_rec(cpu);
            cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* mov ax, word es:[bx+0x2] */
            cpu->ax = flags_add16(cpu, cpu->ax, 0x2); /* add ax, 0x2 */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = mem_read16(cpu, cpu->es, cpu->bx); /* mov ax, word es:[bx] */
            cpu->ax = flags_add16(cpu, cpu->ax, 0x2); /* add ax, 0x2 */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = 0x2;                       /* mov ax, 0x2 */
            push16(cpu, cpu->ax);                /* push ax */
            cpu->ax = cpu->si;                   /* mov ax, si */
            cpu->ax = flags_add16(cpu, cpu->ax, 0x10); /* add ax, 0x10 */
            push16(cpu, cpu->ax);                /* push ax */
            far_call(cpu, SEG_202C, fn_10224);
            pop_args(cpu, 0xA);
            far_call(cpu, SEG_202C, fn_0C2EF);
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, AD_SELECTED), cpu->si); /* cmp word ds:[0x6864], si */
            if (cc_e(cpu))
                mem_write16(cpu, cpu->ds, AD_SELECTED, 0xFFFF); /* mov word ds:[0x6864], 0xFFFF */
            cpu->di = logic16(cpu, 0);           /* xor di, di */
        } else {
            cpu->di = 0x1;                       /* mov di, 0x1 */
        }

        load_rec(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), cpu->di); /* mov word es:[bx+0xE], di */
        cpu->si = inc16(cpu, cpu->si);           /* inc si */
    }

    cpu->di = pop16(cpu);                        /* pop di */
    cpu->si = pop16(cpu);                        /* pop si */
    cpu->sp = cpu->bp;                           /* mov sp, bp */
    cpu->bp = pop16(cpu);                        /* pop bp */
    far_return(cpu);
}

/* 0x2366D: address shim for existing call sites. */
void fn_2366D(CPU *cpu) { refresh_store_ad_flags(cpu); }

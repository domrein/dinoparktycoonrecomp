/*
 * find_hotspot_at.c - cleaned body of fn_0BB29 (linear 0x0BB29).
 *
 * Far, entry 0B29:0899. Arguments: x ss:[bp+6] (DI), y ss:[bp+8]. Frame
 * of 4 bytes: the local far pointer [bp-4]:[bp-2] to the current record.
 * SI and DI are saved. Stack check. Callers: update_cursor (fn_06C43),
 * park_frame (fn_1C2A6) and recomp_004.c; x is the world x (scroll + x).
 *
 * Searches the hotspot / object table: ds:[0x3C54] records of 16 bytes at
 * ds:0x95FD (+0 left, +2 top, +4 right, +6 bottom, +0xA/+0xC callback far
 * pointer, +0xE enabled). Returns the index of the first enabled record
 * whose rectangle contains (x, y) (signed compares), and stores its
 * callback far pointer in ds:[0x91D5]:[0x91D7]. When none matches, the
 * callback pointer is cleared to 0:0 and -1 is returned.
 *
 * The name find_hotspot_at is inferred from behavior. fn_0BB29 is a
 * one-line shim.
 *
 * src/recomp/fn_0BB29_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_X          0x6
#define ARG_Y          0x8
#define REC_SEG        (-0x2)  /* local far pointer to the record: segment */
#define REC_OFF        (-0x4)  /* local far pointer to the record: offset */
#define HOTSPOT_TABLE  0x95FD  /* 16-byte records */
#define HOTSPOT_COUNT  0x3C54  /* word */
#define HS_LEFT        0x0
#define HS_TOP         0x2
#define HS_RIGHT       0x4
#define HS_BOTTOM      0x6
#define HS_CB_OFF      0xA     /* ds:0x9607 = 0x95FD + 0xA */
#define HS_CB_SEG      0xC     /* ds:0x9609 = 0x95FD + 0xC */
#define HS_ENABLED     0xE
#define DG_HOTSPOT_CB_OFF 0x91D5
#define DG_HOTSPOT_CB_SEG 0x91D7

/* les bx, ss:[bp-4] */
#define LES_REC() do { \
    cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + REC_OFF)); \
    cpu->es = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + REC_OFF + 2)); \
} while (0)
// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BB29(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BB29");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BB29_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BB29_000016:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_0BB29_00006C;                  /* jmp 0x006C */
// L_fn_0BB29_00001A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->di); /* cmp word es:[bx], di */
//     if (cc_g(cpu)) goto L_fn_0BB29_00006B;   /* jg 0x006B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->di); /* cmp word es:[bx+0x4], di */
//     if (cc_l(cpu)) goto L_fn_0BB29_00006B;   /* jl 0x006B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
//     if (cc_g(cpu)) goto L_fn_0BB29_00006B;   /* jg 0x006B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
//     if (cc_l(cpu)) goto L_fn_0BB29_00006B;   /* jl 0x006B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0BB29_00006B;   /* je 0x006B */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69F7))); /* mov ax, word ds:[bx+-0x69F7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69F9))); /* mov dx, word ds:[bx+-0x69F9] */
//     mem_write16(cpu, cpu->ds, 0x91D7, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D7], ax */
//     mem_write16(cpu, cpu->ds, 0x91D5, (uint16_t)(cpu->dx)); /* mov word ds:[0x91D5], dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0BB29_00006B:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0BB29_00006C:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp si, word ds:[0x3C54] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0BB29_00001A;   /* jl 0x001A */
//     mem_write16(cpu, cpu->ds, 0x91D7, (uint16_t)(0x0)); /* mov word ds:[0x91D7], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x91D5, (uint16_t)(0x0)); /* mov word ds:[0x91D5], 0x0 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void find_hotspot_at(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BB29");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_X);              /* mov di, word ss:[bp+0x6] */
    stack_check(cpu, SEG_0B29);

    cpu->si = logic16(cpu, 0);               /* xor si, si */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, HOTSPOT_COUNT)); /* cmp si, word ds:[0x3C54] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        /* record pointer = ds:0x95FD + i * 16 */
        cpu->ax = cpu->si;                   /* mov ax, si */
        cpu->cl = 0x4;                       /* mov cl, 0x4 */
        cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
        cpu->ax = flags_add16(cpu, cpu->ax, HOTSPOT_TABLE); /* add ax, 0x95FD */
        set_bp16(cpu, REC_SEG, cpu->ds);     /* mov word ss:[bp+-0x2], ds */
        set_bp16(cpu, REC_OFF, cpu->ax);     /* mov word ss:[bp+-0x4], ax */
        LES_REC();                           /* les bx, word ss:[bp+-0x4] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_LEFT)), cpu->di); /* cmp word es:[bx], di */
        if (!cc_g(cpu)) {
            flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_RIGHT)), cpu->di); /* cmp word es:[bx+0x4], di */
            if (!cc_l(cpu)) {
                cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_TOP)); /* mov ax, word es:[bx+0x2] */
                flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_Y)); /* cmp ax, word ss:[bp+0x8] */
                if (!cc_g(cpu)) {
                    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_BOTTOM)); /* mov ax, word es:[bx+0x6] */
                    flags_cmp16(cpu, cpu->ax, bp16(cpu, ARG_Y)); /* cmp ax, word ss:[bp+0x8] */
                    if (!cc_l(cpu)) {
                        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + HS_ENABLED)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
                        if (!cc_e(cpu)) {
                            /* hit: keep the record's callback pointer */
                            cpu->bx = cpu->si; /* mov bx, si */
                            cpu->bx = shl16(cpu, cpu->bx, cpu->cl); /* shl bx, cl */
                            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + HS_CB_SEG)); /* mov ax, word ds:[bx+-0x69F7] */
                            cpu->dx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + HOTSPOT_TABLE + HS_CB_OFF)); /* mov dx, word ds:[bx+-0x69F9] */
                            mem_write16(cpu, cpu->ds, DG_HOTSPOT_CB_SEG, cpu->ax); /* mov word ds:[0x91D7], ax */
                            mem_write16(cpu, cpu->ds, DG_HOTSPOT_CB_OFF, cpu->dx); /* mov word ds:[0x91D5], dx */
                            cpu->ax = cpu->si; /* mov ax, si */
                            cpu->di = pop16(cpu); /* pop di */
                            cpu->si = pop16(cpu); /* pop si */
                            cpu->sp = cpu->bp; /* mov sp, bp */
                            cpu->bp = pop16(cpu); /* pop bp */
                            far_return(cpu); /* retf */
                            return;
                        }
                    }
                }
            }
        }
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }
    /* no hit */
    mem_write16(cpu, cpu->ds, DG_HOTSPOT_CB_SEG, 0x0); /* mov word ds:[0x91D7], 0x0 */
    mem_write16(cpu, cpu->ds, DG_HOTSPOT_CB_OFF, 0x0); /* mov word ds:[0x91D5], 0x0 */
    cpu->ax = 0xFFFF;                        /* mov ax, 0xFFFF */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0BB29(CPU *cpu) { find_hotspot_at(cpu); }

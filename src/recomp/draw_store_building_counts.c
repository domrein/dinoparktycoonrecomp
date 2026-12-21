/*
 * draw_store_building_counts.c - cleaned body of fn_235BF (linear 0x235BF).
 *
 * Far, entry 202C:330F. No arguments. Frame of 4 bytes: hotspot record far
 * pointer [bp-0x4]/[bp-0x2]. SI (building index) saved. Called from the
 * store screen (store_screen_handler, refresh_store_tab,
 * blink_store_selection) for the buildings tab.
 *
 * For building i = 0..3, if saved count ds:0xB914[i] != 0:
 *   record = find_object_by_id(0xCD + i)
 *   n = count < 3 (signed) ? count : 3
 *   draw_shape_clipped(3 * i + n + 3, 2, record.x + 2, record.y + 2, 0)
 *   mark_all_dirty_tiles()
 *   if count == 3:
 *     record enabled word (+0xE) = 0
 *     if selected building ds:[0x6860] == i: ds:[0x6860] = -1
 *
 * Name inferred from behavior. fn_235BF is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_235BF(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_235BF");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_235BF_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_235BF_000012:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_235BF_0000A1;                  /* jmp 0x00A1 */
// L_fn_235BF_000017:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x0); /* cmp word ds:[bx+-0x46EC], 0x0 */
//     if (cc_e(cpu)) goto L_fn_235BF_0000A0;   /* je 0x00A0 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCD)); /* add ax, 0xCD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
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
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x3); /* cmp word ds:[bx+-0x46EC], 0x3 */
//     if (cc_ge(cpu)) goto L_fn_235BF_000064;  /* jge 0x0064 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC))); /* mov ax, word ds:[bx+-0x46EC] */
//     goto L_fn_235BF_000067;                  /* jmp 0x0067 */
// L_fn_235BF_000064:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
// L_fn_235BF_000067:;
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->si)); /* add dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x3); /* cmp word ds:[bx+-0x46EC], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_235BF_0000A0;  /* jne 0x00A0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0x0)); /* mov word es:[bx+0xE], 0x0 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), cpu->si); /* cmp word ds:[0x6860], si */
//     if (cc_ne(cpu)) goto L_fn_235BF_0000A0;  /* jne 0x00A0 */
//     mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
// L_fn_235BF_0000A0:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_235BF_0000A1:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_ge(cpu)) goto L_fn_235BF_0000A9;  /* jge 0x00A9 */
//     RECOMP_TICK(cpu);
//     goto L_fn_235BF_000017;                  /* jmp 0x0017 */
// L_fn_235BF_0000A9:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_REC_SEG    (-0x2)
#define LOCAL_REC_OFF    (-0x4)
#define BUILDING_COUNTS  (-0x46EC) /* ds:0xB914, int16[4] saved building counts */
#define SELECTED_BUILDING 0x6860  /* -1 = none */
#define BUILDING_HOTSPOT 0xCD     /* hotspot ids 0xCD..0xD0 */
#define HOTSPOT_ENABLED  0xE      /* enabled word of a hotspot record */
#define MAX_SHOWN        0x3

#define LES_LOCAL(off) { uint16_t _o = bp16(cpu, off); uint16_t _s = bp16(cpu, (off) + 2); cpu->bx = _o; cpu->es = _s; }
#define COUNT_BX cpu->bx = cpu->si; cpu->bx = shl16(cpu, cpu->bx, 0x1)

/* Linear 0x235BF. */
void draw_store_building_counts(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_235BF");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_202C);

    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    while (1) {
        flags_cmp16(cpu, cpu->si, 0x4);
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);
        COUNT_BX;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS)), 0x0);
        if (!cc_e(cpu)) {
            cpu->ax = cpu->si;
            cpu->ax = flags_add16(cpu, cpu->ax, BUILDING_HOTSPOT);
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_202C, fn_0BACC);    /* find_object_by_id */
            pop_args(cpu, 0x2);
            set_bp16(cpu, LOCAL_REC_SEG, cpu->dx);
            set_bp16(cpu, LOCAL_REC_OFF, cpu->ax);

            /* Shape = 3 * i + min(count, 3) + 3, drawn at record (x + 2, y + 2). */
            cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
            push16(cpu, cpu->ax);
            LES_LOCAL(LOCAL_REC_OFF);
            cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
            cpu->ax = flags_add16(cpu, cpu->ax, 0x2);
            push16(cpu, cpu->ax);
            cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
            cpu->ax = flags_add16(cpu, cpu->ax, 0x2);
            push16(cpu, cpu->ax);
            cpu->ax = 0x2;
            push16(cpu, cpu->ax);
            COUNT_BX;
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS)), MAX_SHOWN);
            if (cc_ge(cpu)) {
                cpu->ax = MAX_SHOWN;
            } else {
                COUNT_BX;
                cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS));
            }
            cpu->dx = cpu->si;
            cpu->dx = shl16(cpu, cpu->dx, 0x1);
            cpu->dx = flags_add16(cpu, cpu->dx, cpu->si);
            cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
            cpu->dx = flags_add16(cpu, cpu->dx, 0x3);
            push16(cpu, cpu->dx);
            far_call(cpu, SEG_202C, fn_10224);    /* draw_shape_clipped */
            pop_args(cpu, 0xA);
            far_call(cpu, SEG_202C, fn_0C2EF);    /* mark_all_dirty_tiles */

            /* Three owned: disable the building's hotspot, drop the selection. */
            COUNT_BX;
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + BUILDING_COUNTS)), MAX_SHOWN);
            if (cc_e(cpu)) {
                LES_LOCAL(LOCAL_REC_OFF);
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + HOTSPOT_ENABLED), 0x0);
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_BUILDING), cpu->si);
                if (cc_e(cpu))
                    mem_write16(cpu, cpu->ds, SELECTED_BUILDING, 0xFFFF);
            }
        }
        cpu->si = inc16(cpu, cpu->si);
    }

    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x235BF: address shim for existing call sites. */
void fn_235BF(CPU *cpu) { draw_store_building_counts(cpu); }

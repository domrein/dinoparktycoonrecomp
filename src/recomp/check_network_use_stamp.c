/*
 * check_network_use_stamp.c - cleaned body of fn_2EA5D (linear 0x2EA5D).
 *
 * Far, entry 2E79:02CD; also reached by near calls that push CS and
 * 0xFFFF. No arguments. BP saved; 0xC bytes of locals:
 *   [bp-8]  date (fn_01673): word year [bp-8], byte day [bp-6],
 *           byte month [bp-5]
 *   [bp-0xC] time (fn_01686): byte minutes [bp-0xC], byte hours [bp-0xB]
 *   [bp-2]  stored stamp time in minutes; [bp-4] current time in minutes
 * Stack check.
 *
 * Checks the 4-byte DOS stamp ds:0xCD60 read from the network-use file
 * (ds:0xCD10) against the current date and time:
 *   fn_01673(&date); fn_01686(&time)
 *   year = stamp[3] >> 1; if year == 0: return 1
 *   if year + 1980 != date.year or stamp month != date.month or
 *      stamp day != date.day: return 1
 *   stored = stamp hours * 60 + stamp minutes
 *   now = time.hours * 60 + time.minutes
 *   return (now - stored < 30, unsigned) ? 0 : 1
 * The callers (fn_2E89F, fn_2E79A tail) call write_network_use_stamp
 * (fn_2E927) when this returns nonzero, and only when
 * default_drive_is_remote (fn_2EA04) is true.
 *
 * The name check_network_use_stamp is inferred from behavior. fn_2EA5D
 * is a one-line shim.
 *
 * src/recomp/fn_2EA5D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EA5D(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2EA5D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2EA5D_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2EA5D_000011:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01673(cpu);                           /* call 0000:1673 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01686(cpu);                           /* call 0000:1686 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD63)); /* mov al, byte ds:[0xCD63] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _r = cpu->ax & 0x7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7F */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_2EA5D_00003E;  /* jne 0x003E */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EA5D_00003E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD63)); /* mov al, byte ds:[0xCD63] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _r = cpu->ax & 0x7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7F */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7BC)); /* add ax, 0x7BC */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
//     if (cc_ne(cpu)) goto L_fn_2EA5D_000070;  /* jne 0x0070 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov al, byte ss:[bp+-0x5] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCD62)); /* mov dx, word ds:[0xCD62] */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, cl */
//     { uint16_t _r = cpu->dx & 0xF; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0xF */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_ne(cpu)) goto L_fn_2EA5D_000070;  /* jne 0x0070 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD62)); /* mov dl, byte ds:[0xCD62] */
//     { uint16_t _r = cpu->dx & 0x1F; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0x1F */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_e(cpu)) goto L_fn_2EA5D_000077;   /* je 0x0077 */
// L_fn_2EA5D_000070:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EA5D_000077:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xCD61)); /* mov al, byte ds:[0xCD61] */
//     cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     { uint16_t _r = cpu->ax & 0x1F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1F */
//     cpu->dx = (uint16_t)(0x3C);              /* mov dx, 0x3C */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCD60)); /* mov dx, word ds:[0xCD60] */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, cl */
//     { uint16_t _r = cpu->dx & 0x3F; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* and dx, 0x3F */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov al, byte ss:[bp+-0xC] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB))); /* mov dl, byte ss:[bp+-0xB] */
//     cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
//     cpu->bx = (uint16_t)(0x3C);              /* mov bx, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* sub ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, 0x1E);         /* cmp ax, 0x1E */
//     if (cc_b(cpu)) goto L_fn_2EA5D_0000C0;   /* jb 0x00C0 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_2EA5D_0000C0:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_TIME         (-0xC)   /* byte minutes */
#define LOCAL_TIME_HOUR    (-0xB)
#define LOCAL_DATE         (-0x8)   /* word year */
#define LOCAL_DATE_DAY     (-0x6)
#define LOCAL_DATE_MONTH   (-0x5)
#define LOCAL_NOW_MIN      (-0x4)
#define LOCAL_STAMP_MIN    (-0x2)
#define FRAME_LOCALS       0xC
#define DG_STAMP           0xCD60   /* 4-byte DOS stamp: time word, date word */
#define DG_STAMP_TIME_HI   0xCD61
#define DG_STAMP_DATE      0xCD62
#define DG_STAMP_DATE_HI   0xCD63
#define YEAR_1980          0x7BC
#define MINUTES_PER_HOUR   0x3C
#define STAMP_MAX_AGE      0x1E

void check_network_use_stamp(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2EA5D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0xC */
    stack_check(cpu, SEG_2E79);

    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_DATE)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2E79, fn_01673);       /* call 0000:1673 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_TIME)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2E79, fn_01686);       /* call 0000:1686 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    /* Stamp year 0: no stamp. */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DG_STAMP_DATE_HI)); /* mov al, byte ds:[0xCD63] */
    cpu->ax = shr16(cpu, cpu->ax, 0x1);      /* shr ax, 0x1 */
    cpu->ax = logic16(cpu, cpu->ax & 0x7F); /* and ax, 0x7F */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (cc_e(cpu)) {                         /* jne 0x003E */
        cpu->ax = (uint16_t)(0x1);           /* mov ax, 0x1 */
        cpu->sp = (uint16_t)(cpu->bp);       /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));    /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    /* Stamp date must be today. */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DG_STAMP_DATE_HI)); /* mov al, byte ds:[0xCD63] */
    cpu->ax = shr16(cpu, cpu->ax, 0x1);      /* shr ax, 0x1 */
    cpu->ax = logic16(cpu, cpu->ax & 0x7F); /* and ax, 0x7F */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, YEAR_1980)); /* add ax, 0x7BC */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_DATE)); /* cmp ax, word ss:[bp+-0x8] */
    int same_day = cc_e(cpu);                /* jne 0x0070 */
    if (same_day) {
        cpu->al = (uint8_t)(bp8(cpu, LOCAL_DATE_MONTH)); /* mov al, byte ss:[bp+-0x5] */
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_STAMP_DATE)); /* mov dx, word ds:[0xCD62] */
        cpu->cl = (uint8_t)(0x5);            /* mov cl, 0x5 */
        cpu->dx = shr16(cpu, cpu->dx, cpu->cl); /* shr dx, cl */
        cpu->dx = logic16(cpu, cpu->dx & 0xF); /* and dx, 0xF */
        flags_cmp16(cpu, cpu->ax, cpu->dx);  /* cmp ax, dx */
        same_day = cc_e(cpu);                /* jne 0x0070 */
    }
    if (same_day) {
        cpu->al = (uint8_t)(bp8(cpu, LOCAL_DATE_DAY)); /* mov al, byte ss:[bp+-0x6] */
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
        cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, DG_STAMP_DATE)); /* mov dl, byte ds:[0xCD62] */
        cpu->dx = logic16(cpu, cpu->dx & 0x1F); /* and dx, 0x1F */
        flags_cmp16(cpu, cpu->ax, cpu->dx);  /* cmp ax, dx */
        same_day = cc_e(cpu);                /* je 0x0077 */
    }
    if (!same_day) {
        cpu->ax = (uint16_t)(0x1);           /* mov ax, 0x1 */
        cpu->sp = (uint16_t)(cpu->bp);       /* mov sp, bp */
        cpu->bp = (uint16_t)(pop16(cpu));    /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    /* Minutes since midnight, stored stamp and now. */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DG_STAMP_TIME_HI)); /* mov al, byte ds:[0xCD61] */
    cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
    cpu->ax = shr16(cpu, cpu->ax, cpu->cl);  /* shr ax, cl */
    cpu->ax = logic16(cpu, cpu->ax & 0x1F); /* and ax, 0x1F */
    cpu->dx = (uint16_t)(MINUTES_PER_HOUR);  /* mov dx, 0x3C */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, DG_STAMP)); /* mov dx, word ds:[0xCD60] */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    cpu->dx = shr16(cpu, cpu->dx, cpu->cl);  /* shr dx, cl */
    cpu->dx = logic16(cpu, cpu->dx & 0x3F); /* and dx, 0x3F */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    set_bp16(cpu, LOCAL_STAMP_MIN, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    cpu->al = (uint8_t)(bp8(cpu, LOCAL_TIME)); /* mov al, byte ss:[bp+-0xC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dl = (uint8_t)(bp8(cpu, LOCAL_TIME_HOUR)); /* mov dl, byte ss:[bp+-0xB] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->bx = (uint16_t)(MINUTES_PER_HOUR);  /* mov bx, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    imul16(cpu, cpu->bx);                    /* imul bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    set_bp16(cpu, LOCAL_NOW_MIN, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    cpu->ax = (uint16_t)(bp16(cpu, LOCAL_NOW_MIN)); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, bp16(cpu, LOCAL_STAMP_MIN))); /* sub ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, STAMP_MAX_AGE); /* cmp ax, 0x1E */
    if (!cc_b(cpu))                          /* jb 0x00C0 */
        cpu->ax = (uint16_t)(0x1);           /* mov ax, 0x1 */
    else
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2EA5D(CPU *cpu) { check_network_use_stamp(cpu); }

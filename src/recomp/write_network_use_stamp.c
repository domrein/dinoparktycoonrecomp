/*
 * write_network_use_stamp.c - cleaned body of fn_2E927 (linear 0x2E927).
 *
 * Far, entry 2E79:0197; also reached by near calls that push CS and
 * 0xFFFF. No arguments. BP and SI saved; 0xC bytes of locals:
 *   [bp-4]  date (fn_01673): word year [bp-4], byte day [bp-2],
 *           byte month [bp-1]
 *   [bp-8]  time (fn_01686): byte minutes [bp-8], byte hours [bp-7]
 *   [bp-0xC] 4-byte DOS file stamp: time word [bp-0xC], date word
 *           [bp-0xA]
 * Stack check.
 *
 * Writes the current date and time into the 4-byte stamp at the start
 * of the file whose name is ds:0xCD10 (the network-use file read by
 * fn_2EB23, whose callers print "licensed for use by a single computer
 * at a time"):
 *   fn_01673(&date); fn_01686(&time)
 *   if fn_033BB(ds:0xCD10, ..., 6) == 0 (file exists?):
 *     handle = fn_050BF(ds:0xCD10, ..., 4); if handle >= 0:
 *       fn_016D2(handle, &stamp) reads 4 bytes
 *       stamp date: day = date.day, month = date.month,
 *                   year = (date.year - 1980) & 0x7F
 *       stamp time: minutes = time.minutes, hours = time.hours
 *                   (seconds bits kept)
 *       fn_01BEC(handle, &stamp) writes 4 bytes; fn_034A5(handle) closes
 * Called from fn_2E89F and the fn_2E79A tail when
 * check_network_use_stamp (fn_2EA5D) says the stamp is not current.
 *
 * The name write_network_use_stamp is inferred from behavior. fn_2E927
 * is a one-line shim.
 *
 * src/recomp/fn_2E927_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2E927(CPU *cpu)
// {
//     cpu->cs = SEG_2E79;
//     RECOMP_ENTER("fn_2E927");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E927_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E927_000012:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01673(cpu);                           /* call 0000:1673 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01686(cpu);                           /* call 0000:1686 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_033BB(cpu);                           /* call 0000:33BB */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_2E927_000044;   /* je 0x0044 */
//     goto L_fn_2E927_0000D8;                  /* jmp 0x00D8 */
// L_fn_2E927_000044:;
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_050BF(cpu);                           /* call 0000:50BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_l(cpu)) goto L_fn_2E927_0000D8;   /* jl 0x00D8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_016D2(cpu);                           /* call 0000:16D2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax & 0x1F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1F */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) & 0xE0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint8_t)(_r)); } /* and byte ss:[bp+-0xA], 0xE0 */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint8_t)(_r)); } /* or byte ss:[bp+-0xA], al */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
//     { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) & 0xFE1F; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(_r)); } /* and word ss:[bp+-0xA], 0xFE1F */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(_r)); } /* or word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x7BC)); /* sub ax, 0x7BC */
//     { uint16_t _r = cpu->ax & 0x7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7F */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9)) & 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9), (uint8_t)(_r)); } /* and byte ss:[bp+-0x9], 0x1 */
//     { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9), (uint8_t)(_r)); } /* or byte ss:[bp+-0x9], al */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax & 0x3F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x3F */
//     { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)) & 0xF81F; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(_r)); } /* and word ss:[bp+-0xC], 0xF81F */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(_r)); } /* or word ss:[bp+-0xC], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7))); /* mov al, byte ss:[bp+-0x7] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax & 0x1F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1F */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB)) & 0x7; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(_r)); } /* and byte ss:[bp+-0xB], 0x7 */
//     cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
//     { uint8_t _v = cpu->al; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, cl */
//     { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(_r)); } /* or byte ss:[bp+-0xB], al */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01BEC(cpu);                           /* call 0000:1BEC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_034A5(cpu);                           /* call 0000:34A5 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_2E927_0000D8:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define LOCAL_STAMP        (-0xC)   /* 4-byte DOS stamp: time word, date word */
#define LOCAL_STAMP_TIME_HI (-0xB)
#define LOCAL_STAMP_DATE   (-0xA)
#define LOCAL_STAMP_DATE_HI (-0x9)
#define LOCAL_TIME         (-0x8)   /* byte minutes */
#define LOCAL_TIME_HOUR    (-0x7)
#define LOCAL_DATE         (-0x4)   /* word year */
#define LOCAL_DATE_DAY     (-0x2)
#define LOCAL_DATE_MONTH   (-0x1)
#define FRAME_LOCALS       0xC
#define DG_USE_FILE        0xCD10   /* file name of the network-use file */
#define YEAR_1980          0x7BC

void write_network_use_stamp(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2E927");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, FRAME_LOCALS)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_2E79);

    /* Current date and time. */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_DATE)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2E79, fn_01673);       /* call 0000:1673 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_TIME)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2E79, fn_01686);       /* call 0000:1686 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(DG_USE_FILE);       /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2E79, fn_033BB);       /* call 0000:33BB */
    pop_args(cpu, 0x6);                      /* add sp, 0x6 */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (cc_e(cpu)) {                         /* jne 0x00D8 */
        cpu->ax = (uint16_t)(0x4);           /* mov ax, 0x4 */
        push16(cpu, cpu->ax);                /* push ax */
        push16(cpu, cpu->ds);                /* push ds */
        cpu->ax = (uint16_t)(DG_USE_FILE);   /* mov ax, 0xCD10 */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_2E79, fn_050BF);   /* call 0000:50BF */
        pop_args(cpu, 0x6);                  /* add sp, 0x6 */
        cpu->si = (uint16_t)(cpu->ax);       /* mov si, ax */
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
        if (!cc_l(cpu)) {                    /* jl 0x00D8 */
            /* Read the stamp. */
            push16(cpu, cpu->ss);            /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_STAMP)); /* lea ax, word ss:[bp+-0xC] */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->si);            /* push si */
            far_call(cpu, SEG_2E79, fn_016D2); /* call 0000:16D2 */
            pop_args(cpu, 0x6);              /* add sp, 0x6 */

            /* Date word: day bits 0-4, month bits 5-8, year bits 9-15. */
            cpu->al = (uint8_t)(bp8(cpu, LOCAL_DATE_DAY)); /* mov al, byte ss:[bp+-0x2] */
            cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
            cpu->ax = logic16(cpu, cpu->ax & 0x1F); /* and ax, 0x1F */
            set_bp8(cpu, LOCAL_STAMP_DATE, and8(cpu, bp8(cpu, LOCAL_STAMP_DATE), 0xE0)); /* and byte ss:[bp+-0xA], 0xE0 */
            set_bp8(cpu, LOCAL_STAMP_DATE, logic8(cpu, bp8(cpu, LOCAL_STAMP_DATE) | cpu->al)); /* or byte ss:[bp+-0xA], al */
            cpu->al = (uint8_t)(bp8(cpu, LOCAL_DATE_MONTH)); /* mov al, byte ss:[bp+-0x1] */
            cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
            cpu->ax = logic16(cpu, cpu->ax & 0xF); /* and ax, 0xF */
            set_bp16(cpu, LOCAL_STAMP_DATE, logic16(cpu, bp16(cpu, LOCAL_STAMP_DATE) & 0xFE1F)); /* and word ss:[bp+-0xA], 0xFE1F */
            cpu->cl = (uint8_t)(0x5);        /* mov cl, 0x5 */
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
            set_bp16(cpu, LOCAL_STAMP_DATE, logic16(cpu, bp16(cpu, LOCAL_STAMP_DATE) | cpu->ax)); /* or word ss:[bp+-0xA], ax */
            cpu->ax = (uint16_t)(bp16(cpu, LOCAL_DATE)); /* mov ax, word ss:[bp+-0x4] */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, YEAR_1980)); /* sub ax, 0x7BC */
            cpu->ax = logic16(cpu, cpu->ax & 0x7F); /* and ax, 0x7F */
            set_bp8(cpu, LOCAL_STAMP_DATE_HI, and8(cpu, bp8(cpu, LOCAL_STAMP_DATE_HI), 0x1)); /* and byte ss:[bp+-0x9], 0x1 */
            cpu->al = shl8(cpu, cpu->al, 0x1); /* shl al, 0x1 */
            set_bp8(cpu, LOCAL_STAMP_DATE_HI, logic8(cpu, bp8(cpu, LOCAL_STAMP_DATE_HI) | cpu->al)); /* or byte ss:[bp+-0x9], al */

            /* Time word: minutes bits 5-10, hours bits 11-15. */
            cpu->al = (uint8_t)(bp8(cpu, LOCAL_TIME)); /* mov al, byte ss:[bp+-0x8] */
            cpu->ah = (uint8_t)(0x0);        /* mov ah, 0x0 */
            cpu->ax = logic16(cpu, cpu->ax & 0x3F); /* and ax, 0x3F */
            set_bp16(cpu, LOCAL_STAMP, logic16(cpu, bp16(cpu, LOCAL_STAMP) & 0xF81F)); /* and word ss:[bp+-0xC], 0xF81F */
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
            set_bp16(cpu, LOCAL_STAMP, logic16(cpu, bp16(cpu, LOCAL_STAMP) | cpu->ax)); /* or word ss:[bp+-0xC], ax */
            cpu->al = (uint8_t)(bp8(cpu, LOCAL_TIME_HOUR)); /* mov al, byte ss:[bp+-0x7] */
            cpu->ah = (uint8_t)(0x0);        /* mov ah, 0x0 */
            cpu->ax = logic16(cpu, cpu->ax & 0x1F); /* and ax, 0x1F */
            set_bp8(cpu, LOCAL_STAMP_TIME_HI, and8(cpu, bp8(cpu, LOCAL_STAMP_TIME_HI), 0x7)); /* and byte ss:[bp+-0xB], 0x7 */
            cpu->cl = (uint8_t)(0x3);        /* mov cl, 0x3 */
            cpu->al = shl8(cpu, cpu->al, cpu->cl); /* shl al, cl */
            set_bp8(cpu, LOCAL_STAMP_TIME_HI, logic8(cpu, bp8(cpu, LOCAL_STAMP_TIME_HI) | cpu->al)); /* or byte ss:[bp+-0xB], al */

            /* Write the stamp back and close. */
            push16(cpu, cpu->ss);            /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp + LOCAL_STAMP)); /* lea ax, word ss:[bp+-0xC] */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->si);            /* push si */
            far_call(cpu, SEG_2E79, fn_01BEC); /* call 0000:1BEC */
            pop_args(cpu, 0x6);              /* add sp, 0x6 */
            push16(cpu, cpu->si);            /* push si */
            far_call(cpu, SEG_2E79, fn_034A5); /* call 0000:34A5 */
            pop_args(cpu, 0x2);              /* add sp, 0x2 */
        }
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2E927(CPU *cpu) { write_network_use_stamp(cpu); }

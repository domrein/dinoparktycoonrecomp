/*
 * set_item_records_byte.c - cleaned body of fn_1A4A6 (linear 0x1A4A6).
 *
 * Far, entry 1984:0C66. Arguments: id ss:[bp+6], byte value ss:[bp+8].
 * SI is saved. Stack check.
 *
 * For cx = 0 .. ds:[0x580C] - 1 (signed compare), record =
 * ds:0xA8F8 + cx * 0xEA (0xEA-byte item records):
 *   if word record[+0x9B] == id, or id == -1,
 *       byte record[+0xE9] = value
 * Callers (office_screen_handler, dinomart_screen_handler,
 * setup_dinomart_screen) pass (-1, 0), clearing +0xE9 of every record.
 *
 * The name set_item_records_byte is inferred from behavior. fn_1A4A6 is
 * a one-line shim.
 *
 * src/recomp/fn_1A4A6_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ID            0x6
#define ARG_VALUE         0x8
#define ITEM_COUNT        0x580C
#define ITEM_RECORD_SIZE  0xEA
#define ITEM_ID_FIELD     (-0x566D) /* ds:0xA8F8 + 0x9B */
#define ITEM_BYTE_FIELD   (-0x561F) /* ds:0xA8F8 + 0xE9 */


// Old lifted code (src/recomp/gen/recomp_010.c), kept for review:
//
// void fn_1A4A6(CPU *cpu)
// {
//     cpu->cs = SEG_1984;
//     RECOMP_ENTER("fn_1A4A6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1A4A6_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1A4A6_000012:;
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     goto L_fn_1A4A6_00003B;                  /* jmp 0x003B */
// L_fn_1A4A6_000016:;
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x566D)), cpu->si); /* cmp word ds:[bx+-0x566D], si */
//     if (cc_e(cpu)) goto L_fn_1A4A6_00002A;   /* je 0x002A */
//     flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1A4A6_00003A;  /* jne 0x003A */
// L_fn_1A4A6_00002A:;
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
//     cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dl, byte ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x561F], dl */
// L_fn_1A4A6_00003A:;
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
// L_fn_1A4A6_00003B:;
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x580C)); /* cmp cx, word ds:[0x580C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1A4A6_000016;   /* jl 0x0016 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void set_item_records_byte(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_1A4A6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(bp16(cpu, ARG_ID)); /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_1984);

    /* For each 0xEA-byte item record ds:0xA8F8[cx], cx = 0 .. ds:[0x580C]-1:
     * if its +0x9B word equals the id, or the id is -1 (all records),
     * store the byte argument in its +0xE9 byte. */
    cpu->cx = logic16(cpu, cpu->cx ^ cpu->cx); /* xor cx, cx */
    for (;;) {
        flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, ITEM_COUNT)); /* cmp cx, word ds:[0x580C] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x0016 */
            break;

        cpu->ax = (uint16_t)(cpu->cx);       /* mov ax, cx */
        cpu->dx = (uint16_t)(ITEM_RECORD_SIZE); /* mov dx, 0xEA */
        imul16(cpu, cpu->dx);                /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);       /* mov bx, ax */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_ID_FIELD)), cpu->si); /* cmp word ds:[bx+-0x566D], si */
        int match = cc_e(cpu);               /* je 0x002A */
        if (!match) {
            flags_cmp16(cpu, cpu->si, 0xFFFF); /* cmp si, 0xFFFF */
            match = cc_e(cpu);               /* jne 0x003A */
        }
        if (match) {
            cpu->ax = (uint16_t)(cpu->cx);   /* mov ax, cx */
            cpu->dx = (uint16_t)(ITEM_RECORD_SIZE); /* mov dx, 0xEA */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dl = (uint8_t)(bp8(cpu, ARG_VALUE)); /* mov dl, byte ss:[bp+0x8] */
            cpu->bx = (uint16_t)(cpu->ax);   /* mov bx, ax */
            mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + ITEM_BYTE_FIELD), (uint8_t)(cpu->dl)); /* mov byte ds:[bx+-0x561F], dl */
        }
        cpu->cx = inc16(cpu, cpu->cx);       /* inc cx */
    }

    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1A4A6(CPU *cpu) { set_item_records_byte(cpu); }

/*
 * unpack_rle_bytes.c - cleaned body of fn_0EA3E (linear 0x0EA3E).
 *
 * Far, entry 0D88:11BE. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]   uint8_t far *src
 *   ss:[bp+0xA]:[bp+0xC]   uint8_t far *dst
 *   ss:[bp+0xE]:[bp+0x10]  int32_t remaining_len (lo, hi)
 *   ss:[bp+0x12]           int16_t width_or_threshold
 *
 * If (int16_t)width_or_threshold <= 0x40, copies remaining_len.lo bytes
 * directly from src to dst via memcpy (fn_04FB8). Otherwise decodes a
 * PackBits RLE byte stream from src to dst while remaining_len > 0:
 *   - control byte with bit 7 set: repeat the next byte (-ctrl + 1) times.
 *   - control byte with bit 7 clear: copy (ctrl + 1) literal bytes.
 *
 * Name unpack_rle_bytes is inferred from behavior.
 */
#include "clean_ops.h"

#define ARG_SRC_OFF 0x6
#define ARG_SRC_SEG 0x8
#define ARG_DST_OFF 0xA
#define ARG_DST_SEG 0xC
#define ARG_LEN_LO  0xE
#define ARG_LEN_HI  0x10
#define ARG_WIDTH   0x12

#define LOCAL_COUNT (-0x1)
#define LOCAL_FILL  (-0x2)

#define RLE_THRESHOLD 0x40

#define LES_BX_BP(off) do { \
    cpu->bx = bp16(cpu, (off)); \
    cpu->es = bp16(cpu, (off) + 2); \
} while (0)

// Original lifted body (src/recomp/gen/recomp_007.c):
// void fn_0EA3E(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0EA3E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0EA3E_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0EA3E_000011:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)), 0x40); /* cmp word ss:[bp+0x12], 0x40 */
//     if (cc_le(cpu)) goto L_fn_0EA3E_00001A;  /* jle 0x001A */
//     goto L_fn_0EA3E_0000B3;                  /* jmp 0x00B3 */
// L_fn_0EA3E_00001A:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     goto L_fn_0EA3E_0000B3;                  /* jmp 0x00B3 */
// L_fn_0EA3E_000037:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x1))); /* sub word ss:[bp+0xE], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0x0, 16))); /* sbb word ss:[bp+0x10], 0x0 */
//     flags_logic8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)) & 0x80); /* test byte ss:[bp+-0x1], 0x80 */
//     if (cc_e(cpu)) goto L_fn_0EA3E_000086;   /* je 0x0086 */
//     cpu->al = (uint8_t)(flags_sub8(cpu, 0, cpu->al)); /* neg al */
//     { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x2], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x1))); /* sub word ss:[bp+0xE], 0x1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0x0, 16))); /* sbb word ss:[bp+0x10], 0x0 */
//     goto L_fn_0EA3E_00007A;                  /* jmp 0x007A */
// L_fn_0EA3E_00006E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xA] */
// L_fn_0EA3E_00007A:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x1] */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0EA3E_00006E;  /* jne 0x006E */
//     goto L_fn_0EA3E_0000B3;                  /* jmp 0x00B3 */
// L_fn_0EA3E_000086:;
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc byte ss:[bp+-0x1] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), cpu->ax))); /* sub word ss:[bp+0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), cpu->dx, 16))); /* sbb word ss:[bp+0x10], dx */
//     goto L_fn_0EA3E_0000A9;                  /* jmp 0x00A9 */
// L_fn_0EA3E_000097:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0xA] */
// L_fn_0EA3E_0000A9:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+-0x1] */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0EA3E_000097;  /* jne 0x0097 */
// L_fn_0EA3E_0000B3:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0x0); /* cmp word ss:[bp+0x10], 0x0 */
//     if (cc_le(cpu)) goto L_fn_0EA3E_0000BC;  /* jle 0x00BC */
//     RECOMP_TICK(cpu);
//     goto L_fn_0EA3E_000037;                  /* jmp 0x0037 */
// L_fn_0EA3E_0000BC:;
//     if (cc_ne(cpu)) goto L_fn_0EA3E_0000C7;  /* jne 0x00C7 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x0); /* cmp word ss:[bp+0xE], 0x0 */
//     if (cc_be(cpu)) goto L_fn_0EA3E_0000C7;  /* jbe 0x00C7 */
//     RECOMP_TICK(cpu);
//     goto L_fn_0EA3E_000037;                  /* jmp 0x0037 */
// L_fn_0EA3E_0000C7:;
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void unpack_rle_bytes(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0EA3E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2); /* sub sp, 0x2 */
    stack_check(cpu, SEG_0D88);

    /* Uncompressed path when width <= 0x40 */
    flags_cmp16(cpu, bp16(cpu, ARG_WIDTH), RLE_THRESHOLD); /* cmp [bp+0x12], 0x40 */
    if (cc_le(cpu)) {
        push16(cpu, bp16(cpu, ARG_LEN_LO));  /* push word ss:[bp+0xE] */
        push16(cpu, bp16(cpu, ARG_SRC_SEG)); /* push word ss:[bp+0x8] */
        push16(cpu, bp16(cpu, ARG_SRC_OFF)); /* push word ss:[bp+0x6] */
        push16(cpu, bp16(cpu, ARG_DST_SEG)); /* push word ss:[bp+0xC] */
        push16(cpu, bp16(cpu, ARG_DST_OFF)); /* push word ss:[bp+0xA] */
        far_call(cpu, SEG_0D88, fn_04FB8);   /* call memcpy */
        pop_args(cpu, 0xA);                  /* add sp, 0xA */
        cpu->sp = cpu->bp;                   /* mov sp, bp */
        cpu->bp = pop16(cpu);                /* pop bp */
        far_return(cpu);                     /* retf */
        return;
    }

    /* PackBits RLE decode loop while (int32_t)remaining_len > 0 */
    for (;;) {
        flags_cmp16(cpu, bp16(cpu, ARG_LEN_HI), 0x0); /* cmp [bp+0x10], 0 */
        if (cc_le(cpu)) {
            if (cc_ne(cpu))
                break;
            flags_cmp16(cpu, bp16(cpu, ARG_LEN_LO), 0x0); /* cmp [bp+0xE], 0 */
            if (cc_be(cpu))
                break;
        }
        RECOMP_TICK(cpu);

        /* Fetch control byte and advance src / remaining_len */
        LES_BX_BP(ARG_SRC_OFF);              /* les bx, [bp+0x6] */
        cpu->al = mem_read8(cpu, cpu->es, cpu->bx); /* mov al, es:[bx] */
        set_bp8(cpu, LOCAL_COUNT, cpu->al);  /* mov [bp-0x1], al */
        set_bp16(cpu, ARG_SRC_OFF, inc16(cpu, bp16(cpu, ARG_SRC_OFF))); /* inc [bp+0x6] */
        set_bp16(cpu, ARG_LEN_LO, flags_sub16(cpu, bp16(cpu, ARG_LEN_LO), 0x1)); /* sub [bp+0xE], 1 */
        set_bp16(cpu, ARG_LEN_HI, flags_sbb(cpu, bp16(cpu, ARG_LEN_HI), 0x0, 16)); /* sbb [bp+0x10], 0 */

        flags_logic8(cpu, bp8(cpu, LOCAL_COUNT) & 0x80); /* test [bp-0x1], 0x80 */
        if (cc_ne(cpu)) {
            /* RLE repeat run: repeat next byte (-ctrl + 1) times */
            cpu->al = flags_sub8(cpu, 0, cpu->al); /* neg al */
            cpu->al = inc8(cpu, cpu->al);    /* inc al */
            set_bp8(cpu, LOCAL_COUNT, cpu->al); /* mov [bp-0x1], al */
            LES_BX_BP(ARG_SRC_OFF);          /* les bx, [bp+0x6] */
            cpu->al = mem_read8(cpu, cpu->es, cpu->bx); /* mov al, es:[bx] */
            set_bp8(cpu, LOCAL_FILL, cpu->al); /* mov [bp-0x2], al */
            set_bp16(cpu, ARG_SRC_OFF, inc16(cpu, bp16(cpu, ARG_SRC_OFF))); /* inc [bp+0x6] */
            set_bp16(cpu, ARG_LEN_LO, flags_sub16(cpu, bp16(cpu, ARG_LEN_LO), 0x1)); /* sub [bp+0xE], 1 */
            set_bp16(cpu, ARG_LEN_HI, flags_sbb(cpu, bp16(cpu, ARG_LEN_HI), 0x0, 16)); /* sbb [bp+0x10], 0 */

            for (;;) {
                cpu->al = bp8(cpu, LOCAL_COUNT); /* mov al, [bp-0x1] */
                set_bp8(cpu, LOCAL_COUNT, dec8(cpu, bp8(cpu, LOCAL_COUNT))); /* dec [bp-0x1] */
                cpu->al = logic8(cpu, cpu->al); /* or al, al */
                RECOMP_TICK(cpu);
                if (cc_e(cpu))
                    break;
                LES_BX_BP(ARG_DST_OFF);      /* les bx, [bp+0xA] */
                cpu->al = bp8(cpu, LOCAL_FILL); /* mov al, [bp-0x2] */
                mem_write8(cpu, cpu->es, cpu->bx, cpu->al); /* mov es:[bx], al */
                set_bp16(cpu, ARG_DST_OFF, inc16(cpu, bp16(cpu, ARG_DST_OFF))); /* inc [bp+0xA] */
            }
        } else {
            /* Literal run: copy (ctrl + 1) bytes */
            set_bp8(cpu, LOCAL_COUNT, inc8(cpu, bp8(cpu, LOCAL_COUNT))); /* inc [bp-0x1] */
            cpu->al = bp8(cpu, LOCAL_COUNT); /* mov al, [bp-0x1] */
            cpu->ah = 0x0;                   /* mov ah, 0 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            set_bp16(cpu, ARG_LEN_LO, flags_sub16(cpu, bp16(cpu, ARG_LEN_LO), cpu->ax)); /* sub [bp+0xE], ax */
            set_bp16(cpu, ARG_LEN_HI, flags_sbb(cpu, bp16(cpu, ARG_LEN_HI), cpu->dx, 16)); /* sbb [bp+0x10], dx */

            for (;;) {
                cpu->al = bp8(cpu, LOCAL_COUNT); /* mov al, [bp-0x1] */
                set_bp8(cpu, LOCAL_COUNT, dec8(cpu, bp8(cpu, LOCAL_COUNT))); /* dec [bp-0x1] */
                cpu->al = logic8(cpu, cpu->al); /* or al, al */
                RECOMP_TICK(cpu);
                if (cc_e(cpu))
                    break;
                LES_BX_BP(ARG_SRC_OFF);      /* les bx, [bp+0x6] */
                cpu->al = mem_read8(cpu, cpu->es, cpu->bx); /* mov al, es:[bx] */
                LES_BX_BP(ARG_DST_OFF);      /* les bx, [bp+0xA] */
                mem_write8(cpu, cpu->es, cpu->bx, cpu->al); /* mov es:[bx], al */
                set_bp16(cpu, ARG_SRC_OFF, inc16(cpu, bp16(cpu, ARG_SRC_OFF))); /* inc [bp+0x6] */
                set_bp16(cpu, ARG_DST_OFF, inc16(cpu, bp16(cpu, ARG_DST_OFF))); /* inc [bp+0xA] */
            }
        }
    }

    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_0EA3E(CPU *cpu) { unpack_rle_bytes(cpu); }

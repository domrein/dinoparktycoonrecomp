/*
 * free_handle.c - cleaned body of fn_2F28C (linear 0x2F28C).
 *
 * Far, entry 2EE1:047C. Argument: far pointer to a handle entry at
 * ss:[bp+6]:[bp+8]. ES, SI and DI are saved. No stack check.
 *
 * The resource memory manager's free (companion of alloc_handle,
 * lock_handle and unlock_handle). A handle entry (5 bytes) holds
 * +0 offset, +2 segment, +4 flags (bit 0x80 = in use, bit 0x08 = moved /
 * discarded, bits 0..2 = loader index).
 *   - the handle's segment must be the handle table segment ds:[0x7424],
 *     otherwise error 4 (ds:[0x7430] = 4);
 *   - the handle must be in use and its offset below the table end
 *     ds:[0x7428], otherwise error 5;
 *   - bit 0x08 set: AL = flags, DX = segment, BX = offset, the handle
 *     flags are cleared, and the near routine fn_2F9A6 is called with
 *     SI = ds:0x7442[(flags & 7) * 2];
 *   - otherwise the handle flags are cleared, ES = segment - 1 (block
 *     header); if the header's +4 word is not the handle offset, error 6,
 *     else fn_2F40B frees the block.
 * Called by release_view_levels and the view exit code to drop handles.
 *
 * The name free_handle is inferred from behavior. fn_2F28C is a one-line
 * shim.
 *
 * src/recomp/fn_2F28C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_HANDLE_OFF 0x6
#define ARG_HANDLE_SEG 0x8
#define MM_TABLE_SEG   0x7424   /* segment of the handle table */
#define MM_TABLE_END   0x7428   /* end offset of the handle table */
#define MM_ERROR       0x7430   /* last error code */
#define MM_LOADERS     0x7442   /* table of near loader routine offsets */
#define H_SEGMENT      0x2      /* handle entry: segment */
#define H_FLAGS        0x4      /* handle entry: flags */
#define H_MOVED        0x08
#define H_IN_USE       0x80
#define BLK_HANDLE     0x4      /* block header: handle entry offset */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F28C(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F28C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7424)); /* cmp ax, word ds:[0x7424] */
//     if (cc_e(cpu)) goto L_fn_2F28C_00001A;   /* je 0x001A */
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
//     goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
//     /* nop */                                /* nop */
// L_fn_2F28C_00001A:;
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x80); /* test byte es:[di+0x4], 0x80 */
//     if (cc_ne(cpu)) goto L_fn_2F28C_00002A;  /* jne 0x002A */
// L_fn_2F28C_000021:;
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x5)); /* mov word ds:[0x7430], 0x5 */
//     goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
//     /* nop */                                /* nop */
// L_fn_2F28C_00002A:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7428)); /* cmp di, word ds:[0x7428] */
//     RECOMP_TICK(cpu);
//     if (cc_ae(cpu)) goto L_fn_2F28C_000021;  /* jae 0x0021 */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x8); /* test byte es:[di+0x4], 0x8 */
//     if (cc_e(cpu)) goto L_fn_2F28C_000059;   /* je 0x0059 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4))); /* mov al, byte es:[di+0x4] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dx, word es:[di+0x2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov bx, word es:[di] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(0x0)); /* mov byte es:[di+0x4], 0x0 */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     { uint8_t _r = cpu->al & 0x7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x7 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x7442))); /* mov si, word ds:[si+0x7442] */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F9A6(cpu);                           /* call 0x071A */
//     goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
//     /* nop */                                /* nop */
// L_fn_2F28C_000059:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov ax, word es:[di+0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(0x0)); /* mov byte es:[di+0x4], 0x0 */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, 0x4), cpu->di); /* cmp word es:[0x4], di */
//     if (cc_e(cpu)) goto L_fn_2F28C_000075;   /* je 0x0075 */
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x6)); /* mov word ds:[0x7430], 0x6 */
//     goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
//     /* nop */                                /* nop */
// L_fn_2F28C_000075:;
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F40B(cpu);                           /* call 0x017F */
// L_fn_2F28C_000078:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void free_handle(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F28C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = bp16(cpu, ARG_HANDLE_OFF); uint16_t _s = bp16(cpu, ARG_HANDLE_SEG); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */

    /* The handle must be in the handle table segment */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, MM_TABLE_SEG)); /* cmp ax, word ds:[0x7424] */
    if (cc_ne(cpu)) {
        mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
    } else {
        /* ... and in use (bit 0x80) and below the table end */
        flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & H_IN_USE); /* test byte es:[di+0x4], 0x80 */
        int bad = cc_e(cpu);
        if (!bad) {
            flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, MM_TABLE_END)); /* cmp di, word ds:[0x7428] */
            RECOMP_TICK(cpu);
            bad = cc_ae(cpu);
        }
        if (bad) {
            mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(0x5)); /* mov word ds:[0x7430], 0x5 */
        } else {
            flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & H_MOVED); /* test byte es:[di+0x4], 0x8 */
            if (cc_ne(cpu)) {
                /* A moved / discarded block: hand it to the loader routine
                 * for (flags & 7), which frees it */
                cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS))); /* mov al, byte es:[di+0x4] */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT))); /* mov dx, word es:[di+0x2] */
                cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov bx, word es:[di] */
                mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), (uint8_t)(0x0)); /* mov byte es:[di+0x4], 0x0 */
                { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
                { uint8_t _r = cpu->al & 0x7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x7 */
                cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
                cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
                cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + MM_LOADERS))); /* mov si, word ds:[si+0x7442] */
                near_call(cpu, fn_2F9A6);            /* call 0x071A */
            } else {
                /* A resident block: the block header (segment - 1) must point
                 * back at this handle; then free the block */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT))); /* mov ax, word es:[di+0x2] */
                cpu->ax = dec16(cpu, cpu->ax); /* dec ax */
                mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), (uint8_t)(0x0)); /* mov byte es:[di+0x4], 0x0 */
                cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
                flags_cmp16(cpu, mem_read16(cpu, cpu->es, BLK_HANDLE), cpu->di); /* cmp word es:[0x4], di */
                if (cc_ne(cpu)) {
                    mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(0x6)); /* mov word ds:[0x7430], 0x6 */
                } else {
                    near_call(cpu, fn_2F40B);        /* call 0x017F */
                }
            }
        }
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2F28C(CPU *cpu) { free_handle(cpu); }

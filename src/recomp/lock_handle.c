/*
 * lock_handle.c - cleaned body of fn_2F498 (linear 0x2F498).
 *
 * Far, entry 2EE1:0688. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  far pointer to a handle entry
 *   ss:[bp+0xA]           word passed to the error handler with the
 *                         handle's segment (les dx, [bp+0x8])
 * SI, DI and ES are saved.
 *
 * The resource memory manager's lock. A handle entry (5 bytes) holds
 * +0 offset, +2 segment, +4 flags (bit 0x08 = the block was moved /
 * needs reloading, bits 0..2 = loader index, bit 0x20 = locked).
 *   - if bit 0x08 is set: fn_2F041(segment, offset, flags) checks the
 *     block; on failure error 3 (ds:[0x7430] = 3), the error handler far
 *     ds:[0x7434] is called with the second argument, return 0:0;
 *     otherwise the near routine in the table ds:0x7442[(flags & 7) * 2]
 *     is called indirectly, the handle becomes DX:0000 (DX = the block
 *     segment the routine left in ES), bit 0x08 is cleared and the block
 *     header's +4 word gets the handle offset;
 *   - then the handle must lie in the handle table (segment ds:[0x7424],
 *     offset below ds:[0x7428]); if so, bit 0x20 is set on the handle and
 *     on the block header (+8), and DX:AX = segment:0000 of the data;
 *     otherwise error 4, the error handler is called with 0:0, return 0:0.
 *
 * The name lock_handle is inferred from behavior (load_font: "locked
 * pointer (dword) from fn_2F498(handle)"). fn_2F498 is a one-line shim.
 *
 * src/recomp/fn_2F498_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_HANDLE_OFF 0x6
#define ARG_HANDLE_SEG 0x8
#define ARG_ERR_OFF    0x8
#define ARG_ERR_SEG    0xA
#define MM_TABLE_SEG   0x7424   /* segment of the handle table */
#define MM_TABLE_END   0x7428   /* end offset of the handle table */
#define MM_ERROR       0x7430   /* last error code */
#define MM_ERR_HANDLER 0x7434   /* far pointer: error handler */
#define MM_LOADERS     0x7442   /* table of near loader routine offsets */
#define H_OFFSET       0x0      /* handle entry: offset */
#define H_SEGMENT      0x2      /* handle entry: segment */
#define H_FLAGS        0x4      /* handle entry: flags */
#define H_MOVED        0x08
#define H_LOCKED       0x20
#define BLK_HANDLE     0x4      /* block header: handle entry offset */
#define BLK_FLAGS      0x8      /* block header: flags */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F498(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F498");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->es);                    /* push es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x8); /* test byte es:[di+0x4], 0x8 */
//     if (cc_e(cpu)) goto L_fn_2F498_000074;   /* je 0x0074 */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x4))); /* push word es:[di+0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->di)); /* push word es:[di] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov ax, word es:[di+0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F041(cpu);                           /* call 0xFBA9 */
//     if (cc_ne(cpu)) goto L_fn_2F498_000046;  /* jne 0x0046 */
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x3)); /* mov word ds:[0x7430], 0x3 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
//     if (cc_e(cpu)) goto L_fn_2F498_00003C;   /* je 0x003C */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->dx = _o; cpu->es = _s; } /* les dx, word ss:[bp+0x8] */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_2F498_00003C:;
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     goto L_fn_2F498_0000BC;                  /* jmp 0x00BC */
//     /* nop */                                /* nop */
// L_fn_2F498_000046:;
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     { uint8_t _r = cpu->al & 0x7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x7 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x7442))); /* mov si, word ds:[si+0x7442] */
//     push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, cpu->si)); /* call word ds:[si] */
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[di+0x2], dx */
//     mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0xF7; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xF7 */
//     push16(cpu, cpu->es);                    /* push es */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     mem_write16(cpu, cpu->es, 0x4, (uint16_t)(cpu->di)); /* mov word es:[0x4], di */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
// L_fn_2F498_000074:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
//     if (cc_e(cpu)) goto L_fn_2F498_00007F;   /* je 0x007F */
//     if (cc_ne(cpu)) goto L_fn_2F498_000086;  /* jne 0x0086 */
// L_fn_2F498_00007F:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7428)); /* mov ax, word ds:[0x7428] */
//     flags_cmp16(cpu, cpu->di, cpu->ax);      /* cmp di, ax */
//     if (cc_b(cpu)) goto L_fn_2F498_0000A7;   /* jb 0x00A7 */
// L_fn_2F498_000086:;
//     mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
//     if (cc_e(cpu)) goto L_fn_2F498_0000A0;   /* je 0x00A0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_2F498_0000A0:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
//     goto L_fn_2F498_0000BC;                  /* jmp 0x00BC */
//     /* nop */                                /* nop */
// L_fn_2F498_0000A7:;
//     { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x20; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x20 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dx, word es:[di+0x2] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) | 0x20; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* or byte es:[0x8], 0x20 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_2F498_0000BC:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void lock_handle(CPU *cpu)
{
    int bad;

    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F498");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = bp16(cpu, ARG_HANDLE_OFF); uint16_t _s = bp16(cpu, ARG_HANDLE_SEG); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */

    /* Bit 0x08: the block must be brought back before it is locked */
    bad = 0;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & H_MOVED); /* test byte es:[di+0x4], 0x8 */
    if (cc_ne(cpu)) {
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS))); /* push word es:[di+0x4] */
        push16(cpu, mem_read16(cpu, cpu->es, cpu->di)); /* push word es:[di] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT))); /* mov ax, word es:[di+0x2] */
        push16(cpu, cpu->ax);                    /* push ax */
        near_call(cpu, fn_2F041); /* call 0xFBA9 */
        if (cc_ne(cpu)) {
            /* Reload through the loader for (flags & 7) */
            cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
            cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
            { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
            { uint8_t _r = cpu->al & 0x7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x7 */
            cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
            cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
            cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + MM_LOADERS))); /* mov si, word ds:[si+0x7442] */
            push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, cpu->si)); /* call word ds:[si] */
            cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
            { uint16_t _o = bp16(cpu, ARG_HANDLE_OFF); uint16_t _s = bp16(cpu, ARG_HANDLE_SEG); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
            mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT), (uint16_t)(cpu->dx)); /* mov word es:[di+0x2], dx */
            mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
            { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) & 0xF7; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xF7 */
            push16(cpu, cpu->es);                    /* push es */
            cpu->dx = dec16(cpu, cpu->dx); /* dec dx */
            cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
            mem_write16(cpu, cpu->es, BLK_HANDLE, (uint16_t)(cpu->di)); /* mov word es:[0x4], di */
            cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
        } else {
            /* Error 3: report through the error handler, return 0:0 */
            mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(0x3)); /* mov word ds:[0x7430], 0x3 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_ERR_HANDLER)); /* mov ax, word ds:[0x7434] */
            { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, MM_ERR_HANDLER + 2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
            if (cc_ne(cpu)) {
                { uint16_t _o = bp16(cpu, ARG_ERR_OFF); uint16_t _s = bp16(cpu, ARG_ERR_SEG); cpu->dx = _o; cpu->es = _s; } /* les dx, word ss:[bp+0x8] */
                push16(cpu, cpu->es);                    /* push es */
                push16(cpu, cpu->dx);                    /* push dx */
                { uint16_t _o=MM_ERR_HANDLER; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
                pop_args(cpu, 0x4); /* add sp, 0x4 */
            }
            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
            cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
            bad = 1;
        }
    }

    if (!bad) {
        /* The handle must be inside the handle table */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_TABLE_SEG)); /* mov ax, word ds:[0x7424] */
        cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
        flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
        bad = 1;
        if (cc_e(cpu)) {
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_TABLE_END)); /* mov ax, word ds:[0x7428] */
            flags_cmp16(cpu, cpu->di, cpu->ax);      /* cmp di, ax */
            if (cc_b(cpu))
                bad = 0;
        }
        if (bad) {
            /* Error 4: not a handle */
            mem_write16(cpu, cpu->ds, MM_ERROR, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, MM_ERR_HANDLER)); /* mov ax, word ds:[0x7434] */
            { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, MM_ERR_HANDLER + 2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
            if (cc_ne(cpu)) {
                { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o=MM_ERR_HANDLER; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
                pop_args(cpu, 0x4); /* add sp, 0x4 */
            }
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
        } else {
            /* Lock: set bit 0x20 on the handle and its block header */
            { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS)) | H_LOCKED; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x20 */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + H_SEGMENT))); /* mov dx, word es:[di+0x2] */
            cpu->dx = dec16(cpu, cpu->dx); /* dec dx */
            cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
            cpu->dx = inc16(cpu, cpu->dx); /* inc dx */
            { uint8_t _r = mem_read8(cpu, cpu->es, BLK_FLAGS) | H_LOCKED; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, BLK_FLAGS, (uint8_t)(_r)); } /* or byte es:[0x8], 0x20 */
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        }
    }
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_2F498(CPU *cpu) { lock_handle(cpu); }

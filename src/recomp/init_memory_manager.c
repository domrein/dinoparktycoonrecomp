/*
 * init_memory_manager.c - cleaned body of fn_2EE1A (linear 0x2EE1A).
 *
 * Far (retf), entry 2EE1:000A. Arguments:
 *   ss:[bp+6]        handle count (entries of 5 bytes)
 *   ss:[bp+8]        loader budget (paragraphs / 32 units the loaders may take)
 *   ss:[bp+0xA] ...  loader indices into ds:0x743A, ended by 0xFFFF
 * ES, SI and DI saved. No stack check. Called by init_swap_file
 * (fn_2E634) with (0x24E, 0x40, 2, 0, 1, 0xFFFF).
 *
 * Sets up the resource memory manager:
 *   - ds:[0x7438] = 0x7442 (write pointer of the active loader list);
 *   - for each loader index until 0xFFFF, or while the budget is not 0:
 *     BX = descriptor ds:[0x743A + index * 2]; call its probe (+8);
 *     if CF clear, call its init (+4) with AX = 1, DX = budget; if CF
 *     clear, budget -= descriptor[+0xC] >> 5 and the descriptor is
 *     appended to the active list;
 *   - INT 21h AH=48h BX=FFFF gives the largest free DOS block in BX;
 *     BX -= ds:[0x7432]; INT 21h AH=48h allocates it; ds:[0x7424] = AX,
 *     ds:[0x742E] = AX + DX (end);
 *   - table paragraphs = ((count * 5) | 0xF) + 1 >> 4;
 *   - AX = table segment + table paragraphs; for each active loader,
 *     init_block_table (fn_2F984) lays out its table and returns the
 *     next segment in AX;
 *   - first heap block = AX + 1: ds:[0x742A] = ds:[0x742C] = it,
 *     clear_block_header (fn_2F48A), size = end - it;
 *   - clear table paragraphs * 8 words of the handle table;
 *   - ds:[0x7428] = DI after the clear, rounded down to a multiple of 5;
 *     handle entry 0 flags = 0xA0;
 *   - returns DX:AX = (allocated paragraphs - 1) * 16.
 *
 * The name init_memory_manager is inferred from behavior. fn_2EE1A is a
 * one-line shim.
 *
 * src/recomp/fn_2EE1A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#include "runtime16.h"

#define ARG_HANDLE_COUNT  0x6
#define ARG_LOADER_BUDGET 0x8
#define ARG_LOADER_LIST   0xA

#define LOADER_DESCRIPTORS 0x743A /* table of loader descriptor offsets */
#define LOADER_LIST_NEXT   0x7438 /* write pointer into the active list */
#define LOADER_INIT        0x4    /* descriptor: init routine */
#define LOADER_PROBE       0x8    /* descriptor: probe routine */
#define LOADER_CAPACITY    0xC    /* descriptor: capacity */
#define DOS_ALLOC          0x48   /* INT 21h AH=48h: allocate memory */

#define MM_TABLE_SEG     0x7424  /* segment of the handle table; 0 = not set up */
#define MM_TABLE_END     0x7428  /* end offset of the handle table */
#define MM_RESERVE_PARAS 0x7432  /* paragraphs of DOS memory left free */
#define HEAP_FIRST       0x742A  /* segment of the first heap block */
#define HEAP_ROVER       0x742C  /* segment where the free search starts */
#define HEAP_END         0x742E  /* end marker segment */
#define LOADER_LIST      0x7442  /* active loader descriptors, 0-terminated */
#define BLK_PREV         0x0     /* block header: previous block segment */
#define BLK_SIZE         0x2     /* block header: size in paragraphs */
#define BLK_HANDLE       0x4     /* block header: handle entry offset */
#define BLK_FLAGS        0x8     /* block header: flags */
#define BLK_IN_USE       0x80
#define BLK_LOCKED       0x20
#define H_SEGMENT        0x2     /* handle entry: segment */
#define H_FLAGS          0x4     /* handle entry: flags */
#define H_MOVED          0x08

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2EE1A(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2EE1A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(0x743A);            /* mov si, 0x743A */
//     mem_write16(cpu, cpu->ds, 0x7438, (uint16_t)(0x7442)); /* mov word ds:[0x7438], 0x7442 */
//     cpu->di = (uint16_t)(0xA);               /* mov di, 0xA */
// L_fn_2EE1A_000012:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di))); /* mov bx, word ss:[bp+di] */
//     flags_cmp16(cpu, cpu->bx, 0xFFFF);       /* cmp bx, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_2EE1A_000051;   /* je 0x0051 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_2EE1A_000051;   /* je 0x0051 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))); /* mov bx, word ds:[bx+si] */
//     push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8))); /* call word ds:[bx+0x8] */
//     if (cc_b(cpu)) goto L_fn_2EE1A_00004C;   /* jb 0x004C */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4))); /* call word ds:[bx+0x4] */
//     if (cc_b(cpu)) goto L_fn_2EE1A_00004C;   /* jb 0x004C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word ds:[bx+0xC] */
//     cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* sub word ss:[bp+0x8], ax */
//     cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7438)); /* mov bx, word ds:[0x7438] */
//     mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ds:[bx], ax */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x7438, (uint16_t)(cpu->bx)); /* mov word ds:[0x7438], bx */
// L_fn_2EE1A_00004C:;
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x2)); /* add di, 0x2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2EE1A_000012;                  /* jmp 0x0012 */
// L_fn_2EE1A_000051:;
//     cpu->bx = (uint16_t)(0xFFFF);            /* mov bx, 0xFFFF */
//     cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x7432))); /* sub bx, word ds:[0x7432] */
//     cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
//     cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
//     dos_int21(cpu);                          /* int 0x21 */
//     mem_write16(cpu, cpu->ds, 0x7424, (uint16_t)(cpu->ax)); /* mov word ds:[0x7424], ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ds, 0x742E, (uint16_t)(cpu->ax)); /* mov word ds:[0x742E], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     { uint16_t _r = cpu->ax | 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0xF */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7424))); /* add ax, word ds:[0x7424] */
//     cpu->bx = (uint16_t)(0x7442);            /* mov bx, 0x7442 */
// L_fn_2EE1A_000086:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov si, word ds:[bx] */
//     flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
//     if (cc_e(cpu)) goto L_fn_2EE1A_000095;   /* je 0x0095 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F984(cpu);                           /* call 0x0B6A */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
//     RECOMP_TICK(cpu);
//     goto L_fn_2EE1A_000086;                  /* jmp 0x0086 */
// L_fn_2EE1A_000095:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ds, 0x742A, (uint16_t)(cpu->ax)); /* mov word ds:[0x742A], ax */
//     mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F48A(cpu);                           /* call 0x0670 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742E)); /* mov dx, word ds:[0x742E] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
//     cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
//         mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
//     }
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
//     { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->cx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_2EE1; cpu->ip = 0x00C6; recomp_div0("div16"); } } /* div cx */
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->dx)); /* sub di, dx */
//     mem_write16(cpu, cpu->ds, 0x7428, (uint16_t)(cpu->di)); /* mov word ds:[0x7428], di */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(0xA0)); /* mov byte es:[di+0x4], 0xA0 */
//     cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->bx = (uint16_t)(0x10);              /* mov bx, 0x10 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void init_memory_manager(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EE1A");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);

    /* Walk the 0xFFFF-terminated list of loader indices starting at
     * ss:[bp+0xA] and collect the loaders that initialise. */
    cpu->si = LOADER_DESCRIPTORS;
    mem_write16(cpu, cpu->ds, LOADER_LIST_NEXT, LOADER_LIST);
    cpu->di = ARG_LOADER_LIST;
    for (;;) {
        cpu->bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di));
        flags_cmp16(cpu, cpu->bx, 0xFFFF);
        if (cc_e(cpu))
            break;
        flags_cmp16(cpu, bp16(cpu, ARG_LOADER_BUDGET), 0x0);
        if (cc_e(cpu))
            break;
        cpu->bx = shl16(cpu, cpu->bx, 0x1);
        cpu->bx = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si));
        push16(cpu, 0xFFFF);
        dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOADER_PROBE)));
        if (!cc_b(cpu)) {
            cpu->ax = 0x1;
            cpu->dx = bp16(cpu, ARG_LOADER_BUDGET);
            push16(cpu, 0xFFFF);
            dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOADER_INIT)));
            if (!cc_b(cpu)) {
                cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LOADER_CAPACITY));
                cpu->cl = 0x5;
                cpu->ax = shr16(cpu, cpu->ax, cpu->cl);
                set_bp16(cpu, ARG_LOADER_BUDGET,
                         flags_sub16(cpu, bp16(cpu, ARG_LOADER_BUDGET), cpu->ax));
                cpu->ax = cpu->bx;
                cpu->bx = mem_read16(cpu, cpu->ds, LOADER_LIST_NEXT);
                mem_write16(cpu, cpu->ds, cpu->bx, cpu->ax);
                cpu->bx = flags_add16(cpu, cpu->bx, 0x2);
                mem_write16(cpu, cpu->ds, LOADER_LIST_NEXT, cpu->bx);
            }
        }
        cpu->di = flags_add16(cpu, cpu->di, 0x2);
        RECOMP_TICK(cpu);
    }

    /* Take all remaining DOS memory except the reserve ds:[0x7432]. */
    cpu->bx = 0xFFFF;
    cpu->ah = DOS_ALLOC;
    dos_int21(cpu);
    cpu->bx = flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, MM_RESERVE_PARAS));
    cpu->dx = cpu->bx;
    cpu->ah = DOS_ALLOC;
    dos_int21(cpu);
    mem_write16(cpu, cpu->ds, MM_TABLE_SEG, cpu->ax);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
    mem_write16(cpu, cpu->ds, HEAP_END, cpu->ax);

    /* Handle table: round (count * 5 | 0xF) + 1 down to a paragraph. */
    push16(cpu, cpu->dx);
    cpu->ax = bp16(cpu, ARG_HANDLE_COUNT);
    cpu->bx = 0x5;
    mul16(cpu, cpu->bx);
    cpu->dx = pop16(cpu);
    cpu->ax = or16(cpu, cpu->ax, 0xF);
    cpu->ax = inc16(cpu, cpu->ax);
    cpu->bx = cpu->ax;
    cpu->cl = 0x4;
    cpu->ax = shr16(cpu, cpu->ax, cpu->cl);
    push16(cpu, cpu->ax);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, MM_TABLE_SEG));

    /* Lay out each active loader's block table after the handle table. */
    cpu->bx = LOADER_LIST;
    for (;;) {
        cpu->si = mem_read16(cpu, cpu->ds, cpu->bx);
        flags_cmp16(cpu, cpu->si, 0x0);
        if (cc_e(cpu))
            break;
        near_call(cpu, fn_2F984); /* init_block_table */
        cpu->bx = flags_add16(cpu, cpu->bx, 0x2);
        RECOMP_TICK(cpu);
    }

    /* First heap block: one free block from here to the end. */
    cpu->ax = inc16(cpu, cpu->ax);
    mem_write16(cpu, cpu->ds, HEAP_FIRST, cpu->ax);
    mem_write16(cpu, cpu->ds, HEAP_ROVER, cpu->ax);
    cpu->es = cpu->ax;
    near_call(cpu, fn_2F48A); /* clear_block_header */
    cpu->dx = mem_read16(cpu, cpu->ds, HEAP_END);
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
    mem_write16(cpu, cpu->es, BLK_SIZE, cpu->dx);

    /* Clear the handle table (paragraphs * 8 words). */
    cpu->cx = pop16(cpu);
    cpu->cx = shl16(cpu, cpu->cx, 0x1);
    cpu->cx = shl16(cpu, cpu->cx, 0x1);
    cpu->cx = shl16(cpu, cpu->cx, 0x1);
    cpu->ax = mem_read16(cpu, cpu->ds, MM_TABLE_SEG);
    cpu->es = cpu->ax;
    cpu->di = logic16(cpu, cpu->di ^ cpu->di);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    while (cpu->cx != 0) {
        cpu->cx--;
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax);
        cpu->di += df(cpu) ? -2 : 2;
    }

    /* End offset of the handle table, rounded down to a multiple of 5. */
    push16(cpu, cpu->dx);
    cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx);
    cpu->ax = cpu->di;
    cpu->cx = 0x5;
    {
        uint32_t n = ((uint32_t)cpu->dx << 16) | cpu->ax;
        uint16_t d = cpu->cx;
        if (d && n / d <= 0xFFFFu) {
            cpu->ax = (uint16_t)(n / d);
            cpu->dx = (uint16_t)(n % d);
        } else {
            cpu->cs = SEG_2EE1;
            cpu->ip = 0x00C6;
            recomp_div0("div16");
        }
    }
    cpu->di = flags_sub16(cpu, cpu->di, cpu->dx);
    mem_write16(cpu, cpu->ds, MM_TABLE_END, cpu->di);
    cpu->di = logic16(cpu, cpu->di ^ cpu->di);
    cpu->dx = pop16(cpu);
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + H_FLAGS), 0xA0);

    /* Return the heap size in bytes: (paragraphs - 1) * 16. */
    cpu->ax = cpu->dx;
    cpu->ax = dec16(cpu, cpu->ax);
    cpu->bx = 0x10;
    mul16(cpu, cpu->bx);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2EE1A: address shim for existing call sites. */
void fn_2EE1A(CPU *cpu) { init_memory_manager(cpu); }

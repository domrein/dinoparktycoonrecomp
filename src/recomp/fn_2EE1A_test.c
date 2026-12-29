/*
 * Fidelity test for init_memory_manager (fn_2EE1A).
 * Far function. Arguments: handle count ss:[bp+6], loader budget
 * ss:[bp+8], then a 0xFFFF-terminated list of loader indices from
 * ss:[bp+0xA] (0..7 entries, indices 0..3, sometimes without a
 * terminator only when the budget is 0). The budget is 0 on some cases.
 * The loader descriptor table ds:0x743A holds three descriptors at
 * ds:0x746E, 0x7486 and 0x74B2 as in the executable.
 * Stub quirks:
 *  - dispatch_near records (seg, target) and pops the near frame; it
 *    sets CF on about 1/3 of calls, otherwise clears it. It writes a
 *    marker into the descriptor's +0xC capacity sometimes, and never
 *    touches the active list ds:0x7442.. or BX/SI/DI/BP.
 *  - init_block_table (fn_2F984) is a near recording stub that keeps BX
 *    (the list pointer) and returns AX advanced by a small random
 *    amount, as the real routine does.
 *  - clear_block_header (fn_2F48A) is a near recording stub that keeps
 *    AX and DX.
 *  - INT 21h AH=48h goes to the harness int_handler: BX and AX random.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void init_memory_manager(CPU *cpu);

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void dispatch_near(CPU *cpu, unsigned seg, unsigned off)
{
    fid_rec(cpu, 'N', seg, off);
    (void)pop16(cpu);
    uint32_t r = fid_input();
    if (r % 3 == 0)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= (uint16_t)~FLAG_CF;
}

void fn_2F984(CPU *cpu)
{
    uint16_t bx = cpu->bx, si = cpu->si;
    fid_stub(cpu, 0x2F984, 0);
    cpu->bx = bx;
    cpu->si = si;
    cpu->ax = (uint16_t)(cpu->ax + (fid_input() & 0x1F));
}

void fn_2F48A(CPU *cpu)
{
    uint16_t ax = cpu->ax, dx = cpu->dx;
    fid_stub(cpu, 0x2F48A, 0);
    cpu->ax = ax;
    cpu->dx = dx;
}

static void fn_2EE1A_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EE1A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(0x743A);            /* mov si, 0x743A */
    mem_write16(cpu, cpu->ds, 0x7438, (uint16_t)(0x7442)); /* mov word ds:[0x7438], 0x7442 */
    cpu->di = (uint16_t)(0xA);               /* mov di, 0xA */
L_fn_2EE1A_000012:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di))); /* mov bx, word ss:[bp+di] */
    flags_cmp16(cpu, cpu->bx, 0xFFFF);       /* cmp bx, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2EE1A_000051;   /* je 0x0051 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_2EE1A_000051;   /* je 0x0051 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si))); /* mov bx, word ds:[bx+si] */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x8))); /* call word ds:[bx+0x8] */
    if (cc_b(cpu)) goto L_fn_2EE1A_00004C;   /* jb 0x004C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4))); /* call word ds:[bx+0x4] */
    if (cc_b(cpu)) goto L_fn_2EE1A_00004C;   /* jb 0x004C */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word ds:[bx+0xC] */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), cpu->ax))); /* sub word ss:[bp+0x8], ax */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7438)); /* mov bx, word ds:[0x7438] */
    mem_write16(cpu, cpu->ds, cpu->bx, (uint16_t)(cpu->ax)); /* mov word ds:[bx], ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    mem_write16(cpu, cpu->ds, 0x7438, (uint16_t)(cpu->bx)); /* mov word ds:[0x7438], bx */
L_fn_2EE1A_00004C:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x2)); /* add di, 0x2 */
    RECOMP_TICK(cpu);
    goto L_fn_2EE1A_000012;                  /* jmp 0x0012 */
L_fn_2EE1A_000051:;
    cpu->bx = (uint16_t)(0xFFFF);            /* mov bx, 0xFFFF */
    cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0x7432))); /* sub bx, word ds:[0x7432] */
    cpu->dx = (uint16_t)(cpu->bx);           /* mov dx, bx */
    cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
    dos_int21(cpu);                          /* int 0x21 */
    mem_write16(cpu, cpu->ds, 0x7424, (uint16_t)(cpu->ax)); /* mov word ds:[0x7424], ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ds, 0x742E, (uint16_t)(cpu->ax)); /* mov word ds:[0x742E], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    { uint16_t _r = cpu->ax | 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, 0xF */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7424))); /* add ax, word ds:[0x7424] */
    cpu->bx = (uint16_t)(0x7442);            /* mov bx, 0x7442 */
L_fn_2EE1A_000086:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov si, word ds:[bx] */
    flags_cmp16(cpu, cpu->si, 0x0);          /* cmp si, 0x0 */
    if (cc_e(cpu)) goto L_fn_2EE1A_000095;   /* je 0x0095 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F984(cpu);                           /* call 0x0B6A */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x2)); /* add bx, 0x2 */
    RECOMP_TICK(cpu);
    goto L_fn_2EE1A_000086;                  /* jmp 0x0086 */
L_fn_2EE1A_000095:;
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ds, 0x742A, (uint16_t)(cpu->ax)); /* mov word ds:[0x742A], ax */
    mem_write16(cpu, cpu->ds, 0x742C, (uint16_t)(cpu->ax)); /* mov word ds:[0x742C], ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F48A(cpu);                           /* call 0x0670 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x742E)); /* mov dx, word ds:[0x742E] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    mem_write16(cpu, cpu->es, 0x2, (uint16_t)(cpu->dx)); /* mov word es:[0x2], dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cx = (uint16_t)(0x5);               /* mov cx, 0x5 */
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->cx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_2EE1; cpu->ip = 0x00C6; recomp_div0("div16"); } } /* div cx */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->dx)); /* sub di, dx */
    mem_write16(cpu, cpu->ds, 0x7428, (uint16_t)(cpu->di)); /* mov word ds:[0x7428], di */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(0xA0)); /* mov byte es:[di+0x4], 0xA0 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->bx = (uint16_t)(0x10);              /* mov bx, 0x10 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x2EE1A001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[10];
        int n = (int)(fid_rand() % 8);
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = (i % 5 == 0) ? 0 : (uint16_t)(fid_rand() % 0x3000);
        args[1] = (i % 4 == 0) ? 0 : (uint16_t)(fid_rand() % 0x80);
        for (int k = 0; k < n; k++)
            args[2 + k] = (uint16_t)(fid_rand() % 4);
        args[2 + n] = 0xFFFF;
        fid_poke16(c.ds, 0x743A, 0x746E);
        fid_poke16(c.ds, 0x743C, 0x7486);
        fid_poke16(c.ds, 0x743E, 0x74B2);
        fid_poke16(c.ds, 0x7440, 0x0000);
        for (int k = 0; k < 8; k++)
            fid_poke16(c.ds, (uint16_t)(0x7442 + 2 * k), 0); /* list terminator area */
        fid_poke16(c.ds, 0x7432, (uint16_t)(fid_rand() % 0x100));
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 4 + n, 0x2EE1, ret_ip);
        fid_run(fn_2EE1A_lifted, init_memory_manager, &c);
    }
    fid_done("fn_2EE1A");
    return 0;
}

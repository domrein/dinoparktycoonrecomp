/*
 * Fidelity test for store_block_in_xms (fn_2FD04).
 * Near. Register arguments: ES = block segment (size at es:[2]), SI = loader
 * descriptor. Calls find_free_table_slot (fn_2F9C0), stubbed below, and the XMS
 * driver far ds:[0x749C] (AH=0Bh move), recorded by dispatch_far. Block sizes are
 * bounded to 1..0x70 paragraphs so the loop ends. The stack is at 8000:F000.
 * Full CPU (including flags and carry), full memory image and event logs
 * compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define dispatch_far fid_default_dispatch_far
#include "test/harness.h"
#undef dispatch_far
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

/* find_free_table_slot (fn_2F9C0): BX = descriptor. Returns the slot offset
 * in DX (even, inside the table); DI, BX and SI are preserved, as in the
 * real body. Sometimes rewrites the descriptor's table segment, which the
 * caller re-reads after the call. */
void fn_2F9C0(CPU *cpu)
{
    uint32_t r;
    fid_rec(cpu, 'C', 0x2F9C0, cpu->sp);
    fid_rec(cpu, 'a', cpu->bx, cpu->di);
    cpu->sp = (uint16_t)(cpu->sp + 2);
    r = fid_input();
    cpu->dx = (uint16_t)(r & 0x1FE);
    if (r & 0x4000)
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE), (uint16_t)(r >> 16) & 0x2FFF);
}

/* The XMS driver, called far through ds:[0x749C]: recorded with the target
 * and SP, the far frame (CS, 0xFFFF) popped as its retf would, AX and DX
 * scripted. */
void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    uint32_t r;
    fid_rec(cpu, 'F', seg, off);
    fid_rec(cpu, 'a', cpu->ax, cpu->dx | ((uint32_t)cpu->si << 16));
    (void)pop16(cpu);
    (void)pop16(cpu);
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
}
void store_block_in_xms(CPU *cpu);

static void fn_2FD04_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FD04");
    mem_write16(cpu, cpu->ds, 0x74A2, (uint16_t)(0x0)); /* mov word ds:[0x74A2], 0x0 */
    mem_write16(cpu, cpu->ds, 0x74A4, (uint16_t)(0x0)); /* mov word ds:[0x74A4], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov ax, word ds:[0x7498] */
    mem_write16(cpu, cpu->ds, 0x74AA, (uint16_t)(cpu->ax)); /* mov word ds:[0x74AA], ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(cpu->dx)); /* mov word ds:[0x74B0], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ds, 0x74A8, (uint16_t)(cpu->ax)); /* mov word ds:[0x74A8], ax */
    mem_write16(cpu, cpu->ds, 0x74A6, (uint16_t)(0x0)); /* mov word ds:[0x74A6], 0x0 */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2FD04_00002D:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9C0(cpu);                           /* call 0xFCBC */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2FD04_000040;   /* je 0x0040 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
    goto L_fn_2FD04_000042;                  /* jmp 0x0042 */
    /* nop */                                /* nop */
L_fn_2FD04_000040:;
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
L_fn_2FD04_000042:;
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->cx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->cx = (uint16_t)((uint16_t)_r); } } /* rcl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74AC, (uint16_t)(cpu->dx)); /* mov word ds:[0x74AC], dx */
    mem_write16(cpu, cpu->ds, 0x74AE, (uint16_t)(cpu->cx)); /* mov word ds:[0x74AE], cx */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x74B0)); /* cmp cx, word ds:[0x74B0] */
    if (cc_b(cpu)) goto L_fn_2FD04_00007A;   /* jb 0x007A */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x74B0)); /* mov cx, word ds:[0x74B0] */
L_fn_2FD04_00007A:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    mem_write16(cpu, cpu->ds, 0x74A0, (uint16_t)(cpu->cx)); /* mov word ds:[0x74A0], cx */
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    cpu->si = (uint16_t)(0x74A0);            /* mov si, 0x74A0 */
    push16(cpu, cpu->bx);                    /* push bx */
    { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    mem_write16(cpu, cpu->ds, 0x74A8, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x74A8), cpu->cx))); /* add word ds:[0x74A8], cx */
    mem_write16(cpu, cpu->ds, 0x74B0, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x74B0), cpu->cx))); /* sub word ds:[0x74B0], cx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FD04_00002D;  /* jne 0x002D */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FD040001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        /* Bounded block sizes: 1..0x70 paragraphs, so the 0x20-paragraph loop ends. */
        c.es = (uint16_t)(0x3000 + (fid_rand() % 0x1000));
        c.si = 0x7486;
        fid_poke16(c.es, 0x2, (uint16_t)(1 + (fid_rand() % 0x70)));
        if (i % 11 == 0) fid_poke16(c.es, 0x2, 0x21);
        if (i % 13 == 0) fid_poke16(c.es, 0x2, 1);
        fid_poke16(c.ds, 0x7486 + 0xE, (uint16_t)(0x4000 + (fid_rand() % 0x1000)));
        fid_poke16(c.ds, 0x7498, fid_rand16());
        fid_poke16(c.ds, 0x749C, fid_rand16());
        fid_poke16(c.ds, 0x749E, fid_rand16());
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FD04_lifted, store_block_in_xms, &c);
    }
    fid_done("fn_2FD04");
    return 0;
}

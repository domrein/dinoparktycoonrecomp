/*
 * Fidelity test for store_block_in_swap_file (fn_2FB9B).
 * Near. Register arguments: ES = block segment (size at es:[2]), SI = loader
 * descriptor. Calls find_free_table_slot (fn_2F9C0) and seek_swap_block
 * (fn_2FC6C), stubbed below, and INT 21h AH=40h, recorded with its registers.
 * Block sizes are bounded to 1..0x70 paragraphs (size 0 would leave 0xFFFF paragraphs) so the loop ends. The stack is
 * at 8000:F000. Full CPU (including flags and carry), full memory image and
 * event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

/* Near callee stubs. Each pops its near return word, records (address, SP)
 * and the registers it reads, then returns scripted registers. */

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

/* seek_swap_block (fn_2FC6C): DX = block. CX and DX preserved. BX becomes
 * the swap file handle, as the real body loads it from ds:[0x7482]. */
void fn_2FC6C(CPU *cpu)
{
    fid_rec(cpu, 'C', 0x2FC6C, cpu->sp);
    fid_rec(cpu, 'a', cpu->dx, cpu->bx);
    cpu->sp = (uint16_t)(cpu->sp + 2);
    cpu->bx = mem_read16(cpu, cpu->ds, 0x7482);
}
void store_block_in_swap_file(CPU *cpu);

static void fn_2FB9B_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB9B");
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, 0x2)); /* mov dx, word es:[0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(cpu->dx)); /* mov word ds:[0x7484], dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_2FB9B_000014:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9C0(cpu);                           /* call 0xFE25 */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2FB9B_000029;   /* je 0x0029 */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(cpu->dx)); /* mov word es:[di], dx */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    goto L_fn_2FB9B_00002B;                  /* jmp 0x002B */
    /* nop */                                /* nop */
L_fn_2FB9B_000029:;
    cpu->bp = (uint16_t)(cpu->dx);           /* mov bp, dx */
L_fn_2FB9B_00002B:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x7484)); /* cmp cx, word ds:[0x7484] */
    if (cc_b(cpu)) goto L_fn_2FB9B_000038;   /* jb 0x0038 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7484)); /* mov cx, word ds:[0x7484] */
L_fn_2FB9B_000038:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2FC6C(cpu);                           /* call 0x00D1 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ah = (uint8_t)(0x40);               /* mov ah, 0x40 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7484), cpu->cx))); /* sub word ds:[0x7484], cx */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0xFFFE)); /* mov word es:[di], 0xFFFE */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FB9B_000014;  /* jne 0x0014 */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FB9B0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        /* Bounded block sizes: 1..0x70 paragraphs, so the 0x20-paragraph loop ends. */
        c.es = (uint16_t)(0x3000 + (fid_rand() % 0x1000));
        c.si = 0x746E;
        fid_poke16(c.es, 0x2, (uint16_t)(1 + (fid_rand() % 0x70)));
        if (i % 11 == 0) fid_poke16(c.es, 0x2, 0x21);
        if (i % 13 == 0) fid_poke16(c.es, 0x2, 1);
        fid_poke16(c.ds, 0x746E + 0xE, (uint16_t)(0x4000 + (fid_rand() % 0x1000)));
        fid_poke16(c.ds, 0x7482, fid_rand16());

        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FB9B_lifted, store_block_in_swap_file, &c);
    }
    fid_done("fn_2FB9B");
    return 0;
}

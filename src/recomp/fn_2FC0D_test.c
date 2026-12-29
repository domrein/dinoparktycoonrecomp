/*
 * Fidelity test for load_block_from_swap_file (fn_2FC0D).
 * Near. Register arguments: DX = block size, BX = first slot, SI = loader
 * descriptor, ES = destination block segment. Calls seek_swap_block (fn_2FC6C),
 * stubbed below, and INT 21h AH=3Fh, recorded with its registers. Sizes are
 * bounded to 0..0x70 paragraphs so the loop ends. The stack is at 8000:F000.
 * Full CPU (including flags and carry), full memory image and event logs
 * compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

/* Near callee stubs. Each pops its near return word, records (address, SP)
 * and the registers it reads, then returns scripted registers. */
static uint16_t slot_cursor;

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
    slot_cursor = (uint16_t)(slot_cursor + 2);
    cpu->dx = (uint16_t)((slot_cursor + (r & 0x20)) & 0x1FE);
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
void load_block_from_swap_file(CPU *cpu);

static void fn_2FC0D_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FC0D");
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(cpu->dx)); /* mov word ds:[0x7484], dx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->si);                    /* push si */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    push16(cpu, cpu->es);                    /* push es */
L_fn_2FC0D_00000F:;
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0x7484)); /* cmp cx, word ds:[0x7484] */
    if (cc_b(cpu)) goto L_fn_2FC0D_00001C;   /* jb 0x001C */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7484)); /* mov cx, word ds:[0x7484] */
L_fn_2FC0D_00001C:;
    push16(cpu, cpu->cx);                    /* push cx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2FC6C(cpu);                           /* call 0x005F */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ah = (uint8_t)(0x3F);               /* mov ah, 0x3F */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    mem_write16(cpu, cpu->ds, 0x7484, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7484), cpu->cx))); /* sub word ds:[0x7484], cx */
    push16(cpu, (uint16_t)(cpu->flags | 0x0002)); /* pushf */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xE))); /* mov ax, word ds:[bx+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(0xFFFF)); /* mov word es:[si], 0xFFFF */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0xC] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->flags = pop16(cpu);                 /* popf */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2FC0D_00000F;  /* jne 0x000F */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FC0D0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        /* Bounded sizes: 1..0x70 paragraphs, so the 0x20-paragraph loop ends. */
        c.es = (uint16_t)(0x3000 + (fid_rand() % 0x1000));
        c.si = 0x746E;
        c.bx = (uint16_t)(fid_rand() % 0x200);
        c.dx = (uint16_t)(1 + (fid_rand() % 0x70));
        if (i % 11 == 0) c.dx = 0x21;
        if (i % 13 == 0) c.dx = 1;
        fid_poke16(c.ds, 0x746E + 0xE, (uint16_t)(0x4000 + (fid_rand() % 0x1000)));
        fid_poke16(c.ds, 0x7482, fid_rand16());
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FC0D_lifted, load_block_from_swap_file, &c);
    }
    fid_done("fn_2FC0D");
    return 0;
}

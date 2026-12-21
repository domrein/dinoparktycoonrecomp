/*
 * Fidelity test for alloc_handle (fn_2EF2B).
 * Arguments: 32-bit size, flags byte, far pointer for the error
 * handler. No stack check. fn_2F041 (find free block) is a near
 * recording stub that leaves ZF from the scripted flags, forced to
 * success or failure on alternate cases. The handle table is in
 * segment 0x3000 with a random end (5..60 entries); entries are in use
 * (bit 0x80) at random, sometimes all in use. The scan start is a
 * random entry. The error handler far ds:[0x7434] is 0:0 half the time,
 * else 0x2EE1:0x0700; the indirect call is recorded by dispatch_far.
 * Sizes are small, near multiples of 16, or >= 1 MB.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void alloc_handle(CPU *cpu);

void fn_2F041(CPU *cpu)
{
    fid_stub(cpu, 0x2F041, 0);
    if (fid_input() % 3) cpu->flags &= (uint16_t)~FLAG_ZF;
    else cpu->flags |= FLAG_ZF;
}

static void fn_2EF2B_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EF2B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7426)); /* mov di, word ds:[0x7426] */
    cpu->cx = (uint16_t)(cpu->di);           /* mov cx, di */
L_fn_2EF2B_000011:;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x80); /* test byte es:[di+0x4], 0x80 */
    if (cc_e(cpu)) goto L_fn_2EF2B_00004B;   /* je 0x004B */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x5)); /* add di, 0x5 */
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7428)); /* cmp di, word ds:[0x7428] */
    if (cc_b(cpu)) goto L_fn_2EF2B_000023;   /* jb 0x0023 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
L_fn_2EF2B_000023:;
    flags_cmp16(cpu, cpu->di, cpu->cx);      /* cmp di, cx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2EF2B_000011;  /* jne 0x0011 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x1)); /* mov word ds:[0x7430], 0x1 */
L_fn_2EF2B_00002F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
    if (cc_e(cpu)) goto L_fn_2EF2B_000044;   /* je 0x0044 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->dx = _o; cpu->es = _s; } /* les dx, word ss:[bp+0xC] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2EF2B_000044:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    goto L_fn_2EF2B_0000AF;                  /* jmp 0x00AF */
    /* nop */                                /* nop */
L_fn_2EF2B_00004B:;
    mem_write16(cpu, cpu->ds, 0x7426, (uint16_t)(cpu->di)); /* mov word ds:[0x7426], di */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->ax = _o; cpu->es = _s; } /* les ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val >> _c) | (_val << (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)((uint16_t)_r); } } /* rcr ax, 0x1 */
    flags_cmp16(cpu, cpu->dx, 0x0);          /* cmp dx, 0x0 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_2EF2B_00002F;  /* jne 0x002F */
    { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
    if (cc_e(cpu)) goto L_fn_2EF2B_000074;   /* je 0x0074 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_2EF2B_00002F;   /* jb 0x002F */
L_fn_2EF2B_000074:;
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_2EF2B_00002F;   /* jb 0x002F */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F041(cpu);                           /* call 0x0116 */
    if (cc_ne(cpu)) goto L_fn_2EF2B_00007F;  /* jne 0x007F */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    RECOMP_TICK(cpu);
    goto L_fn_2EF2B_00002F;                  /* jmp 0x002F */
L_fn_2EF2B_00007F:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    mem_write16(cpu, cpu->es, 0x4, (uint16_t)(cpu->di)); /* mov word es:[0x4], di */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov cx, word ds:[0x7424] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* or byte es:[0x8], al */
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[di+0x2], dx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(cpu->al)); /* mov byte es:[di+0x4], al */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x80; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x80 */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
L_fn_2EF2B_0000AF:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_args(CPU *c, uint16_t *args, int i)
{
    (void)c;
    switch (i % 6) {
    case 0: args[1] = 0; args[0] = (uint16_t)(fid_rand() % 0x4000); break;
    case 1: args[1] = 0; args[0] = (uint16_t)((fid_rand() % 0x1000) << 4); break;
    case 2: args[1] = (uint16_t)(0x10 + fid_rand() % 0x100); break;
    case 3: args[1] = 0xF; args[0] = 0xFFF0 | (uint16_t)(fid_rand() % 16); break;
    case 4: args[1] = 0; args[0] = 0; break;
    default: break;
    }
    args[2] &= 0xFF;
}
int main(void)
{
    fid_init(0x2EF2B001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x7424, 0x3000);
        uint16_t nent = (uint16_t)(1 + fid_rand() % 12);
        fid_poke16(c.ds, 0x7428, (uint16_t)(nent * 5));
        fid_poke16(c.ds, 0x7426, (uint16_t)((fid_rand() % nent) * 5));
        for (uint16_t k = 0; k < nent; k++) {
            uint8_t f = (uint8_t)fid_rand();
            if ((i % 5) != 0) f |= 0x80;
            if ((i % 7) == 0) f &= 0x7F;
            fid_poke8(0x3000, (uint16_t)(k * 5 + 4), f);
        }
        if (fid_input() % 2) { fid_poke16(c.ds, 0x7434, 0); fid_poke16(c.ds, 0x7436, 0); }
        else { fid_poke16(c.ds, 0x7434, 0x0700); fid_poke16(c.ds, 0x7436, 0x2EE1); }
        uint16_t args[5] = { 0, 0, 0, 0, 0 };
        for (int k = 0; k < 5; k++) args[k] = fid_rand16();
        setup_args(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x2EE1, ret_ip);
        fid_run(fn_2EF2B_lifted, alloc_handle, &c);
    }
    fid_done("fn_2EF2B");
    return 0;
}

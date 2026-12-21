/*
 * Fidelity test for free_handle (fn_2F28C).
 * Argument: far pointer to a handle. The handle table is segment 0x3000,
 * end 60; the handle is 3000:entry (sometimes another segment, sometimes
 * offset >= end). Handle flags: bit 0x80 clear a quarter of the time,
 * bit 0x08 set half the time, loader index random. The handle segment
 * word +2 points at 4001 so the block header is at 4000, whose +4 word
 * is the handle offset (sometimes not). fn_2F9A6 and fn_2F40B are near
 * recording stubs.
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

void free_handle(CPU *cpu);

FID_NEAR_STUB(fn_2F9A6, 0x2F9A6)
FID_NEAR_STUB(fn_2F40B, 0x2F40B)

static void fn_2F28C_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F28C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7424)); /* cmp ax, word ds:[0x7424] */
    if (cc_e(cpu)) goto L_fn_2F28C_00001A;   /* je 0x001A */
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
    goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
    /* nop */                                /* nop */
L_fn_2F28C_00001A:;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x80); /* test byte es:[di+0x4], 0x80 */
    if (cc_ne(cpu)) goto L_fn_2F28C_00002A;  /* jne 0x002A */
L_fn_2F28C_000021:;
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x5)); /* mov word ds:[0x7430], 0x5 */
    goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
    /* nop */                                /* nop */
L_fn_2F28C_00002A:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x7428)); /* cmp di, word ds:[0x7428] */
    RECOMP_TICK(cpu);
    if (cc_ae(cpu)) goto L_fn_2F28C_000021;  /* jae 0x0021 */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x8); /* test byte es:[di+0x4], 0x8 */
    if (cc_e(cpu)) goto L_fn_2F28C_000059;   /* je 0x0059 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4))); /* mov al, byte es:[di+0x4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dx, word es:[di+0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov bx, word es:[di] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(0x0)); /* mov byte es:[di+0x4], 0x0 */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    { uint8_t _r = cpu->al & 0x7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x7 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x7442))); /* mov si, word ds:[si+0x7442] */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F9A6(cpu);                           /* call 0x071A */
    goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
    /* nop */                                /* nop */
L_fn_2F28C_000059:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov ax, word es:[di+0x2] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(0x0)); /* mov byte es:[di+0x4], 0x0 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, 0x4), cpu->di); /* cmp word es:[0x4], di */
    if (cc_e(cpu)) goto L_fn_2F28C_000075;   /* je 0x0075 */
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x6)); /* mov word ds:[0x7430], 0x6 */
    goto L_fn_2F28C_000078;                  /* jmp 0x0078 */
    /* nop */                                /* nop */
L_fn_2F28C_000075:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F40B(cpu);                           /* call 0x017F */
L_fn_2F28C_000078:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2F28C001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x7424, 0x3000);
        fid_poke16(c.ds, 0x7428, 60);
        for (int k = 0; k < 8; k++)
            fid_poke16(c.ds, (uint16_t)(0x7442 + 2 * k), (uint16_t)(0x1000 + 0x10 * k));
        uint16_t args[2] = { 0 };
        for (int k = 0; k < 2; k++) args[k] = fid_rand16();
        uint16_t off = (uint16_t)(5 * (fid_input() % 12));
        args[0] = off;
        args[1] = (i % 5) == 0 ? (uint16_t)fid_rand16() : 0x3000;
        if ((i % 7) == 0) args[0] = (uint16_t)(60 + fid_input() % 20);
        uint8_t fl = (uint8_t)fid_rand16();
        if (fid_input() % 4) fl |= 0x80; else fl &= 0x7F;
        if (fid_input() % 2) fl |= 0x08; else fl &= (uint8_t)~0x08;
        if (args[1] == 0x3000 && args[0] < 0x1000) {
            fid_poke8(0x3000, (uint16_t)(args[0] + 4), fl);
            fid_poke16(0x3000, (uint16_t)(args[0] + 2), 0x4001);
            fid_poke16(0x4000, 4, (fid_input() % 4) ? args[0] : (uint16_t)fid_rand16());
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x2EE1, ret_ip);
        fid_run(fn_2F28C_lifted, free_handle, &c);
    }
    fid_done("fn_2F28C");
    return 0;
}

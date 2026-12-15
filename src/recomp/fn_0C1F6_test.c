/*
 * Fidelity test for fn_0C1F6. The lifted body is copied verbatim as fn_0C1F6_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * fn_031FF, fn_0B099 (set_plane_stride), fn_0C2C3 and fn_10176
 * (copy_wide_rect_to_screen) are recording stubs; the tile slot goes through
 * the harness dispatch_far recorder. DG_SCROLL is 0..0x140 (one case in 13 a
 * random word, negative included, for the sar), ds:[0x4292] is zero a third
 * of the time, and three cases in four make the window's saved scroll equal
 * DG_SCROLL so the tile pass runs.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED refresh_back_window

static void fn_0C1F6_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C1F6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C1F6_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C1F6_000013:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3D13))); /* mov ax, word ds:[bx+0x3D13] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE)); /* cmp ax, word ds:[0x3DEE] */
    if (cc_e(cpu)) goto L_fn_0C1F6_000070;   /* je 0x0070 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C2C3(cpu);                           /* call 0x00CD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE)); /* push word ds:[0x3DEE] */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10176(cpu);                           /* call 0F0B:10C6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov bx, word ss:[bp+-0xA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3D13), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0x3D13], ax */
    goto L_fn_0C1F6_0000BB;                  /* jmp 0x00BB */
L_fn_0C1F6_000070:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x15)); /* add ax, 0x15 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xD)); /* mov word ss:[bp+-0x8], 0xD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x28); /* cmp word ss:[bp+-0x6], 0x28 */
    if (cc_ge(cpu)) goto L_fn_0C1F6_000092;  /* jge 0x0092 */
    goto L_fn_0C1F6_000095;                  /* jmp 0x0095 */
L_fn_0C1F6_000092:;
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
L_fn_0C1F6_000095:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov di, word ss:[bp+-0x4] */
    goto L_fn_0C1F6_0000B6;                  /* jmp 0x00B6 */
L_fn_0C1F6_00009D:;
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov si, word ss:[bp+-0x2] */
    goto L_fn_0C1F6_0000B0;                  /* jmp 0x00B0 */
L_fn_0C1F6_0000A2:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov al, byte ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0x97DF; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97DF] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0C1F6_0000B0:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp si, word ss:[bp+-0x6] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0C1F6_0000A2;   /* jl 0x00A2 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_0C1F6_0000B6:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp di, word ss:[bp+-0x8] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0C1F6_00009D;   /* jl 0x009D */
L_fn_0C1F6_0000BB:;
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

FID_FAR_STUB(fn_0B099, 0x0B099)
FID_FAR_STUB(fn_0C2C3, 0x0C2C3)
FID_FAR_STUB(fn_10176, 0x10176)

int main(void)
{
    fid_init(0x0C1F6);
    for (int i = 0; i < 2000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        {
            uint16_t sc = (i % 13 == 0) ? fid_rand16() : (uint16_t)(fid_rand() % 0x141);
            uint16_t sel = (i % 3 == 0) ? 0 : (uint16_t)(fid_rand() & 0xFF);
            uint16_t w = sel ? 0 : 1;
            fid_poke16(c.ds, 0x3DEE, sc);
            fid_poke8(c.ds, 0x4292, (uint8_t)sel);
            if (i % 4 != 0)
                fid_poke16(c.ds, (uint16_t)(0x3D13 + 2 * w), sc);
        }
        fid_far_frame(&c, args, 0, fid_rand16(), ret);
        fid_run(fn_0C1F6_lifted, CLEANED, &c);
    }
    fid_done("fn_0C1F6");
    return 0;
}

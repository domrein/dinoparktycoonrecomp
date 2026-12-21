/*
 * Fidelity test for find_hotspot_at (fn_0BB29).
 * Far routine, arguments x ss:[bp+6] and y ss:[bp+8]. fn_031FF (stack
 * check) is the harness stub. Word ds:[0x3C54] (record count) is -1..6,
 * 12 or random. The 16-byte records at ds:0x95FD get left/top in a small
 * range around 0 (including negative values), right = left + 0..20,
 * bottom = top + 0..20, a random callback pointer at +0xA/+0xC and an
 * enabled word that is 0 on a quarter of the records. x and y are small
 * values around the rectangles or random. ds:[0x3DE4] is 0 on a quarter
 * of the cases else 0xFFFF. DS is 0x2000, the stack at 8000:F000. Full
 * CPU (including flags), full memory image and event logs compared
 * against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "runtime16.h"
#include "test/callee_stub.h"

void find_hotspot_at(CPU *cpu);



static void fn_0BB29_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BB29");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0BB29_000016;   /* ja 0x0016 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0BB29_000016:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_0BB29_00006C;                  /* jmp 0x006C */
L_fn_0BB29_00001A:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->di); /* cmp word es:[bx], di */
    if (cc_g(cpu)) goto L_fn_0BB29_00006B;   /* jg 0x006B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->di); /* cmp word es:[bx+0x4], di */
    if (cc_l(cpu)) goto L_fn_0BB29_00006B;   /* jl 0x006B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_g(cpu)) goto L_fn_0BB29_00006B;   /* jg 0x006B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_l(cpu)) goto L_fn_0BB29_00006B;   /* jl 0x006B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
    if (cc_e(cpu)) goto L_fn_0BB29_00006B;   /* je 0x006B */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69F7))); /* mov ax, word ds:[bx+-0x69F7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69F9))); /* mov dx, word ds:[bx+-0x69F9] */
    mem_write16(cpu, cpu->ds, 0x91D7, (uint16_t)(cpu->ax)); /* mov word ds:[0x91D7], ax */
    mem_write16(cpu, cpu->ds, 0x91D5, (uint16_t)(cpu->dx)); /* mov word ds:[0x91D5], dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0BB29_00006B:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0BB29_00006C:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp si, word ds:[0x3C54] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0BB29_00001A;   /* jl 0x001A */
    mem_write16(cpu, cpu->ds, 0x91D7, (uint16_t)(0x0)); /* mov word ds:[0x91D7], 0x0 */
    mem_write16(cpu, cpu->ds, 0x91D5, (uint16_t)(0x0)); /* mov word ds:[0x91D5], 0x0 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0BB29001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        int cnt = (i % 9) == 8 ? (int)(int16_t)fid_rand16() : (int)(i % 8) - 1;
        if ((i % 11) == 10) cnt = 12;
        fid_poke16(c.ds, 0x3C54, (uint16_t)cnt);
        for (int k = 0; k < 14; k++) {
            uint16_t r = (uint16_t)(0x95FD + k * 16);
            int16_t l = (int16_t)((int)(fid_rand() % 40) - 20);
            int16_t t = (int16_t)((int)(fid_rand() % 40) - 20);
            fid_poke16(c.ds, r, (uint16_t)l);
            fid_poke16(c.ds, (uint16_t)(r + 2), (uint16_t)t);
            fid_poke16(c.ds, (uint16_t)(r + 4), (uint16_t)(l + (int)(fid_rand() % 21)));
            fid_poke16(c.ds, (uint16_t)(r + 6), (uint16_t)(t + (int)(fid_rand() % 21)));
            fid_poke16(c.ds, (uint16_t)(r + 0xA), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(r + 0xC), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(r + 0xE), (fid_rand() % 4) == 0 ? 0 : (uint16_t)(1 + fid_rand() % 3));
        }
        uint16_t args[2] = {
            (i % 3) == 2 ? fid_rand16() : (uint16_t)((int)(fid_rand() % 50) - 25),
            (i % 3) == 2 ? fid_rand16() : (uint16_t)((int)(fid_rand() % 50) - 25),
        };
        fid_far_frame(&c, args, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0BB29_lifted, find_hotspot_at, &c);
    }
    fid_done("fn_0BB29");
    return 0;
}

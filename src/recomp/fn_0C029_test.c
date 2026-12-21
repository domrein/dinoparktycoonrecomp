/*
 * Fidelity test for scroll_bottom_icon_bar (fn_0C029).
 * Far routine, no arguments. fn_031FF (stack check), draw_park_item
 * (fn_0BDD6), fn_0B37E and fn_04FB8 (only named by the unreachable tail
 * of the lifted copy) are recording stubs. Word ds:[0x3C56] (icon count)
 * is -1..5, or 0..11 when random; word ds:[0x95F3] (first icon) is 0..3 or 0xFFFF;
 * DG_SCROLL ds:[0x3DEE] and ds:[0x3D11] are chosen equal on a third of
 * the cases (delta 0) and random otherwise; byte ds:[0x3C68] is 0 or
 * nonzero. Object and item records hold random words. ds:[0x3DE4] is 0
 * on a quarter of the cases else 0xFFFF. DS is 0x2000, the stack at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against the verbatim lifted copy.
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

void scroll_bottom_icon_bar(CPU *cpu);

FID_FAR_STUB(fn_0BDD6, 0x0BDD6)
FID_FAR_STUB(fn_0B37E, 0x0B37E)
FID_FAR_STUB(fn_04FB8, 0x04FB8)

static void fn_0C029_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C029");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C029_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C029_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C56), 0x0); /* cmp word ds:[0x3C56], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0C029_00001D;  /* jne 0x001D */
    goto L_fn_0C029_0000AA;                  /* jmp 0x00AA */
L_fn_0C029_00001D:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3D11))); /* sub ax, word ds:[0x3D11] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x9139)); /* mov word ss:[bp+-0x8], 0x9139 */
    goto L_fn_0C029_000079;                  /* jmp 0x0079 */
L_fn_0C029_000042:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_e(cpu)) goto L_fn_0C029_000050;   /* je 0x0050 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si))); /* add word es:[bx], si */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->si))); /* add word es:[bx+0x4], si */
L_fn_0C029_000050:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0BDD6(cpu);                           /* call 0xFDAD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x10))); /* add word ss:[bp+-0x4], 0x10 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0xA))); /* add word ss:[bp+-0x8], 0xA */
L_fn_0C029_000079:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x3C56)); /* cmp di, word ds:[0x3C56] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0C029_000042;   /* jl 0x0042 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C68), 0x0); /* cmp byte ds:[0x3C68], 0x0 */
    if (cc_e(cpu)) goto L_fn_0C029_0000A4;   /* je 0x00A4 */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0B37E(cpu);                           /* call 0xF355 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95ED)); /* add ax, 0x95ED */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si))); /* add word es:[bx], si */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), cpu->si))); /* add word es:[bx+0x4], si */
L_fn_0C029_0000A4:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D11], ax */
L_fn_0C029_0000AA:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C029_0000BB;   /* ja 0x00BB */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C029_0000BB:;
    cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
    mem_write16(cpu, cpu->ds, 0x8F57, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F57], ax */
    cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C56)); /* mov ax, word ds:[0x3C56] */
    mem_write16(cpu, cpu->ds, 0x8F55, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F55], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F3)); /* mov ax, word ds:[0x95F3] */
    mem_write16(cpu, cpu->ds, 0x8F53, (uint16_t)(cpu->ax)); /* mov word ds:[0x8F53], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95ED)); /* mov ax, word ds:[0x95ED] */
    mem_write16(cpu, cpu->ds, 0x8EA1, (uint16_t)(cpu->ax)); /* mov word ds:[0x8EA1], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95EB)); /* mov ax, word ds:[0x95EB] */
    mem_write16(cpu, cpu->ds, 0x8E9F, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9F], ax */
    cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
    mem_write8(cpu, cpu->ds, 0x8E9E, (uint8_t)(cpu->al)); /* mov byte ds:[0x8E9E], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3D11)); /* mov ax, word ds:[0x3D11] */
    mem_write16(cpu, cpu->ds, 0x8E9C, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5919)); /* mov ax, word ds:[0x5919] */
    mem_write16(cpu, cpu->ds, 0x8E9A, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E9A], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5917)); /* mov ax, word ds:[0x5917] */
    mem_write16(cpu, cpu->ds, 0x8E98, (uint16_t)(cpu->ax)); /* mov word ds:[0x8E98], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C029_00013F;   /* ja 0x013F */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C029_00013F:;
    cpu->ax = (uint16_t)(0x1E0);             /* mov ax, 0x1E0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F59);            /* mov ax, 0x8F59 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x95FD);            /* mov ax, 0x95FD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F57)); /* mov ax, word ds:[0x8F57] */
    mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C54], ax */
    cpu->ax = (uint16_t)(0x96);              /* mov ax, 0x96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8EA3);            /* mov ax, 0x8EA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9139);            /* mov ax, 0x9139 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F55)); /* mov ax, word ds:[0x8F55] */
    mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C56], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8F53)); /* mov ax, word ds:[0x8F53] */
    mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F3], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8EA1)); /* mov ax, word ds:[0x8EA1] */
    mem_write16(cpu, cpu->ds, 0x95ED, (uint16_t)(cpu->ax)); /* mov word ds:[0x95ED], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9F)); /* mov ax, word ds:[0x8E9F] */
    mem_write16(cpu, cpu->ds, 0x95EB, (uint16_t)(cpu->ax)); /* mov word ds:[0x95EB], ax */
    cpu->ax = (uint16_t)(0x1A);              /* mov ax, 0x1A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x8F39);            /* mov ax, 0x8F39 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x97DF);            /* mov ax, 0x97DF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x8E9E)); /* mov al, byte ds:[0x8E9E] */
    mem_write8(cpu, cpu->ds, 0x3C68, (uint8_t)(cpu->al)); /* mov byte ds:[0x3C68], al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9C)); /* mov ax, word ds:[0x8E9C] */
    mem_write16(cpu, cpu->ds, 0x3D11, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D11], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E9A)); /* mov ax, word ds:[0x8E9A] */
    mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(cpu->ax)); /* mov word ds:[0x5919], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E98)); /* mov ax, word ds:[0x8E98] */
    mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(cpu->ax)); /* mov word ds:[0x5917], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C029_0001C3;   /* ja 0x01C3 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C029_0001C3:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3D15, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D15], ax */
    mem_write16(cpu, cpu->ds, 0x3D13, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D13], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C029001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3C56, (i % 6) == 5 ? (uint16_t)(fid_rand() % 12) : (uint16_t)((int)(i % 7) - 1));
        fid_poke16(c.ds, 0x95F3, (i % 4) == 3 ? 0xFFFF : (uint16_t)(fid_rand() % 4));
        uint16_t scroll = fid_rand16();
        fid_poke16(c.ds, 0x3DEE, scroll);
        fid_poke16(c.ds, 0x3D11, (i % 3) == 0 ? scroll : fid_rand16());
        fid_poke8(c.ds, 0x3C68, (i % 2) ? (uint8_t)(fid_rand() | 1) : 0);
        for (int k = 0; k < 0x120; k++)
            fid_poke8(c.ds, (uint16_t)(0x95DD + k), (uint8_t)fid_rand());
        for (int k = 0; k < 0x70; k++)
            fid_poke8(c.ds, (uint16_t)(0x9139 + k), (uint8_t)fid_rand());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0C029_lifted, scroll_bottom_icon_bar, &c);
    }
    fid_done("fn_0C029");
    return 0;
}

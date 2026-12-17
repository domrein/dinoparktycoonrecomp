/*
 * Fidelity test for fn_236F5. The lifted body is copied verbatim as fn_236F5_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs) and src/recomp/test/callee_stub.h (recorded callees).
 * Callees are recorded stubs. The tab ds:[0x685C] is 0..6, the three
 * selections are 0xFFFF in a third of the cases, the compare stub returns 0
 * for about half the calls, byte ds:[0x686B] is zeroed in half, and the
 * wrap stub stores 0..4 lines, so every case and branch runs.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0C5AC, 0x0C5AC)
FID_FAR_STUB(fn_234B8, 0x234B8)
FID_FAR_STUB(fn_235BF, 0x235BF)
FID_FAR_STUB(fn_2366D, 0x2366D)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_05E79, 0x05E79)
FID_FAR_STUB(fn_10F77, 0x10F77)
FID_FAR_STUB(fn_1101A, 0x1101A)
FID_FAR_STUB(fn_10F4A, 0x10F4A)
FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_FAR_STUB(fn_23936, 0x23936)   /* only in the unreachable tail of the lifted copy */
/* compare: returns 0 (equal) for about half the calls, chosen by the case
 * seed and the event index, so each of the three compares can fail. */
void fn_04F90(CPU *cpu)
{
    fid_stub(cpu, 0x04F90, 1);
    if ((fid_in_seed >> (fid_nlog[fid_side] & 15)) & 1)
        cpu->ax = 0;
}
/* wrap_text_lines: stores a line count of 0..4 through its sixth argument. */
void fn_1127F(CPU *cpu)
{
    fid_stub(cpu, 0x1127F, 1);
    uint16_t o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 20));
    uint16_t sg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 22));
    mem_write16(cpu, sg, o, (uint16_t)((fid_in_seed >> 3) % 5));
}

#define CLEANED refresh_store_tab

static void fn_236F5_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_236F5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x124)); /* sub sp, 0x124 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_236F5_000014;   /* ja 0x0014 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_236F5_000014:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_236F5_00002E;   /* je 0x002E */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
L_fn_236F5_00002E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04F90(cpu);                           /* call 0000:4F90 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_236F5_000081;  /* jne 0x0081 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB914);            /* mov ax, 0xB914 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04F90(cpu);                           /* call 0000:4F90 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_236F5_000081;  /* jne 0x0081 */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6895);            /* mov ax, 0x6895 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04F90(cpu);                           /* call 0000:4F90 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_236F5_000088;   /* je 0x0088 */
L_fn_236F5_000081:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
    goto L_fn_236F5_00008D;                  /* jmp 0x008D */
L_fn_236F5_000088:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
L_fn_236F5_00008D:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x685C)); /* mov bx, word ds:[0x685C] */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_be(cpu)) goto L_fn_236F5_00009A;  /* jbe 0x009A */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
L_fn_236F5_00009A:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    /* jmp word cs:[bx+0x47E]. Table lives in segment 234B (right after this
       function's retf) and every target is a body below, still in fn_236F5.
       Dispatching it as a tail call returned without mov sp, bp, so the
       0x124-byte frame stayed live and the store's fences tab overflowed. */
    switch (cpu->bx) {
    case 0: goto L_fn_236F5_0000A1;
    case 2: goto L_fn_236F5_0000CD;
    case 4: goto L_fn_236F5_0000FD;
    case 6: goto L_fn_236F5_00012C;
    default: goto L_fn_236F5_0001ED;
    }
L_fn_236F5_0000A1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6862), 0xFFFF); /* cmp word ds:[0x6862], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_236F5_0000C2;   /* je 0x00C2 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6862)); /* mov bx, word ds:[0x6862] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x687D))); /* mov ax, word ds:[bx+0x687D] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xFDC3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
L_fn_236F5_0000C2:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
L_fn_236F5_0000CD:;
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_235BF(cpu);                           /* call 0xFECA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), 0xFFFF); /* cmp word ds:[0x6860], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_236F5_0000F2;   /* je 0x00F2 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6860)); /* mov bx, word ds:[0x6860] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xFDC3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
L_fn_236F5_0000F2:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
L_fn_236F5_0000FD:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), 0xFFFF); /* cmp word ds:[0x6864], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_236F5_000120;   /* je 0x0120 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6864)); /* mov bx, word ds:[0x6864] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6887))); /* push word ds:[bx+0x6887] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6885))); /* push word ds:[bx+0x6885] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xFDC3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    goto L_fn_236F5_000125;                  /* jmp 0x0125 */
L_fn_236F5_000120:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
L_fn_236F5_000125:;
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2366D(cpu);                           /* call 0xFF78 */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
L_fn_236F5_00012C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov ax, word ds:[0xBFB7] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8F)); /* add ax, 0x8F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea ax, word ss:[bp+-0x124] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x6E)); /* mov word ss:[bp+-0x8], 0x6E */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5C)); /* lea ax, word ss:[bp+-0x5C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea ax, word ss:[bp+-0x124] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1127F(cpu);                           /* call 10AE:079F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
    cpu->di = (uint16_t)(0x5A);              /* mov di, 0x5A */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_236F5_0001E6;                  /* jmp 0x01E6 */
L_fn_236F5_00017E:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5C)); /* lea ax, word ss:[bp+-0x5C] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea dx, word ss:[bp+-0x124] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F77(cpu);                           /* call 10AE:0497 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->al = (uint8_t)(0xB3);               /* mov al, 0xB3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0xE1);              /* mov dx, 0xE1 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x124)); /* lea dx, word ss:[bp+-0x124] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1101A(cpu);                           /* call 10AE:053A */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_236F5_0001E6:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* cmp si, word ss:[bp+-0xC] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_236F5_00017E;   /* jl 0x017E */
    goto L_fn_236F5_0001ED;                  /* jmp 0x01ED */
L_fn_236F5_0001ED:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x686B), 0x0); /* cmp byte ds:[0x686B], 0x0 */
    if (cc_e(cpu)) goto L_fn_236F5_0001F9;   /* je 0x01F9 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
L_fn_236F5_0001F9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_236F5_000219;   /* je 0x0219 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
    if (cc_e(cpu)) goto L_fn_236F5_00020A;   /* je 0x020A */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_236F5_00020C;                  /* jmp 0x020C */
L_fn_236F5_00020A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_236F5_00020C:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_236F5_000219:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_236F5_000224;   /* je 0x0224 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_236F5_000226;                  /* jmp 0x0226 */
L_fn_236F5_000224:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_236F5_000226:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    port_out8(cpu, 0x02, cpu->al);           /* out 0x2, al */
    cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->di)), 8)); /* adc al, byte ss:[bp+di] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x3)))); /* add si, word ds:[bx+di+0x3] */
    fn_23936(cpu); return;                   /* fallthrough 0x023936 */
}


int main(void)
{
    fid_init(0x236F5);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        fid_far_frame(&c, args, 12, fid_rand16(), ret);
        fid_poke16(c.ds, 0x685C, (uint16_t)(fid_rand() % 7));
        if (i % 3 == 0) { fid_poke16(c.ds, 0x6862, 0xFFFF); fid_poke16(c.ds, 0x6860, 0xFFFF); fid_poke16(c.ds, 0x6864, 0xFFFF); }
        else { fid_poke16(c.ds, 0x6862, (uint16_t)(fid_rand() % 4)); fid_poke16(c.ds, 0x6860, (uint16_t)(fid_rand() % 4)); fid_poke16(c.ds, 0x6864, (uint16_t)(fid_rand() % 4)); }
        if (i & 1) fid_poke16(c.ds, 0x686A, (uint16_t)(fid_rand16() & 0x00FF));
        if (i & 2) fid_poke16(c.ds, 0x685E, 0);
        fid_run(fn_236F5_lifted, CLEANED, &c);
    }
    fid_done("fn_236F5");
    return 0;
}

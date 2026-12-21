/*
 * Fidelity test for park_frame (fn_1C2A6).
 * Argument: view scroll x. Stubs fn_031FF (stack check), escape_menu and
 * the callees with recording stubs; the port's settings hooks are
 * recorded stand-ins returning scripted values. The object table at
 * ds:0x95FD has ds:[0x3C54] (1..6) entries of 8 words with small random
 * coordinates and flags. ds:[0x591F], ds:[0x9AAF], ds:[0x5917],
 * ds:[0x9ABB], ds:[0x9ABD], the callbacks ds:[0x97EB] / ds:[0x97F3] and
 * the key ds:[0x9AB3] (0xF, 0x35, 1 or other) take random and edge
 * values. The stack is at 8000:F000. Full CPU (including flags), full
 * memory image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void park_frame(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

void settings_seen_park(void) { CPU d; memset(&d, 0, sizeof d); fid_rec(&d, 'S', 0x1C2A6, 0); }
int settings_over_hamburger(void) { CPU d; memset(&d, 0, sizeof d); fid_rec(&d, 'H', 0x1C2A6, 0); return (int)(fid_input() % 2); }
static int req_on;
int settings_menu_requested(void) { CPU d; memset(&d, 0, sizeof d); fid_rec(&d, 'Q', 0x1C2A6, 0); return req_on; }
void settings_menu_taken(void) { CPU d; memset(&d, 0, sizeof d); fid_rec(&d, 'T', 0x1C2A6, 0); }

FID_FAR_STUB(fn_079CB, 0x079CB)
FID_FAR_STUB(fn_0761E, 0x0761E)
FID_FAR_STUB(fn_0BEB6, 0x0BEB6)
FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_FAR_STUB(fn_07793, 0x07793)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_05DCD, 0x05DCD)
FID_FAR_STUB(fn_13336, 0x13336)
FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_07A43, 0x07A43)
FID_FAR_STUB(escape_menu, 0x0D1FE)

static int nobj;
void fn_0BB29(CPU *cpu)
{
    fid_stub(cpu, 0x0BB29, 1);
    cpu->ax = (fid_input() % 3) ? (uint16_t)(fid_input() % (uint32_t)nobj) : 0xFFFF;
}
void fn_0BBB0(CPU *cpu)
{
    fid_stub(cpu, 0x0BBB0, 1);
    if (fid_input() % 4 == 0) cpu->ax = 0xFFFF;
}

static void park_frame_lifted(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("park_frame");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x42)); /* sub sp, 0x42 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1C2A6_000016;   /* ja 0x0016 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1C2A6_000016:;
    { extern void settings_seen_park(void); settings_seen_park(); }
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x591F), 0x0); /* cmp word ds:[0x591F], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C2A6_000025;  /* jne 0x0025 */
    goto L_fn_1C2A6_0000CF;                  /* jmp 0x00CF */
L_fn_1C2A6_000025:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
    if (cc_l(cpu)) goto L_fn_1C2A6_000034;   /* jl 0x0034 */
    mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
L_fn_1C2A6_000034:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
    mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov si, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* add ax, word es:[bx+0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5915)); /* mov es, word ds:[0x5915] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* add ax, word es:[bx+0x6] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di); /* cmp word ds:[0x7BBA], di */
    if (cc_l(cpu)) goto L_fn_1C2A6_000083;   /* jl 0x0083 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA)); /* cmp ax, word ds:[0x7BBA] */
    if (cc_ge(cpu)) goto L_fn_1C2A6_0000B0;  /* jge 0x00B0 */
L_fn_1C2A6_000083:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA)); /* cmp ax, word ds:[0x7BBA] */
    if (cc_ge(cpu)) goto L_fn_1C2A6_0000B0;  /* jge 0x00B0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF1)); /* add ax, 0xFFF1 */
    if (cc_ge(cpu)) goto L_fn_1C2A6_0000A4;  /* jge 0x00A4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    goto L_fn_1C2A6_0000AA;                  /* jmp 0x00AA */
L_fn_1C2A6_0000A4:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7BBA)); /* mov ax, word ds:[0x7BBA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF1)); /* add ax, 0xFFF1 */
L_fn_1C2A6_0000AA:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->di)); /* mov word ds:[0x3C58], di */
L_fn_1C2A6_0000B0:;
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA), cpu->di))); /* sub word ds:[0x7BBA], di */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_079CB(cpu);                           /* call 0693:109B */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0761E(cpu);                           /* call 0693:0CEE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0x591F, (uint16_t)(0x0)); /* mov word ds:[0x591F], 0x0 */
L_fn_1C2A6_0000CF:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x7BBA))); /* add ax, word ds:[0x7BBA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB29(cpu);                           /* call 0B29:0899 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xFFFF); /* cmp word ss:[bp+-0x4], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1C2A6_00010C;   /* je 0x010C */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
    mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(cpu->ax)); /* mov word ds:[0x591B], ax */
    goto L_fn_1C2A6_000111;                  /* jmp 0x0111 */
L_fn_1C2A6_00010C:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
L_fn_1C2A6_000111:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_1C2A6_000148;   /* je 0x0148 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591D)); /* mov ax, word ds:[0x591D] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_1C2A6_000141;   /* je 0x0141 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->ds, 0x591D, (uint16_t)(cpu->ax)); /* mov word ds:[0x591D], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0xC] */
    if (cc_e(cpu)) goto L_fn_1C2A6_00013B;   /* je 0x013B */
    mem_write16(cpu, cpu->ds, 0x5911, (uint16_t)(0x1)); /* mov word ds:[0x5911], 0x1 */
    goto L_fn_1C2A6_000141;                  /* jmp 0x0141 */
L_fn_1C2A6_00013B:;
    mem_write16(cpu, cpu->ds, 0x5911, (uint16_t)(0x0)); /* mov word ds:[0x5911], 0x0 */
L_fn_1C2A6_000141:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    goto L_fn_1C2A6_00015F;                  /* jmp 0x015F */
L_fn_1C2A6_000148:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
    mem_write16(cpu, cpu->ds, 0x591D, (uint16_t)(0xFFFF)); /* mov word ds:[0x591D], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(0x0)); /* mov word ds:[0x5915], 0x0 */
    mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(0x0)); /* mov word ds:[0x5913], 0x0 */
L_fn_1C2A6_00015F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AAF), 0x0); /* cmp word ds:[0x9AAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_1C2A6_0001BF;   /* je 0x01BF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5917), 0x0); /* cmp word ds:[0x5917], 0x0 */
    if (cc_e(cpu)) goto L_fn_1C2A6_000170;   /* je 0x0170 */
    goto L_fn_1C2A6_000208;                  /* jmp 0x0208 */
L_fn_1C2A6_000170:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5913)); /* mov ax, word ds:[0x5913] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x5915); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x5915] */
    if (cc_e(cpu)) goto L_fn_1C2A6_0001AA;   /* je 0x01AA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(cpu->ax)); /* mov word ds:[0x5919], ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BBB0(cpu);                           /* call 0B29:0920 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1C2A6_0001B0;   /* je 0x01B0 */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x5913); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x5913 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x5913] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_1C2A6_0001B0;                  /* jmp 0x01B0 */
    goto L_fn_1C2A6_0001B0;                  /* jmp 0x01B0 */
L_fn_1C2A6_0001AA:;
    mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(0x0)); /* mov word ds:[0x5919], 0x0 */
L_fn_1C2A6_0001B0:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x1)); /* mov word ss:[bp+-0x6], 0x1 */
    mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x1)); /* mov word ds:[0x5917], 0x1 */
    goto L_fn_1C2A6_000208;                  /* jmp 0x0208 */
    goto L_fn_1C2A6_000208;                  /* jmp 0x0208 */
L_fn_1C2A6_0001BF:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5917), 0x0); /* cmp word ds:[0x5917], 0x0 */
    if (cc_e(cpu)) goto L_fn_1C2A6_000208;   /* je 0x0208 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x2)); /* mov word ss:[bp+-0x6], 0x2 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BBB0(cpu);                           /* call 0B29:0920 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1C2A6_0001FC;   /* je 0x01FC */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BEB6(cpu);                           /* call 0B29:0C26 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_1C2A6_0001FC;   /* je 0x01FC */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5919)); /* push word ds:[0x5919] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_1C2A6_0001FC:;
    mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x0)); /* mov word ds:[0x5917], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5919)); /* mov ax, word ds:[0x5919] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_1C2A6_000208:;
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07793(cpu);                           /* call 0693:0E63 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABB), 0x0); /* cmp word ds:[0x9ABB], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C2A6_000217;  /* jne 0x0217 */
    goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
L_fn_1C2A6_000217:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x3)); /* mov word ss:[bp+-0x6], 0x3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9ABD), 0xFFFF); /* cmp word ds:[0x9ABD], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1C2A6_000226;  /* jne 0x0226 */
    goto L_fn_1C2A6_00031D;                  /* jmp 0x031D */
L_fn_1C2A6_000226:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x9ABD)); /* mov bx, word ds:[0x9ABD] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x69FB))); /* mov ax, word ds:[bx+-0x69FB] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(0xFFFF)); /* mov word ds:[0x9ABD], 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BBB0(cpu);                           /* call 0B29:0920 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1C2A6_000258;   /* je 0x0258 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_1C2A6_000258:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0xF); /* cmp word ss:[bp+-0x2], 0xF */
    if (cc_e(cpu)) goto L_fn_1C2A6_000261;   /* je 0x0261 */
    goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
L_fn_1C2A6_000261:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FCB)); /* mov ax, word ds:[0x6FCB] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x026D; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x75)); /* add dx, 0x75 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5A16);            /* mov ax, 0x5A16 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0xA); /* cmp word ds:[0x6FCB], 0xA */
    if (cc_l(cpu)) goto L_fn_1C2A6_0002A7;   /* jl 0x02A7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 0x13); /* cmp word ds:[0x6FCB], 0x13 */
    if (cc_g(cpu)) goto L_fn_1C2A6_0002A7;   /* jg 0x02A7 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A30)); /* mov word ss:[bp+-0x10], 0x5A30 */
    goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
L_fn_1C2A6_0002A7:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FCB)); /* mov ax, word ds:[0x6FCB] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1B5D; cpu->ip = 0x02AF; recomp_div0("idiv16"); } } /* idiv bx */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_e(cpu)) goto L_fn_1C2A6_0002C2;   /* je 0x02C2 */
    flags_cmp16(cpu, cpu->dx, 0x2);          /* cmp dx, 0x2 */
    if (cc_e(cpu)) goto L_fn_1C2A6_0002CC;   /* je 0x02CC */
    flags_cmp16(cpu, cpu->dx, 0x3);          /* cmp dx, 0x3 */
    if (cc_e(cpu)) goto L_fn_1C2A6_0002D6;   /* je 0x02D6 */
    goto L_fn_1C2A6_0002E0;                  /* jmp 0x02E0 */
L_fn_1C2A6_0002C2:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A33)); /* mov word ss:[bp+-0x10], 0x5A33 */
    goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
L_fn_1C2A6_0002CC:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x59AD)); /* mov word ss:[bp+-0x10], 0x59AD */
    goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
L_fn_1C2A6_0002D6:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A36)); /* mov word ss:[bp+-0x10], 0x5A36 */
    goto L_fn_1C2A6_0002E8;                  /* jmp 0x02E8 */
L_fn_1C2A6_0002E0:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x5A30)); /* mov word ss:[bp+-0x10], 0x5A30 */
L_fn_1C2A6_0002E8:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05DCD(cpu);                           /* call 0000:5DCD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42)); /* lea ax, word ss:[bp+-0x42] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
    goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
    goto L_fn_1C2A6_000322;                  /* jmp 0x0322 */
L_fn_1C2A6_00031D:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
L_fn_1C2A6_000322:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97EB)); /* mov ax, word ds:[0x97EB] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x97ED); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x97ED] */
    if (cc_e(cpu)) goto L_fn_1C2A6_00033D;   /* je 0x033D */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    { uint16_t _o=0x97EB; uint16_t _s=cpu->ds; push16(cpu,SEG_1B5D); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97EB] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    goto L_fn_1C2A6_000342;                  /* jmp 0x0342 */
L_fn_1C2A6_00033D:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
L_fn_1C2A6_000342:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C2A6_000357;  /* jne 0x0357 */
    { extern int settings_over_hamburger(void);
      if (settings_over_hamburger())
          mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); }
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_1C2A6_000357:;
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x0)); /* mov word ds:[0x9ABB], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0xF); /* cmp word ds:[0x9AB3], 0xF */
    if (cc_e(cpu)) goto L_fn_1C2A6_000367;   /* je 0x0367 */
    goto L_fn_1C2A6_000401;                  /* jmp 0x0401 */
L_fn_1C2A6_000367:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
    if (cc_l(cpu)) goto L_fn_1C2A6_000379;   /* jl 0x0379 */
    mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
L_fn_1C2A6_000379:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x95FD)); /* add ax, 0x95FD */
    mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(cpu->ds)); /* mov word ds:[0x5915], ds */
    mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(cpu->ax)); /* mov word ds:[0x5913], ax */
L_fn_1C2A6_00038A:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x591B), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x591B] */
    mem_write16(cpu, cpu->ds, 0xB8D3, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xB8D3), 0x10))); /* add word ds:[0xB8D3], 0x10 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C54)); /* cmp ax, word ds:[0x3C54] */
    if (cc_l(cpu)) goto L_fn_1C2A6_0003AC;   /* jl 0x03AC */
    mem_write16(cpu, cpu->ds, 0x591B, (uint16_t)(0x0)); /* mov word ds:[0x591B], 0x0 */
    mem_write16(cpu, cpu->ds, 0xB8D5, (uint16_t)(cpu->ds)); /* mov word ds:[0xB8D5], ds */
    mem_write16(cpu, cpu->ds, 0xB8D3, (uint16_t)(0x95FD)); /* mov word ds:[0xB8D3], 0x95FD */
L_fn_1C2A6_0003AC:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xB8D3); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xB8D3 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xB8D3] */
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8D3)); /* mov si, word ds:[0xB8D3] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->si)); /* mov ax, word es:[si] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* add ax, word es:[bx+0x4] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8D5)); /* mov es, word ds:[0xB8D5] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0x0); /* cmp word es:[bx+0xE], 0x0 */
    if (cc_e(cpu)) goto L_fn_1C2A6_0003DF;   /* je 0x03DF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)), cpu->di); /* cmp word ss:[bp+-0xC], di */
    if (cc_l(cpu)) goto L_fn_1C2A6_0003DF;   /* jl 0x03DF */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* cmp ax, word ss:[bp+-0xC] */
    if (cc_ge(cpu)) goto L_fn_1C2A6_0003E7;  /* jge 0x03E7 */
L_fn_1C2A6_0003DF:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_1C2A6_00038A;  /* jne 0x038A */
L_fn_1C2A6_0003E7:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x591B)); /* mov ax, word ds:[0x591B] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    if (cc_e(cpu)) goto L_fn_1C2A6_00044C;   /* je 0x044C */
    mem_write16(cpu, cpu->ds, 0x591F, (uint16_t)(0x1)); /* mov word ds:[0x591F], 0x1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1C2A6_000401:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x35); /* cmp word ds:[0x9AB3], 0x35 */
    if (cc_ne(cpu)) goto L_fn_1C2A6_000430;  /* jne 0x0430 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07A43(cpu);                           /* call 0693:1113 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_1C2A6_000430;   /* je 0x0430 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F3)); /* mov ax, word ds:[0x97F3] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x97F5); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x97F5] */
    if (cc_e(cpu)) goto L_fn_1C2A6_00044C;   /* je 0x044C */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    { uint16_t _o=0x97F3; uint16_t _s=cpu->ds; push16(cpu,SEG_1B5D); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97F3] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1C2A6_000430:;
    /* The corner hamburger asks for this same menu. Only swallow the
     * request when the gates below would let Escape through. */
    { extern int settings_menu_requested(void);
      extern void settings_menu_taken(void);
      if (settings_menu_requested()
          && mem_read16(cpu, cpu->ds, 0x429E) == 0
          && mem_read8(cpu, cpu->ds, 0x3DF2) == 0) {
          settings_menu_taken();
          mem_write16(cpu, cpu->ds, DG_SCAN, (uint16_t)(0x1));
      } }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x9AB3), 0x1); /* cmp word ds:[0x9AB3], 0x1 */
    if (cc_ne(cpu)) goto L_fn_1C2A6_00044C;  /* jne 0x044C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0); /* cmp word ds:[0x429E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1C2A6_00044C;  /* jne 0x044C */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_1C2A6_00044C;  /* jne 0x044C */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    escape_menu(cpu);                       /* call 0C6A:0B5E */
L_fn_1C2A6_00044C:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1C2A6001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t scroll = (i % 5 == 0) ? 0 : (uint16_t)(fid_rand() % 0x300);
        nobj = 1 + (int)(fid_rand() % 6);
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3C54, (uint16_t)nobj);
        for (int k = 0; k < 8; k++) {
            uint16_t b = (uint16_t)(0x95FD + 16 * k);
            uint16_t x = (uint16_t)(fid_rand() % 0x500);
            fid_poke16(c.ds, b, x);
            fid_poke16(c.ds, (uint16_t)(b + 2), (uint16_t)(fid_rand() % 200));
            fid_poke16(c.ds, (uint16_t)(b + 4), (uint16_t)(x + fid_rand() % 80));
            fid_poke16(c.ds, (uint16_t)(b + 6), (uint16_t)(fid_rand() % 40));
            fid_poke16(c.ds, (uint16_t)(b + 8), (fid_rand() % 4 == 0) ? 0xF : (uint16_t)(fid_rand() % 20));
            fid_poke16(c.ds, (uint16_t)(b + 10), (fid_rand() % 2) ? 0 : 0x1234);
            fid_poke16(c.ds, (uint16_t)(b + 12), 0);
            fid_poke16(c.ds, (uint16_t)(b + 14), (uint16_t)(fid_rand() % 2));
        }
        fid_poke16(c.ds, 0x591F, (uint16_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x591B, (uint16_t)(fid_rand() % (uint32_t)nobj));
        fid_poke16(c.ds, 0x591D, (uint16_t)(fid_rand() % 20));
        fid_poke16(c.ds, 0x5917, (uint16_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x5919, (uint16_t)(fid_rand() % 20));
        fid_poke16(c.ds, 0x9AAF, (uint16_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x9ABB, (uint16_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x9ABD, (fid_rand() % 5 == 0) ? 0xFFFF : (uint16_t)(fid_rand() % (uint32_t)nobj));
        {
            static const uint16_t keys[] = { 0xF, 0x35, 1, 0, 0x1C };
            fid_poke16(c.ds, 0x9AB3, keys[fid_rand() % 5]);
        }
        fid_poke16(c.ds, 0x97EB, (fid_rand() % 3) ? 0x1000 : 0);
        fid_poke16(c.ds, 0x97ED, (fid_rand() % 3) ? 0x2000 : 0);
        if (fid_rand() % 4 == 0) { fid_poke16(c.ds, 0x97EB, 0); fid_poke16(c.ds, 0x97ED, 0); }
        fid_poke16(c.ds, 0x97F3, (fid_rand() % 3) ? 0x1000 : 0);
        fid_poke16(c.ds, 0x97F5, (fid_rand() % 3) ? 0x2000 : 0);
        if (fid_rand() % 4 == 0) { fid_poke16(c.ds, 0x97F3, 0); fid_poke16(c.ds, 0x97F5, 0); }
        fid_poke16(c.ds, 0x429E, (uint16_t)(fid_rand() % 2));
        fid_poke8(c.ds, 0x3DF2, (uint8_t)(fid_rand() % 2));
        fid_poke16(c.ds, 0x6FCB, (uint16_t)(fid_rand() % 30));
        fid_poke16(c.ds, 0xCCFE, (uint16_t)(fid_rand() % 24));
        fid_poke16(c.ds, 0xB8D3, (uint16_t)(0x95FD + 16 * (fid_rand() % (uint32_t)nobj)));
        fid_poke16(c.ds, 0xB8D5, c.ds);
        req_on = (int)(fid_rand() % 2);
        uint16_t args[1] = { scroll };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1B5D, ret_ip);
        fid_run(park_frame_lifted, park_frame, &c);
    }
    fid_done("fn_1C2A6");
    return 0;
}

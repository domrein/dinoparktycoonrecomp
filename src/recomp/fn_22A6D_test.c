/*
 * Fidelity test for fn_22A6D (office_report_handler).
 * The stack is pinned at 8000:F000 so it cannot overlap DGROUP. Callees are
 * recording stubs (test/callee_stub.h). Full CPU (including flags), full
 * memory image and event log are compared against a verbatim lifted copy
 * over 4000 randomized and edge cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void office_report_handler(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_27A52, 0x27A52)
FID_FAR_STUB(fn_27764, 0x27764)
FID_FAR_STUB(fn_274F1, 0x274F1)
FID_FAR_STUB(fn_27879, 0x27879)
FID_FAR_STUB(fn_26398, 0x26398)
FID_FAR_STUB(fn_26544, 0x26544)
FID_FAR_STUB(fn_26E05, 0x26E05)
FID_FAR_STUB(fn_271F1, 0x271F1)
FID_NEAR_STUB(fn_20ADE, 0x20ADE)
FID_NEAR_STUB(fn_21A8F, 0x21A8F)
FID_NEAR_STUB(fn_20E95, 0x20E95)
FID_NEAR_STUB(fn_2197A, 0x2197A)
FID_NEAR_STUB(fn_21CAC, 0x21CAC)
FID_FAR_STUB(fn_0B666, 0x0B666)
FID_NEAR_STUB(fn_228FB, 0x228FB)
FID_FAR_STUB(fn_04FB8, 0x04FB8)
FID_FAR_STUB(fn_24646, 0x24646)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_13336, 0x13336)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_2BAE7, 0x2BAE7)
FID_FAR_STUB(fn_05E79, 0x05E79)
FID_NEAR_STUB(fn_22A4B, 0x22A4B)
FID_FAR_STUB(fn_2E46F, 0x2E46F)
FID_FAR_STUB(fn_2E598, 0x2E598)
FID_NEAR_STUB(fn_21D62, 0x21D62)
FID_FAR_STUB(fn_01736, 0x01736)
FID_FAR_STUB(fn_0172F, 0x0172F)
FID_FAR_STUB(fn_0163F, 0x0163F)
FID_FAR_STUB(fn_1D0A0, 0x1D0A0)
FID_FAR_STUB(fn_071EF, 0x071EF)
FID_FAR_STUB(fn_0C2C3, 0x0C2C3)
FID_FAR_STUB(fn_0BB0B, 0x0BB0B)
FID_FAR_STUB(fn_0E7F5, 0x0E7F5)
FID_FAR_STUB(fn_0B099, 0x0B099)
FID_FAR_STUB(fn_0FB30, 0x0FB30)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)
FID_FAR_STUB(fn_0C596, 0x0C596)
FID_FAR_STUB(fn_0B73A, 0x0B73A)
FID_FAR_STUB(fn_08F75, 0x08F75)
FID_FAR_STUB(fn_0C5AC, 0x0C5AC)

static void fn_22A6D_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_22A6D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x9E)); /* sub sp, 0x9E */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_22A6D_000014;   /* ja 0x0014 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_22A6D_000014:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x3); /* cmp word ss:[bp+0x8], 0x3 */
    if (cc_e(cpu)) goto L_fn_22A6D_00001D;   /* je 0x001D */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_00001D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_22A6D_000027;  /* jne 0x0027 */
    goto L_fn_22A6D_0002A7;                  /* jmp 0x02A7 */
L_fn_22A6D_000027:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x64); /* cmp word ss:[bp+0x6], 0x64 */
    if (cc_l(cpu)) goto L_fn_22A6D_00003F;   /* jl 0x003F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x69); /* cmp word ss:[bp+0x6], 0x69 */
    if (cc_g(cpu)) goto L_fn_22A6D_00003F;   /* jg 0x003F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9E)); /* add ax, 0xFF9E */
    mem_write16(cpu, cpu->ds, 0x6338, (uint16_t)(cpu->ax)); /* mov word ds:[0x6338], ax */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_00003F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x96); /* cmp word ss:[bp+0x6], 0x96 */
    if (cc_ge(cpu)) goto L_fn_22A6D_000049;  /* jge 0x0049 */
    goto L_fn_22A6D_0000C8;                  /* jmp 0x00C8 */
L_fn_22A6D_000049:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x9D); /* cmp word ss:[bp+0x6], 0x9D */
    if (cc_g(cpu)) goto L_fn_22A6D_0000C8;   /* jg 0x00C8 */
    mem_write16(cpu, cpu->ds, 0x6256, (uint16_t)(0x1)); /* mov word ds:[0x6256], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6254, (uint16_t)(0xFFFF)); /* mov word ds:[0x6254], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xB)); /* mov word ds:[0x3C5C], 0xB */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x96)); /* sub bx, 0x96 */
    flags_cmp16(cpu, cpu->bx, 0x7);          /* cmp bx, 0x7 */
    if (cc_be(cpu)) goto L_fn_22A6D_000071;  /* jbe 0x0071 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000071:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_202C, (uint16_t)(cpu->bx + 0x30A3)); /* jmp word cs:[bx+0x30A3] */
      switch (_t) {
        case 0x2825: goto L_fn_22A6D_000078;
        case 0x282D: goto L_fn_22A6D_000080;
        case 0x2835: goto L_fn_22A6D_000088;
        case 0x283D: goto L_fn_22A6D_000090;
        case 0x2845: goto L_fn_22A6D_000098;
        case 0x284D: goto L_fn_22A6D_0000A0;
        case 0x2855: goto L_fn_22A6D_0000A8;
        case 0x2863: goto L_fn_22A6D_0000B6;
        default: recomp_dispatch(cpu, SEG_202C, _t); return;
      } }
L_fn_22A6D_000078:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_27A52(cpu);                           /* call 2742:0632 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000080:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_27764(cpu);                           /* call 2742:0344 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000088:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_274F1(cpu);                           /* call 2742:00D1 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000090:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_27879(cpu);                           /* call 2742:0459 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000098:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_26398(cpu);                           /* call 2619:0208 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0000A0:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_26544(cpu);                           /* call 2619:03B4 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0000A8:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xC)); /* mov word ds:[0x3C5C], 0xC */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_26E05(cpu);                           /* call 2619:0C75 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0000B6:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_271F1(cpu);                           /* call 2619:1061 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0000C8:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0xFB); /* cmp word ss:[bp+0x6], 0xFB */
    if (cc_l(cpu)) goto L_fn_22A6D_000142;   /* jl 0x0142 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x100); /* cmp word ss:[bp+0x6], 0x100 */
    if (cc_g(cpu)) goto L_fn_22A6D_000142;   /* jg 0x0142 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6254), 0x3); /* cmp word ds:[0x6254], 0x3 */
    if (cc_ne(cpu)) goto L_fn_22A6D_000102;  /* jne 0x0102 */
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cl, byte ss:[bp+0x6] */
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, 0x5)); /* add cl, 0x5 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6254)); /* mov bx, word ds:[0x6254] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4514)) ^ cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4514), (uint16_t)(_r)); } /* xor word ds:[bx+-0x4514], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF05)); /* add ax, 0xFF05 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20ADE(cpu);                           /* call 0xE071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_22A6D_000134;                  /* jmp 0x0134 */
L_fn_22A6D_000102:;
    cpu->cl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cl, byte ss:[bp+0x6] */
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, 0x5)); /* add cl, 0x5 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6254)); /* mov bx, word ds:[0x6254] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4514), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x4514], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_22A6D_000124;                  /* jmp 0x0124 */
L_fn_22A6D_00011B:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20ADE(cpu);                           /* call 0xE071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_000124:;
    flags_cmp16(cpu, cpu->si, 0x5);          /* cmp si, 0x5 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_22A6D_00011B;   /* jl 0x011B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6254), 0x7); /* cmp word ds:[0x6254], 0x7 */
    if (cc_ge(cpu)) goto L_fn_22A6D_000134;  /* jge 0x0134 */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21A8F(cpu);                           /* call 0xF022 */
L_fn_22A6D_000134:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6254)); /* push word ds:[0x6254] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_20E95(cpu);                           /* call 0xE428 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000142:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x145); /* cmp word ss:[bp+0x6], 0x145 */
    if (cc_l(cpu)) goto L_fn_22A6D_000188;   /* jl 0x0188 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x148); /* cmp word ss:[bp+0x6], 0x148 */
    if (cc_g(cpu)) goto L_fn_22A6D_000188;   /* jg 0x0188 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4547)), 0x0); /* cmp word ds:[bx+-0x4547], 0x0 */
    if (cc_ae(cpu)) goto L_fn_22A6D_000161;  /* jae 0x0161 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000161:;
    if (cc_a(cpu)) goto L_fn_22A6D_00016D;   /* ja 0x016D */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4549)), 0x32); /* cmp word ds:[bx+-0x4549], 0x32 */
    if (cc_a(cpu)) goto L_fn_22A6D_00016D;   /* ja 0x016D */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_00016D:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4549), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4549)), 0x32))); /* sub word ds:[bx+-0x4549], 0x32 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4547), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4547)), 0x0, 16))); /* sbb word ds:[bx+-0x4547], 0x0 */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2197A(cpu);                           /* call 0xEF0D */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000188:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x149); /* cmp word ss:[bp+0x6], 0x149 */
    if (cc_l(cpu)) goto L_fn_22A6D_0001CF;   /* jl 0x01CF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x14C); /* cmp word ss:[bp+0x6], 0x14C */
    if (cc_g(cpu)) goto L_fn_22A6D_0001CF;   /* jg 0x01CF */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4557)), 0x0); /* cmp word ds:[bx+-0x4557], 0x0 */
    if (cc_be(cpu)) goto L_fn_22A6D_0001A7;  /* jbe 0x01A7 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0001A7:;
    if (cc_b(cpu)) goto L_fn_22A6D_0001B4;   /* jb 0x01B4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4559)), 0x3B6); /* cmp word ds:[bx+-0x4559], 0x3B6 */
    if (cc_b(cpu)) goto L_fn_22A6D_0001B4;   /* jb 0x01B4 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0001B4:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4559), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4559)), 0x32))); /* add word ds:[bx+-0x4559], 0x32 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4557), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4557)), 0x0, 16))); /* adc word ds:[bx+-0x4557], 0x0 */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2197A(cpu);                           /* call 0xEF0D */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0001CF:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x12C); /* cmp word ss:[bp+0x6], 0x12C */
    if (cc_ge(cpu)) goto L_fn_22A6D_0001D9;  /* jge 0x01D9 */
    goto L_fn_22A6D_000269;                  /* jmp 0x0269 */
L_fn_22A6D_0001D9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x135); /* cmp word ss:[bp+0x6], 0x135 */
    if (cc_le(cpu)) goto L_fn_22A6D_0001E3;  /* jle 0x01E3 */
    goto L_fn_22A6D_000269;                  /* jmp 0x0269 */
L_fn_22A6D_0001E3:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFED4)); /* add ax, 0xFED4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _r = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D2)) ^ 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D2), (uint16_t)(_r)); } /* xor word ds:[bx+-0x46D2], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(0xA1AC);            /* mov dx, 0xA1AC */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xE)); /* add dx, 0xE */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->bx)); /* mov ax, word ds:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_22A6D_000252;                  /* jmp 0x0252 */
L_fn_22A6D_000213:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp si, word ss:[bp+-0x6] */
    if (cc_e(cpu)) goto L_fn_22A6D_000251;   /* je 0x0251 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D6))); /* mov ax, word ds:[bx+-0x46D6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp ax, word ss:[bp+-0x4] */
    if (cc_ne(cpu)) goto L_fn_22A6D_000251;  /* jne 0x0251 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D2)), 0x0); /* cmp word ds:[bx+-0x46D2], 0x0 */
    if (cc_e(cpu)) goto L_fn_22A6D_000251;   /* je 0x0251 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D2), (uint16_t)(0x0)); /* mov word ds:[bx+-0x46D2], 0x0 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21CAC(cpu);                           /* call 0xF23F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_22A6D_000251:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_000252:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_22A6D_000213;   /* jl 0x0213 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFED4)); /* add ax, 0xFED4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21CAC(cpu);                           /* call 0xF23F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000269:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_22A6D_000279;   /* je 0x0279 */
    flags_cmp16(cpu, cpu->ax, 0x101);        /* cmp ax, 0x101 */
    if (cc_e(cpu)) goto L_fn_22A6D_000293;   /* je 0x0293 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000279:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(0x6)); /* mov word ds:[0x3C5A], 0x6 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B666(cpu);                           /* call 0B29:03D6 */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_228FB(cpu);                           /* call 0xFE8E */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000293:;
    { uint16_t _r = mem_read16(cpu, cpu->ds, 0x633A) ^ 0x1; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ds, 0x633A, (uint16_t)(_r)); } /* xor word ds:[0x633A], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x633A)); /* mov ax, word ds:[0x633A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x7)); /* add ax, 0x7 */
    mem_write16(cpu, cpu->ds, 0x6338, (uint16_t)(cpu->ax)); /* mov word ds:[0x6338], ax */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0002A7:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x68);         /* cmp bx, 0x68 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0002B2;  /* jne 0x02B2 */
    goto L_fn_22A6D_0005BD;                  /* jmp 0x05BD */
L_fn_22A6D_0002B2:;
    if (cc_g(cpu)) goto L_fn_22A6D_0002EB;   /* jg 0x02EB */
    flags_cmp16(cpu, cpu->bx, 0x64);         /* cmp bx, 0x64 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0002BC;  /* jne 0x02BC */
    goto L_fn_22A6D_000343;                  /* jmp 0x0343 */
L_fn_22A6D_0002BC:;
    if (cc_g(cpu)) goto L_fn_22A6D_0002D0;   /* jg 0x02D0 */
    flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
    if (cc_e(cpu)) goto L_fn_22A6D_00031C;   /* je 0x031C */
    flags_cmp16(cpu, cpu->bx, 0x2);          /* cmp bx, 0x2 */
    if (cc_e(cpu)) goto L_fn_22A6D_0002FD;   /* je 0x02FD */
    flags_cmp16(cpu, cpu->bx, 0xA);          /* cmp bx, 0xA */
    if (cc_e(cpu)) goto L_fn_22A6D_000325;   /* je 0x0325 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0002D0:;
    flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0002D8;  /* jne 0x02D8 */
    goto L_fn_22A6D_000561;                  /* jmp 0x0561 */
L_fn_22A6D_0002D8:;
    flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0002E0;  /* jne 0x02E0 */
    goto L_fn_22A6D_0003C7;                  /* jmp 0x03C7 */
L_fn_22A6D_0002E0:;
    flags_cmp16(cpu, cpu->bx, 0x67);         /* cmp bx, 0x67 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0002E8;  /* jne 0x02E8 */
    goto L_fn_22A6D_000790;                  /* jmp 0x0790 */
L_fn_22A6D_0002E8:;
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0002EB:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x69)); /* sub bx, 0x69 */
    flags_cmp16(cpu, cpu->bx, 0x5);          /* cmp bx, 0x5 */
    if (cc_be(cpu)) goto L_fn_22A6D_0002F6;  /* jbe 0x02F6 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0002F6:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_202C, (uint16_t)(cpu->bx + 0x3097)); /* jmp word cs:[bx+0x3097] */
      switch (_t) {
        case 0x2E24: goto L_fn_22A6D_000677;
        case 0x3074: goto L_fn_22A6D_0008C7;
        case 0x307C: goto L_fn_22A6D_0008CF;
        case 0x2C1F: goto L_fn_22A6D_000472;
        case 0x2CD2: goto L_fn_22A6D_000525;
        case 0x2CDB: goto L_fn_22A6D_00052E;
        default: recomp_dispatch(cpu, SEG_202C, _t); return;
      } }
L_fn_22A6D_0002FD:;
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x1)); /* mov word ds:[0x3C5C], 0x1 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_00031C:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x5)); /* mov word ds:[0x3C5C], 0x5 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000325:;
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_24646(cpu);                           /* call 234B:1196 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0x6254, (uint16_t)(0xFFFF)); /* mov word ds:[0x6254], 0xFFFF */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000343:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
    if (cc_ne(cpu)) goto L_fn_22A6D_00036C;  /* jne 0x036C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x4B);              /* mov ax, 0x4B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_00036C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), 0x0); /* cmp word ds:[0xBFE1], 0x0 */
    if (cc_ne(cpu)) goto L_fn_22A6D_00037A;  /* jne 0x037A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), 0x1); /* cmp word ds:[0xBFDF], 0x1 */
    if (cc_e(cpu)) goto L_fn_22A6D_000381;   /* je 0x0381 */
L_fn_22A6D_00037A:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x65B0);            /* mov ax, 0x65B0 */
    goto L_fn_22A6D_000386;                  /* jmp 0x0386 */
L_fn_22A6D_000381:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x65B7);            /* mov ax, 0x65B7 */
L_fn_22A6D_000386:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1)); /* push word ds:[0xBFE1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF)); /* push word ds:[0xBFDF] */
    cpu->ax = (uint16_t)(0x4C);              /* mov ax, 0x4C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0003C7:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2BAE7(cpu);                           /* call 28FF:2AF7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0003F9;  /* jne 0x03F9 */
    cpu->ax = (uint16_t)(0x4D);              /* mov ax, 0x4D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_22A6D_00045A;                  /* jmp 0x045A */
L_fn_22A6D_0003F9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x0); /* cmp word ds:[0x6FA6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_22A6D_00041E;  /* jne 0x041E */
    cpu->ax = (uint16_t)(0x4E);              /* mov ax, 0x4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_22A6D_00045A;                  /* jmp 0x045A */
L_fn_22A6D_00041E:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6)); /* push word ds:[0x6FA6] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_22A4B(cpu);                           /* call 0xFFDE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6)); /* push word ds:[0x6FA6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_22A4B(cpu);                           /* call 0xFFDE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x4F);              /* mov ax, 0x4F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
L_fn_22A6D_00045A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000472:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2BAE7(cpu);                           /* call 28FF:2AF7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x0); /* cmp word ss:[bp+-0x4], 0x0 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0004A7;  /* jne 0x04A7 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x50);              /* mov ax, 0x50 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0004A7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA), 0x0); /* cmp word ds:[0x6FAA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_22A6D_0004CE;  /* jne 0x04CE */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x51);              /* mov ax, 0x51 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0004CE:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA)); /* push word ds:[0x6FAA] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_22A4B(cpu);                           /* call 0xFFDE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA)); /* push word ds:[0x6FAA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_22A4B(cpu);                           /* call 0xFFDE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x52);              /* mov ax, 0x52 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000525:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_00052E:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x65BE);            /* mov ax, 0x65BE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x2); /* cmp word ss:[bp+-0x4], 0x2 */
    if (cc_e(cpu)) goto L_fn_22A6D_000551;   /* je 0x0551 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000551:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2E46F(cpu);                           /* call 28FF:547F */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2E598(cpu);                           /* call 28FF:55A8 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000561:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_22A6D_000580;                  /* jmp 0x0580 */
L_fn_22A6D_00056C:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)))); /* add di, word ds:[bx+0x6F94] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A))); /* mov ax, word ds:[bx+0x6F9A] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax))); /* add word ss:[bp+-0x2], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_000580:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_22A6D_00056C;   /* jl 0x056C */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(0x53);              /* mov ax, 0x53 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0005BD:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FBE), 0x0); /* cmp word ds:[0x6FBE], 0x0 */
    if (cc_l(cpu)) goto L_fn_22A6D_0005FC;   /* jl 0x05FC */
    if (cc_g(cpu)) goto L_fn_22A6D_0005CD;   /* jg 0x05CD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FBC), 0x0); /* cmp word ds:[0x6FBC], 0x0 */
    if (cc_be(cpu)) goto L_fn_22A6D_0005FC;  /* jbe 0x05FC */
L_fn_22A6D_0005CD:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FBE)); /* push word ds:[0x6FBE] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FBC)); /* push word ds:[0x6FBC] */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21D62(cpu);                           /* call 0xF2F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x54);              /* mov ax, 0x54 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_22A6D_00065F;                  /* jmp 0x065F */
L_fn_22A6D_0005FC:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FBE), 0x0); /* cmp word ds:[0x6FBE], 0x0 */
    if (cc_g(cpu)) goto L_fn_22A6D_000643;   /* jg 0x0643 */
    if (cc_l(cpu)) goto L_fn_22A6D_00060C;   /* jl 0x060C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FBC), 0x0); /* cmp word ds:[0x6FBC], 0x0 */
    if (cc_ae(cpu)) goto L_fn_22A6D_000643;  /* jae 0x0643 */
L_fn_22A6D_00060C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FBE)); /* mov ax, word ds:[0x6FBE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FBC)); /* mov dx, word ds:[0x6FBC] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->dx = (uint16_t)(flags_sub16(cpu, 0, cpu->dx)); /* neg dx */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, 0x0, 16)); /* sbb ax, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_202C);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_21D62(cpu);                           /* call 0xF2F5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x55);              /* mov ax, 0x55 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_22A6D_00065F;                  /* jmp 0x065F */
L_fn_22A6D_000643:;
    cpu->ax = (uint16_t)(0x56);              /* mov ax, 0x56 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_22A6D_00065F:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000677:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_22A6D_0006B5;                  /* jmp 0x06B5 */
L_fn_22A6D_000682:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_22A6D_0006A1;   /* je 0x06A1 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394)))); /* add di, word ds:[bx+0x4394] */
    goto L_fn_22A6D_0006B4;                  /* jmp 0x06B4 */
L_fn_22A6D_0006A1:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
    if (cc_le(cpu)) goto L_fn_22A6D_0006B4;  /* jle 0x06B4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
L_fn_22A6D_0006B4:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_0006B5:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_22A6D_000682;   /* jl 0x0682 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(0x57);              /* mov ax, 0x57 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FC0)); /* mov ax, word ds:[0x6FC0] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x6FC2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x6FC2] */
    if (cc_ne(cpu)) goto L_fn_22A6D_0006FB;  /* jne 0x06FB */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0006FB:;
    flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
    if (cc_le(cpu)) goto L_fn_22A6D_000707;  /* jle 0x0707 */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x65F1);            /* mov ax, 0x65F1 */
    goto L_fn_22A6D_00070C;                  /* jmp 0x070C */
L_fn_22A6D_000707:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x65F8);            /* mov ax, 0x65F8 */
L_fn_22A6D_00070C:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
    if (cc_le(cpu)) goto L_fn_22A6D_00071A;  /* jle 0x071A */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x65E7);            /* mov ax, 0x65E7 */
    goto L_fn_22A6D_00071F;                  /* jmp 0x071F */
L_fn_22A6D_00071A:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x65EC);            /* mov ax, 0x65EC */
L_fn_22A6D_00071F:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2)); /* push word ds:[0x6FC2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0)); /* push word ds:[0x6FC0] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_b(cpu)) goto L_fn_22A6D_000745;   /* jb 0x0745 */
    if (cc_a(cpu)) goto L_fn_22A6D_000740;   /* ja 0x0740 */
    flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
    if (cc_be(cpu)) goto L_fn_22A6D_000745;  /* jbe 0x0745 */
L_fn_22A6D_000740:;
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    goto L_fn_22A6D_000759;                  /* jmp 0x0759 */
L_fn_22A6D_000745:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2)); /* push word ds:[0x6FC2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0)); /* push word ds:[0x6FC0] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
L_fn_22A6D_000759:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x6F)); /* add ax, 0x6F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9E)); /* lea ax, word ss:[bp+-0x9E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_000790:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xFFFF)); /* mov word ss:[bp+-0x4], 0xFFFF */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_22A6D_0007D8;                  /* jmp 0x07D8 */
L_fn_22A6D_0007A3:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFF); /* cmp word ds:[bx+0x438E], 0xFFFF */
    if (cc_le(cpu)) goto L_fn_22A6D_0007B4;  /* jle 0x07B4 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_22A6D_0007B4:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_22A6D_0007D7;   /* je 0x07D7 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax))); /* add word ss:[bp+-0x2], ax */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
L_fn_22A6D_0007D7:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_0007D8:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_22A6D_0007A3;   /* jl 0x07A3 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x13A))); /* push word es:[bx+0x13A] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x138))); /* push word es:[bx+0x138] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F88)); /* mov ax, word ds:[0x6F88] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    flags_cmp16(cpu, cpu->bx, cpu->dx);      /* cmp bx, dx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    if (cc_l(cpu)) goto L_fn_22A6D_00080F;   /* jl 0x080F */
    if (cc_g(cpu)) goto L_fn_22A6D_000809;   /* jg 0x0809 */
    flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
    if (cc_be(cpu)) goto L_fn_22A6D_00080F;  /* jbe 0x080F */
L_fn_22A6D_000809:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x58)); /* mov word ss:[bp+-0x4], 0x58 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_00080F:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA2))); /* push word es:[bx+0xA2] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA0))); /* push word es:[bx+0xA0] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8A)); /* mov ax, word ds:[0x6F8A] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    flags_cmp16(cpu, cpu->bx, cpu->dx);      /* cmp bx, dx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    if (cc_l(cpu)) goto L_fn_22A6D_000840;   /* jl 0x0840 */
    if (cc_g(cpu)) goto L_fn_22A6D_00083A;   /* jg 0x083A */
    flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
    if (cc_be(cpu)) goto L_fn_22A6D_000840;  /* jbe 0x0840 */
L_fn_22A6D_00083A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x59)); /* mov word ss:[bp+-0x4], 0x59 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_000840:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8E), 0x0); /* cmp word ds:[0x6F8E], 0x0 */
    if (cc_e(cpu)) goto L_fn_22A6D_00084F;   /* je 0x084F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8E)); /* mov ax, word ds:[0x6F8E] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp ax, word ss:[bp+-0x8] */
    if (cc_ge(cpu)) goto L_fn_22A6D_000855;  /* jge 0x0855 */
L_fn_22A6D_00084F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x5A)); /* mov word ss:[bp+-0x4], 0x5A */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_000855:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F8C)); /* mov ax, word ds:[0x6F8C] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9E))); /* mov dx, word es:[bx+0x9E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9C))); /* mov ax, word es:[bx+0x9C] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFE1)); /* cmp dx, word ds:[0xBFE1] */
    if (cc_a(cpu)) goto L_fn_22A6D_000884;   /* ja 0x0884 */
    if (cc_b(cpu)) goto L_fn_22A6D_00087E;   /* jb 0x087E */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFDF)); /* cmp ax, word ds:[0xBFDF] */
    if (cc_ae(cpu)) goto L_fn_22A6D_000884;  /* jae 0x0884 */
L_fn_22A6D_00087E:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x5C)); /* mov word ss:[bp+-0x4], 0x5C */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_000884:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_22A6D_0008A7;  /* jne 0x08A7 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x5D);              /* mov ax, 0x5D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0008A7:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0008C7:;
    mem_write16(cpu, cpu->ds, 0x6338, (uint16_t)(0x1)); /* mov word ds:[0x6338], 0x1 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0008CF:;
    mem_write16(cpu, cpu->ds, 0x6338, (uint16_t)(0x9)); /* mov word ds:[0x6338], 0x9 */
    mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(0xB)); /* mov word ds:[0x3C5A], 0xB */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B666(cpu);                           /* call 0B29:03D6 */
    goto L_fn_22A6D_0008E2;                  /* jmp 0x08E2 */
L_fn_22A6D_0008E2:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    { uint8_t _r = cpu->al & 0x2E; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x2E */
    if (cc_e(cpu)) { recomp_dispatch(cpu, 0x2338, 0xB); return; } /* tail-jcc 0x02338B */ /* je 0x091E */
    if (cc_l(cpu)) { recomp_dispatch(cpu, 0x2338, 0xD); return; } /* tail-jcc 0x02338D */ /* jl 0x0920 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0xD2)); /* sub al, 0xD2 */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0xDB)); /* sub al, 0xDB */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x25)); /* sub al, 0x25 */
    mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, cpu->di), cpu->ch))); /* sub byte ds:[di], ch */
    mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, cpu->di), cpu->dh))); /* sub byte ds:[di], dh */
    mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, cpu->di), cpu->bh))); /* sub byte ds:[di], bh */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x28), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x28)), cpu->al))); /* sub byte ds:[di+0x28], al */
    { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x28), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di + 0x28)), cpu->dl))); /* sub byte ds:[di+0x28], dl */
    /* data byte: 0x63 */                    /* db 0x63 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x39), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x39)), cpu->dl))); /* sub byte ss:[bp+0x39], dl */
    cpu->al = (uint8_t)(port_in8(cpu, 0x3D)); /* in al, 0x3D */
    if (cc_a(cpu)) goto L_fn_22A6D_000912;   /* ja 0x0912 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_22A6D_000912:;
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D0A0(cpu);                           /* call 1D0A:0000 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_071EF(cpu);                           /* call 0693:08BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2C3(cpu);                           /* call 0B29:1033 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x202C)); /* mov word ds:[0x97E5], 0x202C */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2728)); /* mov word ds:[0x97E3], 0x2728 */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x202C)); /* mov word ds:[0x97ED], 0x202C */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x27AD)); /* mov word ds:[0x97EB], 0x27AD */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x202C)); /* mov word ds:[0x97F1], 0x202C */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x263B)); /* mov word ds:[0x97EF], 0x263B */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x202C)); /* mov word ds:[0x97F5], 0x202C */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x26A4)); /* mov word ds:[0x97F3], 0x26A4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6561);            /* mov ax, 0x6561 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0E7F5(cpu);                           /* call 0D88:0F75 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(SCREEN_H);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(PIC_W);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA242)); /* push word ds:[0xA242] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA240)); /* push word ds:[0xA240] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FB30(cpu);                           /* call 0F0B:0A80 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    mem_write16(cpu, cpu->ds, 0x633A, (uint16_t)(0x0)); /* mov word ds:[0x633A], 0x0 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_22A6D_000A24;                  /* jmp 0x0A24 */
L_fn_22A6D_000A0D:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0xBFBA), 0x0); /* cmp byte ds:[0xBFBA], 0x0 */
    if (cc_e(cpu)) goto L_fn_22A6D_000A19;   /* je 0x0A19 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_22A6D_000A1B;                  /* jmp 0x0A1B */
L_fn_22A6D_000A19:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_22A6D_000A1B:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x450E), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x450E], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_22A6D_000A24:;
    flags_cmp16(cpu, cpu->si, 0x8);          /* cmp si, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_22A6D_000A0D;   /* jl 0x0A0D */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B73A(cpu);                           /* call 0B29:04AA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08F75(cpu);                           /* call 0862:0955 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5AC(cpu);                           /* call 0B29:131C */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t table_a[8] = { 0x2825, 0x282D, 0x2835, 0x283D, 0x2845, 0x284D, 0x2855, 0x2863 };
    static const uint16_t table_b[6] = { 0x2E24, 0x3074, 0x307C, 0x2C1F, 0x2CD2, 0x2CDB };
    static const uint16_t controls[] = { 1, 2, 0xA, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C,
        0x6D, 0x6E, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF, 0x100,
        0x101, 0x12C, 0x130, 0x135, 0x145, 0x146, 0x147, 0x148, 0x149, 0x14A, 0x14B, 0x14C };
    fid_init(0x22A6D0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        for (int k = 0; k < 8; k++) fid_poke16(0x202C, (uint16_t)(0x30A3 + 2 * k), table_a[k]);
        for (int k = 0; k < 6; k++) fid_poke16(0x202C, (uint16_t)(0x3097 + 2 * k), table_b[k]);
        uint16_t event = (i % 4 == 3) ? (uint16_t)(fid_input() & 0xFFFF) : (uint16_t)(i % 4 == 2 ? 2 : 3);
        uint16_t control;
        if (i % 7 == 6) control = (uint16_t)(fid_input() & 0xFFFF);
        else control = controls[(i / 2) % (int)(sizeof controls / sizeof controls[0])];
        fid_poke16(c.ds, 0x3DEE, (i % 3 == 0) ? 0x0000 : 0x0140);
        if (i % 6 != 5) {
            fid_poke16(c.ds, 0x6254, (uint16_t)((i / 3) % 9));
            fid_poke16(c.ds, 0x444C, (uint16_t)(i % 11));
            fid_poke16(c.ds, 0xBFDF, (i % 5 == 0) ? 0 : (i % 5 == 1) ? 1 : (uint16_t)(i * 3));
            fid_poke16(c.ds, 0xBFE1, (i % 5 <= 1) ? 0 : (uint16_t)(i % 2));
            fid_poke16(c.ds, 0x6FA6, (uint16_t)(i % 3));
            fid_poke16(c.ds, 0x6FAA, (uint16_t)((i / 3) % 3));
            fid_poke16(c.ds, 0x6FBE, (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : 1);
            fid_poke16(c.ds, 0x6FBC, (i % 2) ? 0 : (uint16_t)(0xFFFF - i));
            fid_poke16(c.ds, 0x6FC0, (i % 4 == 0) ? 0 : (uint16_t)(i * 7));
            fid_poke16(c.ds, 0x6FC2, (i % 4 == 0) ? 0 : (uint16_t)(i % 3));
            fid_poke16(c.ds, 0x6F8E, (uint16_t)(i % 3));
            fid_poke16(c.ds, 0xBFC7, 0xD000);
            fid_poke16(0xD000, 0x9C, (uint16_t)(i * 5));
            fid_poke16(0xD000, 0x9E, 0);
            fid_poke16(0xD000, 0xA0, (uint16_t)(i % 7));
            fid_poke16(0xD000, 0xA2, 0);
            fid_poke16(0xD000, 0x138, (uint16_t)(i % 5));
            fid_poke16(0xD000, 0x13A, 0);
            for (int p = 0; p < 10; p++) {
                uint16_t b = (uint16_t)(0x4384 + 0x14 * p);
                fid_poke16(c.ds, (uint16_t)(b + 0x0A), (uint16_t)(0xFFFD + (i + p) % 4));
                fid_poke16(c.ds, (uint16_t)(b + 0x0E), ((i + p) % 3 == 0) ? 0xFFFF : (uint16_t)((i + p) % 4));
                fid_poke16(c.ds, (uint16_t)(b + 0x10), (uint16_t)((i + p) % 5));
            }
            for (int k = 0; k < 4; k++) {
                uint16_t idx = (uint16_t)(0x145 + k);
                fid_poke16(c.ds, (uint16_t)(idx * 4 - 0x4549), (i % 3 == 0) ? 0x0032 : (i % 3 == 1) ? 0x0033 : 0x0100);
                fid_poke16(c.ds, (uint16_t)(idx * 4 - 0x4547), (i % 4 == 0) ? 1 : 0);
                idx = (uint16_t)(0x149 + k);
                fid_poke16(c.ds, (uint16_t)(idx * 4 - 0x4559), (i % 3 == 0) ? 0x03B5 : (i % 3 == 1) ? 0x03B6 : 0x0010);
                fid_poke16(c.ds, (uint16_t)(idx * 4 - 0x4557), (i % 4 == 0) ? 1 : 0);
            }
        }
        uint16_t args[2] = { control, event };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x202C, ret_ip);
        fid_run(fn_22A6D_lifted, office_report_handler, &c);
    }
    fid_done("fn_22A6D");
    return 0;
}

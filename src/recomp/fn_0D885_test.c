/*
 * Fidelity test for load_view_level (fn_0D885).
 * Far routine, argument far pointer to a name ss:[bp+6]:[bp+8]. All
 * callees are recording stubs (far, or near with CS pushed). Stub quirk:
 * the read_file stub (fn_19767) returns the requested byte count (stack
 * word at SP+8) on most calls and a short count sometimes, using the
 * scripted input stream (fid_input) so both runs see the same values; the
 * open_file stub returns NULL:NULL sometimes; the tag compare stubs
 * (fn_05E49, fn_05F65) return 0 half the time. The fatal_exit stub
 * returns so the test continues. Level count ds:[0x3F60] is 0..0xE or
 * random small; the object range words ds:0xA1AA[count] and
 * ds:0xA18C[count] span at most 12 records so the reset loop is bounded.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * the stack at 8000:F000. Full CPU (including flags), full memory image
 * and event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

static void fid_read_stub(CPU *cpu)
{
    uint16_t count = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    uint16_t size = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint32_t r;
    fid_stub(cpu, 0x19767, 1);
    r = fid_input() % 5;
    if (r != 0)
        cpu->ax = (uint16_t)(count * size);
    else
        cpu->ax = (uint16_t)(count * size - 1);
}

static void fid_open_stub(CPU *cpu)
{
    uint32_t r;
    fid_stub(cpu, 0x196CF, 1);
    r = fid_input() % 6;
    if (r == 0) {
        cpu->ax = 0;
        cpu->dx = 0;
    } else if (cpu->ax == 0 && cpu->dx == 0) {
        cpu->ax = 0x20;
    }
}

static void fid_cmp_stub(CPU *cpu, uint32_t addr)
{
    uint32_t r;
    fid_stub(cpu, addr, 1);
    r = fid_input() % 2;
    cpu->ax = r ? 0 : (uint16_t)(1 + fid_input() % 5);
}

FID_FAR_STUB(fn_05BE8, 0x05BE8)
void fn_05E49(CPU *cpu) { fid_cmp_stub(cpu, 0x05E49); }
void fn_05F65(CPU *cpu) { fid_cmp_stub(cpu, 0x05F65); }
FID_FAR_STUB(fn_0C4EE, 0x0C4EE)
FID_FAR_STUB(fn_0F4FE, 0x0F4FE)
void fn_196CF(CPU *cpu) { fid_open_stub(cpu); }
FID_FAR_STUB(fn_1972E, 0x1972E)
void fn_19767(CPU *cpu) { fid_read_stub(cpu); }
FID_FAR_STUB(fn_19878, 0x19878)
FID_FAR_STUB(fn_2F0C3, 0x2F0C3)
FID_NEAR_STUB(fn_0DBF1, 0x0DBF1)
FID_NEAR_STUB(fn_0DD23, 0x0DD23)
FID_NEAR_STUB(fn_0E4CB, 0x0E4CB)
static void fn_0D885_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0D885");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x86)); /* sub sp, 0x86 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D885_000014;   /* ja 0x0014 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D885_000014:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 0xE); /* cmp word ds:[0x3F60], 0xE */
    if (cc_ne(cpu)) goto L_fn_0D885_000028;  /* jne 0x0028 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3FB0);            /* mov ax, 0x3FB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_000028:;
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F0C3(cpu);                           /* call 2EE1:02B3 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 0x0); /* cmp word ds:[0x3F60], 0x0 */
    if (cc_e(cpu)) goto L_fn_0D885_000040;   /* je 0x0040 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
    if (cc_e(cpu)) goto L_fn_0D885_000040;   /* je 0x0040 */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C4EE(cpu);                           /* call 0B29:125E */
L_fn_0D885_000040:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3FBD);            /* mov ax, 0x3FBD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_ne(cpu)) goto L_fn_0D885_000085;  /* jne 0x0085 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3FC0);            /* mov ax, 0x3FC0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_000085:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0x4);          /* cmp di, 0x4 */
    if (cc_ae(cpu)) goto L_fn_0D885_0000CE;  /* jae 0x00CE */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3FD5);            /* mov ax, 0x3FD5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_0000CE:;
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint8_t)(0x0)); /* mov byte ss:[bp+-0x6], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA222)); /* add ax, 0xA222 */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ae(cpu)) goto L_fn_0D885_000120;  /* jae 0x0120 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3FEF);            /* mov ax, 0x3FEF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_000120:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x400F);            /* mov ax, 0x400F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E49(cpu);                           /* call 0000:5E49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D885_00017F;  /* jne 0x017F */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0x4);          /* cmp di, 0x4 */
    if (cc_ae(cpu)) goto L_fn_0D885_00017F;  /* jae 0x017F */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4014);            /* mov ax, 0x4014 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_00017F:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA1E6)); /* add ax, 0xA1E6 */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ae(cpu)) goto L_fn_0D885_0001CD;  /* jae 0x01CD */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4033);            /* mov ax, 0x4033 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_0001CD:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA1C8)); /* add ax, 0xA1C8 */
    push16(cpu, cpu->ds);                    /* push ds */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
    if (cc_ae(cpu)) goto L_fn_0D885_00021B;  /* jae 0x021B */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4053);            /* mov ax, 0x4053 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_00021B:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov ax, word ds:[0xA16C] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x5DFC], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA0E2), 0xFFFF); /* cmp word ds:[0xA0E2], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_0D885_00023C;  /* jne 0x023C */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFC))); /* mov ax, word ds:[bx+-0x5DFC] */
    mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E2], ax */
L_fn_0D885_00023C:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E2)); /* mov ax, word ds:[0xA0E2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DDE)))); /* add ax, word ds:[bx+-0x5DDE] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xA0E0, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E0], ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA16C)); /* cmp ax, word ds:[0xA16C] */
    if (cc_ge(cpu)) goto L_fn_0D885_000259;  /* jge 0x0259 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov ax, word ds:[0xA16C] */
    goto L_fn_0D885_00025D;                  /* jmp 0x025D */
L_fn_0D885_000259:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0E0)); /* mov ax, word ds:[0xA0E0] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
L_fn_0D885_00025D:;
    mem_write16(cpu, cpu->ds, 0xA16C, (uint16_t)(cpu->ax)); /* mov word ds:[0xA16C], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92), (uint16_t)(0x0)); /* mov word ds:[bx+-0x5E92], 0x0 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4072);            /* mov ax, 0x4072 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E49(cpu);                           /* call 0000:5E49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D885_000299;  /* jne 0x0299 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0DD23(cpu);                           /* call 0x049E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_0D885_00031B;                  /* jmp 0x031B */
L_fn_0D885_000299:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4077);            /* mov ax, 0x4077 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E49(cpu);                           /* call 0000:5E49 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D885_0002C5;  /* jne 0x02C5 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0DD23(cpu);                           /* call 0x049E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_0D885_00031B;                  /* jmp 0x031B */
L_fn_0D885_0002C5:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x407C);            /* mov ax, 0x407C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05F65(cpu);                           /* call 0000:5F65 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D885_0002EF;  /* jne 0x02EF */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0E4CB(cpu);                           /* call 0x0C46 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_0D885_00031B;                  /* jmp 0x031B */
L_fn_0D885_0002EF:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA)); /* lea ax, word ss:[bp+-0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x4080);            /* mov ax, 0x4080 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x86)); /* lea ax, word ss:[bp+-0x86] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F4FE(cpu);                           /* call 0F0B:044E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_0D885_00031B:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov si, word ds:[bx+-0x5E56] */
    goto L_fn_0D885_00033F;                  /* jmp 0x033F */
L_fn_0D885_000335:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19878(cpu);                           /* call 1984:0038 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0D885_00033F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E74)), cpu->si); /* cmp word ds:[bx+-0x5E74], si */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_0D885_000335;  /* jge 0x0335 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F60, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3F60] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_0D88);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0DBF1(cpu);                           /* call 0x036C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(0xFFFF)); /* mov word ds:[0xA0E2], 0xFFFF */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void load_view_level(CPU *cpu);

int main(void)
{
    fid_init(0x0D8850001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t a[2] = { 0x0200, 0x2000 };
        uint16_t n = (i % 7) == 6 ? (uint16_t)(fid_rand() % 0x20) : (uint16_t)(fid_rand() % 0xF);
        uint16_t first = (uint16_t)(fid_rand() % 40);
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3F60, n);
        fid_poke16(c.ds, 0x3C5A, (i & 1) ? 0 : fid_rand16());
        fid_poke16(c.ds, 0xA0E2, (i % 3) == 0 ? 0xFFFF : (uint16_t)(fid_rand() % 100));
        fid_poke16(c.ds, 0xA16C, (uint16_t)(fid_rand() % 100));
        fid_poke16(c.ds, (uint16_t)(0xA1AA + 2 * n), first);
        fid_poke16(c.ds, (uint16_t)(0xA18C + 2 * n), (uint16_t)(first + (int)(fid_rand() % 14) - 2));
        fid_far_frame(&c, a, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0D885_lifted, load_view_level, &c);
    }
    fid_done("fn_0D885");
    return 0;
}

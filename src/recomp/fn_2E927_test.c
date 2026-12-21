/*
 * Fidelity test for write_network_use_stamp (fn_2E927).
 * Far function, no arguments. fn_01673 (get date), fn_01686 (get time),
 * fn_033BB, fn_050BF (open), fn_016D2 (read), fn_01BEC (write),
 * fn_034A5 (close) and fn_031FF are recording stubs. fn_01673 / fn_01686
 * write nothing, so the date and time fields are the random stack
 * contents. fn_033BB returns 0 on about half the scripted results and
 * fn_050BF's handle is negative on some, so every path occurs. The
 * stack is at 8000:F000. ds:[0x3DE4] is 0 on a quarter of the cases.
 * Full CPU (including flags), full memory image and event logs compared
 * against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_01673, 0x01673)
FID_FAR_STUB(fn_01686, 0x01686)
void fn_033BB(CPU *cpu) { fid_stub(cpu, 0x033BB, 1); cpu->ax = (uint16_t)(fid_input() % 2 ? 0 : cpu->ax); }
void fn_050BF(CPU *cpu) { fid_stub(cpu, 0x050BF, 1); if (fid_input() % 3 == 0) cpu->ax = (uint16_t)(0xFFFF - fid_input() % 4); else cpu->ax = (uint16_t)(fid_input() % 8); }
FID_FAR_STUB(fn_016D2, 0x016D2)
FID_FAR_STUB(fn_01BEC, 0x01BEC)
FID_FAR_STUB(fn_034A5, 0x034A5)

void write_network_use_stamp(CPU *cpu);
static void fn_2E927_lifted(CPU *cpu)
{
    cpu->cs = SEG_2E79;
    RECOMP_ENTER("fn_2E927");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2E927_000012;   /* ja 0x0012 */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2E927_000012:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01673(cpu);                           /* call 0000:1673 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01686(cpu);                           /* call 0000:1686 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_033BB(cpu);                           /* call 0000:33BB */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2E927_000044;   /* je 0x0044 */
    goto L_fn_2E927_0000D8;                  /* jmp 0x00D8 */
L_fn_2E927_000044:;
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCD10);            /* mov ax, 0xCD10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_050BF(cpu);                           /* call 0000:50BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_l(cpu)) goto L_fn_2E927_0000D8;   /* jl 0x00D8 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_016D2(cpu);                           /* call 0000:16D2 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax & 0x1F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1F */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) & 0xE0; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint8_t)(_r)); } /* and byte ss:[bp+-0xA], 0xE0 */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint8_t)(_r)); } /* or byte ss:[bp+-0xA], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) & 0xFE1F; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(_r)); } /* and word ss:[bp+-0xA], 0xFE1F */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(_r)); } /* or word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0x7BC)); /* sub ax, 0x7BC */
    { uint16_t _r = cpu->ax & 0x7F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x7F */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9)) & 0x1; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9), (uint8_t)(_r)); } /* and byte ss:[bp+-0x9], 0x1 */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9), (uint8_t)(_r)); } /* or byte ss:[bp+-0x9], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax & 0x3F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x3F */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)) & 0xF81F; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(_r)); } /* and word ss:[bp+-0xC], 0xF81F */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)) | cpu->ax; flags_logic16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(_r)); } /* or word ss:[bp+-0xC], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7))); /* mov al, byte ss:[bp+-0x7] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax & 0x1F; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x1F */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB)) & 0x7; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(_r)); } /* and byte ss:[bp+-0xB], 0x7 */
    cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
    { uint8_t _v = cpu->al; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, cl */
    { uint8_t _r = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB)) | cpu->al; flags_logic8(cpu, _r); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB), (uint8_t)(_r)); } /* or byte ss:[bp+-0xB], al */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01BEC(cpu);                           /* call 0000:1BEC */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_2E79); push16(cpu, 0xFFFF); /* far call return addr */
    fn_034A5(cpu);                           /* call 0000:34A5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_2E927_0000D8:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2E9270001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_2E927_lifted, write_network_use_stamp, &c);
    }
    fid_done("fn_2E927");
    return 0;
}

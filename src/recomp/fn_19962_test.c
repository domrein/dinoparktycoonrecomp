/*
 * Fidelity test for animate_level_actors (fn_19962).
 * Far routine, arguments page ss:[bp+6] and no-step byte ss:[bp+8] (0 on
 * most cases). All callees are recording far stubs; fn_05000 (fill the
 * list) is left as a stub, since the list count is rebuilt by the body.
 * Current level ds:[0x3F62] is 0..3; the level's first object
 * ds:0xA1AA[cur] is 0..4 and the extra count ds:0xA16E[cur] is 0..12, so
 * at most 12 objects of 0xEA bytes at ds:0xA8F8 are visited and the
 * 0x11-byte list cannot overflow. Each object's sprite far pointer at
 * +0 points into DS; objects are inactive (+0xE9) sometimes, priority
 * +0xCD is 0..17 or negative, +0xCF is 0 sometimes. Command byte +0xAB
 * cycles through 5, 6, 7, 0xF2..0xF6, 0 and random; frame +0xAC is small;
 * the frame table +0xAD gets a 0xFF terminator within 12 bytes so the
 * scans terminate. Next-frame times +0xA7/+0xA9 are near the BIOS timer
 * ds:[0x258]/[0x25A] to exercise the signed-high / unsigned-low compare.
 * Under DINO_DYNAMIC_VGA the test defines g_intro_card_wide (set per
 * case) and SCREEN_W is 320. ds:[0x3DE4] is 0 on a quarter of the cases
 * else 0xFFFF. DS is 0x2000, the stack at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against the verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
int g_intro_card_wide;
#endif
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0163F, 0x0163F)
FID_FAR_STUB(fn_0172F, 0x0172F)
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_05000, 0x05000)
FID_FAR_STUB(fn_06C43, 0x06C43)
FID_FAR_STUB(fn_0C392, 0x0C392)
static void fn_19962_lifted(CPU *cpu)
{
    cpu->cs = SEG_1984;
    RECOMP_ENTER("fn_19962");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x26)); /* sub sp, 0x26 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19962_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19962_000013:;
    cpu->ax = (uint16_t)(0x11);              /* mov ax, 0x11 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E92)))); /* add ax, word ds:[bx+-0x5E92] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    goto L_fn_19962_0000A0;                  /* jmp 0x00A0 */
L_fn_19962_00004B:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F62)); /* mov bx, word ds:[0x3F62] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5E56))); /* mov ax, word ds:[bx+-0x5E56] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    goto L_fn_19962_000095;                  /* jmp 0x0095 */
L_fn_19962_00005A:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x561F))); /* mov al, byte ds:[bx+-0x561F] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_19962_000092;  /* jne 0x0092 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x563B))); /* mov al, byte ds:[bx+-0x563B] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_ne(cpu)) goto L_fn_19962_000092;  /* jne 0x0092 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov bx, word ss:[bp+-0x10] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
    mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(cpu->al)); /* mov byte ss:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
L_fn_19962_000092:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
L_fn_19962_000095:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* cmp ax, word ss:[bp+-0x12] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_19962_00005A;   /* jl 0x005A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
L_fn_19962_0000A0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x10); /* cmp word ss:[bp+-0x6], 0x10 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_19962_00004B;   /* jl 0x004B */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
    goto L_fn_19962_0003BF;                  /* jmp 0x03BF */
L_fn_19962_0000AE:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA8F8)); /* add ax, 0xA8F8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCF))); /* mov al, byte es:[bx+0xCF] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_19962_0000D9;  /* jne 0x00D9 */
    goto L_fn_19962_0003BC;                  /* jmp 0x03BC */
L_fn_19962_0000D9:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE9)), 0x0); /* cmp byte es:[bx+0xE9], 0x0 */
    if (cc_e(cpu)) goto L_fn_19962_0000E4;   /* je 0x00E4 */
    goto L_fn_19962_0003BC;                  /* jmp 0x03BC */
L_fn_19962_0000E4:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, cpu->bx)); /* mov al, byte ss:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xEA);              /* mov dx, 0xEA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5708)); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)((uint16_t)(cpu->bx - 0x5708) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[bx+-0x5708] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x3); /* cmp byte es:[bx], 0x3 */
    if (cc_ne(cpu)) goto L_fn_19962_00011E;  /* jne 0x011E */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB), (uint8_t)(0x0)); /* mov byte es:[bx+0xAB], 0x0 */
L_fn_19962_00011E:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp byte ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_19962_000127;   /* je 0x0127 */
    goto L_fn_19962_000389;                  /* jmp 0x0389 */
L_fn_19962_000127:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9))); /* mov ax, word es:[bx+0xA9] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7))); /* mov dx, word es:[bx+0xA7] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp ax, word ds:[0x25A] */
    if (cc_le(cpu)) goto L_fn_19962_00013D;  /* jle 0x013D */
    goto L_fn_19962_000389;                  /* jmp 0x0389 */
L_fn_19962_00013D:;
    if (cc_ne(cpu)) goto L_fn_19962_000148;  /* jne 0x0148 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x258)); /* cmp dx, word ds:[0x258] */
    if (cc_be(cpu)) goto L_fn_19962_000148;  /* jbe 0x0148 */
    goto L_fn_19962_000389;                  /* jmp 0x0389 */
L_fn_19962_000148:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD1))); /* mov ax, word es:[bx+0xD1] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD3)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0xD3] */
    if (cc_e(cpu)) goto L_fn_19962_00015A;   /* je 0x015A */
    goto L_fn_19962_000389;                  /* jmp 0x0389 */
L_fn_19962_00015A:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB)), 0x0); /* cmp byte es:[bx+0xAB], 0x0 */
    if (cc_ne(cpu)) goto L_fn_19962_000165;  /* jne 0x0165 */
    goto L_fn_19962_000389;                  /* jmp 0x0389 */
L_fn_19962_000165:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAB))); /* mov al, byte es:[bx+0xAB] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, 0xF3);         /* cmp ax, 0xF3 */
    if (cc_ne(cpu)) goto L_fn_19962_000174;  /* jne 0x0174 */
    goto L_fn_19962_0002D3;                  /* jmp 0x02D3 */
L_fn_19962_000174:;
    if (cc_g(cpu)) goto L_fn_19962_000198;   /* jg 0x0198 */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_ne(cpu)) goto L_fn_19962_00017E;  /* jne 0x017E */
    goto L_fn_19962_00020A;                  /* jmp 0x020A */
L_fn_19962_00017E:;
    if (cc_g(cpu)) goto L_fn_19962_00018D;   /* jg 0x018D */
    flags_cmp16(cpu, cpu->ax, 0x5);          /* cmp ax, 0x5 */
    if (cc_e(cpu)) goto L_fn_19962_0001B3;   /* je 0x01B3 */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_19962_0001DF;   /* je 0x01DF */
    goto L_fn_19962_00033D;                  /* jmp 0x033D */
L_fn_19962_00018D:;
    flags_cmp16(cpu, cpu->ax, 0xF2);         /* cmp ax, 0xF2 */
    if (cc_ne(cpu)) goto L_fn_19962_000195;  /* jne 0x0195 */
    goto L_fn_19962_000235;                  /* jmp 0x0235 */
L_fn_19962_000195:;
    goto L_fn_19962_00033D;                  /* jmp 0x033D */
L_fn_19962_000198:;
    flags_cmp16(cpu, cpu->ax, 0xF4);         /* cmp ax, 0xF4 */
    if (cc_ne(cpu)) goto L_fn_19962_0001A0;  /* jne 0x01A0 */
    goto L_fn_19962_000260;                  /* jmp 0x0260 */
L_fn_19962_0001A0:;
    flags_cmp16(cpu, cpu->ax, 0xF5);         /* cmp ax, 0xF5 */
    if (cc_ne(cpu)) goto L_fn_19962_0001A8;  /* jne 0x01A8 */
    goto L_fn_19962_0002FF;                  /* jmp 0x02FF */
L_fn_19962_0001A8:;
    flags_cmp16(cpu, cpu->ax, 0xF6);         /* cmp ax, 0xF6 */
    if (cc_ne(cpu)) goto L_fn_19962_0001B0;  /* jne 0x01B0 */
    goto L_fn_19962_000293;                  /* jmp 0x0293 */
L_fn_19962_0001B0:;
    goto L_fn_19962_00033D;                  /* jmp 0x033D */
L_fn_19962_0001B3:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* cmp ax, word ss:[bp+-0xE] */
    if (cc_l(cpu)) goto L_fn_19962_0001D4;   /* jl 0x01D4 */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_0001D4:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_0001DF:;
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_l(cpu)) goto L_fn_19962_0001FA;   /* jl 0x01FA */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_0001FA:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x99))); /* mov al, byte es:[bx+0x99] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_00020A:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add bx, word ss:[bp+-0xE] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
    if (cc_e(cpu)) goto L_fn_19962_00022A;   /* je 0x022A */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_00022A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_000235:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add bx, word ss:[bp+-0xE] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
    if (cc_e(cpu)) goto L_fn_19962_000255;   /* je 0x0255 */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_000255:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_000260:;
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_l(cpu)) goto L_fn_19962_00027B;   /* jl 0x027B */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_00027B:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_19962_000283;                  /* jmp 0x0283 */
L_fn_19962_00027F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0xE], si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_19962_000283:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_19962_00027F;  /* jne 0x027F */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_000293:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x0)); /* mov word ss:[bp+-0xE], 0x0 */
    goto L_fn_19962_00029D;                  /* jmp 0x029D */
L_fn_19962_00029A:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xE] */
L_fn_19962_00029D:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)))); /* add bx, word ss:[bp+-0xE] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_19962_00029A;  /* jne 0x029A */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x8000);            /* mov dx, 0x8000 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0xE], di */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_0002D3:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAE)), 0xFF); /* cmp byte es:[bx+0xAE], 0xFF */
    if (cc_ne(cpu)) goto L_fn_19962_0002EB;  /* jne 0x02EB */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_19962_0002EE;                  /* jmp 0x02EE */
L_fn_19962_0002EB:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
L_fn_19962_0002EE:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_0002FF:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC)), 0x0); /* cmp byte es:[bx+0xAC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_19962_00030E;  /* jne 0x030E */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_19962_000311;                  /* jmp 0x0311 */
L_fn_19962_00030E:;
    cpu->di = (uint16_t)(0xFFFF);            /* mov di, 0xFFFF */
L_fn_19962_000311:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)), 0x0); /* cmp word ss:[bp+-0xE], 0x0 */
    if (cc_ge(cpu)) goto L_fn_19962_00034E;  /* jge 0x034E */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_19962_00032E;                  /* jmp 0x032E */
L_fn_19962_00032A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0xE], si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_19962_00032E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD)), 0xFF); /* cmp byte es:[bx+0xAD], 0xFF */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_19962_00032A;  /* jne 0x032A */
    goto L_fn_19962_00034E;                  /* jmp 0x034E */
L_fn_19962_00033D:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
L_fn_19962_00034E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA5))); /* mov ax, word es:[bx+0xA5] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x258))); /* add ax, word ds:[0x258] */
    cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x25A), 16)); /* adc dx, word ds:[0x25A] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA9), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xA9], dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA7), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA7], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov al, byte ss:[bp+-0xE] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC), (uint8_t)(cpu->al)); /* mov byte es:[bx+0xAC], al */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAC))); /* mov al, byte es:[bx+0xAC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xAD))); /* mov al, byte es:[bx+0xAD] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x9A], al */
L_fn_19962_000389:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9A))); /* mov al, byte es:[bx+0x9A] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x88))); /* mov dl, byte es:[bx+0x88] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA3))); /* push word es:[bx+0xA3] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
#ifdef DINO_DYNAMIC_VGA
    /* Widescreen Manley card: centre the ACT actors' 320-based x. */
    { extern int g_intro_card_wide;
      uint16_t _x = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA));
      if (g_intro_card_wide) _x = (uint16_t)(_x + (SCREEN_W - 320) / 2);
      push16(cpu, _x); }
#else
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
#endif
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* push word ss:[bp+-0x14] */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_1984); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06C43(cpu);                           /* call 0693:0313 */
L_fn_19962_0003BC:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
L_fn_19962_0003BF:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* cmp ax, word ss:[bp+-0x10] */
    if (cc_ge(cpu)) goto L_fn_19962_0003CA;  /* jge 0x03CA */
    RECOMP_TICK(cpu);
    goto L_fn_19962_0000AE;                  /* jmp 0x00AE */
L_fn_19962_0003CA:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void animate_level_actors(CPU *cpu);

int main(void)
{
    static const uint8_t cmds[] = { 5, 6, 7, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0, 1, 0xF7 };
    fid_init(0x199620001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t a[2];
        uint16_t cur = (uint16_t)(fid_rand() % 4);
        uint16_t first = (uint16_t)(fid_rand() % 5);
        uint16_t extra = (uint16_t)(fid_rand() % 13);
        uint16_t tlo = fid_rand16(), thi = fid_rand16();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
#ifdef DINO_DYNAMIC_VGA
        g_intro_card_wide = (i & 1);
#endif
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3F62, cur);
        fid_poke16(c.ds, (uint16_t)(0xA1AA + 2 * cur), first);
        fid_poke16(c.ds, (uint16_t)(0xA16E + 2 * cur), extra);
        fid_poke16(c.ds, 0x258, tlo);
        fid_poke16(c.ds, 0x25A, thi);
        for (uint16_t k = first; k < first + extra; k++) {
            uint16_t o = (uint16_t)(0xA8F8 + k * 0xEA);
            uint16_t sprite = (uint16_t)(0x1000 + k * 0x10);
            fid_poke16(c.ds, o, sprite);
            fid_poke16(c.ds, (uint16_t)(o + 2), c.ds);
            fid_poke8(c.ds, sprite, (fid_rand() % 4) == 0 ? 3 : (uint8_t)fid_rand());
            fid_poke8(c.ds, (uint16_t)(o + 0xE9), (fid_rand() % 4) == 0 ? (uint8_t)(1 + fid_rand() % 3) : 0);
            fid_poke8(c.ds, (uint16_t)(o + 0xCF), (fid_rand() % 4) == 0 ? 0 : (uint8_t)(1 + fid_rand() % 3));
            fid_poke8(c.ds, (uint16_t)(o + 0xCD), (fid_rand() % 8) == 0 ? (uint8_t)(0xF0 + fid_rand() % 16) : (uint8_t)(fid_rand() % 18));
            fid_poke8(c.ds, (uint16_t)(o + 0xAB), (fid_rand() % 6) == 0 ? (uint8_t)fid_rand() : cmds[(i + k) % 11]);
            fid_poke8(c.ds, (uint16_t)(o + 0xAC), (uint8_t)(fid_rand() % 6));
            fid_poke8(c.ds, (uint16_t)(o + 0x99), (uint8_t)(fid_rand() % 8));
            for (int f = 0; f < 12; f++)
                fid_poke8(c.ds, (uint16_t)(o + 0xAD + f), (uint8_t)(fid_rand() % 20));
            fid_poke8(c.ds, (uint16_t)(o + 0xAD + 3 + fid_rand() % 9), 0xFF);
            switch (fid_rand() % 3) {
            case 0:
                fid_poke16(c.ds, (uint16_t)(o + 0xA7), tlo);
                fid_poke16(c.ds, (uint16_t)(o + 0xA9), thi);
                break;
            case 1:
                fid_poke16(c.ds, (uint16_t)(o + 0xA7), (uint16_t)(tlo + (fid_rand() % 3) - 1));
                fid_poke16(c.ds, (uint16_t)(o + 0xA9), (uint16_t)(thi + (fid_rand() % 3) - 1));
                break;
            default:
                fid_poke16(c.ds, (uint16_t)(o + 0xA7), fid_rand16());
                fid_poke16(c.ds, (uint16_t)(o + 0xA9), fid_rand16());
                break;
            }
            fid_poke16(c.ds, (uint16_t)(o + 0xD1), (fid_rand() % 4) == 0 ? fid_rand16() : 0);
            fid_poke16(c.ds, (uint16_t)(o + 0xD3), (fid_rand() % 4) == 0 ? fid_rand16() : 0);
            fid_poke16(c.ds, (uint16_t)(o + 0xA5), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(o + 0x89), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(o + 0x8B), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(o + 0xA3), fid_rand16());
            fid_poke8(c.ds, (uint16_t)(o + 0x9A), (uint8_t)fid_rand());
            fid_poke8(c.ds, (uint16_t)(o + 0x88), (uint8_t)fid_rand());
        }
        a[0] = fid_rand16();
        a[1] = (i % 4) == 0 ? (uint16_t)(1 + fid_rand() % 3) : 0;
        fid_far_frame(&c, a, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_19962_lifted, animate_level_actors, &c);
    }
    fid_done("fn_19962");
    return 0;
}

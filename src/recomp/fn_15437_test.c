/*
 * Fidelity test for step_park_actor (fn_15437).
 * Far routine, one word argument (actor index). fn_031FF (stack check),
 * commit_actor_location (fn_14CAB) and update_park_actor (fn_14CFC) are
 * recording stubs (fn_05000, fn_01B4D, fn_141ED are also stubbed because
 * the verbatim lifted copy retains the unreachable tail after retf).
 * Actor record array is at 3000:0100; index covers 0..25 (with extra weight
 * on 0x15) and random fields exercise every wait, delay, step and Bresenham
 * branch. Stack at 8000:F000. Full CPU (including flags), full memory image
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

void catz_div0(const char *kind) { (void)kind; }

void step_park_actor(CPU *cpu);

FID_FAR_STUB(fn_14CAB, 0x14CAB)
void commit_actor_location(CPU *cpu) { fn_14CAB(cpu); }
FID_FAR_STUB(fn_14CFC, 0x14CFC)
void update_park_actor(CPU *cpu) { fn_14CFC(cpu); }
/* Unreachable tail callees referenced by the verbatim lifted copy */
FID_FAR_STUB(fn_05000, 0x05000)
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_141ED, 0x141ED)

static void fn_15437_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_15437");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_15437_000015;   /* ja 0x0015 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_15437_000015:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov dx, word ds:[0xA5F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov bx, word ds:[0xA5EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    flags_cmp16(cpu, cpu->si, 0x15);         /* cmp si, 0x15 */
    if (cc_ne(cpu)) goto L_fn_15437_00003E;  /* jne 0x003E */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)), 0x50); /* cmp word es:[bx+0x12], 0x50 */
    if (cc_e(cpu)) goto L_fn_15437_00003E;   /* je 0x003E */
    goto L_fn_15437_000120;                  /* jmp 0x0120 */
L_fn_15437_00003E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 0x0); /* cmp word es:[bx+0x1C], 0x0 */
    if (cc_e(cpu)) goto L_fn_15437_000096;   /* je 0x0096 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)), 0x2); /* cmp word es:[bx+0xC], 0x2 */
    if (cc_ne(cpu)) goto L_fn_15437_000074;  /* jne 0x0074 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov bx, word es:[bx+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B68))); /* mov al, byte ds:[bx+-0x5B68] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_15437_000088;  /* jne 0x0088 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(0x0)); /* mov word es:[bx+0x1C], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_14CAB(cpu);                           /* call 0xF874 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_15437_000088;                  /* jmp 0x0088 */
    goto L_fn_15437_000088;                  /* jmp 0x0088 */
L_fn_15437_000074:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1C)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x1C] */
    if (cc_ne(cpu)) goto L_fn_15437_000088;  /* jne 0x0088 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_14CAB(cpu);                           /* call 0xF874 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_15437_000088:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x1)); /* mov word es:[bx+0x14], 0x1 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_15437_000096:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 0x0); /* cmp word es:[bx+0x18], 0x0 */
    if (cc_ne(cpu)) goto L_fn_15437_000119;  /* jne 0x0119 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E)), 0x0); /* cmp word es:[bx+0x1E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_15437_0000B1;  /* jne 0x00B1 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_14CFC(cpu);                           /* call 0xF8C5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    goto L_fn_15437_0000B8;                  /* jmp 0x00B8 */
L_fn_15437_0000B1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x1E] */
L_fn_15437_0000B8:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20)), 0x0); /* cmp word es:[bx+0x20], 0x0 */
    if (cc_l(cpu)) goto L_fn_15437_0000DB;   /* jl 0x00DB */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x28))); /* mov ax, word es:[bx+0x28] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), cpu->ax))); /* add word es:[bx+0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x26))); /* mov ax, word es:[bx+0x26] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* add word es:[bx], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2A))); /* mov ax, word es:[bx+0x2A] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20)), cpu->ax))); /* add word es:[bx+0x20], ax */
    goto L_fn_15437_0000F5;                  /* jmp 0x00F5 */
L_fn_15437_0000DB:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x24))); /* mov ax, word es:[bx+0x24] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), cpu->ax))); /* add word es:[bx+0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x22))); /* mov ax, word es:[bx+0x22] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* add word es:[bx], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C))); /* mov ax, word es:[bx+0x2C] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x20)), cpu->ax))); /* add word es:[bx+0x20], ax */
L_fn_15437_0000F5:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word es:[bx+0x14] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)), 0x4); /* cmp word es:[bx+0x14], 0x4 */
    if (cc_ne(cpu)) goto L_fn_15437_000109;  /* jne 0x0109 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
L_fn_15437_000109:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16))); /* mov ax, word es:[bx+0x16] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x18], ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_15437_000119:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x18] */
L_fn_15437_000120:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_15437_000132;   /* ja 0x0132 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_15437_000132:;
    cpu->ax = (uint16_t)(0x3A);              /* mov ax, 0x3A */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA498);            /* mov ax, 0xA498 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_15437_000161;                  /* jmp 0x0161 */
L_fn_15437_00014A:;
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0153; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5B2C), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x5B2C], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_15437_000161:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_15437_00014A;   /* jl 0x014A */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_15437_00017E;                  /* jmp 0x017E */
L_fn_15437_00016A:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA5EE); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA5EE + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA5EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x12], 0xFFFF */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_15437_00017E:;
    flags_cmp16(cpu, cpu->si, 0x20);         /* cmp si, 0x20 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_15437_00016A;   /* jl 0x016A */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBF)); /* mov di, word ds:[0xBFBF] */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_15437_000197;  /* jne 0x0197 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFDF)); /* mov ax, word ds:[0xBFDF] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFE1); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFE1] */
    if (cc_e(cpu)) goto L_fn_15437_000197;   /* je 0x0197 */
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
L_fn_15437_000197:;
    mem_write16(cpu, cpu->ds, 0x452C, (uint16_t)(0x0)); /* mov word ds:[0x452C], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_15437_0001A6;                  /* jmp 0x01A6 */
L_fn_15437_0001A1:;
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1518F(cpu);                           /* call 0xFD58 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_15437_0001A6:;
    flags_cmp16(cpu, cpu->si, cpu->di);      /* cmp si, di */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_15437_0001A1;   /* jl 0x01A1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x452C)); /* mov ax, word ds:[0x452C] */
    mem_write16(cpu, cpu->ds, 0x452E, (uint16_t)(cpu->ax)); /* mov word ds:[0x452E], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8C), 0x0); /* cmp word ds:[0x6F8C], 0x0 */
    if (cc_ne(cpu)) goto L_fn_15437_0001D7;  /* jne 0x01D7 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 0x0); /* cmp word ds:[0xA5F6], 0x0 */
    if (cc_e(cpu)) goto L_fn_15437_0001D7;   /* je 0x01D7 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0xA5F6); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x01C4; recomp_div0("idiv16"); } } /* idiv word ds:[0xA5F6] */
    cpu->bx = (uint16_t)(0xB);               /* mov bx, 0xB */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5BD8), (uint16_t)(0x86)); /* mov word ds:[bx+-0x5BD8], 0x86 */
L_fn_15437_0001D7:;
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_141ED(cpu);                           /* call 0xEDB6 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x15437001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t rec_seg = 0x3000;
        uint16_t rec_base = 0x0100;
        fid_poke16(c.ds, 0xA5EE, rec_base);
        fid_poke16(c.ds, 0xA5F0, rec_seg);
        uint16_t idx = (i % 6) == 0 ? 0x15 : (uint16_t)(fid_rand() % 26);
        uint16_t rec = (uint16_t)(rec_base + idx * 0x30);
        for (int k = 0; k < 0x30; k += 2)
            fid_poke16(rec_seg, (uint16_t)(rec + k), fid_rand16());
        uint16_t loc_to = (uint16_t)(fid_rand() % 64);
        fid_poke16(rec_seg, (uint16_t)(rec + 0x6), loc_to);
        fid_poke8(c.ds, (uint16_t)(loc_to - 0x5B68), (i & 1) ? 0 : (uint8_t)(fid_rand() % 4));
        fid_poke16(rec_seg, (uint16_t)(rec + 0xC), (uint16_t)(fid_rand() % 4));
        fid_poke16(rec_seg, (uint16_t)(rec + 0x12), (i % 3) == 0 ? 0x50 : fid_rand16());
        fid_poke16(rec_seg, (uint16_t)(rec + 0x14), (uint16_t)(fid_rand() % 5));
        fid_poke16(rec_seg, (uint16_t)(rec + 0x18), (i % 3) == 0 ? 0 : (uint16_t)(fid_rand() % 4));
        fid_poke16(rec_seg, (uint16_t)(rec + 0x1C), (i % 2) == 0 ? 0 : (uint16_t)(fid_rand() % 3));
        fid_poke16(rec_seg, (uint16_t)(rec + 0x1E), (i % 3) == 0 ? 0 : (uint16_t)(fid_rand() % 4));
        uint16_t args[1] = { idx };
        fid_far_frame(&c, args, 1, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_15437_lifted, step_park_actor, &c);
    }
    fid_done("fn_15437");
    return 0;
}

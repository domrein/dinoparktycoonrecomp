/*
 * Fidelity test for place_flyby_critter (fn_1FE28).
 * Far (retf), entry 1D0A:2D88. No arguments, no frame. Stack check.
 * fn_08AB8, copy fn_04FB8, rand (fn_01B4D) and update_flyby_sound
 * (fn_1FF1C, near) are recording stubs. ds:[0x5EE7] is 0 in a quarter of
 * the cases (early return) and nonzero otherwise. Mouse x ds:[0xBA0E] and
 * y ds:[0xBA0C] cycle around the bounds 0x11, 0x31 and the computed right
 * and bottom limits, with random values too, so every rejection and the
 * placement run. DG_FONT ds:[0x97F9] points at 2000:3000; its word +0x96
 * and byte +0x98 are random small values. The placed count ds:[0x5EE5] is
 * 0..8, or 9 so the count reaches 10 and the record shift runs.
 * ds:[0x3DE4] is 0xFFFF or 0x0100. The stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void place_flyby_critter(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }

FID_FAR_STUB(fn_08AB8, 0x08AB8)
FID_FAR_STUB(fn_04FB8, 0x04FB8)
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_NEAR_STUB(fn_1FF1C, 0x1FF1C)

static void fn_1FE28_lifted(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FE28");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1FE28_00000B;   /* ja 0x000B */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1FE28_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE7), 0x0); /* cmp word ds:[0x5EE7], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1FE28_000015;  /* jne 0x0015 */
    goto L_fn_1FE28_0000F3;                  /* jmp 0x00F3 */
L_fn_1FE28_000015:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0E), 0x11); /* cmp word ds:[0xBA0E], 0x11 */
    if (cc_g(cpu)) goto L_fn_1FE28_00001F;   /* jg 0x001F */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_00001F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA0C), 0x31); /* cmp word ds:[0xBA0C], 0x31 */
    if (cc_g(cpu)) goto L_fn_1FE28_000029;   /* jg 0x0029 */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_000029:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->ax = (uint16_t)(0x13A);             /* mov ax, 0x13A */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x96)))); /* sub ax, word es:[bx+0x96] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBA0E)); /* cmp ax, word ds:[0xBA0E] */
    if (cc_a(cpu)) goto L_fn_1FE28_00003E;   /* ja 0x003E */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_00003E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x98))); /* mov al, byte es:[bx+0x98] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xB1);              /* mov dx, 0xB1 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFC)); /* add dx, 0xFFFC */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBA0C)); /* cmp dx, word ds:[0xBA0C] */
    if (cc_g(cpu)) goto L_fn_1FE28_000056;   /* jg 0x0056 */
    goto L_fn_1FE28_0000D8;                  /* jmp 0x00D8 */
L_fn_1FE28_000056:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA56)); /* push word ds:[0xBA56] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA54)); /* push word ds:[0xBA54] */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0E)); /* mov dx, word ds:[0xBA0E] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45F0), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45F0], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA0C)); /* mov dx, word ds:[0xBA0C] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EE), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EE], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE5)); /* mov ax, word ds:[0x5EE5] */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE3)); /* mov dx, word ds:[0x5EE3] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x45EC), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x45EC], dx */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x5EE5] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 0xA); /* cmp word ds:[0x5EE5], 0xA */
    if (cc_ne(cpu)) goto L_fn_1FE28_0000C1;  /* jne 0x00C1 */
    cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBA16);            /* mov ax, 0xBA16 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xBA10);            /* mov ax, 0xBA10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x5EE5, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5EE5), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x5EE5] */
L_fn_1FE28_0000C1:;
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00CA; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x0)); /* mov word ds:[0x5EE7], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1FE28_0000D8:;
    mem_write16(cpu, cpu->ds, 0x5EE7, (uint16_t)(0x1)); /* mov word ds:[0x5EE7], 0x1 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1FF1C(cpu);                           /* call 0x00F4 */
    push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x64);              /* mov bx, 0x64 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_1D0A; cpu->ip = 0x00EC; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write16(cpu, cpu->ds, 0x5EDD, (uint16_t)(cpu->dx)); /* mov word ds:[0x5EDD], dx */
L_fn_1FE28_0000F3:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1FE28001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x5EE7, (i % 4 == 0) ? 0 : (uint16_t)(1 + fid_rand() % 3));
        uint16_t w = (uint16_t)(fid_rand() % 40);
        uint8_t h = (uint8_t)(fid_rand() % 40);
        fid_poke16(c.ds, 0x97F9, 0x3000);
        fid_poke16(c.ds, 0x97FB, 0x2000);
        fid_poke16(0x2000, 0x3096, w);
        fid_poke8(0x2000, 0x3098, h);
        uint16_t x, y;
        switch (i % 6) {
        case 0: x = (uint16_t)(0x10 + fid_rand() % 3); y = (uint16_t)(fid_rand() % 200); break;
        case 1: x = (uint16_t)(fid_rand() % 320); y = (uint16_t)(0x30 + fid_rand() % 3); break;
        case 2: x = (uint16_t)(0x13A - w - 1 + fid_rand() % 3); y = (uint16_t)(fid_rand() % 200); break;
        case 3: x = (uint16_t)(fid_rand() % 320); y = (uint16_t)(0xB1 - h - 4 - 1 + fid_rand() % 3); break;
        case 4: x = (uint16_t)(0x40 + fid_rand() % 200); y = (uint16_t)(0x40 + fid_rand() % 80); break;
        default: x = fid_rand16(); y = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0xBA0E, x);
        fid_poke16(c.ds, 0xBA0C, y);
        fid_poke16(c.ds, 0x5EE5, (i % 5 == 0) ? 9 : (uint16_t)(fid_rand() % 9));
        fid_poke16(c.ds, 0x5EE3, (uint16_t)(fid_rand() % 3));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1D0A, ret_ip);
        fid_run(fn_1FE28_lifted, place_flyby_critter, &c);
    }
    fid_done("fn_1FE28");
    return 0;
}

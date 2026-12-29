/*
 * Fidelity test for update_actor_slots (fn_14326).
 * Near call with a far frame (push cs). No arguments. byte ds:[0x3DFE] is 0
 * (early exit) on a quarter of cases. The 10 11-byte slots at ds:0xA422 have
 * word +6 == 0xFFFF (free) on a quarter, word +8 zero on a quarter, and
 * word +0 around 0x280 so the > 0x280 exit and the arrival compare are both
 * hit; byte +0xA (actor index) is 0..0x2F. The arrival positions
 * ds:[0x4A12 + si*4] are set near the slot's word +0, sometimes equal. The
 * actor array far ds:[0xA5EE]/ds:[0xA5F0] is at ds:0x6000. ds:[0xA5F6] is
 * random. The callee stubs record their arguments; remove_park_actor
 * (fn_142D0), update_park_actor (fn_14CFC) and add_draw_list_entry
 * (fn_1426B) sometimes change slot fields, actor fields and ds:[0xA5F6],
 * which are re-read after the calls. ds:[0x3DE4] is 0xFFFF or 0x0100 (below
 * SP, so the stack check fires). The stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

static void mutate_slot(CPU *cpu)
{
    uint32_t r = fid_input();
    if (r % 5 == 0) {
        uint16_t s = (uint16_t)(0xA422 + (r >> 8) % 10 * 0xB);
        mem_write16(cpu, cpu->ds, (uint16_t)(s + 8), (uint16_t)(r >> 16));
        mem_write16(cpu, cpu->ds, s, (uint16_t)(r >> 4));
    }
    if (r % 7 == 0)
        mem_write16(cpu, cpu->ds, 0xA5F6, (uint16_t)(r >> 3));
}

void catz_div0(const char *kind) { (void)kind; }

void fn_142D0(CPU *cpu) { fid_stub(cpu, 0x142D0, 1); mutate_slot(cpu); }
void fn_14CFC(CPU *cpu) { fid_stub(cpu, 0x14CFC, 1); mutate_slot(cpu); }
void fn_1426B(CPU *cpu) { fid_stub(cpu, 0x1426B, 1); mutate_slot(cpu); }
FID_FAR_STUB(fn_01B4D, 0x01B4D)

void update_actor_slots(CPU *cpu);

static void fn_14326_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_14326");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_14326_000012;   /* ja 0x0012 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_14326_000012:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_14326_00001E;  /* jne 0x001E */
    goto L_fn_14326_00013F;                  /* jmp 0x013F */
L_fn_14326_00001E:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xA422)); /* mov word ss:[bp+-0x4], 0xA422 */
    goto L_fn_14326_000137;                  /* jmp 0x0137 */
L_fn_14326_00002B:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0xFFFF); /* cmp word es:[bx+0x6], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_14326_000038;  /* jne 0x0038 */
    goto L_fn_14326_000132;                  /* jmp 0x0132 */
L_fn_14326_000038:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* add word es:[bx], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0x0); /* cmp word es:[bx+0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_14326_000049;  /* jne 0x0049 */
    goto L_fn_14326_000116;                  /* jmp 0x0116 */
L_fn_14326_000049:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x280); /* cmp word es:[bx], 0x280 */
    if (cc_le(cpu)) goto L_fn_14326_000071;  /* jle 0x0071 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(0xFFFF)); /* mov word es:[bx+0x6], 0xFFFF */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov al, byte es:[bx+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_142D0(cpu);                           /* call 0xFFAA */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xA5F6, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA5F6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xA5F6] */
    goto L_fn_14326_000116;                  /* jmp 0x0116 */
L_fn_14326_000071:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4A12))); /* mov ax, word ds:[bx+0x4A12] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx)); /* cmp ax, word es:[bx] */
    if (cc_e(cpu)) goto L_fn_14326_000086;   /* je 0x0086 */
    goto L_fn_14326_000116;                  /* jmp 0x0116 */
L_fn_14326_000086:;
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x0)); /* mov word es:[bx+0x8], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov al, byte es:[bx+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5F0)); /* mov dx, word ds:[0xA5F0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA5EE)); /* mov bx, word ds:[0xA5EE] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov es, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x0)); /* mov word es:[bx+0xC], 0x0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x30)); /* add ax, 0x30 */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->dx = (uint16_t)(0xC);               /* mov dx, 0xC */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4744)); /* add ax, 0x4744 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0x0)); /* mov word es:[bx+0xA], 0x0 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x00F8; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov al, byte es:[bx+0xA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_14CFC(cpu);                           /* call 0x09D6 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_14326_000116:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, SEG_13C5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1426B(cpu);                           /* call 0xFF45 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_14326_000132:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0xB))); /* add word ss:[bp+-0x4], 0xB */
L_fn_14326_000137:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_ge(cpu)) goto L_fn_14326_00013F;  /* jge 0x013F */
    RECOMP_TICK(cpu);
    goto L_fn_14326_00002B;                  /* jmp 0x002B */
L_fn_14326_00013F:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x14326001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke8(c.ds, 0x3DFE, (uint8_t)(i % 4 == 0 ? 0 : 1));
        fid_poke16(c.ds, 0xA5EE, 0x6000);
        fid_poke16(c.ds, 0xA5F0, 0x2000);
        fid_poke16(c.ds, 0xA5F6, (uint16_t)(fid_rand() % 12));
        for (int s = 0; s < 10; s++) {
            uint16_t b = (uint16_t)(0xA422 + s * 0xB);
            uint16_t x = (uint16_t)(0x270 + fid_rand() % 0x20);
            if (i % 3 == 0) x = fid_rand16();
            fid_poke16(c.ds, b, x);
            fid_poke16(c.ds, (uint16_t)(b + 2), fid_rand16());
            fid_poke16(c.ds, (uint16_t)(b + 4), fid_rand16());
            uint16_t w6 = (fid_rand() % 4 == 0) ? 0xFFFF : fid_rand16();
            if (w6 == 0xFFFF && fid_rand() % 4) w6 = 1;
            fid_poke16(c.ds, (uint16_t)(b + 6), w6);
            uint16_t sp = (fid_rand() % 4 == 0) ? 0 : (uint16_t)(fid_rand() % 9) - 4;
            fid_poke16(c.ds, (uint16_t)(b + 8), sp);
            fid_poke8(c.ds, (uint16_t)(b + 0xA), (uint8_t)(fid_rand() % 0x30));
            uint16_t tgt = (fid_rand() % 2) ? (uint16_t)(x + sp) : fid_rand16();
            fid_poke16(c.ds, (uint16_t)(0x4A12 + s * 4), tgt);
        }
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x13C5, ret_ip);
        fid_run(fn_14326_lifted, update_actor_slots, &c);
    }
    fid_done("fn_14326");
    return 0;
}

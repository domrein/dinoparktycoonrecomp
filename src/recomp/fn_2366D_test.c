/*
 * Fidelity test for fn_2366D (refresh_store_ad_flags).
 * Stubs fn_031FF (stack check). fn_0BACC is a recording stub that returns
 * a far pointer in DX:AX to one of four scratch records (chosen by its
 * argument 0xD1 + i, with a random segment); fn_10224 and fn_0C2EF are
 * recording stubs.
 * The four ad flags ds:0x6895 are swept through all 16 zero/nonzero
 * patterns plus random values; the selected ad ds:0x6864 is -1, 0..3 or
 * random.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void refresh_store_ad_flags(CPU *cpu);

static uint16_t rec_seg;

/* fn_0BACC(id): far pointer to a record. */
void fn_0BACC(CPU *cpu)
{
    uint16_t id = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    fid_rec(cpu, 'C', 0x0BACC, cpu->sp);
    fid_rec(cpu, 'a', 0, id);
    (void)pop16(cpu);
    (void)pop16(cpu);
    cpu->ax = (uint16_t)(0x0100 + ((id - 0xD1) & 3) * 0x20);
    cpu->dx = rec_seg;
}

FID_FAR_STUB(fn_10224, 0x10224)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)

static void fn_2366D_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_2366D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2366D_000013;   /* ja 0x0013 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2366D_000013:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2366D_00007D;                  /* jmp 0x007D */
L_fn_2366D_000017:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xD1)); /* add ax, 0xD1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6895)), 0x0); /* cmp word ds:[bx+0x6895], 0x0 */
    if (cc_e(cpu)) goto L_fn_2366D_000072;   /* je 0x0072 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6864), cpu->si); /* cmp word ds:[0x6864], si */
    if (cc_ne(cpu)) goto L_fn_2366D_00006E;  /* jne 0x006E */
    mem_write16(cpu, cpu->ds, 0x6864, (uint16_t)(0xFFFF)); /* mov word ds:[0x6864], 0xFFFF */
L_fn_2366D_00006E:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2366D_000075;                  /* jmp 0x0075 */
L_fn_2366D_000072:;
    cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
L_fn_2366D_000075:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(cpu->di)); /* mov word es:[bx+0xE], di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2366D_00007D:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2366D_000017;   /* jl 0x0017 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2366D001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        rec_seg = (uint16_t)(0x3000 + (fid_rand() % 0x100));
        for (int k = 0; k < 4; k++) {
            uint16_t f;
            if (i % 3 == 0) f = (uint16_t)(((i / 3) >> k) & 1);
            else if (i % 3 == 1) f = (fid_rand() % 2) ? (uint16_t)(1 + fid_rand() % 5) : 0;
            else f = fid_rand16();
            fid_poke16(c.ds, (uint16_t)(0x6895 + 2 * k), f);
        }
        uint16_t sel;
        switch (i % 4) {
        case 0: sel = 0xFFFF; break;
        case 1: sel = (uint16_t)(fid_rand() % 4); break;
        case 2: sel = (uint16_t)(fid_rand() % 6); break;
        default: sel = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x6864, sel);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x202C, ret_ip);
        fid_run(fn_2366D_lifted, refresh_store_ad_flags, &c);
    }
    printf("fn_2366D: 4000 cases ok\n");
    return 0;
}

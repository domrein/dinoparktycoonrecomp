/*
 * Fidelity test for draw_store_building_counts (fn_235BF).
 * No arguments. fn_031FF, draw_shape_clipped fn_10224 and
 * mark_all_dirty_tiles fn_0C2EF are recording stubs. find_object_by_id
 * fn_0BACC is a recording stub returning 3000:1000 + 0x20 * (id - 0xCD).
 * The saved building counts ds:0xB914[0..3] are 0, 1, 2, 3, 4 or random;
 * the selected building ds:[0x6860] is -1..3 mostly, sometimes any word.
 * The stack is at 8000:F000. Full CPU (including flags), full memory image
 * and event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

FID_FAR_STUB(fn_10224, 0x10224)
FID_FAR_STUB(fn_0C2EF, 0x0C2EF)

/* find_object_by_id: returns 3000:1000 + 0x20 * (id - 0xCD), a record
 * area filled by the test. */
void fn_0BACC(CPU *cpu)
{
    uint16_t id = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    fid_stub(cpu, 0x0BACC, 1);
    cpu->ax = (uint16_t)(0x1000 + 0x20 * (uint16_t)(id - 0xCD));
    cpu->dx = 0x3000;
}

void draw_store_building_counts(CPU *cpu);

static void fn_235BF_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_235BF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_235BF_000012;   /* ja 0x0012 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_235BF_000012:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_235BF_0000A1;                  /* jmp 0x00A1 */
L_fn_235BF_000017:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x0); /* cmp word ds:[bx+-0x46EC], 0x0 */
    if (cc_e(cpu)) goto L_fn_235BF_0000A0;   /* je 0x00A0 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCD)); /* add ax, 0xCD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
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
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x3); /* cmp word ds:[bx+-0x46EC], 0x3 */
    if (cc_ge(cpu)) goto L_fn_235BF_000064;  /* jge 0x0064 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC))); /* mov ax, word ds:[bx+-0x46EC] */
    goto L_fn_235BF_000067;                  /* jmp 0x0067 */
L_fn_235BF_000064:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
L_fn_235BF_000067:;
    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->si)); /* add dx, si */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3)); /* add dx, 0x3 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46EC)), 0x3); /* cmp word ds:[bx+-0x46EC], 0x3 */
    if (cc_ne(cpu)) goto L_fn_235BF_0000A0;  /* jne 0x00A0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE), (uint16_t)(0x0)); /* mov word es:[bx+0xE], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6860), cpu->si); /* cmp word ds:[0x6860], si */
    if (cc_ne(cpu)) goto L_fn_235BF_0000A0;  /* jne 0x00A0 */
    mem_write16(cpu, cpu->ds, 0x6860, (uint16_t)(0xFFFF)); /* mov word ds:[0x6860], 0xFFFF */
L_fn_235BF_0000A0:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_235BF_0000A1:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    if (cc_ge(cpu)) goto L_fn_235BF_0000A9;  /* jge 0x00A9 */
    RECOMP_TICK(cpu);
    goto L_fn_235BF_000017;                  /* jmp 0x0017 */
L_fn_235BF_0000A9:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x235BF0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        for (int k = 0; k < 4; k++) {
            uint16_t v;
            switch (fid_rand() % 6) {
            case 0: v = 0; break;
            case 1: v = 1; break;
            case 2: v = 2; break;
            case 3: v = 3; break;
            case 4: v = 4; break;
            default: v = fid_rand16(); break;
            }
            fid_poke16(c.ds, (uint16_t)(0xB914 + 2 * k), v);
        }
        fid_poke16(c.ds, 0x6860, (i % 3) ? (uint16_t)(fid_rand() % 5 - 1) : fid_rand16());
        uint16_t args[1] = { 0 };
        int nargs = 0;
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, nargs, 0x1111, ret_ip);
        fid_run(fn_235BF_lifted, draw_store_building_counts, &c);
    }
    fid_done("fn_235BF");
    return 0;
}

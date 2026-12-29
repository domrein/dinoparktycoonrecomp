/*
 * Fidelity test for place_dino_hotspot (fn_13E5D).
 * Near call with a far frame (push cs). Arguments: far dino [bp+6]:[bp+8]
 * and far pen record [bp+0xA]:[bp+0xC]. The dino is at 3000:0xA5FA + k*0x40
 * (k 0..9), the pen record at 3000:0x0500, and the pen's ground table
 * pointer at pen +0x0C points to 4800:0x0100. dino +8 (x) is pen x_left
 * - 2..+40 so the table index stays inside the table. dino +0x2C is 5 on a
 * quarter of the cases. Species dino +0 is 0..30. The divide stub
 * (fn_0172F) computes the real quotient; the add_hotspot stub (fn_0B977)
 * records its seven argument words. ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires).
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases (the unreachable copy of clear_dino_slots after the retf is
 * not executed by either side).
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"
#include "multi_dino.h"

void place_dino_hotspot(CPU *cpu);

static uint32_t arg32(CPU *cpu, uint16_t off)
{
    return (uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + off)) |
           ((uint32_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + off + 2)) << 16);
}

/* fn_0172F: signed 32-bit quotient, retf 8. */
void fn_0172F(CPU *cpu)
{
    int32_t a = (int32_t)arg32(cpu, 4), b = (int32_t)arg32(cpu, 8);
    fid_rec(cpu, 'C', 0x0172F, cpu->sp);
    for (int k = 0; k < 4; k++)
        fid_rec(cpu, 'a', (uint32_t)k, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * k)));
    (void)pop16(cpu);
    (void)pop16(cpu);
    int32_t q = (b && !(a == INT32_MIN && b == -1)) ? a / b : 0;
    cpu->ax = (uint16_t)q;
    cpu->dx = (uint16_t)((uint32_t)q >> 16);
    cpu->sp = (uint16_t)(cpu->sp + 8);
}

FID_FAR_STUB(fn_0B977, 0x0B977)

static void fn_13E5D_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_13E5D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13E5D_000012;   /* ja 0x0012 */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13E5D_000012:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x40);              /* mov dx, 0x40 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 0xA5FA)); /* sub ax, 0xA5FA */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C54)); /* mov ax, word ds:[0x3C54] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x32], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0xC] */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->si + 0x8))); /* mov ax, word es:[si+0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* sub ax, word es:[si] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* sub ax, word es:[bx+0x18] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2C)), 0x5); /* cmp word es:[bx+0x2C], 0x5 */
    if (cc_ne(cpu)) goto L_fn_13E5D_00006C;  /* jne 0x006C */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xA))); /* sub word es:[bx+0xA], 0xA */
L_fn_13E5D_00006C:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3E8)); /* add ax, 0x3E8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x18)))); /* add ax, word es:[bx+0x18] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x16)))); /* add ax, word es:[bx+0x16] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)))); /* add ax, word es:[bx+0x14] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12)))); /* add ax, word es:[bx+0x12] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13E5D_0000CF;   /* ja 0x00CF */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13E5D_0000CF:;
    mem_write16(cpu, cpu->ds, 0x4526, (uint16_t)(0x0)); /* mov word ds:[0x4526], 0x0 */
    multi_dino_reset();
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA87A);            /* mov ax, 0xA87A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x13E5D001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[4];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t k = (uint16_t)(fid_rand() % 10);
        uint16_t dino = (uint16_t)(0xA5FA + k * 0x40);
        uint16_t pen = 0x0500;
        args[0] = dino; args[1] = 0x3000;
        args[2] = pen;  args[3] = 0x3000;
        uint16_t xl = (uint16_t)(fid_rand() % 300);
        fid_poke16(0x3000, pen, xl);
        fid_poke16(0x3000, (uint16_t)(pen + 0xC), 0x0100);
        fid_poke16(0x3000, (uint16_t)(pen + 0xE), 0x4800);
        int dx = (int)(fid_rand() % 43) - 2;
        fid_poke16(0x3000, (uint16_t)(dino + 8), (uint16_t)(xl + dx));
        fid_poke16(0x3000, dino, (uint16_t)(fid_rand() % 31));
        fid_poke16(0x3000, (uint16_t)(dino + 0x2C), (i % 4 == 0) ? 5 : (uint16_t)(fid_rand() % 10));
        fid_poke16(c.ds, 0x3C54, (uint16_t)(fid_rand() % 40));
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 4, 0x13C5, ret_ip);
        fid_run(fn_13E5D_lifted, place_dino_hotspot, &c);
    }
    fid_done("fn_13E5D");
    return 0;
}

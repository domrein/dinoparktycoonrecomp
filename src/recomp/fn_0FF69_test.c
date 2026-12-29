/*
 * Fidelity test for fn_0FF69 (clip_blit_rect).
 * DS = 0x2000. No callees besides the stack check fn_031FF (recording stub).
 * Out pair at 3000:0200, width word at 3000:0300, height word at 3000:0400.
 * Clip words ds:[0xA282..0xA288] are set to a small rectangle (top 10,
 * left 20, bottom 150, right 300) and x/y/width/height are chosen around
 * those edges (including negative values) so each of the six clip branches
 * runs with the flip flag zero and nonzero; other cases use random words.
 * Every 16th case points the width word at out[1] (alias) so the right-edge
 * test sees the left-edge write.
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void clip_blit_rect(CPU *cpu);

static void fn_0FF69_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FF69");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov di, word ss:[bp+0x16] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0FF69_000019;   /* ja 0x0019 */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0FF69_000019:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, cpu->es);                    /* push es */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->es, cpu->si, (uint16_t)(cpu->ax)); /* mov word es:[si], ax */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp dx, word ds:[0xA284] */
    if (cc_ge(cpu)) goto L_fn_0FF69_00003F;  /* jge 0x003F */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_0FF69_00003F;   /* je 0x003F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA284)); /* mov ax, word ds:[0xA284] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* sub word es:[bx], ax */
L_fn_0FF69_00003F:;
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp dx, word ds:[0xA284] */
    if (cc_ge(cpu)) goto L_fn_0FF69_000055;  /* jge 0x0055 */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_0FF69_000055;  /* jne 0x0055 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA284)); /* mov ax, word ds:[0xA284] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
L_fn_0FF69_000055:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
    if (cc_le(cpu)) goto L_fn_0FF69_00007C;  /* jle 0x007C */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_e(cpu)) goto L_fn_0FF69_00007C;   /* je 0x007C */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->es = _s; } /* les si, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->si))); /* add ax, word es:[si] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288))); /* sub ax, word ds:[0xA288] */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x2], ax */
L_fn_0FF69_00007C:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
    if (cc_le(cpu)) goto L_fn_0FF69_00009A;  /* jle 0x009A */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_0FF69_00009A;  /* jne 0x009A */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288))); /* sub ax, word ds:[0xA288] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* sub word es:[bx], ax */
L_fn_0FF69_00009A:;
    flags_cmp16(cpu, cpu->cx, mem_read16(cpu, cpu->ds, 0xA282)); /* cmp cx, word ds:[0xA282] */
    if (cc_ge(cpu)) goto L_fn_0FF69_0000AB;  /* jge 0x00AB */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA282)); /* mov ax, word ds:[0xA282] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
L_fn_0FF69_0000AB:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286)); /* cmp ax, word ds:[0xA286] */
    if (cc_le(cpu)) goto L_fn_0FF69_0000C5;  /* jle 0x00C5 */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286))); /* sub ax, word ds:[0xA286] */
    mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->ax))); /* sub word es:[bx], ax */
L_fn_0FF69_0000C5:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x0FF690001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[9];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        args[0] = 0x0200; args[1] = 0x3000;
        args[4] = 0x0300; args[5] = 0x3000;
        args[6] = 0x0400; args[7] = 0x3000;
        if ((i & 15) == 15) { args[4] = 0x0202; }
        if (i % 3 != 0) {
            static const int16_t xs[6] = {5, 20, 100, 290, 320, -30};
            static const int16_t ys[5] = {3, 10, 80, 140, 160};
            fid_poke16(c.ds, 0xA282, 10);
            fid_poke16(c.ds, 0xA284, 20);
            fid_poke16(c.ds, 0xA286, 150);
            fid_poke16(c.ds, 0xA288, 300);
            args[2] = (uint16_t)xs[(i / 3) % 6];
            args[3] = (uint16_t)ys[(i / 5) % 5];
            fid_poke16(0x3000, 0x0300, (uint16_t)(10 + (i * 7) % 60));
            fid_poke16(0x3000, 0x0400, (uint16_t)(5 + (i * 3) % 40));
            args[8] = (uint16_t)((i >> 1) & 1);
        } else {
            fid_poke16(c.ds, 0xA282, fid_rand16());
            fid_poke16(c.ds, 0xA284, fid_rand16());
            fid_poke16(c.ds, 0xA286, fid_rand16());
            fid_poke16(c.ds, 0xA288, fid_rand16());
            args[2] = fid_rand16();
            args[3] = fid_rand16();
            fid_poke16(0x3000, 0x0300, fid_rand16());
            fid_poke16(0x3000, 0x0400, fid_rand16());
            args[8] = (i & 4) ? fid_rand16() : 0;
        }
        fid_poke16(0x3000, 0x0200, 0x5555);
        fid_poke16(0x3000, 0x0202, 0x6666);

        fid_far_frame(&c, args, 9, 0x1111, ret_ip_for(i));
        fid_run(fn_0FF69_lifted, clip_blit_rect, &c);
    }
    fid_done("fn_0FF69");
    return 0;
}

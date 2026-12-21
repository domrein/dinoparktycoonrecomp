/*
 * Fidelity test for lock_handle (fn_2F498).
 * Arguments: far pointer to a handle, word for the error handler. No
 * stack check. fn_2F041 is a near recording stub whose ZF is forced
 * either way on alternate cases. The handle table is segment 0x3000,
 * end 60; the handle argument is 3000:entry (sometimes another
 * segment, sometimes offset >= end). Handle flags have bit 0x08 set
 * half the time, loader index random. The handle segment word +2
 * points at 4001 so the block header is at 4000. The loader table
 * ds:0x7442 holds near offsets; the indirect near call is recorded by
 * dispatch_near, which returns with ES = 4001. The error handler is
 * set or null.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void lock_handle(CPU *cpu);

void fn_2F041(CPU *cpu)
{
    fid_stub(cpu, 0x2F041, 0);
    if (fid_input() % 3) cpu->flags &= (uint16_t)~FLAG_ZF;
    else cpu->flags |= FLAG_ZF;
}

void dispatch_near(CPU *cpu, unsigned seg, unsigned off)
{
    fid_rec(cpu, 'N', seg, off);
    (void)pop16(cpu);
    cpu->es = 0x4001;
}

static void fn_2F498_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F498");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x8); /* test byte es:[di+0x4], 0x8 */
    if (cc_e(cpu)) goto L_fn_2F498_000074;   /* je 0x0074 */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x4))); /* push word es:[di+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->di)); /* push word es:[di] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov ax, word es:[di+0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F041(cpu);                           /* call 0xFBA9 */
    if (cc_ne(cpu)) goto L_fn_2F498_000046;  /* jne 0x0046 */
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x3)); /* mov word ds:[0x7430], 0x3 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
    if (cc_e(cpu)) goto L_fn_2F498_00003C;   /* je 0x003C */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x8) + 2)); cpu->dx = _o; cpu->es = _s; } /* les dx, word ss:[bp+0x8] */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2F498_00003C:;
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    goto L_fn_2F498_0000BC;                  /* jmp 0x00BC */
    /* nop */                                /* nop */
L_fn_2F498_000046:;
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    { uint8_t _r = cpu->al & 0x7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x7 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x7442))); /* mov si, word ds:[si+0x7442] */
    push16(cpu,0xFFFF); dispatch_near(cpu, SEG_2EE1, mem_read16(cpu, cpu->ds, cpu->si)); /* call word ds:[si] */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[di+0x2], dx */
    mem_write16(cpu, cpu->es, cpu->di, (uint16_t)(0x0)); /* mov word es:[di], 0x0 */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0xF7; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xF7 */
    push16(cpu, cpu->es);                    /* push es */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    mem_write16(cpu, cpu->es, 0x4, (uint16_t)(cpu->di)); /* mov word es:[0x4], di */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
L_fn_2F498_000074:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    if (cc_e(cpu)) goto L_fn_2F498_00007F;   /* je 0x007F */
    if (cc_ne(cpu)) goto L_fn_2F498_000086;  /* jne 0x0086 */
L_fn_2F498_00007F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7428)); /* mov ax, word ds:[0x7428] */
    flags_cmp16(cpu, cpu->di, cpu->ax);      /* cmp di, ax */
    if (cc_b(cpu)) goto L_fn_2F498_0000A7;   /* jb 0x00A7 */
L_fn_2F498_000086:;
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
    if (cc_e(cpu)) goto L_fn_2F498_0000A0;   /* je 0x00A0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2F498_0000A0:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    goto L_fn_2F498_0000BC;                  /* jmp 0x00BC */
    /* nop */                                /* nop */
L_fn_2F498_0000A7:;
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) | 0x20; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* or byte es:[di+0x4], 0x20 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dx, word es:[di+0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) | 0x20; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* or byte es:[0x8], 0x20 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_2F498_0000BC:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_args(CPU *c, uint16_t *args, int i)
{
    uint16_t off = (uint16_t)((fid_rand() % 12) * 5);
    args[0] = off;
    args[1] = (i % 6 == 0) ? 0x3001 : 0x3000;
    if (i % 6 == 1) args[0] = (uint16_t)(60 + fid_rand() % 20);
    uint16_t seg = args[1];
    uint8_t f = (uint8_t)fid_rand();
    if (i & 1) f |= 0x08; else f &= (uint8_t)~0x08;
    fid_poke8(seg, (uint16_t)(args[0] + 4), f);
    fid_poke16(seg, (uint16_t)(args[0] + 2), 0x4001);
    fid_poke16(seg, args[0], (uint16_t)fid_rand());
    (void)c;
}
int main(void)
{
    fid_init(0x2F498001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x7424, 0x3000);
        fid_poke16(c.ds, 0x7428, 60);
        for (int k = 0; k < 8; k++)
            fid_poke16(c.ds, (uint16_t)(0x7442 + 2 * k), (uint16_t)(0x1000 + 0x10 * k));
        if (fid_input() % 2) { fid_poke16(c.ds, 0x7434, 0); fid_poke16(c.ds, 0x7436, 0); }
        else { fid_poke16(c.ds, 0x7434, 0x0700); fid_poke16(c.ds, 0x7436, 0x2EE1); }
        uint16_t args[3] = { 0, 0, 0 };
        for (int k = 0; k < 3; k++) args[k] = fid_rand16();
        setup_args(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 3, 0x2EE1, ret_ip);
        fid_run(fn_2F498_lifted, lock_handle, &c);
    }
    fid_done("fn_2F498");
    return 0;
}

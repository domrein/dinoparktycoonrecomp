/*
 * Fidelity test for fade_out_palette (fn_0F5C8).
 * No arguments. fn_031FF (stack check), fn_04FB8 (copy) and fn_0F57D
 * are recording stubs; fn_04FB8 copies 0x300 bytes from the source far
 * pointer to the destination like the real copy. Byte ds:[0x3DF2] is 0
 * or not; word ds:[0xA280] is 0x100 or not. The palette slot far
 * ds:[0xA2AA] is recorded by dispatch_far. The palette ds:0x9DBF is
 * random.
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

void fade_out_palette(CPU *cpu);

FID_FAR_STUB(fn_0F57D, 0x0F57D)
void fn_04FB8(CPU *cpu)
{
    uint16_t sp = cpu->sp;
    uint16_t doff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 4));
    uint16_t dseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 6));
    uint16_t soff = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 8));
    uint16_t sseg = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 10));
    uint16_t n = mem_read16(cpu, cpu->ss, (uint16_t)(sp + 12));
    fid_stub(cpu, 0x04FB8, 1);
    for (uint16_t k = 0; k < n; k++)
        mem_write8(cpu, dseg, (uint16_t)(doff + k), mem_read8(cpu, sseg, (uint16_t)(soff + k)));
}

static void fn_0F5C8_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0F5C8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x304)); /* sub sp, 0x304 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0F5C8_000014;   /* ja 0x0014 */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0F5C8_000014:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0F5C8_00008B;  /* jne 0x008B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA280), 0x100); /* cmp word ds:[0xA280], 0x100 */
    if (cc_ne(cpu)) goto L_fn_0F5C8_000082;  /* jne 0x0082 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x9DBF)); /* mov word ss:[bp+-0x4], 0x9DBF */
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->di = (uint16_t)(0x10);              /* mov di, 0x10 */
    goto L_fn_0F5C8_00007C;                  /* jmp 0x007C */
L_fn_0F5C8_000048:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_0F5C8_000061;                  /* jmp 0x0061 */
L_fn_0F5C8_00004C:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->di; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul di */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x304), (uint8_t)(cpu->al)); /* mov byte ss:[bp+si+-0x304], al */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0F5C8_000061:;
    flags_cmp16(cpu, cpu->si, 0x300);        /* cmp si, 0x300 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0F5C8_00004C;   /* jl 0x004C */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x304)); /* lea ax, word ss:[bp+-0x304] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
L_fn_0F5C8_00007C:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    RECOMP_TICK(cpu);
    if (cc_ge(cpu)) goto L_fn_0F5C8_000048;  /* jge 0x0048 */
    goto L_fn_0F5C8_000086;                  /* jmp 0x0086 */
L_fn_0F5C8_000082:;
    push16(cpu, SEG_0F0B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0F57D(cpu);                           /* call 0xFFB5 */
L_fn_0F5C8_000086:;
    mem_write8(cpu, cpu->ds, 0x3DF2, (uint8_t)(0x1)); /* mov byte ds:[0x3DF2], 0x1 */
L_fn_0F5C8_00008B:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0F5C8_00009C;   /* ja 0x009C */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0F5C8_00009C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0F5C8_0000DB;   /* je 0x00DB */
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA280), 0x100); /* cmp word ds:[0xA280], 0x100 */
    if (cc_ne(cpu)) goto L_fn_0F5C8_0000D6;  /* jne 0x00D6 */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0F5C8_0000D6:;
    mem_write8(cpu, cpu->ds, 0x3DF2, (uint8_t)(0x0)); /* mov byte ds:[0x3DF2], 0x0 */
L_fn_0F5C8_0000DB:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_args(CPU *c, uint16_t *args, int i) { (void)c; (void)args; (void)i; }
int main(void)
{
    fid_init(0x0F5C8001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(c.ds, 0x3DF2, (i % 4 == 0) ? 1 : (i % 9 == 0) ? (uint8_t)(fid_rand() & 0xFF) : 0);
        fid_poke16(c.ds, 0xA280, (i % 3 == 0) ? (uint16_t)(fid_rand() % 0x200) : 0x100);
        fid_poke16(c.ds, 0xA2AA, 0x0200);
        fid_poke16(c.ds, 0xA2AC, 0x0F0B);
        uint16_t args[1] = { 0 };
        for (int k = 0; k < 0; k++) args[k] = fid_rand16();
        setup_args(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 0, 0x0F0B, ret_ip);
        fid_run(fn_0F5C8_lifted, fade_out_palette, &c);
    }
    fid_done("fn_0F5C8");
    return 0;
}

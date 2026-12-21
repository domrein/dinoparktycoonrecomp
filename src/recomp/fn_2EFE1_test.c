/*
 * Fidelity test for alloc_mem (fn_2EFE1).
 * One word argument: size in bytes (0 on some cases, small, multiple of
 * 16, or random). fn_031FF is the harness stub. fn_2F041 is a near
 * recording stub that leaves ES at a block header in segment 0x3100 and
 * scripts ZF. INT 21h goes to the harness int_handler (scripted CF).
 * Word ds:[0x7424] is 0 on half the cases, else nonzero.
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

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }
/* fn_2F041: find paragraphs. Leaves ES at a block header. */
void fn_2F041(CPU *cpu)
{
    fid_stub(cpu, 0x2F041, 0);
    cpu->es = 0x3100;
}

void alloc_mem(CPU *cpu);


static void fn_2EFE1_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2EFE1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_ne(cpu)) goto L_fn_2EFE1_000013;  /* jne 0x0013 */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    goto L_fn_2EFE1_00004A;                  /* jmp 0x004A */
    /* nop */                                /* nop */
L_fn_2EFE1_000013:;
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
    if (cc_e(cpu)) goto L_fn_2EFE1_00001F;   /* je 0x001F */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
L_fn_2EFE1_00001F:;
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x7424), 0x0); /* cmp word ds:[0x7424], 0x0 */
    if (cc_e(cpu)) goto L_fn_2EFE1_000051;   /* je 0x0051 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F041(cpu);                           /* call 0x0060 */
    if (cc_ne(cpu)) goto L_fn_2EFE1_000039;  /* jne 0x0039 */
L_fn_2EFE1_00002C:;
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x2)); /* mov word ds:[0x7430], 0x2 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    goto L_fn_2EFE1_00004A;                  /* jmp 0x004A */
    /* nop */                                /* nop */
L_fn_2EFE1_000039:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->es, 0x4, (uint16_t)(cpu->ax)); /* mov word es:[0x4], ax */
    { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) | 0x20; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* or byte es:[0x8], 0x20 */
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_2EFE1_00004A:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2EFE1_000051:;
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ah = (uint8_t)(0x48);               /* mov ah, 0x48 */
    dos_int21(cpu);                          /* int 0x21 */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_2EFE1_00002C;   /* jb 0x002C */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    RECOMP_TICK(cpu);
    goto L_fn_2EFE1_00004A;                  /* jmp 0x004A */
L_fn_2EFE1_000060:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x0359 */
    if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F0CD(cpu);                           /* call 0x00EC */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x0359 */
    if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F3C6(cpu);                           /* call 0x03E5 */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    if (cc_e(cpu)) goto L_fn_2EFE1_000085;   /* je 0x0085 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x0359 */
    if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F0CD(cpu);                           /* call 0x00EC */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F33A(cpu);                           /* call 0x0359 */
    if (cc_ne(cpu)) goto L_fn_2EFE1_000097;  /* jne 0x0097 */
L_fn_2EFE1_000085:;
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2F87F(cpu);                           /* call 0x089E */
    if (cc_b(cpu)) goto L_fn_2EFE1_00008E;   /* jb 0x008E */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    RECOMP_TICK(cpu);
    goto L_fn_2EFE1_000060;                  /* jmp 0x0060 */
L_fn_2EFE1_00008E:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x2)); /* mov word ds:[0x7430], 0x2 */
    flags_cmp8(cpu, cpu->al, cpu->al);       /* cmp al, al */
L_fn_2EFE1_000097:;
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2EFE10001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[1] = { 0 };
        switch (i % 5) {
        case 0: args[0] = 0; break;
        case 1: args[0] = (uint16_t)(fid_rand() % 0x400); break;
        case 2: args[0] = (uint16_t)((fid_rand() % 0x40) * 16); break;
        default: args[0] = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x7424, (i & 1) ? 0 : (uint16_t)(0x3200 + fid_rand() % 16));
        fid_poke16(c.ds, 0x7430, fid_rand16());
        fid_poke16(0x3100, 0x4, fid_rand16());
        fid_poke8(0x3100, 0x8, (uint8_t)fid_rand());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1111, ret_ip);
        fid_run(fn_2EFE1_lifted, alloc_mem, &c);
    }
    fid_done("fn_2EFE1");
    return 0;
}

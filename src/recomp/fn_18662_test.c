/*
 * Fidelity test for cycle_rainbow_palette (fn_18662).
 * Far routine, arguments first_color (ss:[bp+6]) and last_color (ss:[bp+8]).
 * Exercises all four rainbow RGB state-machine branches (rising < 0x3C,
 * falling != 0, index rotation with rising != 0, index wrap rising == 0),
 * plus both first_color == last_color and first_color != last_color.
 * Stubs fn_031FF, fn_0EEDB, fn_04FB8, fn_101F0. ds:[0x3DE4] is 0 on a
 * quarter of the cases else 0xFFFF. DS is 0x2000, stack at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

FID_FAR_STUB(fn_0EEDB, 0x0EEDB)
FID_FAR_STUB(fn_04FB8, 0x04FB8)
FID_FAR_STUB(fn_101F0, 0x101F0)

static void fn_18662_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_18662");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_18662_000016;   /* ja 0x0016 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_18662_000016:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov al, byte ds:[0x5687] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684)), 0x3C); /* cmp byte ds:[bx+0x5684], 0x3C */
    if (cc_ae(cpu)) goto L_fn_18662_00003F;  /* jae 0x003F */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov al, byte ds:[0x5687] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684))); /* mov al, byte ds:[bx+0x5684] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x4)); /* add al, 0x4 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov dl, byte ds:[0x5687] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684), (uint8_t)(cpu->al)); /* mov byte ds:[bx+0x5684], al */
    goto L_fn_18662_000087;                  /* jmp 0x0087 */
L_fn_18662_00003F:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5688)); /* mov al, byte ds:[0x5688] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684)), 0x0); /* cmp byte ds:[bx+0x5684], 0x0 */
    if (cc_e(cpu)) goto L_fn_18662_000068;   /* je 0x0068 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5688)); /* mov al, byte ds:[0x5688] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684))); /* mov al, byte ds:[bx+0x5684] */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xFC)); /* add al, 0xFC */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5688)); /* mov dl, byte ds:[0x5688] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5684), (uint8_t)(cpu->al)); /* mov byte ds:[bx+0x5684], al */
    goto L_fn_18662_000087;                  /* jmp 0x0087 */
L_fn_18662_000068:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x5687), 0x0); /* cmp byte ds:[0x5687], 0x0 */
    if (cc_e(cpu)) goto L_fn_18662_00007D;   /* je 0x007D */
    { int _cf = cf(cpu); mem_write8(cpu, cpu->ds, 0x5687, (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ds, 0x5687), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ds:[0x5687] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5687)); /* mov al, byte ds:[0x5687] */
    { int _cf = cf(cpu); cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc al */
    mem_write8(cpu, cpu->ds, 0x5688, (uint8_t)(cpu->al)); /* mov byte ds:[0x5688], al */
    goto L_fn_18662_000087;                  /* jmp 0x0087 */
L_fn_18662_00007D:;
    mem_write8(cpu, cpu->ds, 0x5687, (uint8_t)(0x2)); /* mov byte ds:[0x5687], 0x2 */
    mem_write8(cpu, cpu->ds, 0x5688, (uint8_t)(0x0)); /* mov byte ds:[0x5688], 0x0 */
L_fn_18662_000087:;
    flags_cmp16(cpu, cpu->di, cpu->si);      /* cmp di, si */
    if (cc_e(cpu)) goto L_fn_18662_00009D;   /* je 0x009D */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0EEDB(cpu);                           /* call 0D88:165B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_18662_00009D:;
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5684);            /* mov ax, 0x5684 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9DBF)); /* add ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9DBF);            /* mov ax, 0x9DBF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_101F0(cpu);                           /* call 0F0B:1140 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void cycle_rainbow_palette(CPU *cpu);

int main(void)
{
    fid_init(0x186620001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t first = (uint16_t)(fid_rand() & 0xFF);
        uint16_t last = ((i & 3) == 0) ? first : (uint16_t)(fid_rand() & 0xFF);
        uint16_t a[2] = { first, last };
        uint8_t rise = (uint8_t)(fid_rand() % 3);
        uint8_t fall = (uint8_t)(fid_rand() % 3);
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke8(c.ds, 0x5687, rise);
        fid_poke8(c.ds, 0x5688, fall);
        for (int k = 0; k < 3; k++) {
            uint32_t r = fid_rand();
            uint8_t v = ((r & 3) == 0) ? 0x00 : ((r & 3) == 1 ? 0x3C : (uint8_t)(r & 0x3F));
            fid_poke8(c.ds, (uint16_t)(0x5684 + k), v);
        }
        fid_far_frame(&c, a, 2, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_18662_lifted, cycle_rainbow_palette, &c);
    }
    fid_done("fn_18662");
    return 0;
}

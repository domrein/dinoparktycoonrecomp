/*
 * fn_1834F_test.c - fidelity test for top_ten_insert (top_ten_insert.c).
 *
 * Stubs fn_031FF (stack check) with a recording stub. fn_18228 (load top
 * ten, near) records its arguments and fills the 10 entries of 0x19 bytes
 * at its far pointer argument with scores, descending from a base that
 * depends on the scripted input, sometimes with ties. fn_05071 (block
 * move) really copies its (9 - rank) * 0x19 bytes so the shift of the
 * lower entries is visible in memory. The other callees (fn_0C596,
 * get_string fn_195ED, strcpy fn_05E79, strcat fn_05DCD, message_box
 * fn_130A0, save top ten fn_181AB) are recording stubs.
 * Committed cash ds:0x5C3A is chosen around the table scores (above the
 * first, between entries, equal to an entry, below the last, negative), or
 * random, so every rank 0..10 is reached.
 * The stack is placed at 8000:F000 so the 0x15E-byte frame cannot overlap
 * DGROUP (DS 0x2000).
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void top_ten_insert(CPU *cpu);

FID_FAR_STUB(fn_0C596, 0x0C596)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_05E79, 0x05E79)
FID_FAR_STUB(fn_05DCD, 0x05DCD)
FID_FAR_STUB(fn_130A0, 0x130A0)
FID_NEAR_STUB(fn_181AB, 0x181AB)

/* fn_18228: near; argument far pointer (off at ss:sp+4, seg at ss:sp+6). */
void fn_18228(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    fid_stub(cpu, 0x18228, 0);
    int32_t base = (int32_t)(int16_t)cpu->ax * 16;
    int32_t step = (int32_t)((cpu->dx & 0x3F) + 1) * 7;
    int ties = cpu->bx & 1;
    for (int k = 0; k < 10; k++) {
        for (int b = 0; b < 0x15; b++)
            mem_write8(cpu, seg, (uint16_t)(off + k * 0x19 + b), (uint8_t)('A' + (k + b) % 26));
        int32_t score = base - step * (ties ? k / 2 : k);
        mem_write16(cpu, seg, (uint16_t)(off + k * 0x19 + 0x15), (uint16_t)score);
        mem_write16(cpu, seg, (uint16_t)(off + k * 0x19 + 0x17), (uint16_t)((uint32_t)score >> 16));
    }
}

/* fn_05071: far; args dst off, dst seg, src off, src seg, n (dst last pushed). */
void fn_05071(CPU *cpu)
{
    uint16_t dst_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t dst_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    uint16_t src_off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 8));
    uint16_t src_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 10));
    uint16_t n = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 12));
    uint8_t tmp[256];
    if (n > 256) n = 256;
    for (uint16_t k = 0; k < n; k++)
        tmp[k] = mem_read8(cpu, src_seg, (uint16_t)(src_off + k));
    fid_stub(cpu, 0x05071, 1);
    for (uint16_t k = 0; k < n; k++)
        mem_write8(cpu, dst_seg, (uint16_t)(dst_off + k), tmp[k]);
}

static void fn_1834F_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_1834F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x15E)); /* sub sp, 0x15E */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1834F_000014;   /* ja 0x0014 */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1834F_000014:;
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea ax, word ss:[bp+-0xFA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_18228(cpu);                           /* call 0xFED9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_1834F_000054;                  /* jmp 0x0054 */
L_fn_1834F_00002F:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xE5)); /* lea dx, word ss:[bp+-0xE5] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word ss:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov dx, word ss:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
    if (cc_g(cpu)) goto L_fn_1834F_000053;   /* jg 0x0053 */
    if (cc_l(cpu)) goto L_fn_1834F_000059;   /* jl 0x0059 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
    if (cc_b(cpu)) goto L_fn_1834F_000059;   /* jb 0x0059 */
L_fn_1834F_000053:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_1834F_000054:;
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1834F_00002F;   /* jl 0x002F */
L_fn_1834F_000059:;
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
    if (cc_ne(cpu)) goto L_fn_1834F_000061;  /* jne 0x0061 */
    goto L_fn_1834F_00016B;                  /* jmp 0x016B */
L_fn_1834F_000061:;
    cpu->ax = (uint16_t)(0x97);              /* mov ax, 0x97 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x56FC);            /* mov ax, 0x56FC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05DCD(cpu);                           /* call 0000:5DCD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x56FE);            /* mov ax, 0x56FE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05DCD(cpu);                           /* call 0000:5DCD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCE3);            /* mov ax, 0xCCE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x15E)); /* lea ax, word ss:[bp+-0x15E] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_130A0(cpu);                           /* call 10AE:25C0 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, cpu->di, 0x9);          /* cmp di, 0x9 */
    if (cc_e(cpu)) goto L_fn_1834F_0000F0;   /* je 0x00F0 */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea dx, word ss:[bp+-0xFA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xE1)); /* lea dx, word ss:[bp+-0xE1] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05071(cpu);                           /* call 0000:5071 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1834F_0000F0:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCE3);            /* mov ax, 0xCCE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea dx, word ss:[bp+-0xFA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    push16(cpu, cpu->ss);                    /* push ss */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0xE5)); /* lea dx, word ss:[bp+-0xE5] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov dx, word ds:[0x5C3C] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov bx, word ds:[0x5C3A] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->si + 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[si+0x2], dx */
    mem_write16(cpu, cpu->ss, cpu->si, (uint16_t)(cpu->bx)); /* mov word ss:[si], bx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xFA)); /* lea ax, word ss:[bp+-0xFA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_181AB(cpu);                           /* call 0xFE5C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_1834F_000159;  /* jne 0x0159 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x10)); /* mov word ds:[0x3C5C], 0x10 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xCCE3);            /* mov ax, 0xCCE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xA8A2);            /* mov ax, 0xA8A2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05E79(cpu);                           /* call 0000:5E79 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1834F_000159:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xE)); /* mov word ds:[0x3C5C], 0xE */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1834F_00016B:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x11)); /* mov word ds:[0x3C5C], 0x11 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void poke32(uint16_t seg, uint16_t off, uint32_t v)
{
    fid_poke16(seg, off, (uint16_t)v);
    fid_poke16(seg, (uint16_t)(off + 2), (uint16_t)(v >> 16));
}

int main(void)
{
    fid_init(0x1834F001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint32_t cash;
        switch (i % 6) {
        case 0: cash = 0x7FFFFFFF; break;
        case 1: cash = 0x80000000u; break;
        case 2: cash = (uint32_t)(int32_t)((int)(fid_rand() % 2000) - 1000); break;
        case 3: cash = ((uint32_t)fid_rand16() << 16) | fid_rand16(); break;
        case 4: cash = 0; break;
        default: cash = fid_rand16(); break;
        }
        poke32(c.ds, 0x5C3A, cash);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x17E5, ret_ip);
        fid_run(fn_1834F_lifted, top_ten_insert, &c);
    }
    fid_done("fn_1834F");
    return 0;
}
